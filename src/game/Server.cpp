#include "Common.h"
#include "Server.h"
#include "Connection.h"
#include "Options.h"
#include "System.h"
#include "App.h"

// this is the address of the server server
static char *defServServAddr = "127.0.0.1:8080";
static char *defMoveServAddr = "127.0.0.1:8081";

class FindServiceTaskP : public FindServiceTask {
public:
	FindServiceTaskP(char *type);
	virtual void Update(void);

	int state;
	Connection *servServ;
};

FindServiceTask *Service::StartFind(char *type)
{
	return new FindServiceTaskP(type);
}

FindServiceTaskP::FindServiceTaskP(char *type)
{
	char msg[512];

	isDone = false;
	serverList = ServerList::Build();
	char *servServAddr;
	Options::Get("network/server/servServAddr", servServAddr, defServServAddr);
	servServ = Connection::Build(servServAddr);
	if (servServ != NULL)
	{
		sprintf(msg, "list %s", type);
		servServ->MakeRequest(msg);
		isDone = false;
		state = 1;
	}
	else
	{
		// can't find service server, use default address
		char *addr = NULL;
		if (strstr(type, "MoveServer.2") == type)
			Options::Get("network/server/moveServAddr", addr, defMoveServAddr);
		if (addr != NULL)
		{
			// test to see if the server is there
			Connection *conn = Connection::Build(addr);
			if (conn)
			{
				sprintf(msg, "list Test.1");
				conn->MakeRequest(msg);
				serverList->Add(addr);
				delete conn;
			}
		}
		isDone = true;
		state = 100;
	}
}

void FindServiceTaskP::Update(void)
{
	char msg[512];

	switch (state)
	{
	case 0:
		// done
		break;
	case 1:
		// get list
		if (servServ->HasReply())
		{
			servServ->GetReply(msg);
			char *done = "done";
			if (strncmp(msg, done, strlen(done)) == 0)
			{
				delete servServ;
				servServ = NULL;
				isDone = true;
				state = 1;
				break;
			}
			serverList->Add(msg);
		}
		break;
	}
}

ServerList *Service::Find(char *type)
{
	char *servServAddr;
	Options::Get("network/server/servServAddr", servServAddr, defServServAddr);
	ServerList *list = ServerList::Build();
	Connection *servServ = Connection::Build(servServAddr);
	char msg[512];
	if (servServ != NULL)
	{
		sprintf(msg, "list %s", type);
		servServ->MakeRequest(msg);
		while (true)
		{
			if (!servServ->HasReply())
			{
				System::Sleep(5);
				App::Async();
				continue;
			}
			servServ->GetReply(msg);
			char *done = "done";
			if (strncmp(msg, done, strlen(done)) == 0)
				break;
			list->Add(msg);
		}
		delete servServ;
	}
	else
	{
		// can't find service server, use default address
		char *addr = NULL;
		if (strstr(type, "MoveServer.2") == type)
			Options::Get("network/server/moveServAddr", addr, defMoveServAddr);
		if (addr != NULL)
		{
			// test to see if the server is there
			Connection *conn = Connection::Build(addr);
			if (conn)
			{
				sprintf(msg, "list Test.1");
				conn->MakeRequest(msg);
				list->Add(addr);
				delete conn;
			}
		}
	}
	return list;
}

class ServerList1 : public ServerList {
public:
	~ServerList1()
	{
		while (!list.empty())
		{
			char *s = list.back();
			list.pop_back();
			free(s);
		}
	}
	void Add(char *addr)
	{
		list.push_back(strdup(addr));
	}
	int GetCount(void)
	{
		return list.size();
	}
	char *GetAddr(int i)
	{
		return list[i];
	}
	vector<char *> list;
};

ServerList *ServerList::Build(void)
{
	return new ServerList1();
}
