#ifndef LOG_H
#define LOG_H

class Log {
public:
	Log(char *name);
	void Print(char *format, ...);

protected:
	bool enabled;
};

extern Log console;

#endif
