#ifndef MOVESERVER_H
#define MOVESERVER_H

class Server;
class Connection;
class GameList;
class FileSet;
class ClientList;

class MoveServer {
public:
	MoveServer(void);
	~MoveServer();

	void Init(void);

	Server *server;

	// add files we need data from to the file set
	void Add(FileSet *fs);

	// keep the games going
	void Update(void);

	// list all games
	void DoList(Connection *conn, char *line);

	// create a game
	void DoCreate(Connection *conn, char *line);

	// join a game
	void DoJoin(Connection *conn, char *line);

	GameList *gameList;
	ClientList *clientList;

	void Test(void);
};

#endif
