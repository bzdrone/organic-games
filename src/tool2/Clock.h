#ifndef _Clock_
#define _Clock_

class Clock {
public:
	static void Init(void);
	static void Clean(void);
	static void Update(void);
	static long GetTime(void);
};

#endif
