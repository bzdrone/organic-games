// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "Record.h"
#include "Options.h"
#include "Error.h"

static FILE *rec = NULL;

RecMode Record::mode = REC_NONE;

void Record::Init(void)
{
	// get mode from options file
	char *modeStr;
	Options::Get("options/record/mode", modeStr, "none");
	if (stricmp(modeStr, "write") == 0)
		mode = REC_WRITE;
	else if (stricmp(modeStr, "read") == 0)
		mode = REC_READ;
	else
		mode = REC_NONE;
	// open file
	char *recFile = NULL;
	if (mode != REC_NONE)
	{
		Options::Get("options/record/file", recFile, NULL);
		if (recFile == NULL)
		{
			Error::Warn("noRecFile");
			mode = REC_NONE;
		}
	}
	switch (mode) {
	case REC_NONE:
		break;
	case REC_WRITE:
		rec = fopen(recFile, "wb");
		if (rec == NULL)
		{
			Error::Warn("openRecFile");
			mode = REC_NONE;
		}
		break;
	case REC_READ:
		rec = fopen(recFile, "rb");
		if (rec == NULL)
		{
			Error::Warn("openRecFile");
			mode = REC_NONE;
		}
		break;
	}
}

void Record::Clean(void)
{
	if (rec != NULL)
	{
		fclose(rec);
		rec = NULL;
	}
}

void Record::Write(void *data, int size)
{
	fwrite(data, 1, size, rec);
}

void Record::Read(void *data, int size)
{
	fread(data, 1, size, rec);
}
