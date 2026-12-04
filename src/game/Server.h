#ifndef SERVER_H
#define SERVER_H

class ServerList;

class Service {
public:
	// a function that returns a list of all servers of a type
	static ServerList *Find(char *type);
};

// an interface class for keeping a list of servers
class ServerList {
public:
	virtual void Add(char *addr) = 0;
	virtual int GetCount(void) = 0;
	virtual char *GetAddr(int i) = 0;
	
	static ServerList *Build(void);
};

#endif
