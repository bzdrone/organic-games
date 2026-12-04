#include "Common.h"
#include "Error.h"

#include <stdio.h>
#include <stdlib.h>

void Error::Info(char *msg, ...)
{
	fprintf(stdout, "%s\n", msg);
}

void Error::Warn(char *msg, ...)
{
	fprintf(stderr, "%s\n", msg);
}

void Error::Fatal(char *msg, ...)
{
	fprintf(stderr, "%s\n", msg);
	exit(-1);
}

#include <ctype.h>

void strlwr(char *s)
{
	while (*s)
	{
		*s = tolower(*s);
		++s;
	}
}

int stricmp(char *a, char *b)
{
	char buf1[128];
	char buf2[128];
	strcpy(buf1, a);
	strcpy(buf2, b);
	strlwr(buf1);
	strlwr(buf2);
	return strcmp(buf1, buf2);
}
