#include "Common.h"

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Connection.h"
#include "Log.h"
#include "Record.h"
#include "System.h"
#include "Error.h"
#include "Sync.h"
#include "FileSet.h"

extern void StartSockets(void);

class Requests {
public:
	void Push(char *req)
	{
		q.push_back(strdup(req));
	}

	char *Top(void)
	{
		return q.front();
	}

	void Pop(void)
	{
		free(q.front());
		q.pop_front();
	}

	bool Empty(void)
	{
		return q.empty();
	}

	deque<char *> q;
};

class WinConnection : public Connection {
public:
	WinConnection(char *host, int port);
	WinConnection(int s);
	~WinConnection();

	char *GetLocalAddress(void);
	char *GetRemoteAddress(void);

	virtual bool IsClosed(void);
	virtual bool HasReply(void);
	virtual void MakeRequest(char *req);
	virtual void GetReply(char *repl);
	virtual void Add(FileSet *fs);

	bool isOpen;
	SOCKET sock;
	sockaddr_in addr;

	bool hasReply;
	int replyBytes;
	char replyBuffer[512];
	int extraBytes;
	char extraBuffer[512];

	Requests requests;
	void SendRequests(void);
};

static char addrStr[32];

Connection *Connection::Build(const char *addr)
{
	StartSockets();
	char host[128];
	strcpy(host, addr);
	char *port = strchr(host, ':');
	*port++ = 0;
	int portNum = atoi(port);
	WinConnection *conn = new WinConnection(host, portNum);
	if (!conn->isOpen)
	{
		delete conn;
		return NULL;
	}
	return conn;
}

Connection *Connection::Build(int sock)
{
	Connection *conn = new WinConnection(sock);
	return conn;
}

Connection::~Connection()
{
}

WinConnection::~WinConnection()
{
	if (isOpen)
		closesocket(sock);
}

static bool IsIP(char *host)
{
	char *p = host;
	int dots = 0;
	while (true)
	{
		int c = *p++;
		if (c == 0)
			return dots == 3;
		else if (c == '.')
			++dots;
		else if (c < '0')
			return false;
		else if (c > '9')
			return false;
	}
}

WinConnection::WinConnection(char *host, int port)
{
	isOpen = false;
	hasReply = false;
	replyBytes = 0;
	extraBytes = 0;
	// if playing a recording
	if (Record::IsPlaying())
	{
		// read connection info from recording
		RecordData(sock);
		RecordData(addr);
		RecordData(isOpen);
		return;
	}
	//
	u_long host_ip;
	if (IsIP(host))
		host_ip = inet_addr(host);
	else
	{
		hostent *hostEnt = gethostbyname(host);
		if (hostEnt == NULL)
		{
			consoleLog.Print("cant find host %s\n", host);
			return;
		}
		memcpy(&host_ip, hostEnt->h_addr_list[0], sizeof(host_ip));
	}
	sock = socket(AF_INET, SOCK_STREAM, 0);
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	addr.sin_addr.S_un.S_addr = host_ip;
	if (connect(sock, (sockaddr *)&addr, sizeof(addr)) == 0)
		isOpen = true;
	else
	{
		int err = WSAGetLastError();
		consoleLog.Print("cant open %s, error %d\n", GetRemoteAddress(), err);
	}
	// if making a recording
	if (Record::mode == REC_WRITE)
	{
		// save connection info
		RecordData(sock);
		RecordData(addr);
		RecordData(isOpen);
	}
	// make the socket non blocking
	if (isOpen)
	{
		u_long arg = 1;
		ioctlsocket(sock, FIONBIO, &arg);
	}
}

WinConnection::WinConnection(int s)
{
	sock = s;
	isOpen = true;
	//
	hasReply = false;
	replyBytes = 0;
	extraBytes = 0;
	// make the socket non blocking
	if (isOpen)
	{
		u_long arg = 1;
		ioctlsocket(sock, FIONBIO, &arg);
	}
}

void WinConnection::Add(FileSet *fs)
{
	fs->Set(sock);
}

bool WinConnection::IsClosed(void)
{
	return !isOpen;
}

bool WinConnection::HasReply(void)
{
	Sync::Check(hasReply, SYN_LOCAL);
	if (hasReply)
		return true;
	while (true)
	{
		// copy extra bytes
		int i;
		for (i = 0; i < extraBytes; ++i)
		{
			char c = extraBuffer[i];
			if (c == '\n')
			{
				// finish off reply
				replyBuffer[replyBytes] = 0;
				hasReply = true;
				// move extra bytes forward in buffer
				++i;
				extraBytes -= i;
				memcpy(extraBuffer, extraBuffer + i, extraBytes);
				return true;
			}
			replyBuffer[replyBytes++] = c;
		}
		extraBytes = 0;
		// try to read bytes to extra buffer
		if (!Record::IsPlaying())
			extraBytes = recv(sock, extraBuffer, SIZEOF(extraBuffer), 0);
		RecordData(extraBytes);
		if (extraBytes < 0)
		{
			int err;
			if (!Record::IsPlaying())
				err = WSAGetLastError();
			RecordData(err);
			if (err == WSAEWOULDBLOCK)
				break;
			consoleLog.Print("cant recv, error %d\n", err);
			isOpen = false;
			break;
		}
		RecordData(extraBuffer, extraBytes);
	}
	SendRequests();
	return hasReply;
}

void WinConnection::MakeRequest(char *req)
{
	char buf[512];
	strcpy(buf, req);
	strcat(buf, "\n");
	requests.Push(buf);
	SendRequests();
}

void WinConnection::GetReply(char *repl)
{
	if (!HasReply())
	{
		repl[0] = 0;
		return;
	}
	strcpy(repl, replyBuffer);
	replyBytes = 0;
	hasReply = false;
}

char *WinConnection::GetRemoteAddress(void)
{
	sprintf(addrStr, "%s:%d",
		inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
	return addrStr;
}

char *WinConnection::GetLocalAddress(void)
{
	sockaddr_in laddr;
	int len = sizeof(laddr);
	getsockname(sock, (sockaddr *)&laddr, &len);
	sprintf(addrStr, "%s:%d",
		inet_ntoa(laddr.sin_addr), ntohs(laddr.sin_port));
	return addrStr;
}


void WinConnection::SendRequests(void)
{
	Sync::Check(isOpen, SYN_LOCAL);
	if (!isOpen)
		return;
	while (true)
	{
		bool empty = requests.Empty();
		Sync::Check(empty, SYN_LOCAL);
		if (requests.Empty())
			break;
		char *buf = requests.Top();
		int sent;
		if (!Record::IsPlaying())
			sent = send(sock, buf, strlen(buf), 0);
		RecordData(sent);
		Sync::Check(sent, SYN_LOCAL);
		if (sent == SOCKET_ERROR)
		{
			int err;
			if (Record::mode != REC_READ)
				err = WSAGetLastError();
			RecordData(err);
			if (err == WSAEWOULDBLOCK)
				break;
			isOpen = false;
			consoleLog.Print("cant send, error %d\n", err);
			break;
		}
		requests.Pop();
	}
}

void StopSockets(void)
{
	if (!Record::IsPlaying())
		WSACleanup();
}

void StartSockets(void)
{
	static bool started = false;
	if (started)
		return;
	started = true;

	WORD wVersionRequested;
	WSADATA wsaData;
	int err;
	
	wVersionRequested = MAKEWORD( 1, 1 );

	if (!Record::IsPlaying())
		err = WSAStartup( wVersionRequested, &wsaData );
	RecordData(err);
	if ( err != 0 ) {
		/* Tell the user that we could not find a usable */
		/* WinSock DLL.                                  */
		return;
	}
	RecordData(wsaData.wVersion);
	
	/* Confirm that the WinSock DLL supports 1.1.*/
	/* Note that if the DLL supports versions greater    */
	/* than 1.1 in addition to 1.1, it will still return */
	/* 1.1 in wVersion since that is the version we      */
	/* requested.                                        */
	
	if ( LOBYTE( wsaData.wVersion ) != 1 ||
        HIBYTE( wsaData.wVersion ) != 1 ) {
		/* Tell the user that we could not find a usable */
		/* WinSock DLL.                                  */
		if (!Record::IsPlaying())
			WSACleanup( );
		return; 
	}
	
	/* The WinSock DLL is acceptable. Proceed. */

	atexit(StopSockets);
}
