#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "StaticObject.h"
#include "Sprite.h"
#include "Video.h"
#include "Camera.h"

StaticObject::StaticObject(void)
{
	spriteName = NULL;
	sId = -1;
}

StaticObject::~StaticObject(void)
{
	if (spriteName != NULL)
		Sprite::Free(spriteName);
}

void StaticObject::Init(Dist x, Dist y)
{
	Object::Init(x, y);
	if (spriteName != NULL)
		sId = Sprite::Alloc(spriteName);
}

void StaticObject::Load(void)
{
	Object::Load();
	if (spriteName != NULL)
		sId = Sprite::Alloc(spriteName);
}

void StaticObject::Draw(void)
{
	if (sId < 0)
		return;
	Vec2 sPos = camera->Transform(pos);
	video->DrawSprite(sId, (int)sPos.x, (int)sPos.y, true);
}
