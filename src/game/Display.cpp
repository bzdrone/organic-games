#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Display.h"
#include "Interface.h"

Display::Display(char *name) : name(name)
{
	Interface::Register(this);
	root = NULL;
}

void Display::Init(void)
{
}

void Display::Clean(void)
{
}

void Display::Sample(void)
{
}

void Display::Draw(void)
{
}
