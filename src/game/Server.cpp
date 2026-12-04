#include "Common.h"
#include "Server.h"
#include "Connection.h"
#include "Options.h"

// this is the address of the server server
static char *defServServAddr = "127.0.0.1:8080";
static char *defMoveServAddr = "127.0.0.1:8081";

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
				continue;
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
		if (strstr(type, "MoveServer.1") == type)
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
