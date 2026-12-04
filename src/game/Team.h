#ifndef TEAM_H
#define TEAM_H

const int MAX_TEAMS = 8;

class Player;

class Team {
public:
	static Team teams[MAX_TEAMS];

	// return the team with the given team number
	static Team *GetTeam(int n)
	{
		return &teams[n];
	}

	// return the team number of this team
	int GetNumber(void)
	{
		return (this - teams);
	}

	// return the player controlling this team
	Player *GetPlayer(void);
};

#endif
