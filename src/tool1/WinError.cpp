#include "Game.h"
#include "Error.h"

#include <stdarg.h>
#include <windows.h>

//HINSTANCE mainInst;
HWND mainWnd;



void Error::Fatal(char *msg, ...)
{
mainWnd = GetActiveWindow();
if(mainWnd)
	MessageBox(mainWnd, msg, "Fatal Error", MB_OK);
else
	OutputDebugString(msg);
exit(0);
}

void Error::Warn(char *msg, ...)
{
	// show warning and allow user to choose to continue or not
}

void Error::Info(char *msg, ...)
{
	// show the user some information
}
