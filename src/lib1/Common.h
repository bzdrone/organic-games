#ifndef COMMON_H
#define COMMON_H

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define Escape WinEscape
#include <rpcsal.h>
#include <windows.h>
#include <winsock.h>
#include <crtdbg.h>
#undef Escape
#define PATH_SEP "\\"
#else
#define PATH_SEP "/"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <stdarg.h>
#include <limits.h>
#include <float.h>

#include <list>
#include <deque>
#include <map>
#include <vector>
#include <algorithm>
#include <string>

using namespace std ;

#define SIZEOF(array) (sizeof(array)/sizeof(array[0]))
#define CEIL(value,align) ((int)n+(align-1))&~(align-1)
#define FLOOR(value,align) ((int)n&~(align-1))

typedef unsigned char U8;
typedef unsigned short U16;
typedef unsigned long U32;

extern int dbgCond;

inline void SetCondition(int i)
{
	dbgCond |= (1 << i);
}

inline bool TestCondition(int i)
{
	return (dbgCond & (1 << i)) != 0;
}

typedef float Dist, Angle, Time;

inline bool Eq(float a, float b)
{
	float diff = a - b;
	if (diff < 0)
		diff = -diff;
	if (diff < FLT_EPSILON)
		return true;
	else
		return false;
}

void *op_new(size_t size);
void op_delete(void *ptr);

inline void *operator new(size_t size)
{
	return op_new(size);
}

inline void operator delete(void *ptr)
{
	op_delete(ptr);
}

#endif
