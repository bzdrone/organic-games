#include "Common.h"
#include "Input.h"
#include "Record.h"

const char UP_BTN = 'w';
const char RIGHT_BTN = 'd';
const char DOWN_BTN = 's';
const char LEFT_BTN = 'a';
const char FIRE_BTN = ' ';
const char JUMP_BTN = 'e';
const char SELECT_BTN = '\r';
const char START_BTN = '\033';

Input::Controls Input::controls;

void Input::Init(void)
{
}

void Input::Clean(void)
{
}

void Input::PostEvent(Device dev, int button, Event event)
{
	int shift = -1;
	//
	switch (dev) {
	case KEYBOARD:
		switch (button) {
		case UP_BTN:
			shift = D_UP;
			break;
		case RIGHT_BTN:
			shift = D_RIGHT;
			break;
		case DOWN_BTN:
			shift = D_DOWN;
			break;
		case LEFT_BTN:
			shift = D_LEFT;
			break;
		case JUMP_BTN:
			shift = JUMP;
			break;
		case FIRE_BTN:
			shift = FIRE;
			break;
		case SELECT_BTN:
			shift = SELECT;
			break;
		case START_BTN:
			shift = START;
			break;
		}
		break;
	case MOUSE:
		shift = FIRE;
		break;
	case JOYSTICK:
		break;
	}
	//
	if (shift >= 0) {
		unsigned char mask = (1 << shift);
		if (event == DOWN)
			controls.buttons |= mask;
		else
			controls.buttons &= ~mask;
	}
}

void Input::PostSample(Device dev, int axis, int sample)
{
}

void Input::Update(void)
{
	switch (Record::mode) {
	case REC_NONE:
		break;
	case REC_WRITE:
		Record::Write(&controls.buttons, sizeof(controls.buttons));
		break;
	case REC_READ:
		Record::Read(&controls.buttons, sizeof(controls.buttons));
		break;
	}
}
