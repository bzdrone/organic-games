#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Quit.h"
#include "Player.h"

class QuitP : public Quit {
public:
	QuitP(void)
		: Quit("Quit")
	{
	}

	virtual void Enter(void)
	{
	}

	virtual void Update(void)
	{
		Player *local = App::GetLocalPlayer(0);
		if (local->left)
			App::Quit();
	}

	virtual void Store(void)
	{
	}

	virtual void Draw(void)
	{
	}
};

static QuitP quitState;

AppState *Quit::GetState(void)
{
	return &quitState;
}
