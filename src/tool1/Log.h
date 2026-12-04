#ifndef _Log_
#define _Log_

class Log
{
public:
	Log(char *name);
	void Print(char *format, ...);

protected:
	bool enabled;
};

extern Log err;
extern Log console;

#endif
