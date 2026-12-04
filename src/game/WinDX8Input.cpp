#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Hooks.h"
#include "Input.h"
#include "WinMain.h"
#include "Error.h"
#include "Log.h"

#define DIRECTINPUT_VERSION 0x0800
#define INITGUID
#include <dinput.h>

IDirectInput8 *di;
IDirectInputDevice8 *dev[2];
DIJOYSTATE2 lastState[2];

static int upBtn;
static int rightBtn;
static int downBtn;
static int leftBtn;
static int aBtn;
static int bBtn;
static int selectBtn;
static int startBtn;

static void Init(void);
static void Clean(void);
static void Update(void);

static void ShowError(HRESULT hr);

struct DeviceContext {
	char *name;
	int index;
	LPCDIDEVICEINSTANCE inst;
};

BOOL CALLBACK DIEnumDevicesCallback(
  LPCDIDEVICEINSTANCE lpddi,  
  LPVOID pvRef  
);

struct ObjectContext {
	char *name;
	LPCDIDEVICEOBJECTINSTANCE inst;
};

BOOL CALLBACK DIEnumDeviceObjectsCallback(
  LPCDIDEVICEOBJECTINSTANCE lpddoi,
  LPVOID pvRef 
);

static struct WinDX8Module {
	WinDX8Module()
	{
		AddHook(HT_INIT, Init);
	}
} winDX8Module;

static void Init(void)
{
	HRESULT hr;

	AddHook(HT_CLEAN, Clean);
	AddHook(HT_UPDATE, Update);

	DirectInput8Create(mainInst, DIRECTINPUT_VERSION, IID_IDirectInput8, (void **)&di, NULL);
	if (di == NULL)
		return;

	DeviceContext deviceContext = {
		"4 axis 16 button joystick",
		1,
		NULL
	};

	for (int i = 0; i < 2; i++)
	{
		dev[i] = NULL;
		deviceContext.index = i + 1;
		deviceContext.inst = NULL;
		hr = di->EnumDevices(DI8DEVCLASS_GAMECTRL, DIEnumDevicesCallback, &deviceContext, DIEDFL_ALLDEVICES);
		if (deviceContext.inst)
		{
			hr = di->CreateDevice(deviceContext.inst->guidInstance, &dev[i], NULL);

			hr = dev[i]->SetCooperativeLevel(mainWnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
			hr = dev[i]->SetDataFormat(&c_dfDIJoystick2);
			hr = dev[i]->Acquire();
			if (FAILED(hr))
				ShowError(hr);
		}
	}

#if 0
	ObjectContext upContext = { "Button 13", NULL };
	dev->EnumObjects(DIEnumDeviceObjectsCallback, &upContext, DIDFT_BUTTON);
	upBtn = upContext.inst->dwOfs;
#else
	upBtn = 12;
	rightBtn = 13;
	downBtn = 14;
	leftBtn = 15;

	aBtn = 1;
	bBtn = 2;

	selectBtn = 8;
	startBtn = 11;
#endif

}

static void Clean(void)
{
	if (di)
	{
		for (int i = 0; i < SIZEOF(dev); i++)
		{
			if (dev[i])
			{
				dev[i]->Unacquire();
				dev[i]->Release();
				dev[i] = NULL;
			}
		}
		di->Release();
		di = NULL;
	}
}

static void CheckButton(int devNum, DIJOYSTATE2 &curState, int btnIndex, int btnNum)
{
	Input::Device devType = (Input::Device)(Input::JOYSTICK0 + devNum);

	if (curState.rgbButtons[btnIndex] && !lastState[devNum].rgbButtons[btnIndex])
		input->PostEvent(devType, btnNum, Input::DOWN);
	if (!curState.rgbButtons[btnIndex] && lastState[devNum].rgbButtons[btnIndex])
		input->PostEvent(devType, btnNum, Input::UP);
}

static void Update(void)
{
	if (!di)
		return;
	//
	HRESULT hr;
	for (int i = 0; i < SIZEOF(dev); i++)
	{
		if (!dev[i])
			break;

		hr = dev[i]->Poll();
		if (FAILED(hr))
		{

			hr = dev[i]->Acquire();
			if (FAILED(hr))
				continue;
			hr = dev[i]->Poll();
			if (FAILED(hr))
				continue;
		}

		DIJOYSTATE2 curState;
		hr = dev[i]->GetDeviceState(sizeof(curState), &curState);

	#if 0
		for (int j = 0; j < 128; j++)
		{
			if (curState.rgbButtons[j])
			{
				debugLog.Print("down(%d)\n", j);
			}
		}
	#endif

		CheckButton(i, curState, upBtn, 0);
		CheckButton(i, curState, rightBtn, 1);
		CheckButton(i, curState, downBtn, 2);
		CheckButton(i, curState, leftBtn, 3);

		CheckButton(i, curState, aBtn, 4);
		CheckButton(i, curState, bBtn, 5);

		CheckButton(i, curState, selectBtn, 6);
		CheckButton(i, curState, startBtn, 7);

		lastState[i] = curState;
	}
}

BOOL CALLBACK DIEnumDevicesCallback(
  LPCDIDEVICEINSTANCE lpddi,  
  LPVOID pvRef  
)
{
	DeviceContext &deviceContext = *(DeviceContext *)pvRef;
	if (stricmp(lpddi->tszInstanceName, deviceContext.name) == 0)
	{
		if (--deviceContext.index == 0)
		{
			deviceContext.inst = lpddi;
			return DIENUM_STOP;
		}

	}
	return DIENUM_CONTINUE;
}

static void ShowError(HRESULT hr)
{
	int code = HRESULT_CODE(hr);
}

BOOL CALLBACK DIEnumDeviceObjectsCallback(
  LPCDIDEVICEOBJECTINSTANCE lpddoi,
  LPVOID pvRef 
)
{
	ObjectContext &objContext = *(ObjectContext *)pvRef;
	if (stricmp(lpddoi->tszName, objContext.name) == 0)
	{
		objContext.inst = lpddoi;
		return DIENUM_STOP;
	}
	return DIENUM_CONTINUE;
}
