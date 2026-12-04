#ifndef _Timer_
#define _Timer_

class Timer
{
public:
	// create a timer with a given start time
	Timer(int start)
	{
		time = start;
		delta = 0;
	}

	// add time to the timer (or subtract)
	void Add(int dt)
	{
		delta = dt;
		time += delta;
	}

	// get the current time
	int GetTime(void)
	{
		return time;
	}

	// get the last delta time
	int GetDelta(void)
	{
		return delta;
	}

protected:
	int time;
	int delta;
};

#endif
