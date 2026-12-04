#ifndef TEAM_H
#define TEAM_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

const int MAX_TEAMS = 8;

class Player;
class Bank;

class Team {
public:
	Team(void)
	{
	}

	// return the team number of this team
	int GetNumber(void)
	{
		return number;
	}

	// return the player controlling this team
	Player *GetPlayer(void);

	int number;

	// how many ships has this team killed
	int kills;

	// how many times has this team been killed
	int deaths;

	// can this team build this object
	bool CanBuild(unsigned int sig);

	// build it
	void Build(unsigned int sig);

	void Store(void);

	void Save(void);
	void Load(void);

	int gold;
};

class Teams {
public:
	// return the team with the given team number
	static Team *GetTeam(int n)
	{
		return &teams[n];
	}

	static Team teams[MAX_TEAMS];

	static void Init(void);
	static void Clean(void);

	static void Store(void);

	static void Save(void);
	static void Load(void);
};

#endif
