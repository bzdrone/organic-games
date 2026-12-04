#include "Common.h"
#include "Sprite.h"
#include "Video.h"
#include "ImageFile.h"
#include "Options.h"
#include "Palette.h"
#include "Error.h"

struct SpriteInfo {
	char *name;
	int x0, y0, x1, y1;
	int xO, yO;
	int id;
	int count;
};

static int tId;
static int spriteCount;
static SpriteInfo *sprites;
static Image *spriteSheet;

void Sprite::Init(void)
{
	Options::Load("sprites");
	Palette *spritePal;
	ImageFile::Read("sprites", spriteSheet, spritePal);
	if (spritePal == NULL)
		Error::Fatal("load_sprites");
	video->SetPalette(spritePal);
	Palette::SetCommon(spritePal);
	tId = video->LoadTexture(spriteSheet, 0);
	Options::Get("sprites/global/spriteCount", spriteCount);
	sprites = new SpriteInfo[spriteCount];
	int i;
	for (i = 0; i < spriteCount; ++i)
	{
		SpriteInfo &sprite = sprites[i];
		sprite.id = -1;
		char param[64];
		sprintf(param, "sprites/global/name%d", i);
		char *name;
		Options::Get(param, name);
		sprite.name = new char[strlen(name) + 1];
		strcpy(sprite.name, name);
		sprintf(param, "sprites/%s/x0", sprite.name);
		Options::Get(param, sprite.x0);
		sprintf(param, "sprites/%s/y0", sprite.name);
		Options::Get(param, sprite.y0);
		sprintf(param, "sprites/%s/x1", sprite.name);
		Options::Get(param, sprite.x1);
		sprintf(param, "sprites/%s/y1", sprite.name);
		Options::Get(param, sprite.y1);
		sprintf(param, "sprites/%s/xO)", sprite.name);
		Options::Get(param, sprite.xO, sprite.x0);
		sprintf(param, "sprites/%s/yO", sprite.name);
		Options::Get(param, sprite.yO, sprite.y0);
		sprite.xO -= sprite.x0;
		sprite.yO -= sprite.y0;
	}
}

void Sprite::Clean(void)
{
	for (int i = 0; i < spriteCount; ++i)
	{
		SpriteInfo &sprite = sprites[i];
		delete []sprite.name;
	}
	delete []sprites;
}

int Sprite::Alloc(char *name)
{
	for (int i = 0; i < spriteCount; ++i)
	{
		if (strcmp(sprites[i].name, name) == 0)
		{
			SpriteInfo &info = sprites[i];
			if (info.id < 0)
			{
				info.id = video->AddSprite(tId, info.x0, info.y0, info.x1, info.y1, info.xO, info.yO);
				info.count = 0;
			}
			++info.count;
			return info.id;
		}
	}
	return -1;
}

void Sprite::Free(char *name)
{
	for (int i = 0; i < spriteCount; ++i)
	{
		if (strcmp(sprites[i].name, name) == 0)
		{
			SpriteInfo &info = sprites[i];
			if (info.id >= 0)
			{
				if (--info.count == 0)
				{
					video->DeleteSprite(info.id);
					info.id = -1;
				}
			}
			break;
		}
	}
}
