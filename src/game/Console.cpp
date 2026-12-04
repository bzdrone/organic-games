#include "Common.h"

#include "Console.h"
#include "Input.h"
#include "Font.h"
#include "Interface.h"
#include "Palette.h"
#include "Sync.h"
#include "Clock.h"

const int MAX_HISTORY = 20;
const char CONSOLE_TOGGLE = '~';
const int START_Y = 220;
const int START_X = 5;

static void Toggle(void)
{
	if (console->IsShowing())
		console->Hide();
	else
		console->Show();
}

class Console0 : public Console {
public:
	Console0(void)
	{
		isShowing = false;
		showTime = 0;
		inLine[0] = 0;

		input->Bind(CONSOLE_TOGGLE, Toggle);

		inFont = Interface::AllocFont("courier", 9, Color(255, 255, 255));
		outFont = Interface::AllocFont("courier", 9, Color(255, 0, 0));

	}

	~Console0()
	{
		deque<char *>::iterator i;
		for (i = history.begin(); i != history.end(); ++i)
		{
			char *line = *i;
			delete []line;
		}
		Interface::FreeFont(inFont);
		Interface::FreeFont(outFont);
	}

	virtual void Update(void)
	{
		Sync::Check(2213, SYN_LOCAL);
		Sync::Check(isShowing, SYN_LOCAL);
		if (!isShowing)
			return;
		if (strchr(input->line, '~'))
		{
			Toggle();
			return;
		}
		strcpy(inLine, "] ");
		char *line = inLine + 2;
		strcpy(line, input->line);
		if (input->eoln)
		{
			input->eoln = false;
			input->line[0] = 0;
			Write(line);
			Exec(line);
		}
	}

	virtual void Draw(void)
	{
		int x1, y1;
		int y0 = START_Y;
		int lineCount = 5;
		if (isShowing || (Clock::GetTime() < showTime + 5))
		{
			lineCount = 15;
			inFont->Draw(START_X, y0, x1, y1, inLine);
			int dy = y1 - y0;
			y0 -= dy;
			int j;
			deque<char *>::reverse_iterator i;
			for (j = 0, i = history.rbegin(); (j < lineCount) && (i != history.rend()); j++, ++i)
			{
				char *line = *i;
				outFont->Draw(START_X, y0, x1, y1, line);
				int dy = y1 - y0;
				y0 -= dy;
			}
		}
	}

	virtual void Show(void)
	{
		isShowing = true;
		input->SetMode(Input::READLINE);
		inLine[0] = 0;
	}

	virtual void Hide(void)
	{
		isShowing = false;
		input->SetMode(Input::GAMEPAD);
	}

	virtual bool IsShowing(void)
	{
		return isShowing;
	}

	virtual void Write(char *msg)
	{
		if (history.size() >= MAX_HISTORY)
		{
			char *line = history.front();
			delete []line;
			history.pop_front();
		}
		char *buffer = new char[strlen(msg) + 1];
		strcpy(buffer, msg);
		history.push_back(buffer);
		showTime = Clock::GetTime(true);
	}

	virtual void Add(Command *cmd)
	{
		commands.push_back(cmd);
	}

	virtual void Add(Var *var)
	{
		variables.push_back(var);
	}

	void Exec(char *line)
	{
		char buf[512];
		strcpy(buf, line);
		int argc = 0;
		char *argv[32];
		char *p = buf;
		argv[argc] = ParseArg(p);
		if (argv[argc] == NULL)
			return;
		++argc;
		while (true)
		{
			argv[argc] = ParseArg(p);
			if (argv[argc] == NULL)
				break;
			++argc;
		}
		Command *command = NULL;
		for (CmdIter i = commands.begin(); i != commands.end(); ++i)
		{
			Command *cmd = *i;
			if (cmd->name == argv[0])
			{
				command = cmd;
				break;
			}
		}
		if (command)
			command->Exec(argc, argv);
	}

	char *ParseArg(char *&p)
	{
		// find arg start
		while (true)
		{
			int c = *p;
			if (c == 0)
			{
				// end of string
				return NULL;
			}
			if ((c == ' ') || (c == '\t'))
			{
				// white space
				++p;
				continue;
			}
			// must be an arg
			break;
		}
		char *start = p;
		// find arg end
		while (true)
		{
			int c = *p;
			if (c == 0)
			{
				// end of string
				return start;
			}
			if ((c == ' ') || (c == '\t'))
			{
				// white space
				*p++ = 0;
				return start;
			}
			++p;
		}
		// not reached
		return NULL;
	}

	bool isShowing;
	char inLine[128];
	Time showTime;

	Font *inFont;
	Font *outFont;
	deque<char *> history;

	typedef vector<Command *> CmdList;
	typedef CmdList::iterator CmdIter;

	CmdList commands;
	vector<Var *> variables;
};

class CloseConsole : public Console::Command {
public:
	CloseConsole() : Console::Command("close")
	{
	}

	int Exec(int argc, char **argv)
	{
		Toggle();
		return 0;
	}
} closeConsole;

// Console *console;

void Console::Init(void)
{
	console = new Console0();
	console->Add(&closeConsole);
}

void Console::Clean(void)
{
	delete console;
}
