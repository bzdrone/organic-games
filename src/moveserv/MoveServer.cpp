// public domain code written by Drone <uubp@earthlink.net>

#include "Common.h"
#include "MoveServer.h"
#include "Server.h"
#include "Connection.h"
#include "Game.h"
#include "Player.h"
#include "Options.h"
#include "MoveDB.h"
#include "Record.h"
#include "Sync.h"

char *defServServAddr = "127.0.0.1:8080";
int defMoveServPort = 8081;

class GameList : public list<Game *> {
};

MoveServer::MoveServer(void)
{
	finished = false;
}

void MoveServer::Finish(void)
{
	finished = true;
}

void MoveServer::Start(void)
{
	char *servServAddr = NULL;
	Options::Get("options/server/servServAddr", servServAddr, defServServAddr);
	int moveServPort;
	Options::Get("options/server/moveServPort", moveServPort, defMoveServPort);
	Connection *conn = Connection::Build(servServAddr);
	int port = (conn == NULL) ? moveServPort : -1;
	server = Server::Build(port);
	char req[256];
	if (conn == NULL)
	{
		printf("can't find ServiceServer, MoveServer not registered\n");
		printf("serving on port: %s\n", strchr(server->GetAddress(), ':') + 1);
	}
	else
	{
		sprintf(req, "add MoveServer.1 %s", strchr(server->GetAddress(), ':') + 1);
		conn->MakeRequest(req);
		delete conn;
	}
	gameList = new GameList();
	int loops = 0;
	while (true)
	{
		++loops;
		Sync::Check(loops);
		Update();
		Record::RW(finished);
		Sync::Check(finished);
		if (finished)
			break;
		conn = server->AcceptClient(gameList->size() == 0);
		if (conn == NULL)
			continue;
		while (!conn->HasReply())
			Update();
		conn->GetReply(req);
		Sync::Check(req[0]);
		if (strstr(req, "list") == req)
			DoList(conn, req);
		else if (strstr(req, "create") == req)
			DoCreate(conn, req);
		else if (strstr(req, "join") == req)
			DoJoin(conn, req);
		else
		{
			delete conn;
		}
	}
	delete gameList;
	Sync::Check(999);
}

void MoveServer::Update(void)
{
	GameList::iterator i;
	for (i = gameList->begin(); i != gameList->end(); ++i)
	{
		Game *g = *i;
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
	sscanf(line, "list %s", type);
	GameList::iterator i;
	for (i = gameList->begin(); i != gameList->end(); ++i)
	{
		Game *g = *i;
		if (strcmp(g->type, type) == 0)
		{
			char req[256];
			sprintf(req, "%d '%s' %d %d", g->id, g->name, g->playerList->GetSize(), g->moveDB->nextTurn);
			conn->MakeRequest(req);
		}
	}
	conn->MakeRequest("done\n");
	delete conn;
}

void MoveServer::DoCreate(Connection *conn, char *line)
{
	char type[64];
	sscanf(line, "create %s ", type);
	char *name = strchr(line, '\'') + 1;
	char *end = strchr(name, '\'');
	*end = 0;
	Game *game = new Game(type, name);
	name = strchr(end + 1, '\'') + 1;
	end = strchr(name, '\'');
	*end = 0;
	Player *player = new Player(conn, name);
	game->Add(player);
	gameList->push_back(game);
	char req[512];
	sprintf(req, "%d %d", game->id, player->id);
	conn->MakeRequest(req);
	// don't delete the connection it will be handled
	// by the Player object
}

void MoveServer::DoJoin(Connection *conn, char *line)
{
	int id = -1;
	sscanf(line, "join %d", &id);
	char *name = strchr(line, '\'') + 1;
	char *end = strchr(name, '\'');
	*end = 0;
	Game *game = NULL;
	GameList::iterator i;
	for (i = gameList->begin(); i != gameList->end(); ++i)
	{
		Game *g = *i;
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
	Player *player = new Player(conn, name);
	game->Add(player);
	// tell the player what player id he is
	char req[512];
	sprintf(req, "%d", player->id);
	conn->MakeRequest(req);
	// don't delete the connection it will be handled
	// by the Player object
}
