#ifndef INPUT_H
#define INPUT_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

/*
	The Input class translates input device events into control settings.
	Currently it only handles something like the controllers that came
	with the NES 8 bit game console.
	
	It can also be put in a mode for reading a line of text from the user. This
	mode can be used for entering a player name, a chat line, a file name, etc.

	It also handles binding keyboard buttons to functions.
*/

enum {
	ASCII_BS = 0x08,
	ASCII_LF = 0x0A,
	ASCII_US = 0x1F,
	ASCII_FS = 0x1C
};

class Input {
public:
	enum Device {
		KEYBOARD,
		MOUSE,
		JOYSTICK0,
		JOYSTICK1
	};

	enum Event {
		DOWN,
		UP
	};

	enum Button {
		D_UP,
		D_RIGHT,
		D_DOWN,
		D_LEFT,
		T_A,
		T_B,
		SELECT,
		START,
		BUTTON_COUNT
	};

	enum Mode {
		GAMEPAD,
		READLINE,
		ONEPAD,
		TWOPADS
	};

	class Controls {
	public:
		unsigned char buttons;
		char impulse;
	};

	static void Init(void);
	static void Clean(void);

	// interpret inputs for this frame
	virtual void Update(void) = 0;

	// collect controls for the current local turn
	virtual void Sample(void) = 0;

	// change the input mode
	virtual void SetMode(Mode mode) = 0;

	// bind a command to a keyboard button
	virtual void Bind(int button, void (*command)(void)) = 0;

	// cancel a key binding
	virtual void Unbind(int button) = 0;

	// see if a controller button is down
	inline bool IsDown(Button button, int pad = 0)
	{
		return (controls[pad].buttons & (1 << button)) != 0;
	}

	// post digital transition
	virtual void PostEvent(Device dev, int button, Event event) = 0;

	// post analog sample value
	virtual void PostSample(Device dev, int axis, int sample) = 0;

	// current state of user controls
	Controls controls[2];

	// what mode is the input system in
	bool lineMode;	// are we in line input mode?
	bool onePad;	// are we using only one game pad?

	// a line has been entered
	bool eoln;

	// the line was canceled
	bool cancel;

	// how many characters can a line have
	enum { INPUT_LINE_MAX = 128 };

	// the contents of the line (without \n)
	char line[INPUT_LINE_MAX];
};

extern Input *input;

#endif
