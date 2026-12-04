// The shared code calls op_new/op_delete, which each program supplies. The game
// defines them in WinMain.cpp; this gives the stand-alone move server the same ones.
// Written with an AI coding agent for the archive's author (see AI-ASSISTANCE.md).
#include <stdlib.h>

void *op_new(size_t size)
{
	return malloc(size);
}

void op_delete(void *ptr)
{
	free(ptr);
}
