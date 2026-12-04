#ifndef SYNC_H
#define SYNC_H

#define DO_SYNC 1

#if DO_SYNC

// this class can record a stream of values to check whether
// the simulation is in sync between networked machines or
// a playback is in sync with the original recording

class Sync {
public:
	// initialize the module
	static void Init(void);

	// cleanup the module
	static void Clean(void);

	// reset the check sum value
	static void Reset(void);

	// add an integer value to the sync stream
	static void Check(int v);

	// add a float value to the sync stream
	static void Check(float v);

	// return a check sum value
	static int GetSum(void);
};

#else

class Sync {
	static void Init(void)
	{
	}
	static void Clean(void)
	{
	}
	static void Reset(void)
	{
	}
	static void Check(int v)
	{
	}
	static void Check(float v)
	{
	}
	static int GetSum(void)
	{
		return 0;
	}
};

#endif

#endif
