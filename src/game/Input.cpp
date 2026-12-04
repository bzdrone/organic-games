#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Input.h"
#include "Record.h"
#include "Log.h"
#include "Clock.h"
#include "Sync.h"
#include "Error.h"

#define TRACE 0

const char UP_BTN_0 = 'w';
const char RIGHT_BTN_0 = 'd';
const char DOWN_BTN_0 = 's';
const char LEFT_BTN_0 = 'a';
const char A_BTN_0 = 'e';
const char B_BTN_0 = ' ';
const char SELECT_BTN_0 = '\t';		// tab
const char START_BTN_0 = '\033';	// escape

const char UP_BTN_1 = ASCII_US;
const char RIGHT_BTN_1 = ASCII_FS;
const char DOWN_BTN_1 = ASCII_LF;
const char LEFT_BTN_1 = ASCII_BS;
const char A_BTN_1 = ',';
const char B_BTN_1 = '.';
const char SELECT_BTN_1 = '\r';
const char START_BTN_1 = '[';

struct EventRec {
	EventRec()
	{
	}

	EventRec(Input::Device dev0, int button0, Input::Event event0)
	{
		dev = dev0;
		button = button0;
		event = event0;
	}

	int button;
	Input::Device dev;
	Input::Event event;
};

typedef deque<EventRec> EventQueue;

static EventQueue eventQueue;

enum {
	BE_INIT,
	BE_DOWN,
	BE_UP,
	BE_SAMPLE
};

struct ButtonState {

	bool down;
	int transitions;
	int last;

	void Send(unsigned char &buttons, int be, int index)
	{
		// if ((be != BE_SAMPLE) || (transitions != 0))
		//	debugLog.Print("%d,%d,%d,%s\n", index, be, transitions, down ? "down" : "up");
		switch (be) {
		case BE_INIT:
			down = false;
			transitions = 0;
			last = BE_INIT;
			break;
		case BE_DOWN:
			if (last != BE_DOWN)
			{
				++transitions;
				if (((transitions + (down ? 1 : 0)) & 1) != 1)
					++transitions;
				last = BE_DOWN;
			}
			break;
		case BE_UP:
			if (last != BE_UP)
			{
				++transitions;
				if (((transitions + (down ? 1 : 0)) & 1) != 0)
					++transitions;
				last = BE_UP;
			}
			break;
		case BE_SAMPLE:
			{
				if (transitions > 0)
				{
					--transitions;
					down = !down;
				}
				unsigned char mask = (1 << index);
				if (down)
					buttons |= mask;
				else
					buttons &= ~mask;
			}
			break;
		}
	}
};

class Input0 : public Input {
public:
	Input0(void)
	{
		for (int pad = 0; pad < SIZEOF(controls); pad++)
		{
			controls[pad].buttons = 0;
			controls[pad].impulse = 0;
			for (int i = 0; i < SIZEOF(buttonState); i++)
				buttonState[i].Send(controls[pad].buttons, BE_INIT, i);
		}
		eoln = false;
		cancel = false;
		line[0] = 0;
		lineMode = false;
		onePad = true;
	}

	void PostEvent(Device dev, int button, Event event)
	{
		if (Record::mode == REC_READ)
			return;

		eventQueue.push_back(EventRec(dev, button, event));
	}

	void PostSample(Device dev, int axis, int sample)
	{
	}

	void Update(void)
	{
		Sync::Check(9221, SYN_LOCAL);
		int count = 0;

		while (true)
		{
			bool empty;
			EventRec eventRec;

			++count;
			Sync::Check(count, SYN_LOCAL);

			switch (Record::mode)
			{
			case REC_NONE:
				// get event
				empty = eventQueue.empty();
				if (!empty)
				{
					eventRec = eventQueue.front();
					eventQueue.pop_front();
				}
				break;

			case REC_WRITE:
				// get event and record
				empty = eventQueue.empty();
				RecordData(empty);
				Sync::Check(empty, SYN_LOCAL);
				if (!empty)
				{
					eventRec = eventQueue.front();
					eventQueue.pop_front();
					unsigned char marker = 0xAA;
					RecordData(marker);
					Sync::Check(marker, SYN_LOCAL);
					Record::Write(&eventRec, sizeof(eventRec));
				}
				break;

			case REC_READ:
				// throw away current events
				while (!eventQueue.empty())
					eventQueue.pop_front();
				// process recorded event

				RecordData(empty);
				Sync::Check(empty, SYN_LOCAL);
				if (!empty)
				{
					unsigned char marker = 0xAA;
					RecordData(marker);
					Sync::Check(marker, SYN_LOCAL);
					Record::Read(&eventRec, sizeof(eventRec));
				}
				break;
			}
			if (empty)
				break;

			Sync::Check(lineMode, SYN_LOCAL);
			Sync::Check(onePad, SYN_LOCAL);

			if (!lineMode)
			{
				UpdateBindings(eventRec);
				UpdateGamePad(eventRec);
			}
			else
			{
				UpdateReadLine(eventRec);
			}
		}

		Sync::Check(9231, SYN_LOCAL);
	}

	void UpdateGamePad(EventRec &eventRec)
	{
		int button = -1;
		//
		int pad = 0;
		switch (eventRec.dev) {
		case KEYBOARD:
			switch (eventRec.button) {
			case UP_BTN_1:
				pad = 1;
			case UP_BTN_0:
				button = D_UP;
				break;
			case RIGHT_BTN_1:
				pad = 1;
			case RIGHT_BTN_0:
				button = D_RIGHT;
				break;
			case DOWN_BTN_1:
				pad = 1;
			case DOWN_BTN_0:
				button = D_DOWN;
				break;
			case LEFT_BTN_1:
				pad = 1;
			case LEFT_BTN_0:
				button = D_LEFT;
				break;
			case A_BTN_1:
				pad = 1;
			case A_BTN_0:
				button = T_A;
				break;
			case B_BTN_1:
				pad = 1;
			case B_BTN_0:
				button = T_B;
				break;
			case SELECT_BTN_1:
				pad = 1;
			case SELECT_BTN_0:
				button = SELECT;
				break;
			case START_BTN_1:
				pad = 1;
			case START_BTN_0:
				button = START;
				break;
			}
			break;
		case MOUSE:
			switch (eventRec.button) {
			case 0:
				button = T_B;
				break;
			case 1:
				button = T_A;
				break;
			}
			break;
		case JOYSTICK1:
			pad = 1;
		case JOYSTICK0:
			switch (eventRec.button) {
			case 0:
				button = D_UP;
				break;
			case 1:
				button = D_RIGHT;
				break;
			case 2:
				button = D_DOWN;
				break;
			case 3:
				button = D_LEFT;
				break;
			case 4:
				button = T_A;
				break;
			case 5:
				button = T_B;
				break;
			case 6:
				button = SELECT;
				break;
			case 7:
				button = START;
				break;
			}
			break;
		}
		if (onePad)
			pad = 0;
		Sync::Check(button, SYN_LOCAL);
		Sync::Check(pad, SYN_LOCAL);
		if (button >= 0)
		{
			int buttonEvent = (eventRec.event == DOWN) ? BE_DOWN : BE_UP;
			ButtonState &state = buttonState[button + BUTTON_COUNT * pad];
			state.Send(controls[pad].buttons, buttonEvent, button);
		}
	}

	void UpdateReadLine(EventRec &eventRec)
	{
		Sync::Check(eventRec.button, SYN_LOCAL);
		if (eventRec.event != DOWN)
			return;
		if (eventRec.dev != KEYBOARD)
			return;
		if (eventRec.button == '\r')
		{
			eoln = true;
			return;
		}
		int len = strlen(line);
		line[len++] = eventRec.button;
		line[len] = 0;
		Sync::Check(len, SYN_LOCAL);
	}

	void UpdateBindings(EventRec &eventRec)
	{
		if (eventRec.event != DOWN)
			return;
		if (eventRec.dev != KEYBOARD)
			return;
		vector<KeyBind>::iterator i;
		for (i = bindings.begin(); i != bindings.end(); ++i)
		{
			KeyBind &bind = *i;
			if (bind.first == eventRec.button)
				(*bind.second)();
		}
	}

	void Sample(void)
	{
		if (TRACE)
		{
			if (controls[0].buttons & D_DOWN)
				consoleLog.Print("keydown %d\n", Clock::GetTime());
		}
		for (int i = 0; i < SIZEOF(buttonState); i++)
		{
			int pad = i / BUTTON_COUNT;
			buttonState[i].Send(controls[pad].buttons, BE_SAMPLE, i % BUTTON_COUNT);
		}
		if (TRACE)
			consoleLog.Print("sampled buttons %x\n", controls[0].buttons);
		controls[0].impulse = 0;
	}

	void SetMode(Mode mode)
	{
		switch (mode)
		{
		case GAMEPAD:
			lineMode = false;
			break;
		case READLINE:
			lineMode = true;
			line[0] = 0;
			break;
		case ONEPAD:
			onePad = true;
			break;
		case TWOPADS:
			onePad = false;
			break;
		}
	}

	typedef void (*Command)(void);

	struct KeyBind : public pair<int, Command> {
		KeyBind(int button, Command command)
		{
			first = button;
			second = command;
		}
		bool operator==(KeyBind &test)
		{
			return (test.first == first);
		}
	};

	vector<KeyBind> bindings;

	void Bind(int button, void (*command)(void))
	{
		bindings.push_back(KeyBind(button, command));
	}

	void Unbind(int button)
	{
		vector<KeyBind>::iterator i = remove(bindings.begin(), bindings.end(), KeyBind(button, 0));
		bindings.erase(i, bindings.end());
	}

	ButtonState buttonState[BUTTON_COUNT*2];
};

Input *input;

void Input::Init(void)
{
	input = new Input0();
}

void Input::Clean(void)
{
	delete input;
	input = NULL;
}

#if 0

static void DebugEvent(Input::Device dev, int button, Input::Event event);

struct DebugButton {
	DebugButton(void)
	{
		button = -1;
		count = 0;
		lastEvent = (Input::Event)-1;
	}
	int button;
	int count;
	Input::Event lastEvent;
} debugButtons[8];

static void DebugEvent(Input::Device dev, int button, Input::Event event)
{
	int i = 0;
	for (i = 0; i < SIZEOF(debugButtons); i++)
	{
		if (debugButtons[i].button == -1)
		{
			debugButtons[i].button = button;
			break;
		}
		if (debugButtons[i].button == button)
			break;
	}
	Assert(debugButtons[i].lastEvent != event);
	if (event == Input::DOWN)
	{
		++debugButtons[i].count;
	}
	else if (event == Input::UP)
	{
		--debugButtons[i].count;
	}
	Assert(debugButtons[i].count >= 0);
	debugButtons[i].lastEvent = event;
}

#endif
