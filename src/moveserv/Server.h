#ifndef SERVER_H
#define SERVER_H

class Connection;
class FileSet;

// interface class for server object
class Server {
public:
	// build a server object
	// addr == NULL means use INADDR_ANY
	// port == -1 means use 0 as the port (let os decide)
	static Server *Build(char *addr, int port);

	// destructor
	virtual ~Server() {}

	// return a pointer to a string representing the address of this server.
	// format: <ip addr>:<port>
	// ie: 192.168.1.10:6590
	virtual char *GetAddress(void) = 0;

	// return a connection with a client.
	virtual Connection *AcceptClient(bool block = true) = 0;

	// add files that we need to wait for to the file set
	virtual void Add(FileSet *fs) = 0;
};

#endif
