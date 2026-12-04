#ifndef PLAYER_H
#define PLAYER_H

class Ship;

// this class contains info about a player
class Player {
public:
	Player(int id);

	// this player joined
	void Join(int turn);

	// this player left
	void Leave(int turn);

	// send locally sampled move
	void SetMove(void);

	// set controls for this player
	void GetMove(char *data);

	void SetShip(Ship *o);

	int id;
	char name[64];
	bool joined;
	bool left;

	// how many ships have i killed
	int kills;

	// how many times has my ship been killed
	int deaths;

	// what ship am i driving
	Ship *ship;

	struct Controls {
		bool up;
		bool right;
		bool down;
		bool left;
		bool jump;
		bool fire;
	} controls;
};

// this class maintains a list of players
class PlayerList : public list<Player *> {
public:
	Player *Find(int id)
	{
		PlayerList::iterator i;
		for (i = begin(); i != end(); ++i)
		{
			Player *p = *i;
			if (p->id == id)
				return p;
		}
		return NULL;
	}
	void Remove(int id)
	{
		PlayerList::iterator i;
		for (i = begin(); i != end(); ++i)
		{
			Player *p = *i;
			if (p->id == id)
			{
				erase(i);
				break;
			}
		}
	}
};

#endif
