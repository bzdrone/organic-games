#include "Common.h"

#if 0

#ifndef _WIN32
#define CCALL
#else
#define CCALL __cdecl
#endif

void * CCALL operator new(
        size_t size,
        int,
        const char *,
        int
        )
{
	return malloc(size);
}

#ifdef _DEBUG

void *operator new(size_t size, const char *file, int line)
{
	return malloc(size);
}

void operator delete(void *ptr, const char *file, int line)
{
	free(ptr);
}

#else

void *operator new(size_t size)
{
	return malloc(size);
}

void operator delete(void *ptr)
{
	free(ptr);
}

#endif

#endif
