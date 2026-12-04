#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "FileSet.h"
#include "Log.h"

#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

class UnixFileSet : public FileSet {
public:
	UnixFileSet(void)
	{
		FD_ZERO(&readSet);
		maxSock = 0;
	}

	void Set(int sock)
	{
		FD_SET(sock, &readSet);
		if (sock > maxSock)
				maxSock = sock;
	}

	void Wait(void)
	{
		bool block = true;
		struct timeval timeout;
		timeout.tv_usec = 1;
		timeout.tv_sec = block ? 5 : 0;
		if (select(maxSock + 1, &readSet, NULL, NULL, &timeout) == 0)
		{
		}
		else
		{
			// console.Print("data is ready\n");
		}
	}

	int maxSock;
	fd_set readSet;
};

FileSet *FileSet::Build(void)
{
	return new UnixFileSet();
}
