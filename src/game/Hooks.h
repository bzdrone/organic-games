#ifndef HOOKS_H
#define HOOKS_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

/*

  manage calling functions at various common points in a game

*/

enum HookType {
	HT_INIT,
	HT_CLEAN,
	HT_UPDATE,
	HT_ENTER_STATE,
	HT_LEAVE_STATE
};

#define HS_ANY (-1)

typedef void (*Hook)(void);

class Hooks {
public:
	static Hooks *GetHooks(void);

	virtual void Add(HookType type, Hook hook, int slot) = 0;
	virtual void Do(HookType type) = 0;
};

extern Hooks *hooks;

inline Hooks *GetHooks(void)
{
	return Hooks::GetHooks();
}

inline void AddHook(HookType type, Hook hook, int slot = HS_ANY)
{
	Hooks::GetHooks()->Add(type, hook, slot);
}

#endif
