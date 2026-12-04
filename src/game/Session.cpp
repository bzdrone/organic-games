#include "Common.h"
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

char *defaultPlayerName = "New Player";

Session *session = NULL;

class LocalSession : public Session {
public:
	LocalSession();
};

// find all instances of this game type
static SessionList *FindSessions(ServerList *serverList)
{
	SessionList *sessionList = SessionList::Build();
	int n = serverList->GetCount();
	for (int i = 0; i < n; ++i)
	{
		char *addr = serverList->GetAddr(i);
		Connection *moveServer = Connection::Build(addr);
		if (moveServer != NULL)
		{
			moveServer->MakeRequest("list Game.2");
			while (true)
			{
				if (!moveServer->HasReply())
					continue;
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

void Session::Init(void)
{
	Options::Load("network");
	// search for move servers
	ServerList *moveServers = Service::Find("MoveServer.1");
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

void Session::Clean(void)
{
	if (session != NULL)
		delete session;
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
	moveDB = NULL;
	name[0] = 0;
	playerList = NULL;
	addr = NULL;
	finished = false;
	localTurn = 0;
	//
	addr = strdup(a);
	Parse(desc);
}

Session::Session(int gId, Connection *m, char *nm, int local)
{
	moveServer = NULL;
	moveDB = NULL;
	name[0] = 0;
	playerList = NULL;
	addr = NULL;
	finished = false;
	localTurn = 0;
	//
	id = gId;
	moveServer = m;
	strcpy(name, nm);
	playerId = local;
	playerList = new PlayerList();
	// add the server player
	Player *controller = FindPlayer(0);
	controller->joined = true;
	// create the move database
	moveDB = MoveDB::Build(this);
}

Session::~Session()
{
	if (addr)
		free(addr);
	if (moveServer)
		delete moveServer;
	if (playerList)
		delete playerList;
	if (moveDB)
		delete moveDB;
}

Player *Session::FindPlayer(int pId)
{
	Player *player = playerList->Find(pId);
	if (player == NULL)
	{
		player = new Player(pId);
		playerList->push_back(player);
	}
	return player;
}

Session *Session::Create(ServerList *serverList)
{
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
		;
	char resp[512];
	moveServer->GetReply(resp);
	int sessionId, playerId;
	sscanf(resp, "%d %d", &sessionId, &playerId);
	Session *session = new Session(sessionId, moveServer, gameName, playerId);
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
		;
	moveServer->GetReply(msg);
	sscanf(msg, "%d", &playerId);
	//
	playerList = new PlayerList();
	// add the server player
	Player *controller = FindPlayer(0);
	controller->joined = true;
	// create the move database
	moveDB = MoveDB::Build(this);
	return true;
}

void Session::Leave(void)
{
	if (moveServer != NULL)
	{
		char req[512];
		sprintf(req, "l %d", playerId);
		moveServer->MakeRequest(req);
	}
	else
	{
		Move *move = new Move();
		move->type = MT_LEAVE;
		move->pId = playerId;
		moveDB->Store(move);
		//
		move = new Move();
		move->pId = 0;
		move->type = MT_MOVE;
		strcpy(move->data, "m ");
		moveDB->Store(move);
	}
}

void Session::SetMove(char *req)
{
	++localTurn;
	if (moveServer != NULL)
	{
		moveServer->MakeRequest(req);
	}
	else
	{
		Move *move = new Move();
		move->type = MT_MOVE;
		move->pId = playerId;
		strcpy(move->data, req);
		moveDB->Store(move);
		//
		move = new Move();
		move->pId = 0;
		move->type = MT_MOVE;
		strcpy(move->data, "m ");
		moveDB->Store(move);
	}
}

// get moves from the move server
static void ReceiveMoves(Connection *moveServer, MoveDB &moveDB)
{
	Move *move;
	while (true)
	{
		if (!moveServer->HasReply())
			break;
		char resp[512];
		moveServer->GetReply(resp);
		int pId;
		switch (resp[0]) {
		case 'j':
			// join
			{
				sscanf(resp, "j %d", &pId);
				move = new Move();
				move->pId = 0;
				move->type = MT_JOIN;
				move->joinId = pId;
				char *start = strchr(resp, '\'');
				if (start != NULL)
				{
					strcpy(move->data, start + 1);
					char *end = strchr(move->data, '\'');
					if (end != NULL)
						*end = 0;
				}
				moveDB.Store(move);
			}
			break;
		case 'l':
			// leave
			sscanf(resp, "l %d", &pId);
			move = new Move();
			move->type = MT_LEAVE;
			move->pId = pId;
			moveDB.Store(move);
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
				moveDB.Store(move);
			}
			break;
		case 'z':
			// nothing
			sscanf(resp, "z %d", &pId);
			move = new Move();
			move->pId = pId;
			move->type = MT_MOVE;
			strcpy(move->data, "m ");
			moveDB.Store(move);
			break;
		}
	}
}

void Session::Update(void)
{
	if (moveServer != NULL)
	{
		// receive any new moves
		ReceiveMoves(moveServer, *moveDB);
	}
}

typedef vector<Player *> PlayerArray;

void Session::PlayTurn(int turn)
{
	PlayerArray joined;
	PlayerArray left;
	PlayerList::iterator i;
	for (i = playerList->begin(); i != playerList->end(); ++i)
	{
		Player *player = *i;
		if ((!player->joined) || (player->left))
			continue;
		Move *m = moveDB->Get(turn, player->id);
		switch (m->type) {
		case MT_JOIN:
			{
				Player *p = FindPlayer(m->joinId);
				strcpy(p->name, m->data);
				joined.push_back(p);
			}
			break;
		case MT_LEAVE:
			left.push_back(player);
			break;
		case MT_MOVE:
			if (m->pId != 0)
				player->GetMove(m->data);
			break;
		}
	}
	PlayerArray::iterator j;
	for (j = joined.begin(); j != joined.end(); ++j)
	{
		Player *p = *j;
		p->Join(turn);
	}
	for (j = left.begin(); j != left.end(); ++j)
	{
		Player *p = *j;
		p->Leave(turn);
	}
}

void Session::Progress(int turn)
{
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
: Session(1, NULL, "local", 1)
{
	char *playerName;
	Options::Get("network/player/name", playerName, defaultPlayerName);
	Move *move = new Move();
	move->pId = 0;
	move->type = MT_JOIN;
	move->joinId = playerId;
	strcpy(move->data, playerName);
	moveDB->Store(move);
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
