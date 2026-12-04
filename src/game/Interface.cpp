#include "Common.h"
#include "Interface.h"
#include "Display.h"

static vector<Display *> displays;

void Interface::Init(void)
{
	vector<Display *>::iterator i;
	for (i = displays.begin(); i != displays.end(); ++i)
	{
		Display *display = *i;
		display->Init();
	}
}

void Interface::Clean(void)
{
	vector<Display *>::iterator i;
	for (i = displays.begin(); i != displays.end(); ++i)
	{
		Display *display = *i;
		display->Clean();
	}
}

void Interface::Register(Display *d)
{
	displays.push_back(d);
}

void Interface::Update(void)
{
	vector<Display *>::iterator i;
	for (i = displays.begin(); i != displays.end(); ++i)
	{
		Display *display = *i;
		display->Draw();
	}
}
