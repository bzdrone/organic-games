#include "Common.h"
#include "MoveServer.h"
#include "Options.h"
#include "Record.h"
#include "Sync.h"

#include <signal.h>

HWND mainWnd = NULL;

static MoveServer *server = NULL;

void __cdecl SignalHandler(int sig)
{
	if (server)
		server->Finish();
}

int main(int argc, char **argv)
{
	signal(SIGBREAK, SignalHandler);
	Options::Load("options");
	Record::Init();
	Sync::Init();
	server = new MoveServer();
	server->Start();
	Sync::Clean();
	Record::Clean();
	return 0;
}
