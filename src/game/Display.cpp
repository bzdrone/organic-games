#include "Common.h"
#include "Display.h"
#include "Interface.h"

Display::Display(void)
{
	Interface::Register(this);
}

void Display::Init(void)
{
}

void Display::Clean(void)
{
}

void Display::Draw(void)
{
}
