#ifndef LOG_H
#define LOG_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Log {
public:
	Log(char *name);
	void Print(char *format, ...);

protected:
	bool enabled;
	unsigned int flags;
};

extern Log consoleLog;
extern Log debugLog;

class Console;
extern Console *console;

#endif
