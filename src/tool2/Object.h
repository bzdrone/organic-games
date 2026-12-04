#ifndef _Object_
#define _Object_

#include "Matrix.h"

const int MAX_OBJECTS = 10;

class Object
{
public:
	static void Init(void);
	static void Clean(void);

	static Object *Create(char *type);
	static void Destroy(Object *o);

	static Object *objects[];

	Object(void);
	virtual ~Object();
	virtual void Init(Vector &pos);

	virtual void Think(void);
	virtual void Move(void);

	virtual void Draw(void);
	virtual void Render(void);

	virtual void Save(void);
	virtual void Load(void);

	Matrix const &GetMatrix(void)
	{
		return m;
	}

	// index of object in objects array
	int index;

	Matrix m;
};

#endif
