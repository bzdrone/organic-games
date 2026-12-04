#include "Common.h"

#include "Shell.h"
#include "Menu.h"

#include "Session.h"
#include "Server.h"
#include "Log.h"
#include "Task.h"

class MultiPlayerPage : public ShellPage {
public:
	virtual bool Update(ShellState &shell);

	enum ServersState
	{
		WAITING,
		FINDING_SERVERS,
		FINDING_SESSIONS
	};

	void RefreshServers(void);
	void ClearServers(void);

	ServerList *moveServers;
	SessionList *sessionList;

	ServersState serversState;
	Time refreshTime;
	FindServiceTask *findServers;
	FindSessionTask *findSessions;

	CreateSessionTask *createSession;
	JoinSessionTask *joinSession;
};

MultiPlayerPage multiPlayerPage;

ShellPage *GetMultiPlayerPage(void)
{
	return &multiPlayerPage;
}

class Strings {
public:
	void Clear()
	{
		vector<char *>::iterator i;
		for (i = sList.begin(); i != sList.end(); i++)
			free(*i);
		sList.clear();
	}
	char *Add(char *str)
	{
		char *dup = strdup(str);
		sList.push_back(dup);
		return dup;
	}
	vector<char *> sList;
};

Strings strings;

bool MultiPlayerPage::Update(ShellState &shellState)
{
	if (shellState.enter)
	{
		shellState.enter = false;
		shellState.leave = false;
		//
		menu->Clear();
		moveServers = NULL;
		sessionList = NULL;
		refreshTime = 0;
		serversState = WAITING;
		createSession = NULL;
		joinSession = NULL;
	}
	if (shellState.leave)
	{
		strings.Clear();
		ClearServers();
		shellState.SetState();
		return true;
	}
	if (createSession)
	{
		createSession->Update();
		if (!createSession->IsDone())
			return false;
		// pull out the results and delete
		Session *s = createSession->session;
		createSession->session = NULL;
		delete createSession;
		createSession = NULL;
		//
		if (s == NULL)
		{
			consoleLog.Print("Can't create session\n");
			return false;
		}
		consoleLog.Print("Created session %s(%d)\n", s->name, s->id);
		App::SetNext(s);
		App::SetState(AS_GAME);
		strcpy(shell->missionName, "mission1");
		return false;
	}
	RefreshServers();
	menu->Update();
	if (menu->select && !App::predicting)
	{
		switch (menu->selection)
		{
		case 0:
			shellState.SetNextState(SP_MAIN);
			break;
		case 1:
			createSession = Session::StartCreate(moveServers);
			break;
		default:
			{
				Session *s = sessionList->GetSession(menu->selection - 2);
				s->Join();
				App::SetNext(s);
				// go to join state as a joiner
				AppState *join = GetAppState(AS_JOIN);
				join->SetState(NULL, 0);
				App::SetState(AS_JOIN);
			}
			break;
		}
	}
	return false;
}

void MultiPlayerPage::RefreshServers(void)
{
	if (App::predicting)
		return;

	switch (serversState)
	{
	case WAITING:
		{
			if (Clock::GetTime() < refreshTime)
				return;

			// set up initial menu
			ClearServers();
			static char *items[] =
			{
				"Back To Main",
				"Create Session"
			};
			int curSelect = menu->selection;
			menu->Set(SIZEOF(items), items);
			strings.Clear();
			menu->Select(curSelect);

			// start looking for move servers
			findServers = Service::StartFind("MoveServer.2");
			serversState = FINDING_SERVERS;
		}
		break;

	case FINDING_SERVERS:
		findServers->Update();

		if (!findServers->IsDone())
			break;

		// clean up
		moveServers = findServers->serverList;
		findServers->serverList = NULL;
		delete findServers;

		// start looking for sessions
		findSessions = Session::StartFind(moveServers, "Game.2");
		serversState = FINDING_SESSIONS;

		break;

	case FINDING_SESSIONS:
		findSessions->Update();

		if (!findSessions->IsDone())
			break;

		// clean up 
		// ? delete moveServers;
		sessionList = findSessions->sessionList;
		findSessions->sessionList = NULL;
		delete findSessions;

		consoleLog.Print("%d sessions on %d move servers found\n", sessionList->GetCount(), moveServers->GetCount());
		refreshTime = Clock::GetTime() + S2T(5);
		serversState = WAITING;

		// add sessions to menu
		if (sessionList == NULL)
		{
			int n = sessionList->GetCount();
			for (int i = 0; i < n; i++)
			{
				Session *s = sessionList->GetSession(i);
				char desc[64];
				sprintf(desc, "%s %d", s->name, s->id);
				menu->Add(strings.Add(desc));
			}
		}

	}

}

void MultiPlayerPage::ClearServers(void)
{
	if (sessionList != NULL)
	{
		delete sessionList;
		sessionList = NULL;
	}
	if (moveServers != NULL)
	{
		delete moveServers;
		moveServers = NULL;
	}
}
