#ifndef MEMORY_H
#define MEMORY_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

enum AllocType {
	MEM_STACK,
	MEM_QUEUE,
	MEM_POOL,
	MEM_HEAP
};

enum AllocSlot {
	MEM_STACK1,	// LIFO blocks
	MEM_STACK2,	// another LIFO blocks
	MEM_QUEUE1,	// FIFO blocks
	MEM_POOL1,	// small fixed size blocks
	MEM_POOL2	// large fixed size blocks
};

class Block {
public:
	AllocType type;
	int size;
	unsigned int flags;
	char data[4];
};

class Allocator {
public:
	~Allocator() {}

	// allocate a block from this allocator's pool
	virtual Block *Alloc(int size) = 0;

	// free a block
	virtual void Free(Block *block) = 0;

	// mark the current location for future purge
	virtual void Mark(void) = 0;

	// free all allocations since the last mark
	virtual void Purge(void) = 0;

	// start over
	virtual void Reset(void) = 0;

	int GetSlot(void) {	return slot; }

	int slot;
};

class Memory {
public:
	static void Init(void);

	virtual ~Memory() {}

	// make a new allocator
	virtual Allocator *CreateAllocator(AllocType type, char *pool, int poolSize, int blockSize) = 0;

	// get the allocator with the given slot
	virtual Allocator *GetAllocator(AllocSlot slot) = 0;
};

extern Memory *memory;

#endif
