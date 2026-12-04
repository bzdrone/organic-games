#include "Common.h"

// Replaces WinDX8Input.cpp (DirectInput 8) with XInput, which is the current
// way to read game controllers on Windows. The button mapping is unchanged:
// pad directions, A, B, Back (select) and Start are posted to the same
// Input buttons as before. Written with an AI coding agent (see AI-ASSISTANCE.md)
// for the archive's author; placed in the public domain like the rest of the code.

#include "Hooks.h"
#include "Input.h"
#include "WinMain.h"
#include "Error.h"
#include "Log.h"

#include <xinput.h>

enum { PAD_MAX = 2 };

// stick and trigger values below these count as released
static const int STICK_DEADZONE = 12000;

static bool padConnected[PAD_MAX];
static WORD lastButtons[PAD_MAX];
static WORD lastDirs[PAD_MAX];

static void Init(void);
static void Clean(void);
static void Update(void);

static struct WinXInputModule {
	WinXInputModule()
	{
		AddHook(HT_INIT, Init);
	}
} winXInputModule;

static void Init(void)
{
	AddHook(HT_CLEAN, Clean);
	AddHook(HT_UPDATE, Update);

	for (int i = 0; i < PAD_MAX; i++)
	{
		padConnected[i] = false;
		lastButtons[i] = 0;
		lastDirs[i] = 0;
	}
}

static void Clean(void)
{
}

static void CheckButton(int padNum, WORD cur, WORD last, WORD mask, int btnNum)
{
	Input::Device devType = (Input::Device)(Input::JOYSTICK0 + padNum);

	if ((cur & mask) && !(last & mask))
		input->PostEvent(devType, btnNum, Input::DOWN);
	if (!(cur & mask) && (last & mask))
		input->PostEvent(devType, btnNum, Input::UP);
}

// the left stick also works as the pad directions
static WORD StickDirs(const XINPUT_GAMEPAD &pad)
{
	WORD dirs = 0;
	if (pad.sThumbLY > STICK_DEADZONE)
		dirs |= XINPUT_GAMEPAD_DPAD_UP;
	if (pad.sThumbLY < -STICK_DEADZONE)
		dirs |= XINPUT_GAMEPAD_DPAD_DOWN;
	if (pad.sThumbLX > STICK_DEADZONE)
		dirs |= XINPUT_GAMEPAD_DPAD_RIGHT;
	if (pad.sThumbLX < -STICK_DEADZONE)
		dirs |= XINPUT_GAMEPAD_DPAD_LEFT;
	return dirs;
}

static void Update(void)
{
	for (int i = 0; i < PAD_MAX; i++)
	{
		XINPUT_STATE state;
		if (XInputGetState(i, &state) != ERROR_SUCCESS)
		{
			// controller unplugged: forget what was held
			padConnected[i] = false;
			lastButtons[i] = 0;
			lastDirs[i] = 0;
			continue;
		}
		padConnected[i] = true;

		WORD cur = state.Gamepad.wButtons;
		WORD dirs = (cur & (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN |
			XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT)) | StickDirs(state.Gamepad);
		WORD last = lastButtons[i];
		WORD lastD = lastDirs[i];

		CheckButton(i, dirs, lastD, XINPUT_GAMEPAD_DPAD_UP, Input::D_UP);
		CheckButton(i, dirs, lastD, XINPUT_GAMEPAD_DPAD_RIGHT, Input::D_RIGHT);
		CheckButton(i, dirs, lastD, XINPUT_GAMEPAD_DPAD_DOWN, Input::D_DOWN);
		CheckButton(i, dirs, lastD, XINPUT_GAMEPAD_DPAD_LEFT, Input::D_LEFT);

		CheckButton(i, cur, last, XINPUT_GAMEPAD_A, Input::T_A);
		CheckButton(i, cur, last, XINPUT_GAMEPAD_B, Input::T_B);

		CheckButton(i, cur, last, XINPUT_GAMEPAD_BACK, Input::SELECT);
		CheckButton(i, cur, last, XINPUT_GAMEPAD_START, Input::START);

		lastButtons[i] = cur;
		lastDirs[i] = dirs;
	}
}
