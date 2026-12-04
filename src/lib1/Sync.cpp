#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Sync.h"
#include "Options.h"
#include "Error.h"
#include "Log.h"
#include "Record.h"
#include "System.h"

static FILE *sync = NULL;

enum SyncMode {
	SYNC_NONE,
	SYNC_WRITE,
	SYNC_READ
};

const int histCount = 32;
static SyncMode mode;
static int intHist[histCount];
static int intHistIdx;
static int restarts = 0;
static bool enabled;
static int checkCount;

const SyncType syncType = SYN_LOCAL;

inline bool DoCheck(SyncType t)
{
	if (!enabled)
		return false;
	if (syncType == SYN_LOCAL)
		return true;
	else
		return (t == SYN_NETWORK);
}

static char *MakeSyncFile(char *buffer, char *file)
{
	char *dot = strrchr(file, '.');
	if (dot == NULL)
		return file;
	char *p = buffer;
	int len = dot - file;
	memcpy(p, file, len);
	p += len;
	// todo - make this work for > 10 restarts
	*p++ = '0' + restarts;
	strcpy(p, dot);
	return buffer;
}

void Sync::Init(void)
{
	// get mode from options file
	char *modeStr;
	Options::Get("options/sync/mode", modeStr, "none");
	if (stricmp(modeStr, "write") == 0)
		mode = SYNC_WRITE;
	else if (stricmp(modeStr, "read") == 0)
		mode = SYNC_READ;
	else
		mode = SYNC_NONE;
	// open file
	char *syncFile = NULL;
	if (mode != SYNC_NONE)
	{
		Options::Get("options/sync/file", syncFile, NULL);
		if (syncFile == NULL)
		{
			Error::Warn("noSyncFile");
			mode = SYNC_NONE;
		}
	}
	char buffer[64];
	if (syncFile)
		syncFile = MakeSyncFile(buffer, syncFile);
	switch (mode) {
	case SYNC_NONE:
		break;
	case SYNC_WRITE:
		sync = fopen(syncFile, "wb");
		if (sync == NULL)
		{
			Error::Warn("openSyncFile");
			mode = SYNC_NONE;
		}
		break;
	case SYNC_READ:
		sync = fopen(syncFile, "rb");
		if (sync == NULL)
		{
			Error::Warn("openSyncFile");
			mode = SYNC_NONE;
		}
		intHistIdx = 0;
		break;
	}
	enabled = true;
	checkCount = 0;
}

void Sync::Clean(void)
{
	if (sync != NULL)
	{
		fclose(sync);
		sync = NULL;
	}
}

void Sync::Restart(SyncType type)
{
	if (type != syncType)
		return;
	Clean();
	++restarts;
	Init();
}

void Sync::Disable(SyncType type)
{
	if (syncType == type)
		enabled = false;
}

void Sync::Enable(SyncType type)
{
	if (syncType == type)
		enabled = true;
}

void Sync::Check(int v, SyncType type)
{
	if (!DoCheck(type))
		return;
	++checkCount;
	if (Record::mode == REC_READ)
	{
		if (checkCount == -1)
			System::Break();
	}
	int logV;
	switch (mode) {
	case SYNC_NONE:
		break;
	case SYNC_WRITE:
		fwrite(&v, 1, sizeof(v), sync);
		break;
	case SYNC_READ:
		if (fread(&logV, 1, sizeof(v), sync) != sizeof(v))
		{
			consoleLog.Print("ran out of sync data\n");
			fclose(sync);
			sync = NULL;
			mode = SYNC_NONE;
			break;
		}
		if (--intHistIdx < 0)
			intHistIdx = SIZEOF(intHist) - 1;
		intHist[intHistIdx] = logV;
		Assert(v == logV);
		break;
	}
}

template <class T>
bool Equal(const T &a, const T &b)
{
	return a == b;
}

template <>
bool Equal(const bool &a, const bool &b)
{
	if (a && b)
		return true;
	if (!a && !b)
		return true;
	return false;
}

template <class T>
void SyncCheck(T v, SyncType type)
{
	if (!DoCheck(type))
		return;
	T logV;
	switch (mode) {
	case SYNC_NONE:
		break;
	case SYNC_WRITE:
		fwrite(&v, 1, sizeof(v), sync);
		break;
	case SYNC_READ:
		fread(&logV, 1, sizeof(v), sync);
		Assert(Equal(v, logV));
		break;
	}
}

void Sync::Check(float v, SyncType type)
{
	SyncCheck(v, type);
}

void Sync::Check(bool v, SyncType type)
{
	// try forcing to only true and false
	if (v)
		v = true;
	else
		v = false;
	SyncCheck(v, type);
}

void Sync::Check(unsigned int v, SyncType type)
{
	SyncCheck(v, type);
}
