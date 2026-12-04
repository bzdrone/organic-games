// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "Sync.h"
#include "Options.h"
#include "Error.h"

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
}

void Sync::Clean(void)
{
	if (sync != NULL)
	{
		fclose(sync);
		sync = NULL;
	}
}

void Sync::Check(int v)
{
	int logV;
	switch (mode) {
	case SYNC_NONE:
		break;
	case SYNC_WRITE:
		fwrite(&v, 1, sizeof(v), sync);
		break;
	case SYNC_READ:
		fread(&logV, 1, sizeof(v), sync);
		if (--intHistIdx < 0)
			intHistIdx = SIZEOF(intHist) - 1;
		intHist[intHistIdx] = logV;
		Assert(v == logV);
		break;
	}
}

void Sync::Check(float v)
{
	float logV;
	switch (mode) {
	case SYNC_NONE:
		break;
	case SYNC_WRITE:
		fwrite(&v, 1, sizeof(v), sync);
		break;
	case SYNC_READ:
		fread(&logV, 1, sizeof(v), sync);
		Assert(v == logV);
		break;
	}
}
