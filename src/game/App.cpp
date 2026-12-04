#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "App.h"
#include "Input.h"
#include "Clock.h"
#include "Video.h"
#include "Session.h"
#include "Player.h"
#include "Connection.h"
#include "Move.h"
#include "Options.h"
#include "Record.h"
#include "Sync.h"
#include "Interface.h"
#include "Log.h"
#include "Storage.h"
#include "Shell.h"
#include "Game.h"
#include "Escape.h"
#include "Quit.h"
#include "Join.h"
#include "Error.h"
#include "Sound.h"
#include "Sprite.h"
#include "Menu.h"
#include "System.h"
#include "Console.h"
#include "Hooks.h"
#include "Memory.h"

int tps = 20;
Time spt = MS2T(50);

int dbgCond = 0;

static bool done;
static Time startTime;
static int frameNum;
static int sampleCount;
static Time sampleSkew;
static Time sampleAcc;

bool App::predicting;
bool App::predictionFutile;

Player *App::localPlayer[MAX_LOCAL_PLAYERS];
int App::turnNum;

AppStates App::state;
AppStates App::prevState;
AppStates App::nextState;
bool App::initState;
AppState *App::appState;

bool App::asyncActive;
Time App::asyncTime;
Time App::asyncDelta;

bool App::leaving;
bool App::sentLeave;
Session *App::nextSession;

static char checkPoint[256*1024];

static bool TooSlow(Time dt);
static void TestSlow(void);

void App::Init(void)
{
	done = false;
	predicting = false;
	for (int i = 0; i < SIZEOF(localPlayer); i++)
		localPlayer[i] = NULL;
	turnNum = 0;
	frameNum = 0;
	state = AS_SHELL;
	appState = NULL;
	initState = true;
	//
	Memory::Init();
	Options::Load("options");
	//
	Record::Init();
	Sync::Init();
	Clock::Init();
	Input::Init();
	Video::Init();
	Session::Init();
	MoveDB::Init();
	Sprite::Init();
	Interface::Init();
	Menu::Init();
	Console::Init();
	//
	Shell::Init();
	Game::Init();
	Escape::Init();
	Join::Init();
	//
	hooks->Do(HT_INIT);
	//
	startTime = Clock::GetTime();
	asyncTime = startTime;
	sampleAcc = 0;
	sampleSkew = 0;
	sampleCount = 0;
	//
	SetNext(Session::Create(NULL));
	NewSession();
	leaving = false;

	// make sure these constants match
	Assert(Eq(TPS * DT, S2T(1)));
}

void App::Clean(void)
{
	hooks->Do(HT_CLEAN);
	//
	Join::Clean();
	Escape::Clean();
	Game::Clean();
	Shell::Clean();
	//
	Console::Clean();
	Menu::Clean();
	Interface::Clean();
	Sprite::Clean();
	MoveDB::Clean();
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

void App::SetState(AppStates next)
{
	if (predicting)
	{
		// don't allow state change during prediction
		predictionFutile = true;
		return;
	}
	initState = true;
	nextState = next;
}

void App::Update(void)
{
	Time t0, t1, t2, t3, t4, t5, t6;

	// see if a playback is in sync with a recording
	Sync::Check(9871, SYN_LOCAL);

//	if (frameNum == 1795)
//		System::Break();

	t0 = Clock::GetTime();
	input->Update();
	Sync::Check(t0, SYN_LOCAL);
	console->Update();
	Sync::Check(frameNum, SYN_LOCAL);
	Async();
	++frameNum;
	Sync::Check(frameNum, SYN_LOCAL);
	System::Sleep(1);

	// handle app state transitions
	if (initState)
	{
		initState = false;
		hooks->Do(HT_LEAVE_STATE);
		if (appState)
			appState->Leave();
		prevState = state;
		state = nextState;
		appState = GetAppState(state);
		appState->Enter();
		hooks->Do(HT_ENTER_STATE);
	}
	hooks->Do(HT_UPDATE);

	// simulate global turns
	t1 = Clock::GetTime();
	int globalTurns = 0;
	while (moveDB->IsReady(turnNum))
	{
		Time t = Clock::GetTime();
		moveDB->PlayTurn(turnNum);
		//
		if (localPlayer[0] == NULL)
			localPlayer[0] = session->FindPlayer(session->playerId[0], false);
		if ((localPlayer[1] == NULL) && (session->playerId[1] >= 0))
			localPlayer[1] = session->FindPlayer(session->playerId[1], false);
		//
		appState->Update();

		TestSlow();
		t = Clock::GetTime() - t;
		++turnNum;
		++globalTurns;
		// see if we cant keep up
		if ((App::state != AS_QUIT) && TooSlow(t))
		{
			consoleLog.Print("tooSlow\n");
			App::SetState(AS_QUIT);
			App::LeaveSession();
			return;
		}
		// see if we just left the session
		if (nextSession != NULL)
			NewSession();
		if (initState || done)
			return;
		//
		Async();
	}
//	console.Print("turns: %d\n", globalTurns);

	const int okGlobalTurns = TPS / 2;
	if (globalTurns < okGlobalTurns)
	{
		// save check point
		t2 = Clock::GetTime();
		Storage::Begin(checkPoint, sizeof(checkPoint), false);
		Store();
		int storageSize = (char *)Storage::End() - checkPoint;

		// do prediction
		Sync::Disable();
		t3 = Clock::GetTime();
		predicting = true;
		predictionFutile = false;
		while (moveDB->IsPredicted(turnNum))
		{
			moveDB->PlayTurn(turnNum);
			appState->Update();
			++turnNum;
			Async();
			if (predictionFutile)
				break;
		}
		// render predicted state
		t4 = Clock::GetTime();
		Video::BeginDraw();
		appState->Draw();
		console->Draw();
		Video::EndDraw();
		Async();
		// roll back to check point
		t5 = Clock::GetTime();
		predicting = false;
		Sync::Enable();
		Storage::Begin(checkPoint, storageSize, true);
		Store();
		Storage::End();
	}
	t6 = Clock::GetTime();

	t6 -= t0;
//	console.Print("frame time %d\n", t5);
}

void App::Store(void)
{
	Storage::Store(&turnNum, sizeof(turnNum));
	Player::StoreAll();
	appState->Store();
}

void App::SetNext(Session *s)
{
	Assert(nextSession == NULL);
	nextSession = s;
}

void App::NewSession(void)
{
	// debugLog.Print("App::NewSession\n");
	MoveDB::Clean();
	players.Clear();
	Assert(!predicting);
	if (session != NULL)
		delete session;
	session = nextSession;
	MoveDB::Init();
	turnNum = 0;
	localPlayer[0] = NULL;
	localPlayer[1] = NULL;
	//
	leaving = false;
	sentLeave = false;
	nextSession = NULL;
}

void App::LeaveSession(void)
{
//	debugLog.Print("App::LeaveSession\n");
	leaving = true;
}

void App::Join(Player *p)
{
	// for now lets not deal with predicted joins
	if (predicting)
		return;
	// see if we should start sampling now
	Assert(p != NULL);
	if ((p == localPlayer[0]) || (p == localPlayer[1]))
		sampleAcc = 0;
	// let the current game state decide what to do about the join
	appState->Join(p);
}

void App::Leave(Player *p)
{
	appState->Leave(p);
	int localCount = 0;
	bool isLocal = false;
	for (int i = 0; i < SIZEOF(localPlayer); i++)
	{
		if (localPlayer[i] != NULL)
			++localCount;
		if (localPlayer[i] == p)
			isLocal = true;
	}
	if (isLocal && (localCount == 1))
	{
		Assert(nextSession == NULL);
		nextSession = Session::Create(NULL);
	}
}

void App::Quit(void)
{
	done = true;
}

void App::Async(void)
{
	Time lastTime = asyncTime;
	asyncTime = Clock::GetTime();
	asyncDelta = asyncTime - lastTime;
	Sync::Check(asyncDelta, SYN_LOCAL);
	if (asyncDelta < MS2T(2))
	{
		asyncTime = lastTime;
		return;
	}
	if (asyncDelta > MS2T(500))
		asyncDelta = MS2T(16);
	//
	int samples = 0;
	bool localJoined = (localPlayer[0] != NULL) && localPlayer[0]->joined;
	Sync::Check(localJoined, SYN_LOCAL);
	if (localJoined)
	{
		while (true)
		{
			if (leaving && sentLeave)
				break;
			// see if the local turns are too far ahead of the global turns
			int predictCount = moveDB->GetPredictCount();
			Sync::Check(predictCount, SYN_LOCAL);
			if (predictCount > TPS*2)
				break;
			// see if the local turns are too far ahead of the global state
			Sync::Check(turnNum, SYN_LOCAL);
			Sync::Check(predicting, SYN_LOCAL);
			if (!predicting && moveDB->IsPredicted(turnNum + (TPS * 2)))
				break;
			Sync::Check(sampleAcc, SYN_LOCAL);
			sampleAcc += asyncDelta;
			Time sampleTime = DT + sampleSkew;
			if (sampleAcc < sampleTime)
				break;
			// sample inputs
			sampleAcc -= sampleTime;
			input->Sample();
			Sync::Check(sampleTime, SYN_LOCAL);
			Interface::Sample();
			++samples;
			Sync::Check(samples, SYN_LOCAL);
			if (!leaving)
			{
				localPlayer[0]->SetMove(0);
				if ((localPlayer[1] != NULL) && localPlayer[1]->joined)
					localPlayer[1]->SetMove(1);
			}
			else
			{
				sentLeave = true;
				session->Leave();
			}
			// do clock adjustment
			if (--sampleCount <= 0)
			{
				sampleCount = TPS;
				if (sampleSkew == 0)
				{
					int diff = session->GetTurnSkew();
					if (diff > 1)
						sampleSkew = (DT/5);
					else if (diff < -1)
						sampleSkew = -(DT/5);
				}
				else
				{
					// let time settle
					sampleSkew = 0;
				}
			}
		}
	}
//	console.Print("samples %d\n", samples);
	//
	session->Update();
	Sounds::Update();
}

static int slowCount = 0;
static Time slowTimes[10];
static int stall = 0;

void TestSlow(void)
{
	++stall;
//	System::Sleep(stall);
}

bool TooSlow(Time dt)
{
	if (moveDB->GetPlayerCount() < 3)
		return false;
	slowTimes[slowCount++] = dt;
	if (slowCount < MS2T(10))
		return false;
	slowCount = 0;
	Time total = 0;
	for (int i = 0; i < 10; i++)
	{
		total += slowTimes[i];
		if (slowTimes[i] > DT)
			++slowCount;
	}
	Time turnTime = total / 10;
	if (slowCount > 2)
		return true;
	return false;
}

AppState *GetAppState(AppStates state)
{
	AppState *appState = NULL;
	switch (state)
	{
	case AS_GAME:
		appState = Game::GetState();
		break;
	case AS_SHELL:
		appState = Shell::GetState();
		break;
	case AS_ESCAPE:
		appState = Escape::GetState();
		break;
	case AS_QUIT:
		appState = Quit::GetState();
		break;
	case AS_JOIN:
		appState = Join::GetState();
		break;
	}
	return appState;
}
