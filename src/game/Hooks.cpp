#include "Common.h"
#include "Hooks.h"

#define MAX_TYPES 10
#define MAX_SLOTS 32

Hooks *hooks = NULL;

static void Clean(void)
{
	delete hooks;
}

class CHooks : public Hooks {
public:
	CHooks(void)
	{
		hooks = this;
		memset(hookTable, 0, sizeof(hookTable));
		Add(HT_CLEAN, Clean, HS_ANY);
	}

	virtual void Add(HookType type, Hook hook, int slot)
	{
		Hook (&hookRow)[MAX_SLOTS] = hookTable[type];
		if (slot == HS_ANY)
		{
			slot = 0;
			while (hookRow[slot])
				++slot;
		}
		hookRow[slot] = hook;
	}

	virtual void Do(HookType type)
	{
		bool reverse = (type == HT_CLEAN) || (type == HT_LEAVE_STATE);
		Hook (&hookRow)[MAX_SLOTS] = hookTable[type];
		for (int slot = 0; slot < MAX_SLOTS; ++slot)
		{
			int i = reverse ? (MAX_SLOTS - 1 - slot) : slot;
			Hook hook = hookRow[i];
			if (hook)
				(*hook)();
		}
	}

	Hook hookTable[MAX_TYPES][MAX_SLOTS];
};

Hooks *Hooks::GetHooks(void)
{
	if (!hooks)
		hooks = new CHooks();
	return hooks;
}
