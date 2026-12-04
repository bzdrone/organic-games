// written by Drone and placed in the Public Domain

#include "Common.h"
#include "Module.h"

typedef vector<Module *> ModuleList;

static ModuleList moduleList;

Module::Module(void)
{
	initPhase = 0;
	cleanPhase = 0;
	updatePhase = 0;
	moduleList.push_back(this);
}

void Module::InitAll(int phase)
{
	ModuleList::iterator i;
	for (i = moduleList.begin(); i != moduleList.end(); ++i)
	{
		Module *m = *i;
		if (m->initPhase == phase)
			m->Init();
	}
}

void Module::CleanAll(int phase)
{
	ModuleList::reverse_iterator i;
	for (i = moduleList.rbegin(); i != moduleList.rend(); ++i)
	{
		Module *m = *i;
		if (m->cleanPhase == phase)
			m->Clean();
	}
}

void Module::UpdateAll(int phase)
{
	ModuleList::reverse_iterator i;
	for (i = moduleList.rbegin(); i != moduleList.rend(); ++i)
	{
		Module *m = *i;
		if (m->updatePhase == phase)
			m->Update();
	}
}

void Module::Init(void)
{
}

void Module::Clean(void)
{
}

void Module::Update(void)
{
}
