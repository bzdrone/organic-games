#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "Server.h"
#include "Connection.h"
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
#include <sys/time.h>

class UnixServer : public Server {
public:
	UnixServer(char *home, int port);
	virtual char *GetAddress(void);
	virtual Connection *AcceptClient(bool block);
	virtual void Add(FileSet *fs);
	int sock;
	sockaddr_in addr;
};

#define INVALID_SOCKET (-1)
// #define EWOULDBLOCK (-1234) // i cant find the definition of this
#define EWOULDBLOCK EAGAIN

static int GetLastError(void)
{
	return errno;
}

Server *Server::Build(char *home, int port)
{
	return new UnixServer(home, port);
}

UnixServer::UnixServer(char *home, int port)
{
	if (Record::mode != REC_READ)
		sock = socket(AF_INET, SOCK_STREAM, 0);
	Record::RW(sock);
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	if (port == -1)
		addr.sin_port = 0;
	else
		addr.sin_port = htons(port);
	if (home == NULL)
		addr.sin_addr.s_addr = INADDR_ANY;
	else
		addr.sin_addr.s_addr = inet_addr(home);
	int err;
	if (Record::mode != REC_READ)
		err = bind(sock, (sockaddr *)&addr, sizeof(addr));
	Record::RW(err);
	Record::RW(addr);
	socklen_t len = sizeof(addr);
	getsockname(sock, (sockaddr *)&addr, &len);
	if (Record::mode != REC_READ)
		err = listen(sock, SOMAXCONN);
	Record::RW(err);
}

char *UnixServer::GetAddress(void)
{
	static char addrStr[32];
	sprintf(addrStr, "%s:%d",
		inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
	return addrStr;
}

Connection *UnixServer::AcceptClient(bool block)
{
	int s, err;
	sockaddr a;
	unsigned int len;
	if (Record::mode != REC_READ)
	{
		int blocking, err2;
		if (!block)
		{
			blocking = 1;
			err2 = ioctl(sock, FIONBIO, &blocking);
		}
		s = accept(sock, &a, &len);
		err = (s < 0) ? GetLastError() : 0;
		if (!block)
		{
			blocking = 0;
			err2 = ioctl(sock, FIONBIO, &blocking);
		}
	}
	Record::RW(s);
	Record::RW(err);
	if (s < 0)
	{
		s = INVALID_SOCKET;
		if (err == EWOULDBLOCK)
		{
			// might want to handle this differently
		}
		return NULL;
	}
	Record::RW(a);
	Record::RW(len);
	return Connection::Build(s);
}

void UnixServer::Add(FileSet *fs)
{
	fs->Set(sock);
}
