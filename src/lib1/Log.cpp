#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Log.h"
#include "Console.h"

Log consoleLog("console");
Log debugLog("debug");

// the application can set this to anything that is derived from Console
Console *console = NULL;

enum LogFlags {
	LF_CONSOLE,
	LF_DEBUG
};

#define MASK(n) (1<<n)

Log::Log(char *name)
{
	flags = 0;
	enabled = false;
	if (strstr(name, "console") != 0)
	{
		enabled = true;
		flags |= MASK(LF_CONSOLE);
	}
	if (strstr(name, "debug") != 0)
	{
		enabled = true;
		flags |= MASK(LF_DEBUG);
	}
}

void Log::Print(char *format, ...)
{
	if (!enabled)
		return;
	char msg[512];
	va_list args;
	va_start(args, format);
	vsprintf(msg, format, args);
	if ((flags & MASK(LF_CONSOLE)) && console)
		console->Write(msg);
	if (flags & MASK(LF_DEBUG))
	{
#ifdef _WIN32
		OutputDebugString(msg);
#else
	fprintf(stderr, "%s", msg);
#endif
	}
}
