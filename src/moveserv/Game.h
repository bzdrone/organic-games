#ifndef GAME_H
#define GAME_H

// this code is public domain - Drone <uubp@earthlink.net>

class sv_Player;
class PlayerList;
class sv_MoveDB;
class FileSet;

class sv_Game {
public:
	sv_Game(char *type, char *name);
	~sv_Game();

	// add a player to this game
	void Add(sv_Player *player);

	// add files that we need to wait for to the file set
	void Add(FileSet *fs);

	// keep the game going
	void Update(void);

	// is this game over
	bool IsFinished(void);

	// what type of game is this
	char *type;

	// game name
	char *name;

	// uniq game id (per move server)
	int id;

	// list of all players in the game
	PlayerList *playerList;

	// storage for the moves of this game
	sv_MoveDB *moveDB;

	// what id to give the next player
	int playerId;
};

#endif
