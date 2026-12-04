#ifndef DISPLAYELEMENT_H
#define DISPLAYELEMENT_H

class DisplayElement {
public:
	DisplayElement *parent;
	virtual void Draw(void) {}
	list<DisplayElement *> children;
	Vec2 pos;
	Vec2 size;
	unsigned int nameSig;
	unsigned int classSig;
	unsigned int layoutFlags;
	static DisplayElement *focus;
};

#endif
