#ifndef BRAIN_H
#define BRAIN_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Object;

class Brain {
public:
	static Brain *CreateFast(int i);
	static int FindClass(unsigned int classId);
	static int FindClass(char *name);
	static Brain *Create(char *type);
	static Brain *Create(unsigned int classId);

	// memory management
	void *operator new(size_t size);
	void operator delete(void *ptr);

	Brain(void);
	virtual ~Brain();

	virtual void Init(Object *o);
	virtual void Think(void);

	virtual void Save(void);
	virtual void Load(void);

	Object *SetObject(Object *o);

	// index of brain in brains array
	int index;

	// class identifier
	unsigned int classId;

	// uniq id
	int id;

	// object this brain controls (if any)
	Object *obj;
};

class Brains {
public:
	static void Init(void);
	static void Clean(void);

	static void Store(void);

	static Brain *Find(int id);

	static int count;
	static Brain *ptrs[];

	static void Think(void);
};

#endif
