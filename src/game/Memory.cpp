#include "Common.h"
#include "Memory.h"
#include "Hooks.h"
#include "Error.h"

#define HEADER_SIZE(blk) (sizeof(*blk) - sizeof(blk->data))

class StackAllocator : public Allocator {
public:
	StackAllocator(char *pool, int poolSize)
	{
		base = pool;
		end = pool + poolSize;
		top = base;
	}

	Block *Alloc(int size)
	{
		Block *blk = (Block *)top;
		top += HEADER_SIZE(blk) + size;
		Assert(top <= end);
		return blk;
	}

	void Free(Block *blk)
	{
		top = (char *)blk;
	}

	virtual void Mark(void)
	{
	}

	virtual void Purge(void)
	{
	}

	virtual void Reset(void)
	{
		top = base;
	}

	char *base;
	char *end;
	char *top;
};

class QueueAllocator : public Allocator {
public:
	QueueAllocator(char *pool, int poolSize)
	{
	}

	Block *Alloc(int size)
	{
		return NULL;
	}

	void Free(Block *blk)
	{
	}

	virtual void Mark(void)
	{
	}

	virtual void Purge(void)
	{
	}

	virtual void Reset(void)
	{
	}
};

class PoolAllocator : public Allocator {
public:
	PoolAllocator(char *pool, int poolSize, int blockSize)
	{
	}

	Block *Alloc(int size)
	{
		return NULL;
	}

	void Free(Block *blk)
	{
	}

	virtual void Mark(void)
	{
	}

	virtual void Purge(void)
	{
	}

	virtual void Reset(void)
	{
	}
};

class CMemory : public Memory {
public:

	CMemory(void)
	{
		allocators[0] = CreateAllocator(MEM_STACK, stack1, sizeof(stack1), 0);
		allocators[1] = CreateAllocator(MEM_STACK, stack2, sizeof(stack2), 0);
		allocators[2] = CreateAllocator(MEM_QUEUE, queue1, sizeof(queue1), 0);
	}

	Allocator *CreateAllocator(AllocType type, char *pool, int poolSize, int blockSize)
	{
		if (type == MEM_STACK)
			return new StackAllocator(pool, poolSize);
		else if (type == MEM_QUEUE)
			return new QueueAllocator(pool, poolSize);
		else if (type == MEM_POOL)
			return new PoolAllocator(pool, poolSize, blockSize);
		else
			return NULL;
	}

	Allocator *GetAllocator(AllocSlot slot)
	{
		return allocators[slot];
	}

	Allocator *allocators[10];
	char stack1[1024*1024];
	char stack2[1024*1024];
	char queue1[1024*1024];
};

Memory *memory;

static void Clean(void)
{
	delete memory;
}

void Memory::Init(void)
{
	memory = new CMemory();
	AddHook(HT_CLEAN, Clean);
}
