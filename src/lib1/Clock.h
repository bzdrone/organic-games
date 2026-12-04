#ifndef CLOCK_H
#define CLOCK_H

class Clock {
public:
	// initialize the clock module
	static void Init(void);

	// cleanup the clock module
	static void Clean(void);

	// get the current system time in milliseconds
	static Time GetTime(bool record = true);

	// time returned by last recorded call to GetTime
	static Time lastTime;
};

// convert integer seconds to time
inline Time S2T(int s)
{
	return (Time)s;
}

// convert integer milliseconds to time
inline Time MS2T(int ms)
{
	return ms * ((Time)1/1000);
}

#endif
