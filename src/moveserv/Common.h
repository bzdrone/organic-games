#ifndef COMMON_H
#define COMMON_H

#ifdef WIN32
#include <windows.h>
#include <winsock.h>
#ifdef _MSC_VER
#pragma warning(disable: 4786)
#endif
#endif

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <vector>
#include <list>
#include <algorithm>
using namespace std;

#define SIZEOF(array) (sizeof(array)/sizeof(array[0]))

#endif
