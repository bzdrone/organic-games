#ifndef _Input_
#define _Input_

/*
	The Input class translates input device events into control settings.
	Currently it only handles something like the controllers that came
	with the NES 8 bit game console, and it only handles one local player.
*/

class Input {
public:
	enum Device {
		KEYBOARD,
		MOUSE,
		JOYSTICK
	};

	enum Event {
		DOWN,
		UP
	};

	enum ControlButton {
		D_UP,
		D_RIGHT,
		D_DOWN,
		D_LEFT,
		JUMP,
		FIRE,
		SELECT,
		START
	};

	class Controls {
	public:
		unsigned char buttons;
	};

	static void Init(void);
	static void Clean(void);

	// interpret inputs for this frame
	static void Update(void);

	// see if a controller button is down
	static inline bool IsDown(ControlButton button)
	{
		return (controls.buttons & (1 << button)) != 0;
	}

	// post digital transition
	static void PostEvent(Device dev, int button, Event event);

	// post analog sample value
	static void PostSample(Device dev, int axis, int sample);

	// current state of user controls
	static Controls controls;
};

#endif
