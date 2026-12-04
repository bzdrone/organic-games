#include "Common.h"
#include "MoveServer.h"
#include "Options.h"
#include "Record.h"
#include "Sync.h"
#include "FileSet.h"

#include <signal.h>

static MoveServer *server = NULL;
static bool finished = false;

void OnInterrupt(void)
{
	finished = true;
}

#ifdef _WIN32
// win32 signal handler

#define INT_SIG SIGBREAK

void __cdecl SignalHandler(int sig)
{
  OnInterrupt();
}

#else
// unix signal handler

#define INT_SIG SIGINT

void SignalHandler(int sig)
{
  OnInterrupt();
}

#endif

int main(int argc, char **argv)
{
	Options::Load("options");
	Record::Init();
	Sync::Init();
	if (Record::mode != REC_READ)
		signal(INT_SIG, SignalHandler);
	server = new MoveServer();
	server->Init();
	int loops = 0;
	while (true)
	{
		++loops;
		Sync::Check(loops);
		// wait for input
		FileSet *fs = FileSet::Build();
		server->Add(fs);
		fs->Wait();
		delete fs;
		server->Update();
		Record::RW(finished);
		Sync::Check(finished);
		if (finished)
			break;
	}
	Sync::Check(999);
	Sync::Clean();
	Record::Clean();
	return 0;
}
