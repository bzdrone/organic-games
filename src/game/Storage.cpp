#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Storage.h"

static char *curPtr;
static char *bufPtr;
static unsigned int bufSize;

bool Storage::readMode;

void Storage::Begin(char *buffer, unsigned int size, bool readMode0)
{
	bufPtr = buffer;
	bufSize = size;
	readMode = readMode0;
	curPtr = bufPtr;
}

void *Storage::End(void)
{
	return curPtr;
}

void *Storage::Store(void *data, unsigned int size)
{
	if (readMode)
		memcpy(data, curPtr, size);
	else
		memcpy(curPtr, data, size);
	void *ptr = curPtr;
	curPtr += size;
	return ptr;
}

void *Storage::Skip(unsigned int size)
{
	void *ptr = curPtr;
	curPtr += size;
	return ptr;
}
