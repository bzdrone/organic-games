#include "Common.h"

// public domain code written by Drone <uubp@earthlink.net>

#include "MoveServer.h"
#include "Server.h"
#include "Connection.h"
#include "Game.h"
#include "Player.h"
#include "Options.h"
#include "MoveDB.h"
#include "Record.h"
#include "Sync.h"
#include "Log.h"
#include "FileSet.h"

class Client {
public:
	Client(void)
	{
		finished = false;
	}

	bool IsFinished(void)
	{
		return finished;
	}

	virtual void Update(void)
	{
	}

	virtual void Add(FileSet *fs)
	{
	}

	bool finished;
};

class GameList : public list<sv_Game *> {
};

class ClientList : public list<Client *> {
};

char *defServServAddr = "127.0.0.1:8080";
int defMoveServPort = 8081;

static Client *CreateClient(Connection *conn, MoveServer *server);

MoveServer::MoveServer(void)
{
}

void MoveServer::Init(void)
{
	Options::Load("moveserv");

	char *servServAddr = NULL;
	Options::Get("moveserv/server/servServAddr", servServAddr, defServServAddr);
	int moveServPort;
	Options::Get("moveserv/server/moveServPort", moveServPort, defMoveServPort);
	int usePort;
	Options::Get("moveserv/server/usePort", usePort, 0);
	Connection *conn = Connection::Build(servServAddr);
	// create and register server port
	char req[256];
	if (conn == NULL)
	{
		consoleLog.Print("can't find ServiceServer, MoveServer not registered\n");
		// we aren't going to register so we need to use a fixed port
		server = Server::Build(NULL, moveServPort);
		consoleLog.Print("serving on port: %s\n", strchr(server->GetAddress(), ':') + 1);
	}
	else
	{
		// we are going to register so we need to bind to the same net
		// address as we used to connect to the service server. this 
		// will allow us to get a real port number when we try to get
		// the address we are serving on
		char local[32];
		strcpy(local, conn->GetLocalAddress());
		*strchr(local, ':') = 0;
		int port = usePort ? moveServPort : -1;
		server = Server::Build(local, port);
		//
		strcpy(local, server->GetAddress());
		consoleLog.Print("serving on: %s\n", local);
		sprintf(req, "add MoveServer.1 %s", strchr(local, ':') + 1);
		conn->MakeRequest(req);
		delete conn;
	}
	//
	gameList = new GameList();
	clientList = new ClientList();
}

MoveServer::~MoveServer()
{
	delete gameList;
	delete clientList;
}

void MoveServer::Add(FileSet *fs)
{
	server->Add(fs);
	ClientList::iterator j;
	for (j = clientList->begin(); j != clientList->end(); ++j)
	{
		Client *c = *j;
		c->Add(fs);
	}
	GameList::iterator i;
	for (i = gameList->begin(); i != gameList->end(); ++i)
	{
		sv_Game *g = *i;
		g->Add(fs);
	}
}

void MoveServer::Update(void)
{
	// check for new connections
	Connection *conn = server->AcceptClient(false);
	if (conn)
		clientList->push_back(CreateClient(conn, this));
	// update the clients
	ClientList::iterator j;
	for (j = clientList->begin(); j != clientList->end(); ++j)
	{
		Client *c = *j;
		if (c->IsFinished())
		{
			clientList->erase(j);
			delete c;
			break;
		}
		c->Update();
	}
	// update the games
	GameList::iterator i;
	for (i = gameList->begin(); i != gameList->end(); ++i)
	{
		sv_Game *g = *i;
		g->Update();
		if (g->IsFinished())
		{
			gameList->erase(i);
			delete g;
			break;
		}
	}
}

void MoveServer::DoList(Connection *conn, char *line)
{
	char type[64];
	*type = 0;
	sscanf(line, "list %s", type);
	GameList::iterator i;
	for (i = gameList->begin(); i != gameList->end(); ++i)
	{
		sv_Game *g = *i;
		// see if the game type matches
		if (strcmp(g->type, type) != 0)
			continue;
		// see if the game has move 0 still
		if (!g->moveDB->IsReady(0))
			continue;
		// the the client about this game
		char req[256];
		sprintf(req, "%d '%s' %d %d", g->id, g->name, g->playerList->GetSize(), g->moveDB->nextTurn);
		conn->MakeRequest(req);
	}
	conn->MakeRequest("done\n");
	delete conn;
}

void MoveServer::DoCreate(Connection *conn, char *line)
{
	char type[64], name[64];
	sscanf(line, "create %s ", type);
	char *start = strchr(line, '\'') + 1;
	char *end = strchr(start, '\'');
	strncpy(name, start, end - start);
	*(name + (end - start)) = 0;
	sv_Game *game = new sv_Game(type, name);
	start = strchr(end + 1, '\'') + 1;
	end = strchr(start, '\'');
	strncpy(name, start, end - start);
	*(name + (end - start)) = 0;
	sv_Player *player = new sv_Player(conn, name);
	game->Add(player);
	gameList->push_back(game);
	char req[512];
	sprintf(req, "%d %d", game->id, player->id);
	conn->MakeRequest(req);
	// don't delete the connection it will be handled
	// by the Player object

	// i lost my latest source code. the game is looking for this i think
	sprintf(req, "%d", 0);
	conn->MakeRequest(req);
}

void MoveServer::DoJoin(Connection *conn, char *line)
{
	int id = -1;
	sscanf(line, "join %d", &id);
	char *name = strchr(line, '\'') + 1;
	char *end = strchr(name, '\'');
	*end = 0;
	sv_Game *game = NULL;
	GameList::iterator i;
	for (i = gameList->begin(); i != gameList->end(); ++i)
	{
		sv_Game *g = *i;
		if (g->id == id)
		{
			game = g;
			break;
		}
	}
	if (game == NULL)
	{
		delete conn;
		return;
	}
	sv_Player *player = new sv_Player(conn, name);
	game->Add(player);
	// tell the player what player id he is
	char req[512];
	sprintf(req, "%d", player->id);
	conn->MakeRequest(req);
	// don't delete the connection it will be handled
	// by the Player object

	// list the players in the game
	PlayerList::iterator j;
	for (j = game->playerList->begin(); j != game->playerList->end(); ++j)
	{
		sv_Player *p = *j;
		if (p->state != PS_PLAYING)
			continue;
		sprintf(req, "%d '%s'", p->id, p->name);
		conn->MakeRequest(req);
	}
	sprintf(req, "%d", 0);
	conn->MakeRequest(req);
}

class FakeConnection : public Connection {
public:
	FakeConnection(char **replies)
	{
		reply = replies;
		replyCount = 0;
		hasReply = false;
	}

	virtual void MakeRequest(char *req)
	{
		debugLog.Print("req: %s\n", req);
	}

	virtual char *GetLocalAddress(void)
	{
		return NULL;
	}

	virtual char *GetRemoteAddress(void)
	{
		return NULL;
	}

	bool IsClosed(void)
	{
		return false;
	}

	virtual bool HasReply(void)
	{
		hasReply = !hasReply;
		return hasReply;
	}

	virtual void GetReply(char *repl)
	{
		strcpy(repl, reply[replyCount++]);
	}

	virtual void Add(FileSet *fs)
	{
	}

	bool hasReply;
	char **reply;
	int replyCount;
};

void MoveServer::Test(void)
{
	int i;

	static char *r1[] = {
		"m a"
	};

	Connection *c1 = new FakeConnection(r1);
	DoCreate(c1, "create game.2 'game name' 'player name'");

	for (i = 0; i < 3; i++)
	{
		Update();
	}

	static char *r2[] = {
		NULL
	};

	Connection *c2 = new FakeConnection(r2);
	DoJoin(c2, "join 1");

	for (i = 0; i < 10; i++)
	{
	}

}

class UnknownClient : public Client {
public:
	UnknownClient(Connection *c, MoveServer *s)
	{
		conn = c;
		server = s;
	}

	virtual void Add(FileSet *fs)
	{
		if (conn)
			conn->Add(fs);
	}

	virtual void Update(void)
	{
		if (!conn->HasReply())
			return;
		char req[256];
		conn->GetReply(req);
		Sync::Check(req[0]);
		if (strstr(req, "list") == req)
			server->DoList(conn, req);
		else if (strstr(req, "create") == req)
			server->DoCreate(conn, req);
		else if (strstr(req, "join") == req)
			server->DoJoin(conn, req);
		else
			delete conn;
		finished = true;
		conn = NULL;
	}

	Connection *conn;
	MoveServer *server;
};


Client *CreateClient(Connection *conn, MoveServer *server)
{
	return new UnknownClient(conn, server);
}
