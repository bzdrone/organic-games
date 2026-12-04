#ifndef SESSION_H
#define SESSION_H

class ServerList;
class GameList;
class Connection;
class MoveDB;
class PlayerList;
class Player;

// a class describing a session
class Session {
public:
	static void Init(void);

	static void Clean(void);

	// this function creates a session on a move server
	static Session *Create(ServerList *serverList);

	// constructors
	Session(char *addr, char *desc);
	Session(int gameId, Connection *moveServer, char *name, int localPlayer);

	// destructor
	~Session();

	// this function joins a game on a move server
	bool Join(void);

	// leave this session
	void Leave(void);

	// keep the game going
	void Update(void);

	// send the local player's move
	void SetMove(char *move);

	// process the moves for a turn
	void PlayTurn(int turn);

	// report game progress
	void Progress(int turn);

	// parse info out of a game description
	void Parse(char *desc);

	// find existing player or create him
	Player *FindPlayer(int id);

	// address of move server
	char *addr;

	// connection to move server
	Connection *moveServer;

	// uniq id on server
	int id;

	// name
	char name[64];

	// number of players at last query
	int playerCountLatch;

	// game turn at last query
	int gameTurnLatch;

	// is this game over yet
	bool finished;

	// what turn the global game is at
	int globalTurn;

	// what turn the local game is at
	int localTurn;

	// local player id
	int playerId;

	// this object stores the moves for the game
	MoveDB *moveDB;

	// the players in our game
	PlayerList *playerList;
};

// an interface class for keeping track of all the games
class SessionList {
public:
	virtual void Add(Session *game) = 0;
	virtual void Remove(Session *game) = 0;
	virtual int GetCount(void) = 0;
	virtual Session *GetSession(int i) = 0;
	
	static SessionList *Build(void);
};

extern Session *session;

#endif
