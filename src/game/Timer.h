#ifndef TIMER_H
#define TIMER_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Storage.h"
#include "Clock.h"

class Timer {
public:
	// construct an undefined timer
	Timer()
	{
	}

	// create a timer with a given start time
	Timer(Time start)
	{
		time = start;
		delta = 0;
	}

	// add time to the timer (or subtract)
	void Add(Time dt)
	{
		delta = dt;
		time += delta;
	}

	// get the current time
	Time GetTime(void)
	{
		return time;
	}

	// get the last delta time
	Time GetDelta(void)
	{
		return delta;
	}

	void Store(void)
	{
		StoreData(time);
		StoreData(delta);
	}

protected:
	Time time;
	Time delta;
};

#endif
