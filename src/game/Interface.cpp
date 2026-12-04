#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Interface.h"
#include "Display.h"
#include "Log.h"
#include "Video.h"
#include "Font.h"
#include "Palette.h"
#include "Error.h"

static void InitFonts(void);
static void CleanFonts(void);

static vector<Display *> *displays;

int Interface::curPlayer;

void Interface::Init(void)
{
	InitFonts();
	//
	vector<Display *>::iterator i;
	for (i = displays->begin(); i != displays->end(); ++i)
	{
		Display *display = *i;
	//	console.Print("Interface::Init %s\n", display->name);
		display->Init();
	}

	curPlayer = -1;
}

void Interface::Clean(void)
{
	vector<Display *>::iterator i;
	for (i = displays->begin(); i != displays->end(); ++i)
	{
		Display *display = *i;
		display->Clean();
	}
	//
	CleanFonts();
}

void Interface::Register(Display *d)
{
	static vector<Display *> dl;
	displays = &dl;
	displays->push_back(d);
}

void Interface::Sample(void)
{
	vector<Display *>::iterator i;
	for (i = displays->begin(); i != displays->end(); ++i)
	{
		Display *display = *i;
		display->Sample();
	}
}

void Interface::Draw(int playerNum)
{
	curPlayer = playerNum;
	vector<Display *>::iterator i;
	for (i = displays->begin(); i != displays->end(); ++i)
	{
		Display *display = *i;
		display->Draw();
	}
}

struct FontEntry {
	Font *font;
	string name;
	int size;
	int color;
	int refCount;
};

static FontEntry fonts[5];

static void InitFonts(void)
{
	for (int i = 0; i < SIZEOF(fonts); i++)
		fonts[i].refCount = 0;
}

static void CleanFonts(void)
{
	for (int i = 0; i < SIZEOF(fonts); i++)
	{
		FontEntry *entry = &fonts[i];
		Assert(entry->refCount == 0);
	}
}

Font *Interface::AllocFont(char *name, int size, const Color &color)
{
	string nameStr(name);
	int colorIndex = Palette::GetCommon()->Find(color);
	int freeIndex = -1;
	for (int i = 0; i < SIZEOF(fonts); i++)
	{
		FontEntry *entry = &fonts[i];
		if (entry->refCount == 0)
		{
			if (freeIndex == -1)
				freeIndex = i;
			continue;
		}
		if (entry->name != nameStr)
			continue;
		if (entry->size != size)
			continue;
		if (entry->color != colorIndex)
			continue;
		++entry->refCount;
		return entry->font;
	}
	Assert(freeIndex != -1);
	FontEntry *entry = &fonts[freeIndex];
	Font *font = Font::Alloc(name, size);
	font->SetColor(colorIndex);
	font->Load(video);
	entry->refCount = 1;
	entry->name = nameStr;
	entry->size = size;
	entry->color = colorIndex;
	entry->font = font;
	return font;
}

void Interface::FreeFont(Font *font)
{
	for (int i = 0; i < SIZEOF(fonts); i++)
	{
		FontEntry *entry = &fonts[i];
		if (entry->font == font)
		{
			--entry->refCount;
			Assert(entry->refCount >= 0);
			if (entry->refCount == 0)
			{
				font->Unload();
				Font::Free(font);
			}
			return;
		}
	}
	Assert(false);
}
