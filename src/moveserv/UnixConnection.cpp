#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "Connection.h"
#include "Log.h"
#include "Record.h"
#include "FileSet.h"

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/ioctl.h>

class UnixConnection : public Connection {
public:
	UnixConnection(char *host, int port);
	UnixConnection(int s);
	~UnixConnection();

	virtual void Add(FileSet *fs);
	virtual bool IsClosed(void);
	virtual bool HasReply(void);
	virtual void MakeRequest(char *req);
	virtual void GetReply(char *repl);

	char *GetRemoteAddress(void);
	char *GetLocalAddress(void);

	bool isOpen;
	int sock;
	sockaddr_in addr;

	bool hasReply;
	int replyBytes;
	char replyBuffer[512];
	int extraBytes;
	char extraBuffer[512];
};

#define SOCKET_ERROR (-1)

static int GetLastError(void)
{
	return errno;
}

Connection *Connection::Build(const char *addr)
{
	char host[128];
	strcpy(host, addr);
	char *port = strchr(host, ':');
	*port++ = 0;
	UnixConnection *conn = new UnixConnection(host, atoi(port));
	if (!conn->isOpen)
	{
		delete conn;
		return NULL;
	}
	return conn;
}

Connection *Connection::Build(int sock)
{
	Connection *conn = new UnixConnection(sock);
	return conn;
}

UnixConnection::~UnixConnection()
{
	if (Record::mode != REC_READ)
	{
		if (isOpen)
			close(sock);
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

UnixConnection::UnixConnection(char *host, int port)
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
	if (IsIP(host) && false)
	{
		// host_ip = inet_addr(host);
	}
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
	addr.sin_addr.s_addr = host_ip;
	if (connect(sock, (sockaddr *)&addr, sizeof(addr)) == 0)
		isOpen = true;
	else
	{
		int err = GetLastError();
		console.Print("cant open %s, error %d\n", GetRemoteAddress(), err);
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

UnixConnection::UnixConnection(int s)
{
	sock = s;
	isOpen = true;
	//
	hasReply = false;
	replyBytes = 0;
	extraBytes = 0;
}

void UnixConnection::Add(FileSet *fs)
{
	fs->Set(sock);
}

bool UnixConnection::IsClosed(void)
{
	return !isOpen;
}

bool UnixConnection::HasReply(void)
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
		int s = ioctl(sock, FIONREAD, &ready);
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
			int err = GetLastError();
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

void UnixConnection::MakeRequest(char *req)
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
		int err = GetLastError();
		console.Print("cant send, error %d\n", err);
	}
}

void UnixConnection::GetReply(char *repl)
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

static char addrStr[32];

char *UnixConnection::GetRemoteAddress(void)
{
	sprintf(addrStr, "%s:%d",
		inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
	return addrStr;
}

char *UnixConnection::GetLocalAddress(void)
{
	sockaddr_in laddr;
	socklen_t len = sizeof(laddr);
	getsockname(sock, (sockaddr *)&laddr, &len);
	sprintf(addrStr, "%s:%d",
		inet_ntoa(laddr.sin_addr), ntohs(laddr.sin_port));
	return addrStr;
}
