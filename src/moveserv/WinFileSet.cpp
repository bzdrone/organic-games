#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "FileSet.h"
#include "Log.h"

class WinFileSet : public FileSet {
public:
	WinFileSet(void)
	{
		FD_ZERO(&readSet);
	}

	void Set(int sock)
	{
		FD_SET(sock, &readSet);
	}

	void Wait(void)
	{
		bool block = true;
		struct timeval timeout;
		timeout.tv_usec = 1;
		timeout.tv_sec = block ? 5 : 0;
		if (select(1, &readSet, NULL, NULL, &timeout) == 0)
		{
		}
		else
		{
		//	console.Print("data is ready\n");
		}
	}

	fd_set readSet;
};

FileSet *FileSet::Build(void)
{
	return new WinFileSet();
}
