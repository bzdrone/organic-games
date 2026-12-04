#ifndef SYNC_H
#define SYNC_H

#define DO_SYNC 1

enum SyncType {
	SYN_NETWORK,
	SYN_LOCAL
};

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

	// start a new sync stream
	static void Restart(SyncType type = SYN_NETWORK);

	// reset the check sum value
	static void Reset(void);

	// add an integer value to the sync stream
	static void Check(int v, SyncType type = SYN_NETWORK);

	// add a float value to the sync stream
	static void Check(float v, SyncType type = SYN_NETWORK);

	// add a bool value to the sync stream
	static void Check(bool v, SyncType type = SYN_NETWORK);

	// add an unsigned value to the sync stream
	static void Check(unsigned int v, SyncType type = SYN_NETWORK);

	// turn off sync collecting and checking
	static void Disable(SyncType type = SYN_NETWORK);

	// turn on sync collecting and checking
	static void Enable(SyncType = SYN_NETWORK);

	// return a check sum value
	static int GetSum(void);
};

#else

class Sync {
	static void Init(void) {}
	static void Clean(void) {}
	static void Restart(SyncType type = SYN_NETWORK) {}
	static void Reset(void) {}
	static void Check(int v, SyncType type = SYN_NETWORK) {}
	static void Check(float v, SyncType type = SYN_NETWORK) {}
	static void Check(bool v, SyncType type = SYN_NETWORK) {}
	static void Check(unsigned int v, SyncType type = SYN_NETWORK) {}
	static void Disable(SyncType type = SYN_NETWORK) {}
	static void Enable(SyncType = SYN_NETWORK) {}
	static int GetSum(void) { return 0; }
};

#endif

#endif
