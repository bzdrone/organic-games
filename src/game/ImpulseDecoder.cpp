#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "ImpulseDecoder.h"
#include "Player.h"
#include "Storage.h"
#include "Object.h"
#include "Team.h"

class ImpDecoder : public ImpulseDecoder {
public:
	enum State {
		READY,
		BUILD
	};

	ImpDecoder(Player *p)
	{
		player = p;
		state = READY;
	}

	virtual void Add(char impulse)
	{
		switch (state) {
		case READY:
			{
				switch (impulse) {
				case 'B':
					state = BUILD;
					break;
				}
			}
			break;
		case BUILD:
			{
				unsigned int sig = 0;
				switch (impulse) {
				case 'T':
					sig = 'TANK';
					break;
				case 'S':
					sig = 'SLDR';
					break;
				case 'D':
					sig = 'TRUK';
					break;
				}
				if (sig != 0)
					Build(sig);
				state = READY;
			}
			break;
		}
	}

	virtual void Store(void)
	{
		StoreData(state);
	}

	void Build(unsigned int sig)
	{
		// get player team
		Team *team = Teams::GetTeam(player->team);
		assert(team);
		if (!team->CanBuild(sig))
			return;
		team->Build(sig);
	}

	State state;
	Player *player;
};

ImpulseDecoder *CreateImpulseDecoder(Player *p)
{
	return new ImpDecoder(p);
}
