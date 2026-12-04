#ifndef GAME_H
#define GAME_H

// this code is public domain - Drone <uubp@earthlink.net>

class Player;
class PlayerList;
class MoveDB;

class Game {
public:
	Game(char *type, char *name);
	~Game();

	// add a player to this game
	void Add(Player *player);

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
	MoveDB *moveDB;

	// what id to give the next player
	int playerId;
};

#endif
