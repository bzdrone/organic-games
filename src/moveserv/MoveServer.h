#ifndef MOVESERVER_H
#define MOVESERVER_H

class Server;
class Connection;
class GameList;

class MoveServer {
public:
	MoveServer(void);

	void Start(void);
	void Finish(void);

	Server *server;

protected:
	// keep the games going
	void Update(void);

	// list all games
	void DoList(Connection *conn, char *line);

	// create a game
	void DoCreate(Connection *conn, char *line);

	// join a game
	void DoJoin(Connection *conn, char *line);

	GameList *gameList;

	bool finished;
};

#endif
