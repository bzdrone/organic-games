#include <windows.h>
#include <string.h>

#include "WinMain.h"
#include "App.h"
#include "Input.h"

HINSTANCE mainInst;
HWND mainWnd;

static LPSTR mainCmdLine;

static void HandleMouseEvent(UINT message)
{
	enum { LeftBtn, RightBtn, MiddleBtn };
	
	switch (message) {
	case WM_LBUTTONDOWN:
		Input::PostEvent(Input::MOUSE, LeftBtn, Input::DOWN);
		break;
	case WM_LBUTTONUP:
		Input::PostEvent(Input::MOUSE, LeftBtn, Input::UP);
		break;
	}
}

static int MapVK(UINT wParam)
{
	int key;
	switch (wParam) {
	case VK_SPACE:
		key = ' ';
		break;
	case VK_ESCAPE:
		key = '\033';
		break;
	case VK_RETURN:
		key = '\r';
		break;
	default:
		if ((wParam >= 'A') && (wParam <= 'Z'))
			key = 'a' + (wParam - 'A');
		else
			key = wParam;
		break;
	}
	return key;
}

static void HandleKeyEvent(UINT message, UINT wParam, LONG lParam)
{	
	int button = MapVK(wParam);
	switch (message) {
	case WM_KEYDOWN:
		Input::PostEvent(Input::KEYBOARD, button, Input::DOWN);
		break;
	case WM_KEYUP:
		Input::PostEvent(Input::KEYBOARD, button, Input::UP);
		break;
	}
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	// handle windows messages
	if ((message >= WM_MOUSEFIRST) && (message <= WM_MOUSELAST))
		HandleMouseEvent(message);
	else if ((message >= WM_KEYFIRST) && (message <= WM_KEYLAST))
		HandleKeyEvent(message, wParam, lParam);
	else {
		switch (message) { 
		case WM_PAINT:
			PAINTSTRUCT ps;
			HDC hdc;
			hdc = BeginPaint(hWnd, &ps);
			EndPaint(hWnd, &ps);
			break;        
			
		case WM_DESTROY:
			App::Quit();
			PostQuitMessage(0);
			break;
			
		default:
			return (DefWindowProc(hWnd, message, wParam, lParam));
		}
	}

	return 0;
}

static void RegisterWindowClass(void)
{
	// register the main window class for this application
	WNDCLASS wc;
	memset(&wc, 0, sizeof(wc));
	wc.style = CS_OWNDC;
	wc.lpfnWndProc = WndProc;
	wc.lpszClassName = "Game1";
	wc.hInstance = mainInst;
	if (!RegisterClass(&wc))
		exit(0);
}

static void CreateMainWindow(void)
{
	// create the main window and store its handle in mainWnd
	int x = 0;
	int y = 0;
	int width = 320;
	int height = 240;
	HWND parent = 0;
	HMENU menu = 0;
	void *param = NULL;
	mainWnd = CreateWindow("Game1", "GameWindow", WS_VISIBLE,
		x, y, width, height,
		parent, menu, mainInst, param);
	if (mainWnd == NULL)
		exit(0);
	ShowWindow(mainWnd, SW_SHOWDEFAULT);
	UpdateWindow(mainWnd);
}

static void ProcessEvents(void)
{
	// poll system events and dispatch until no more waiting events
	MSG msg;
	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	LPSTR lpCmdLine, int nShowCmd)
{
	mainInst = hInstance;
	mainCmdLine = lpCmdLine;
	mainWnd = 0;
	//
	RegisterWindowClass();
	CreateMainWindow();
	//
	App::Init();
	while (!App::IsDone())
	{
		ProcessEvents();
		App::Update();
	}
	App::Clean();
	//
	return 0;
}
