#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain

#include "Clock.h"
#include "Record.h"
#include "Sync.h"

/*

Below is some code from [Chris] . The code is public domain
from [email removed]

From Drone:
I sent this a while back but haven't heard back.  The main thing I need 
is for you to send me the class again with clear indication that the code
is public domain. I'd be happy to rearrange the code to fit in the Organic
Game once it is clear that there's no copyright issues to get tangled with later.

From Chris:
Sorry, I've had a bunch of holidays and am now on a course. The code is fine
to use as PD. As for fitting it to Organic I was going initially to fit it but
the layout I ended up comming up with seemed more logical, so I sent it on in
the same format I'm using it for in my game so you could make the decision. 

*/

// High accuracy timer. 
// Not affected by potential context switches. Ensure that this timer is not 
// used for long periods of time as it may starve system process or your other threads. 

class CStopWatch 
{ 
public: 
        CStopWatch(); 

        //Start the timer 
        inline void Reset(void); 

        //Obtain the timer time since last reset. 
        inline unsigned long ElapsedMillisecondsInt(void); 
        inline float             ElapsedMillisecondsFloat(void); 
        inline double            ElapsedMillisecondsDouble(void); 
        inline unsigned long ElapsedClockCycles(void); 

private: 
        LONGLONG Freq; //Clock cycles per millisecond. 
        LONGLONG Start; 
        LONGLONG End; 
        LONGLONG Overhead; 
}; 


// High accuracy timer. 
// Not safe from potential context switches. No overhead compensation. 

class CClock 
{ 
public: 
        CClock(); 

        // Provides the time elapsed since last time it ElapsedMillisecondsXXX() was called. 
        inline unsigned long ElapsedMillisecondsInt(void); 
        inline float             ElapsedMillisecondsFloat(void); 
        inline double            ElapsedMillisecondsDouble(void);

		inline bool Supported(void)
		{
			return Freq != 0;
		}

private: 
        LONGLONG Freq; //Clock cycles per millisecond. 
        LONGLONG Start; 
        LONGLONG End; 
        LONGLONG Delta; 
        LONGLONG Overhead; 
}; 


inline CStopWatch::CStopWatch(void) 
{ 
        QueryPerformanceFrequency((LARGE_INTEGER*)&Freq); 

        // Calculate Overhead 
        Reset(); 
        ElapsedClockCycles(); 
        Overhead = End - Start; 
} 

inline void CStopWatch::Reset(void) 
{ 
        // Ensure that context switch doesn't take place during timing. 
        SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_TIME_CRITICAL); 
        QueryPerformanceCounter((LARGE_INTEGER*)&Start); 
} 

inline unsigned long CStopWatch::ElapsedMillisecondsInt(void) 
{ 
        QueryPerformanceCounter((LARGE_INTEGER*)&End); 
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL); 
        return (unsigned long)((((End-Start)-Overhead)*1000) / Freq); 
} 

inline float CStopWatch::ElapsedMillisecondsFloat(void) 
{ 
        QueryPerformanceCounter((LARGE_INTEGER*)&End); 
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL); 
        return (float)((((End-Start)-Overhead)*1000.0) / Freq); 
} 

inline double CStopWatch::ElapsedMillisecondsDouble(void) 
{ 
        QueryPerformanceCounter((LARGE_INTEGER*)&End); 
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL); 
        return (double)((((End-Start)-Overhead)*1000.0) / Freq); 
} 

inline unsigned long CStopWatch::ElapsedClockCycles(void) 
{ 
        QueryPerformanceCounter((LARGE_INTEGER*)&End); 
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL); 
        return (unsigned long)((End-Start)-Overhead); 
} 

inline CClock::CClock(void) 
{ 
        if (!QueryPerformanceFrequency((LARGE_INTEGER*)&Freq))
			Freq = 0;
        QueryPerformanceCounter((LARGE_INTEGER*)&Start); 
} 

inline unsigned long CClock::ElapsedMillisecondsInt(void) 
{ 
        QueryPerformanceCounter((LARGE_INTEGER*)&End); 
        Delta = ((((End-Start)-Overhead)*1000) / Freq); 
        return (unsigned long)Delta; 
} 

inline float CClock::ElapsedMillisecondsFloat(void) 
{ 
        QueryPerformanceCounter((LARGE_INTEGER*)&End); 
        Delta = (LONGLONG)((((End-Start)-Overhead)*1000.0) / Freq); 
        return (float)Delta; 
} 

inline double CClock::ElapsedMillisecondsDouble(void) 
{ 
        QueryPerformanceCounter((LARGE_INTEGER*)&End); 
        Delta = (LONGLONG)((((End-Start)-Overhead)*1000.0) / Freq); 
        return (double)Delta; 
}

/* end Chris code */

static CClock hiPerfClock;
static bool useHiPerfClock = false;

Time Clock::lastTime;

void Clock::Init(void)
{
	useHiPerfClock = hiPerfClock.Supported();
//	useHiPerfClock = false;
	lastTime = 0;
}

void Clock::Clean(void)
{
}

Time Clock::GetTime(bool record)
{
	long clockTicks = useHiPerfClock ? hiPerfClock.ElapsedMillisecondsInt() : GetTickCount();
	if (record)
	{
		unsigned char marker = 0xff;
		RecordData(marker);
		Sync::Check(marker, SYN_LOCAL);
		RecordData(clockTicks);
	}
	lastTime = MS2T(clockTicks);
	return lastTime;
}
