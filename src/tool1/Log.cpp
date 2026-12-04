#include "Game.h"
#include "Log.h"

#include <stdarg.h>

Log err("console");
Log console("console");

Log::Log(char *name)
{
	enabled = false;
	if (strcmp(name, "console") != 0)
		return;
	enabled = true;
}

void Log::Print(char *format, ...)
{
	if (!enabled)
		return;
	char msg[512];
	va_list args;
	va_start(args, format);
	vsprintf(msg, format, args);
	OutputDebugString(msg);
}
