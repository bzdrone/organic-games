#include "Common.h"
#include "System.h"
#include "Record.h"

void System::Sleep(int ms)
{
	if (!Record::IsPlaying())
		::Sleep(ms);
}
