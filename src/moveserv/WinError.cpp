#include "Common.h"
#include "Error.h"

#include <stdarg.h>
#include <windows.h>

extern HINSTANCE mainInst;
extern HWND mainWnd;

HWND mainWnd = NULL;

void Error::Fatal(char *msg, ...)
{
	MessageBox(mainWnd, msg, "Fatal Error", MB_OK);
	exit(0);
}

void Error::Warn(char *msg, ...)
{
	int id = MessageBox(mainWnd, msg, "Warning", MB_OKCANCEL);
	if (id != IDOK)
		exit(1);
}

void Error::Info(char *msg, ...)
{
	// show the user some information
}
