#include "Common.h"

#include "Hooks.h"
#include "../moveserv/MoveServer.h"

static void Update(void);
static void Clean(void);

MoveServer *moveServer;

static bool didInit;
static int preInitCount;

static void Init(void)
{
	didInit = false;
	preInitCount = 0;
	moveServer = new MoveServer();

	AddHook(HT_CLEAN, Clean, HS_ANY);
	AddHook(HT_UPDATE, Update, HS_ANY);
}

static void Update(void)
{
	if (!didInit)
	{
		if (++preInitCount < 30)
			return;
		moveServer->Init();
		didInit = true;
	}

	moveServer->Update();
}

static void Clean(void)
{
	delete moveServer;
}

struct MvSrv {
	MvSrv()
	{
		AddHook(HT_INIT, Init, HS_ANY);
	}
} mvSrv;
