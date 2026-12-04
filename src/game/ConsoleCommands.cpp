#include "Common.h"
#include "Console.h"
#include "Hooks.h"
#include "Log.h"

class EchoCmd : public Console::Command {
public:
	EchoCmd() : Console::Command("echo")
	{
	}

	int Exec(int argc, char **argv)
	{
		if (argc > 1)
			consoleLog.Print("%s\n", argv[1]);
		return 0;
	}
} echoCmd;

static void Init(void)
{
	console->Add(&echoCmd);
}

static struct ConsoleCommandsModule {
	ConsoleCommandsModule()
	{
		AddHook(HT_INIT, Init);
	}
} module;
