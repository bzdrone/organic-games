#include "Common.h"

#include "WinMain.h"
#include "App.h"
#include "Log.h"

HINSTANCE mainInst;
HWND mainWnd;

static LPSTR mainCmdLine;

static void ProcessEvents(void)
{
	// poll system events and dispatch until no more waiting events
	MSG msg;
	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

static void CheckBreak(void)
{
	SHORT r1 = GetAsyncKeyState(VK_INSERT);
	SHORT r2 = GetAsyncKeyState(VK_CONTROL);
	if ((r1 & 0x8000) && (r2 & 0x8000))
	{
#ifdef _MSC_VER
		_asm {
			int 3;
		}
#endif
	}
}

#if 0
#define TRY __try
#define EXCEPT(a) __except(a)
#else
#define TRY if (true)
#define EXCEPT(a) if (false)
#endif

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	LPSTR lpCmdLine, int nShowCmd)
{
	mainInst = hInstance;
	mainCmdLine = lpCmdLine;
	mainWnd = 0;
	//
	//
	TRY
	{
		App::Init();
		while (!App::IsDone())
		{
			ProcessEvents();
			CheckBreak();
			App::Update();
		}
		App::Clean();
	}
	EXCEPT(EXCEPTION_EXECUTE_HANDLER)
	{
		exit(-1);
	}
	//
	return 0;
}

void * __cdecl operator new(
        size_t size,
        int,
        const char *,
        int
        )
{
	return malloc(size);
}

void *op_new(size_t size)
{
	return malloc(size);
}

void op_delete(void *ptr)
{
	free(ptr);
}
