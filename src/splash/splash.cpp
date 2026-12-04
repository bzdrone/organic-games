#include <windows.h>
#include <stdio.h>

#ifdef _DEBUG
bool debug = true;
#else
bool debug = false;
#endif

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	LPSTR lpCmdLine, int nShowCmd)
{
    char exePath[MAX_PATH];
    GetModuleFileName(NULL, exePath, MAX_PATH);
    char *s = strchr(exePath, '\\');
    char *e = strrchr(exePath, '\\');
	if (s != e)
		*e = 0;

	char *ignoreDir;
	if (debug)
		ignoreDir = "debug";
	else
		ignoreDir = "release";
	e = strrchr(exePath, '\\');
	if (e && (stricmp(e + 1, ignoreDir) == 0))
		*e = 0;

	char params[1024];
	sprintf(params, "-cp %s\\java Shell", exePath);

	char dir[512];
	GetCurrentDirectory(sizeof(dir), dir);

	SHELLEXECUTEINFO execInfo;
	memset(&execInfo, 0, sizeof(execInfo));
	execInfo.cbSize = sizeof(execInfo);

//	execInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
	execInfo.lpVerb = "open";
	execInfo.lpFile = "java";
	execInfo.lpParameters = params;
	execInfo.lpDirectory = dir;
	execInfo.nShow = SW_SHOWNORMAL;

	BOOL ok = ShellExecuteEx(&execInfo);
	if (ok)
	{
		// wait for shell to exit
	}

	return 0;
}
