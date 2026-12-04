#include "App.h"
#include "Input.h"
#include "Clock.h"
#include "Video.h"
#include "World.h"
#include "Module.h"

static bool done;
static long startTime;

void App::Init(void)
{
	done = false;
	//
	Module::InitAll(0);
	Clock::Init();
	Input::Init();
	Video::Init();
	World::Init();
	Module::InitAll(1);
	//
	startTime = Clock::GetTime();
}

void App::Clean(void)
{
	Module::CleanAll(1);
	World::Clean();
	Video::Clean();
	Input::Clean();
	Clock::Clean();
	Module::CleanAll(0);
}

bool App::IsDone(void)
{
	return done;
}

void App::Update(void)
{
	Clock::Update();
	Input::Update();
	if (Input::IsDown(Input::START))
		Quit();
	Module::UpdateAll(0);
	World::Update();
	Module::UpdateAll(1);
	Video::BeginFrame();
	World::Draw();
	Video::EndFrame();
}

void App::Quit(void)
{
	done = true;
}
