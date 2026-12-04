// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "Connection.h"
#include "Log.h"
#include "Record.h"

extern void StartSockets(void);

class WinConnection : public Connection {
public:
	WinConnection(char *host, int port);
	WinConnection(int s);
	~WinConnection();

	virtual bool IsClosed(void);
	virtual bool HasReply(void);
	virtual void MakeRequest(char *req);
	virtual void GetReply(char *repl);

	char *GetAddress(void);

	bool isOpen;
	SOCKET sock;
	sockaddr_in addr;

	bool hasReply;
	int replyBytes;
	char replyBuffer[512];
	int extraBytes;
	char extraBuffer[512];
};

Connection *Connection::Build(const char *addr)
{
	StartSockets();
	char host[128];
	strcpy(host, addr);
	char *port = strchr(host, ':');
	*port++ = 0;
	WinConnection *conn = new WinConnection(host, atoi(port));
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
	if (Record::mode != REC_READ)
	{
		if (isOpen)
			closesocket(sock);
	}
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
	if (Record::mode == REC_READ)
	{
		// read connection info from recording
		Record::Read(&sock, sizeof(sock));
		Record::Read(&addr, sizeof(addr));
		Record::Read(&isOpen, sizeof(isOpen));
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
			console.Print("cant find host %s\n", host);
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
		console.Print("cant open %s, error %d\n", GetAddress(), err);
	}
	// if making a recording
	if (Record::mode == REC_WRITE)
	{
		// save connection info
		Record::Write(&sock, sizeof(sock));
		Record::Write(&addr, sizeof(addr));
		Record::Write(&isOpen, sizeof(isOpen));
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
}

bool WinConnection::IsClosed(void)
{
	return !isOpen;
}

bool WinConnection::HasReply(void)
{
	if (hasReply)
		return true;
	if (Record::mode == REC_READ)
	{
		Record::Read(&replyBytes, sizeof(replyBytes));
		if (replyBytes > 0)
		{
			Record::Read(replyBuffer, replyBytes);
			replyBuffer[replyBytes] = 0;
		}
		Record::Read(&hasReply, sizeof(hasReply));
		Record::Read(&isOpen, sizeof(isOpen));
		return hasReply;
	}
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
				if (Record::mode == REC_WRITE)
				{
					Record::Write(&replyBytes, sizeof(replyBytes));
					if (replyBytes > 0)
						Record::Write(replyBuffer, replyBytes);
					Record::Write(&hasReply, sizeof(hasReply));
					Record::Write(&isOpen, sizeof(isOpen));
				}
				return true;
			}
			replyBuffer[replyBytes++] = c;
		}
		extraBytes = 0;
		// check ready bytes
		u_long ready;
		int s = ioctlsocket(sock, FIONREAD, &ready);
		if (s != 0)
		{
			isOpen = false;
			break;
		}
		if (ready == 0)
			break;
		if (ready > SIZEOF(extraBuffer))
			ready = SIZEOF(extraBuffer);
		// read ready bytes to extra buffer
		extraBytes = recv(sock, extraBuffer, ready, 0);
		if (extraBytes <= 0)
		{
			int err = WSAGetLastError();
			console.Print("cant recv, error %d\n", err);
			isOpen = false;
			break;
		}
	}
	if (Record::mode == REC_WRITE)
	{
		Record::Write(&replyBytes, sizeof(replyBytes));
		if (replyBytes > 0)
			Record::Write(replyBuffer, replyBytes);
		Record::Write(&hasReply, sizeof(hasReply));
		Record::Write(&isOpen, sizeof(isOpen));
	}
	return hasReply;
}

void WinConnection::MakeRequest(char *req)
{
	// if playback
	if (Record::mode == REC_READ)
	{
		// don't really send request
		return;
	}
	char buf[512];
	strcpy(buf, req);
	strcat(buf, "\n");
	int sent = send(sock, buf, strlen(buf), 0);
	if (sent == SOCKET_ERROR)
	{
		int err = WSAGetLastError();
		console.Print("cant send, error %d\n", err);
	}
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

char *WinConnection::GetAddress(void)
{
	static char addrStr[32];
	sprintf(addrStr, "%s:%d",
		inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
	return addrStr;
}

void StopSockets(void)
{
	WSACleanup( );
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
	
	wVersionRequested = MAKEWORD( 2, 2 );
	
	err = WSAStartup( wVersionRequested, &wsaData );
	if ( err != 0 ) {
		/* Tell the user that we could not find a usable */
		/* WinSock DLL.                                  */
		return;
	}
	
	/* Confirm that the WinSock DLL supports 2.2.*/
	/* Note that if the DLL supports versions greater    */
	/* than 2.2 in addition to 2.2, it will still return */
	/* 2.2 in wVersion since that is the version we      */
	/* requested.                                        */
	
	if ( LOBYTE( wsaData.wVersion ) != 2 ||
        HIBYTE( wsaData.wVersion ) != 2 ) {
		/* Tell the user that we could not find a usable */
		/* WinSock DLL.                                  */
		WSACleanup( );
		return; 
	}
	
	/* The WinSock DLL is acceptable. Proceed. */

	atexit(StopSockets);
}
