#include "Common.h"
#include "App.h"
#include "Input.h"
#include "Clock.h"
#include "Video.h"
#include "World.h"
#include "Camera.h"
#include "Session.h"
#include "Player.h"
#include "Connection.h"
#include "Move.h"
#include "Options.h"
#include "Record.h"
#include "Sync.h"
#include "Interface.h"
#include "Log.h"

static bool done;
static long startTime;
static int lastTime;

void App::Init(void)
{
	done = false;
	//
	Options::Load("options");
	//
	Record::Init();
	Sync::Init();
	Clock::Init();
	Input::Init();
	Video::Init();
	Session::Init();
	World::Init();
	Interface::Init();
	//
	startTime = Clock::GetTime();
	lastTime = startTime;
}

void App::Clean(void)
{
	Interface::Clean();
	World::Clean();
	Session::Clean();
	Video::Clean();
	Input::Clean();
	Clock::Clean();
	Sync::Clean();
	Record::Clean();
}

bool App::IsDone(void)
{
	return done;
}

void App::Update(void)
{
	Clock::Update();
	session->Update();
	while (session->moveDB->IsReady(World::turn))
		World::Update(100);
	Player *localPlayer = session->playerList->Find(session->playerId);
	if ((localPlayer == NULL) || (!localPlayer->joined))
	{
		console.Print("!joined player at turn %d\n", World::turn);
		session->Progress(World::turn);
		return;
	}
	int thisTime = Clock::GetTime();
	int dt = thisTime - lastTime;
	if (dt < 100)
		return;
	lastTime = thisTime;
	Input::Update();
	if (Input::IsDown(Input::START))
	{
		session->Leave();
		return;
	}
	localPlayer->SetMove();
	camera->Update();
	World::Draw();
	Interface::Update();
	Video::Update();
}

void App::Join(Player *p)
{
	Player *localPlayer = session->playerList->Find(session->playerId);
	if (p == localPlayer)
		lastTime = Clock::GetTime();
	World::Join(p);
}

void App::Leave(Player *p)
{
	World::Leave(p);
	Player *localPlayer = session->playerList->Find(session->playerId);
	if (p == localPlayer)
		Quit();
}

void App::Quit(void)
{
	done = true;
}
