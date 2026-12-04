#ifndef SERVER_H
#define SERVER_H

#include "Task.h"

class ServerList;
class FindServiceTask;

class Service {
public:
	// a function that returns a list of all servers of a type
	static ServerList *Find(char *type);
	static FindServiceTask *StartFind(char *type);
};

// an interface class for keeping a list of servers
class ServerList {
public:
	virtual void Add(char *addr) = 0;
	virtual int GetCount(void) = 0;
	virtual char *GetAddr(int i) = 0;
	
	static ServerList *Build(void);
};

class FindServiceTask : public Task {
public:
	FindServiceTask(void)
	{
		serverList = NULL;
	}

	~FindServiceTask()
	{
		if (serverList)
			delete serverList;
	}

	ServerList *serverList;
};

#endif
