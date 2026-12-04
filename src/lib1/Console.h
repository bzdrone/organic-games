#ifndef CONSOLE_H
#define CONSOLE_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Console {
public:
	static void Init(void);
	static void Clean(void);

	class Var {
	public:
		int GetInt(void);
		char *GetStr(void);
		string value;
	};

	class Command {
	public:
		Command(char *nm)
			: name(nm)
		{
		}
		virtual ~Command() {}
		virtual int Exec(int argc, char **argv) = 0;
		string name;
	};

	virtual ~Console() {}

	virtual void Store(void) {}

	virtual void Update(void) = 0;
	virtual void Draw(void) = 0;

	// show the console
	virtual void Show(void) = 0;

	// hide the console
	virtual void Hide(void) = 0;

	// check the console state
	virtual bool IsShowing(void) = 0;

	// write a message to the console
	virtual void Write(char *msg) = 0;

	// add a command to the console
	virtual void Add(Command *cmd) = 0;

	// add a variable to the console
	virtual void Add(Var *var) = 0;
};

extern Console *console;

#endif
