#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Game.h"
#include "World.h"
#include "Camera.h"
#include "Player.h"
#include "Menu.h"
#include "Mission.h"
#include "Error.h"
#include "Join.h"
#include "Shell.h"
#include "Input.h"
#include "Video.h"
#include "Interface.h"

class GameP : public Game {
public:
	GameP(void);
	~GameP();

	virtual void Enter(void);
	virtual void Leave(void);

	virtual void Store(void);
	virtual void Update(void);
	virtual void Draw(void);

	virtual void Join(Player *p);
	virtual void Leave(Player *p);

	virtual void Finish(Reason reason);

	virtual void Save(void);
	virtual void Load(void);

	virtual void SetState(void *buffer, int size);
	virtual void AddJoin(Player *player);

	bool loadMission;
	bool loadSave;
	bool resume;
	bool lastStart;

	bool abort;

	PlayerList joinPlayers;
	char *loadBuffer;
	int loadSize;
};

Game *game = NULL;

void Game::Init(void)
{
	game = new GameP();
}

void Game::Clean(void)
{
	if (game)
		delete game;
}

AppState *Game::GetState(void)
{
	return game;
}

GameP::GameP(void) : Game("Game")
{
	abort = false;
}

GameP::~GameP()
{
	World::Destroy();
}

void GameP::Enter(void)
{
	if (shell->localPlayerCount == 2)
		input->SetMode(Input::TWOPADS);
	else
		input->SetMode(Input::ONEPAD);

	loadMission = false;
	loadSave = false;
	resume = false;
	lastStart = true;
	if (App::prevState == AS_SHELL)
	{
		loadMission = true;
	}
	else if (App::prevState == AS_ESCAPE)
	{
		resume = true;
	}
	else if (App::prevState == AS_JOIN)
	{
		loadSave = true;
	}
}

void GameP::Leave(void)
{
	if (App::nextState == AS_SHELL)
	{
		delete cameras[0];
		cameras[0] = NULL;
		if (cameras[1])
		{
			delete cameras[1];
			cameras[1] = NULL;
		}
		input->SetMode(Input::ONEPAD);
	}
}

void GameP::Join(Player *p)
{
	// see if this is the first player in
	if (loadMission)
	{
		// player will join after load
		return;
	}
	// dont deal with prediction (yet?)
	if (App::predicting)
		return;
	if ((p->sessionPlayer->joined) || (players.size() == 0))
	{
		// we already have the state
		world->Join(p);
	}
	else
	{
		// request switch to join state
		App::SetState(AS_JOIN);
		// save game
		const int SIZE = 1024*512;
		char *joinBuffer = new char[SIZE];
		Storage::Begin(joinBuffer, SIZE, false);
		int joinSize = 0;
		void *sizePtr = Storage::Store(&joinSize, sizeof(joinSize));
		Save();
		joinSize = (char *)Storage::End() - joinBuffer;
		memcpy(sizePtr, &joinSize, sizeof(joinSize));
		// hand state buffer to join
		AppState *join = GetAppState(AS_JOIN);
		join->SetState(joinBuffer, joinSize);
		join->AddJoin(p);
	}
}

void GameP::Leave(Player *p)
{
	if (world)
		world->Leave(p);
}

void GameP::Update(void)
{
	bool pause = false;
	if (!App::predicting)
	{
		// see if someone pressed start
		PlayerList::iterator i;
		for (i = players.begin(); i != players.end(); i++)
		{
			Player *player = *i;
			if (player->controls.start && !lastStart)
			{
				menu->SetPlayer(player);
				App::SetState(AS_ESCAPE);
				pause = true;
				break;
			}
			lastStart = player->controls.start;
		}
	}
	//
	if (loadMission)
	{
		if (App::predicting)
		{
			App::predictionFutile = true;
			return;
		}
		loadMission = false;
		World::Create(shell->missionName);
		world->Init();
		// add players
		PlayerList::iterator i;
		for (i = players.begin(); i != players.end(); i++)
		{
			Player *p = *i;
			if (p->id != 0)
				world->Join(p);
		}
	}
	else if (loadSave)
	{
		if (App::predicting)
		{
			App::predictionFutile = true;
			return;
		}
		loadSave = false;
		Load();
		// add joining players
		PlayerList::iterator i;
		for (i = joinPlayers.begin(); i != joinPlayers.end(); i++)
		{
			Player *p = *i;
			mission->Join(p);
		}
		joinPlayers.clear();
	}
	else if (resume)
	{
		resume = false;
		// do anything needed to resume the game
	}
	//
	world->Update(DT);
	//
	if (pause)
	{
		// do anything needed to pause the game
	}
	else if (abort && !App::predicting)
	{
		abort = false;
		App::SetState(AS_SHELL);
		World::Destroy();
	}
}

static void DrawRect(int x0, int y0, int x1, int y1, int color)
{
	video->DrawLine(x0, y0, x1, y0, color);
	video->DrawLine(x1, y0, x1, y1, color);
	video->DrawLine(x1, y1, x0, y1, color);
	video->DrawLine(x0, y1, x0, y0, color);
}

void GameP::Draw(void)
{
	if (world)
	{
		camera = cameras[0];
		camera->Update();
		camera->Begin();
		world->Draw();
		Interface::Draw(0);
		camera->End();
		if (cameras[1])
		{
			DrawRect((int)camera->screenOrigin.x, (int)camera->screenOrigin.y, (int)(camera->screenOrigin.x + camera->screenSize.x), (int)camera->screenSize.y, 0);

			camera = cameras[1];
			camera->Update();
			camera->Begin();
			world->Draw();
			Interface::Draw(1);
			camera->End();

			DrawRect((int)camera->screenOrigin.x, (int)camera->screenOrigin.y, (int)(camera->screenOrigin.x + camera->screenSize.x), (int)camera->screenSize.y, 0);
			camera = cameras[0];
		}
	}
}

void GameP::Finish(Reason reason)
{
	if (App::predicting)
	{
		App::predictionFutile = true;
		return;
	}
	abort = true;
}

void GameP::Store(void)
{
	StoreData(loadMission);
	StoreData(loadSave);
	StoreData(resume);
	StoreData(world);
	StoreData(abort);
	StoreData(lastStart);
	if (world)
		world->Store();
}

void GameP::Save(void)
{
	int check = 1234;
	StoreData(check);
	world->Save();
}

void GameP::Load(void)
{
	// cleanup
	World::Destroy();
	//
	Storage::Begin(loadBuffer, loadSize, true);
	int size;
	StoreData(size);
	Assert(size == loadSize);
	int check;
	StoreData(check);
	StoreData(shell->missionName);
	World::Create(shell->missionName);
	world->Load();
	Storage::End();
	//
	delete []loadBuffer;
}

void GameP::SetState(void *buffer, int size)
{
	loadBuffer = (char *)buffer;
	loadSize = size;
	loadSave = true;
}

void GameP::AddJoin(Player *player)
{
	joinPlayers.push_back(player);
}
