#include "Common.h"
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

void StaticObject::Init(int x, int y, int dir)
{
	Object::Init(x, y, dir);
	if (spriteName != NULL)
		sId = Sprite::Alloc(spriteName);
}

void StaticObject::Draw(void)
{
	if (sId < 0)
		return;
	Vec2 sPos = camera->Transform(pos);
	video->Draw(sId, sPos.x, sPos.y, true);
}
