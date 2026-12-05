#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Session.h"
#include "Connection.h"
#include "Server.h"
#include "Move.h"
#include "Random.h"
#include "Clock.h"
#include "Player.h"
#include "Log.h"
#include "Error.h"
#include "Options.h"
#include "System.h"
#include "App.h"
#include "Input.h"

char *defaultPlayerName = "New Player";

Session *session = NULL;

class LocalSession : public Session {
public:
	LocalSession();

	virtual void Leave(void);
	virtual void Update(void);
	virtual void SetMove(Move *move);

	int updateCount;
	int fakeLag;
	MoveQueue moves[2];
};

class FindSessionTaskP : public FindSessionTask {
public:
	FindSessionTaskP(ServerList *serverList0, char *type0);
	~FindSessionTaskP();

	virtual void Update(void);

	int state;
	int next;
	ServerList *serverList;
	Connection *moveServer;
	char type[64];
	char addr[32];
};

class CreateSessionTaskP : public CreateSessionTask {
public:
	CreateSessionTaskP(ServerList *serverList0);
	~CreateSessionTaskP();

	virtual void Update(void);

	int state;
	ServerList *serverList;
	Connection *moveServer;
	char gameName[64];
};

// todo - make session more abstract and create RemoteSession class

// find all instances of this game type
static SessionList *FindSessions(ServerList *serverList)
{
	return Session::Find(serverList, "Game.2");
}

FindSessionTask *Session::StartFind(ServerList *serverList, char *type)
{
	return new FindSessionTaskP(serverList, type);
}

FindSessionTaskP::FindSessionTaskP(ServerList *serverList0, char *type0)
{
	isDone = false;
	serverList = serverList0;
	strcpy(type, type0);
	sessionList = SessionList::Build();
	next = 0;
	state = 0;
	moveServer = NULL;
}

FindSessionTaskP::~FindSessionTaskP()
{
	if (moveServer)
		delete moveServer;
}

void FindSessionTaskP::Update(void)
{
	switch (state)
	{
	case 0:
		// make list request to next server
		{
			if (next >= serverList->GetCount())
			{
				isDone = true;
				state = 100;
				break;
			}
			strcpy(addr, serverList->GetAddr(next));
			moveServer = Connection::Build(addr);
			if (moveServer == NULL)
			{
				++next;
				break;
			}
			char req[512];
			sprintf(req, "list %s", type);
			moveServer->MakeRequest(req);
			state = 1;
		}
		break;
	case 1:
		// retrieve results from server
		{
			if (moveServer->IsClosed())
			{
				delete moveServer;
				moveServer = NULL;
				++next;
				state = 0;
				break;
			}
			if (!moveServer->HasReply())
				break;
			char resp[512];
			moveServer->GetReply(resp);
			if (strstr(resp, "done") == resp)
			{
				delete moveServer;
				moveServer = NULL;
				++next;
				state = 0;
				break;
			}
			Session *game = new Session(addr, resp);
			sessionList->Add(game);
		}
		break;
	}
}

SessionList *Session::Find(ServerList *serverList, char *type)
{
	char req[512];
	sprintf(req, "list %s", type);
	SessionList *sessionList = SessionList::Build();
	int n = serverList->GetCount();
	for (int i = 0; i < n; ++i)
	{
		char *addr = serverList->GetAddr(i);
		Connection *moveServer = Connection::Build(addr);
		if (moveServer != NULL)
		{
			moveServer->MakeRequest(req);
			while (true)
			{
				if (moveServer->IsClosed())
					break;
				if (!moveServer->HasReply())
				{
					System::Sleep(5);
					App::Async();
					continue;
				}
				char resp[512];
				moveServer->GetReply(resp);
				if (strstr(resp, "done") == resp)
					break;
				Session *game = new Session(addr, resp);
				sessionList->Add(game);
			}
			delete moveServer;
		}
	}
	return sessionList;
}

void Session::Connect(void)
{
	// delete old session
	if (session != NULL)
	{
		delete session;
		session = NULL;
	}
	// search for move servers
	ServerList *moveServers = Service::Find("MoveServer.2");
	if (moveServers->GetCount() < 1)
	{
		session = new LocalSession();
		return;
	}
	// search for games on move servers
	SessionList *sessionList = FindSessions(moveServers);
	// choose one to join
	session = NULL;
	for (int i = 0; i < sessionList->GetCount(); ++i)
	{
		Session *s = sessionList->GetSession(i);
		if (s->playerCountLatch < 8)
		{
			session = s;
			break;
		}
	}
	// if none to join, create a new one
	if (session == NULL)
	{
		session = Session::Create(moveServers);
		if (session == NULL)
			Error::Fatal("sessionCreate");
	}
	else
	{
		session->Join();
	}
}

void Session::Init(void)
{
	Options::Load("network");
}

void Session::Clean(void)
{
	if (session != NULL)
	{
		delete session;
		session = NULL;
	}
}

void Session::Parse(char *line)
{
	char *tok1 = strtok(line, " ");
	id = atoi(tok1);
	char *tok2 = strtok(NULL, " ");
	strcpy(name, tok2 + 1);
	char *end = strchr(name, '\'');
	if (end == NULL)
		return;
	*end++ = 0;
	char *tok3 = strtok(NULL, " ");
	playerCountLatch = atoi(tok3);
	char *tok4 = strtok(NULL, " ");
	gameTurnLatch = atoi(tok4);
}

Session::Session(char *a, char *desc)
{
	moveServer = NULL;
	name[0] = 0;
	playerList = NULL;
	addr = NULL;
	finished = false;
	localTurn = 0;
	globalTurn = 0;
	turnSkew = 0;
	addPlayers = false;
	//
	addr = strdup(a);
	Parse(desc);
}

Session::Session(int gId, Connection *m, char *nm, int local)
{
	moveServer = NULL;
	name[0] = 0;
	playerList = NULL;
	addr = NULL;
	finished = false;
	localTurn = 0;
	globalTurn = 0;
	turnSkew = 0;
	addPlayers = false;
	//
	id = gId;
	moveServer = m;
	strcpy(name, nm);
	playerId[0] = local;
	playerId[1] = -1;
	playerList = new PlayerList();
	// add the server player
	Player *controller = FindPlayer(0);
	controller->joined = true;
}

Session::~Session()
{
	if (addr)
		free(addr);
	if (moveServer)
		delete moveServer;
	if (playerList)
		delete playerList;
}

Player *Session::FindPlayer(int pId, bool create)
{
	Player *player = playerList->Find(pId);
	if ((player == NULL) && create)
	{
		player = new Player(pId);
		playerList->push_back(player);
	}
	return player;
}

CreateSessionTask *Session::StartCreate(ServerList *serverList)
{
	return new CreateSessionTaskP(serverList);
}

CreateSessionTaskP::CreateSessionTaskP(ServerList *serverList0)
{
	isDone = false;
	moveServer = NULL;
	serverList = serverList0;

	// if there are no move servers then create a local session
	if ((serverList == NULL) || (serverList->GetCount() < 1))
	{
		session = new LocalSession();
		state = 100;
		isDone = true;
		return;
	}

	// choose a random move server
	for (int t = 0; t < 10; ++t)
	{
		int n = serverList->GetCount();
		int r = (int)floor(Rand() * n);
		char *addr = serverList->GetAddr(r);
		moveServer = Connection::Build(addr);
		if (moveServer != NULL)
			break;
	}

	// if we cant connect to a move server then create a local session
	if (moveServer == NULL)
	{
		session = new LocalSession();
		state = 100;
		isDone = true;
		return;
	}

	state = 0;
}

CreateSessionTaskP::~CreateSessionTaskP()
{
	if (moveServer)
		delete moveServer;
}

void CreateSessionTaskP::Update(void)
{
	char resp[512];

	switch (state)
	{
	case 0:
		// make the create request
		{
			sprintf(gameName, "Game_%d", (int)floor(Rand() * 1000));
			char *playerName;
			Options::Get("network/player/name", playerName, defaultPlayerName);
			char req[512];
			sprintf(req, "create Game.2 '%s' '%s'", gameName, playerName);
			moveServer->MakeRequest(req);

			state = 1;
		}
		break;
	case 1:
		// wait for reply to create
		{
			if (!moveServer->HasReply())
				break;
			moveServer->GetReply(resp);
			int sessionId, playerId;
			sscanf(resp, "%d %d", &sessionId, &playerId);
			session = new Session(sessionId, moveServer, gameName, playerId);

			state = 2;
		}
		break;
	case 2:
		// wait for list of players
		{
			if (!moveServer->HasReply())
				break;
			moveServer->GetReply(resp);
			int pId;
			sscanf(resp, "%d", &pId);
			Assert(pId == 0);
			moveServer = NULL;
			state = 100;
			isDone = true;
		}
		break;
	}
}

Session *Session::Create(ServerList *serverList)
{
	// if there are no move servers then create a local session
	if ((serverList == NULL) || (serverList->GetCount() < 1))
		return new LocalSession();
	//
	Connection *moveServer;
	for (int t = 0; t < 10; ++t)
	{
		int n = serverList->GetCount();
		int r = (int)floor(Rand() * n);
		char *addr = serverList->GetAddr(r);
		moveServer = Connection::Build(addr);
		if (moveServer != NULL)
			break;
	}
	if (moveServer == NULL)
		return NULL;
	char gameName[64];
	sprintf(gameName, "Game_%d", (int)floor(Rand() * 1000));
	char *playerName;
	Options::Get("network/player/name", playerName, defaultPlayerName);
	char req[512];
	sprintf(req, "create Game.2 '%s' '%s'", gameName, playerName);
	moveServer->MakeRequest(req);
	while (!moveServer->HasReply())
	{
		System::Sleep(5);
		App::Async();
	}
	char resp[512];
	moveServer->GetReply(resp);
	int sessionId, playerId;
	sscanf(resp, "%d %d", &sessionId, &playerId);
	Session *session = new Session(sessionId, moveServer, gameName, playerId);
	// receive (empty) list of players in game
	while (true)
	{
		while (!moveServer->HasReply())
		{
			System::Sleep(5);
			App::Async();
		}
		char resp[512];
		moveServer->GetReply(resp);
		int pId;
		sscanf(resp, "%d", &pId);
		Assert(pId == 0);
		break;
	}
	return session;
}

bool Session::Join(void)
{
	moveServer = Connection::Build(addr);
	char *playerName;
	Options::Get("network/player/name", playerName, "New Player");
	char msg[512];
	sprintf(msg, "join %d '%s'", id, playerName);
	moveServer->MakeRequest(msg);
	while (!moveServer->HasReply())
	{
		System::Sleep(5);
		App::Async();
	}
	moveServer->GetReply(msg);
	sscanf(msg, "%d", &playerId);
	//
	playerList = new PlayerList();
	// add the server player
	Player *controller = FindPlayer(0);
	controller->joined = true;
	// add the players already in game
	while (true)
	{
		while (!moveServer->HasReply())
		{
			System::Sleep(5);
			App::Async();
		}
		int pId;
		moveServer->GetReply(msg);
		sscanf(msg, "%d", &pId);
		if (pId == 0)
			break;
		Player *p = FindPlayer(pId);
		p->joined = true;
		// parse out name
		char *mark1 = strchr(msg, '\'');
		char *mark2 = mark1 ? strchr(mark1 + 1, '\'') : NULL;
		if (!mark2)
		{
			strcpy(p->name, "Unnamed");
		}
		else
		{
			*mark2 = 0;
			strcpy(p->name, mark1 + 1);
		}
	}
	addPlayers = true;
	return true;
}

void Session::Leave(void)
{
	++localTurn;
	char req[512];
	sprintf(req, "l %d", playerId);
	Assert(moveServer);
	moveServer->MakeRequest(req);
}

void Session::SetMove(Move *move)
{
	++localTurn;
	if (moveServer != NULL)
		moveServer->MakeRequest(move->data);
}

// get moves from the move server
void Session::ReceiveMoves(Connection *moveServer)
{
	Move *move;
	if (moveServer->IsClosed())
	{
		// session closed prematurely - quit
		PlayerList::iterator i;
		for (i = playerList->begin(); i != playerList->end(); ++i)
		{
			Player *p = *i;
			if (!p->joined)
				continue;
			if (p->left)
				continue;
			move = new Move();
			move->pId = p->id;
			if ((p->id == playerId[0]) || (p->id == playerId[1]))
			{
				move->type = MT_LEAVE;
			}
			else
			{
				move->type = MT_MOVE;
				strcpy(move->data, "m ");
			}
			moveDB->Store(move);
		}
		return;
	}
	while (true)
	{
		if (!moveServer->HasReply())
			break;
		char resp[512];
		moveServer->GetReply(resp);
		int pId;
		switch (resp[0]) {
		case 'j':
			{
				sscanf(resp, "j %d", &pId);
				Player *player = FindPlayer(pId, true);
				char *start = strchr(resp, '\'');
				if (start != NULL)
				{
					char *end = strchr(start + 1, '\'');
					if (end != NULL)
						*end = 0;
					strcpy(player->name, start + 1);
				}
				move = new Move();
				move->pId = 0;
				move->type = MT_JOIN;
				move->joinId = pId;
				moveDB->Store(move);
			}
			break;
		case 'e':
			// join
			{
				sscanf(resp, "e %d", &pId);
				move = new Move();
				move->pId = 0;
				move->type = MT_ENTER;
				move->joinId = pId;
				char *start = strchr(resp, '\'');
				if (start != NULL)
				{
					char *end = strchr(start + 1, '\'');
					if (end != NULL)
						*end = 0;
				}
				moveDB->Store(move);
			}
			break;
		case 'l':
			// leave
			sscanf(resp, "l %d", &pId);
			move = new Move();
			move->type = MT_LEAVE;
			move->pId = pId;
			moveDB->Store(move);
			break;
		case 'm':
			// move
			{
				char *p = resp;
				while (*p != ';')
					++p;
				*p++ = 0;
				sscanf(p, "%d", &pId);
				move = new Move();
				move->type = MT_MOVE;
				move->pId = pId;
				strcpy(move->data, resp);
				moveDB->Store(move);
			}
			break;
		case 'z':
			// nothing
			sscanf(resp, "z %d", &pId);
			move = new Move();
			move->pId = pId;
			move->type = MT_MOVE;
			strcpy(move->data, "m ");
			moveDB->Store(move);
			break;
		case 'd':
			sscanf(resp, "d %d", &turnSkew);
			break;
		}
	}
}

void Session::Update(void)
{
	if (addPlayers)
	{
		addPlayers = false;
		PlayerList::iterator i;
		for (i = playerList->begin(); i != playerList->end(); ++i)
		{
			Player *p = *i;
			if (p->id == SERVER_PLAYER_ID)
				continue;
			if (!p->joined)
				continue;
			moveDB->AddPlayer(p->id);
		}
	}

	// todo - Assert(moveServer != NULL);
	if (moveServer != NULL)
	{
		// receive any new moves
		ReceiveMoves(moveServer);
	}

}

int Session::GetTurnSkew(void)
{
	return turnSkew;
}

void Session::Progress(int turn)
{
	// todo - remove this function (obsolete)
	if (moveServer == NULL)
		return;
	if (moveServer->IsClosed())
	{
		delete moveServer;
		moveServer = NULL;
		Leave();
		return;
	}
	if (turn <= localTurn)
		return;
	localTurn = turn;
	char req[512];
	sprintf(req, "p %d", turn);
	moveServer->MakeRequest(req);
}

LocalSession::LocalSession(void)
: Session(-1, NULL, "local", 1)
{
	updateCount = 0;
}

void LocalSession::Update(void)
{
//	const int fakeJoinTurn = 200;
	const int fakeJoinTurn = 0x7fffffff;
	const int FAKE_PID = 5551212;

	Move *move;

	if (updateCount++ == 0)
	{
		Options::Get("options/session/fakeLag", fakeLag, 0);
	}

	if (updateCount == 4)
	{
		char *playerName;
		Options::Get("network/player/name", playerName, defaultPlayerName);
		Player *p0 = FindPlayer(playerId[0], true);
		strcpy(p0->name, playerName);

		move = new Move();
		move->pId = 0;
		move->type = MT_ENTER;
		move->joinId = playerId[0];
		strcpy(move->data, playerName);
		moveDB->Store(move);

		if (!input->onePad)
		{
			Player *p1 = FindPlayer(p0->id + 1, true);
			strcpy(p1->name, "Guest");

			p1->sessionPlayer = p0;
			playerId[1] = p1->id;
			move = new Move();
			move->pId = 0;
			move->type = MT_ENTER;
			move->joinId = playerId[1];
			moveDB->Store(move);
		}

		++localTurn;
		++globalTurn;
	}

	while ((int)moves[0].size() > fakeLag)
	{
		move = moves[0].front();
		moves[0].pop_front();
		moveDB->Store(move);

		if (moves[1].size() > 0)
		{
			move = moves[1].front();
			moves[1].pop_front();
			moveDB->Store(move);
		}

		if (globalTurn == fakeJoinTurn)
		{
			Player *p1 = FindPlayer(FAKE_PID, true);
			strcpy(p1->name, "lamer");
			// use this code to test join
			move = new Move();
			move->pId = 0;
			move->type = MT_ENTER;
			move->joinId = FAKE_PID;
			moveDB->Store(move);
		}
		else
		{
			move = new Move();
			move->pId = 0;
			move->type = MT_MOVE;
			strcpy(move->data, "m ");
			moveDB->Store(move);

			if (globalTurn > fakeJoinTurn)
			{
				// submit move for fake joiner
				move = new Move();
				move->pId = FAKE_PID;
				move->type = MT_MOVE;
				strcpy(move->data, "m ");
				moveDB->Store(move);
			}
		}

		++globalTurn;
	}
}

void LocalSession::Leave(void)
{
	++localTurn;
	Move *move = new Move();
	move->type = MT_LEAVE;
	move->pId = playerId[0];
	moves[0].push_back(move);
	if (playerId[1] >= 0)
	{
		move = new Move();
		move->type = MT_LEAVE;
		move->pId = playerId[1];
		moves[0].push_back(move);
	}
}

void LocalSession::SetMove(Move *move)
{
	if (move->pId == playerId[0])
		++localTurn;
	Move *m = new Move();
	*m = *move;
	if (move->pId == playerId[0])
		moves[0].push_back(m);
	else
		moves[1].push_back(m);
	// debug
	if (m->pId == 2)
		System::Nop();
}

class SessionList1 : public SessionList {
public:
	void Add(Session *session)
	{
		list.push_back(session);
	}
	void Remove(Session *session)
	{
		vector<Session *>::iterator i = find(list.begin(), list.end(), session);
		list.erase(i);
	}
	int GetCount(void)
	{
		return list.size();
	}
	Session *GetSession(int i)
	{
		return list[i];
	}
	vector<Session *> list;
};

SessionList *SessionList::Build(void)
{
	return new SessionList1();
}
