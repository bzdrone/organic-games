#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "Server.h"
#include "Connection.h"
#include "Record.h"
#include "FileSet.h"

extern void StartSockets(void);

class WinServer : public Server {
public:
	WinServer(char *home, int port);
	virtual char *GetAddress(void);
	virtual Connection *AcceptClient(bool block);
	virtual void Add(FileSet *fs);
	SOCKET sock;
	sockaddr_in addr;
};

Server *Server::Build(char *home, int port)
{
	return new WinServer(home, port);
}

WinServer::WinServer(char *home, int port)
{
	StartSockets();
	if (Record::mode == REC_READ)
	{
		Record::RW(sock);
		Record::RW(addr);
		return;
	}
	sock = socket(AF_INET, SOCK_STREAM, 0);
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	if (port == -1)
		addr.sin_port = 0;
	else
		addr.sin_port = htons(port);
	if (home == NULL)
		addr.sin_addr.S_un.S_addr = INADDR_ANY;
	else
		addr.sin_addr.S_un.S_addr = inet_addr(home);
	int err = bind(sock, (sockaddr *)&addr, sizeof(addr));
	int len = sizeof(addr);
	err = listen(sock, SOMAXCONN);
	getsockname(sock, (sockaddr *)&addr, &len);
	if (Record::mode == REC_WRITE)
	{
		Record::RW(sock);
		Record::RW(addr);
	}
}

char *WinServer::GetAddress(void)
{
	static char addrStr[32];
	sprintf(addrStr, "%s:%d",
		inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
	return addrStr;
}

Connection *WinServer::AcceptClient(bool block)
{
	// try to accept connection
	SOCKET s;
	int err;
	if (Record::mode == REC_READ)
	{
		Record::Read(&s, sizeof(s));
		Record::Read(&err, sizeof(err));
	}
	else
	{
		// setup timout
		struct timeval timeout;
		timeout.tv_usec = 1;
		timeout.tv_sec = block ? 5 : 0;
		// wait for connection or timeout
		fd_set readSet;
		FD_ZERO(&readSet);
		FD_SET(sock, &readSet);
		if (select(1, &readSet, NULL, NULL, &timeout) == 0)
		{
			s = INVALID_SOCKET;
			err = WSAEWOULDBLOCK;
		}
		else
		{
			s = accept(sock, NULL, NULL);
			err = WSAGetLastError();
		}
		if (Record::mode == REC_WRITE)
		{
			Record::Write(&s, sizeof(s));
			Record::Write(&err, sizeof(err));
		}
	}
	if (s == INVALID_SOCKET)
	{
		if (err == WSAEWOULDBLOCK)
		{
			// might want to handle this differently
		}
		return NULL;
	}
	return Connection::Build(s);
}

void WinServer::Add(FileSet *fs)
{
	fs->Set(sock);
}
