#include "Common.h"
#include "Error.h"
#include "System.h"

#include <stdarg.h>
#include <windows.h>

extern HINSTANCE mainInst;
extern HWND mainWnd;

void Error::Fatal(char *msg, ...)
{
//	MessageBox(mainWnd, msg, "Fatal Error", MB_OK);
	System::Break();
#ifndef _DEBUG
	exit(0);
#endif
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
