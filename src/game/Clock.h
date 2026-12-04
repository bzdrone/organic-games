#ifndef CLOCK_H
#define CLOCK_H

class Clock {
public:
	// initialize the clock module
	static void Init(void);

	// cleanup the clock module
	static void Clean(void);

	// update the clock module
	static void Update(void);

	// get the current system time in milliseconds
	static long GetTime(void);
};

// convert seconds to milliseconds
inline long S2MS(int s)
{
	return s * 1000;
}

#endif
