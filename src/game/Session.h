#ifndef SESSION_H
#define SESSION_H

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Task.h"

class ServerList;
class GameList;
class Connection;
class PlayerList;
class Player;
class Move;
class SessionList;
class MoveDB;
class FindSessionTask;
class CreateSessionTask;
class JoinSessionTask;

#define MAX_LOCAL_PLAYERS 2

// a class describing a session
class Session {
public:
	static void Init(void);
	static void Clean(void);

	static void Enable(void);
	static void Disable(void);

	static void Connect(void);

	static SessionList *Find(ServerList *serverList, char *type);
	static FindSessionTask *StartFind(ServerList *serverList, char *type);

	// this function creates a session on a move server
	static Session *Create(ServerList *serverList);
	static CreateSessionTask *StartCreate(ServerList *serverList);

	// constructors
	Session(char *addr, char *desc);
	Session(int gameId, Connection *moveServer, char *name, int localPlayer);

	// destructor
	virtual ~Session();

	// this function joins a game on a move server
	bool Join(void);

	// leave this session
	virtual void Leave(void);

	// keep the game going
	virtual void Update(void);

	// send the local player's move
	virtual void SetMove(Move *move);

	// find out if our local time is ahead or behind
	virtual int GetTurnSkew(void);

	// report game progress
	void Progress(int turn);

	// parse info out of a game description
	void Parse(char *desc);

	// find existing player or create him
	Player *FindPlayer(int id, bool create = true);

	// get moves from move server
	void ReceiveMoves(Connection *moveServer);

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

	// number of turns ahead or behind
	int turnSkew;

	// local player id
	int playerId[MAX_LOCAL_PLAYERS];

	// the players in our game
	PlayerList *playerList;

	// flag to indicate that players in session should be added to the movedb
	bool addPlayers;

	// todo - have session send moves to its own copy of the move db so that
	// multiple sessions can exist at once
	MoveDB *mvDB;
};

// an interface class for keeping track of all the games
class SessionList {
public:
	virtual ~SessionList() {}
	virtual void Add(Session *game) = 0;
	virtual void Remove(Session *game) = 0;
	virtual int GetCount(void) = 0;
	virtual Session *GetSession(int i) = 0;
	
	static SessionList *Build(void);
};

class FindSessionTask : public Task {
public:
	FindSessionTask(void)
	{
		sessionList = NULL;
	}

	~FindSessionTask()
	{
		if (sessionList)
			delete sessionList;
	}

	SessionList *sessionList;
};

class CreateSessionTask : public Task {
public:
	CreateSessionTask()
	{
		session = NULL;
	}

	~CreateSessionTask()
	{
		if (session)
			delete session;
	}

	Session *session;
};

class JoinSessionTask : public Task {
public:
	JoinSessionTask()
	{
		session = NULL;
	}

	~JoinSessionTask()
	{
		if (session)
			delete session;
	}

	Session *session;
};

extern Session *session;

#endif
