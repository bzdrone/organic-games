#ifndef COMMON_H
#define COMMON_H

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <winsock.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <list>
#include <deque>
#include <map>
#include <vector>
#include <algorithm>

using namespace std ;

#define SIZEOF(array) (sizeof(array)/sizeof(array[0]))

typedef unsigned char U8;
typedef unsigned short U16;
typedef unsigned long U32;

#endif
