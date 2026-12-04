#include "Common.h"

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

#include "Join.h"
#include "Game.h"
#include "Display.h"
#include "Storage.h"
#include "Player.h"
#include "Input.h"
#include "Log.h"
#include "Session.h"
#include "Sync.h"

/*

when a new player joins, all current players go into join mode. the players already
in the game save their state, cooperate to send state to the joining player, and all
players load from the state, the new player is joined to the game immediately after
the reload

things to remember
- controls submitted by Sample dont arrive as moves for some time
- it is possible that the host might quit during join
- some players may be in the middle of sending something else using impulse

ideas - maybe all players should send a move with all controls on and impluse 255 to
signal that they are in join mode

*/

class JoinP : public Join {
public:
	enum State {
		SAVE,
		SEND,
		LOAD
	};

	void Enter(void)
	{
		state = SAVE;
		prevState = App::prevState;
		if (joining)
		{
			PlayerList::iterator i;
			PlayerList &list = *session->playerList;
			for (i = list.begin(); i != list.end(); ++i)
			{
				Player *p = *i;
				if (p->id == SERVER_PLAYER_ID)
					continue;
				if (!p->joined)
					continue;
				p->Add();
			}
		}
	}

	void Update(void)
	{
		if (App::predicting)
			return;
		//
		switch (state) {
		case SAVE:
			{
				state = SEND;
				sendOffset = 0;
				recvOffset = 0;
			}
			break;
		case SEND:
			{
				// state is sent via the sample function

				Player *host = FindHost();
				Player *localPlayer = App::GetLocalPlayer(0);

				if (host->moveDataSize > 0)
				{
					if (joinBuffer == NULL)
					{
						unsigned char *p = (unsigned char *)host->moveData;
						joinSize = (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
						joinBuffer = new char[joinSize];
					}
					memcpy(joinBuffer + recvOffset, host->moveData, host->moveDataSize);
					recvOffset += host->moveDataSize;
				}
				if ((recvOffset & 0x1f) == 0)
					consoleLog.Print("%d/%d\n", recvOffset, joinSize);

				// check to see when we are done
				if (recvOffset == joinSize)
				{
					state = LOAD;
					break;
				}
			}
			break;
		case LOAD:
			{
				if (joining)
				{
					// this isn't right, but it will do for now
					prevState = AS_GAME;
					// neither is this
					Player *localPlayer = App::GetLocalPlayer(0);
					joinPlayers.push_back(localPlayer);
				}
				App::SetState(prevState);
				AppState *nextState = GetAppState(prevState);
				nextState->SetState(joinBuffer, joinSize);
				vector<Player *>::iterator i;
				for (i = joinPlayers.begin(); i != joinPlayers.end(); ++i)
					nextState->AddJoin(*i);
				//
				Sync::Restart();
			}
			break;
		}
	}

	Player *FindHost(void)
	{
		// find host (lowest id)
		Player *host = NULL;
		int hostId = 0x1fffffff;
		PlayerList::iterator i;
		for (i = players.begin(); i != players.end(); ++i)
		{
			Player *player = *i;
			// skip controller player
			if (player->id == 0)
				continue;
			// see if this player has a lower id
			if (player->id < hostId)
			{
				host = player;
				hostId = player->id;
			}
		}
		return host;
	}

	void Sample(void)
	{
		if (state != SEND)
			return;
		// find host
		Player *host = FindHost();
		bool send = (App::GetLocalPlayer(0) == host);
		if (send && (sendOffset < joinSize))
		{
			if (startsSend > 0)
			{
				// send start markers
				input->controls[0].impulse = -1;
				--startsSend;
			}
			else
			{
				// send state
				input->controls[0].impulse = joinBuffer[sendOffset++];
			}
		}
	}

#if 0
	void Join(Player *p)
	{
		// keep track of players who join
		debugLog.Print("Join state: joiner(%d)\n", p->id);
	}

	void Leave(Player *p)
	{
		debugLog.Print("Join state: leaver(%d)\n", p->id);
	}
#endif

	void Store(void)
	{
	}

	void Draw(void)
	{
	}

	virtual void SetState(void *buf, int size)
	{
		if (buf == NULL)
		{
			joining = true;
			joinBuffer = NULL;
			joinSize = 0;
		}
		else
		{
			joining = false;
			joinBuffer = (char *)buf;
			joinSize = size;
		}
	}

	virtual void AddJoin(Player *player)
	{
		joinPlayers.push_back(player);
	}

	State state;
	Player *joinPlayer;
	char *joinBuffer;
	int joinSize;
	int sendOffset;
	int recvOffset;
	int startsSend;
	int startsRecv;
	vector<Player *> joinPlayers;
	AppStates prevState;
	bool joining;
	char sizeBuffer[4];
};

Join *join = NULL;

AppState *Join::GetState(void)
{
	if (!join)
		join = new JoinP();
	return join;
}

void Join::Init(void)
{
}

void Join::Clean(void)
{
}

class JoinDisplay : public Display {
public:
	JoinDisplay() : Display("Join")
	{
	}

	virtual void Sample(void)
	{
		if (App::appState != join)
			return;
		((JoinP *)join)->Sample();
	}
};

JoinDisplay joinDisplay;

/*
	if a player joins we should immediately switch to join mode. maybe
	the state should be saved before switching to join mode. state can be sent out
	via impulse
*/
