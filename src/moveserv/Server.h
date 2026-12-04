#ifndef SERVER_H
#define SERVER_H

class Connection;

// interface class for server object
class Server {
public:
	// build a server object
	static Server *Build(int port = -1);

	// destructor
	virtual ~Server();

	// return a pointer to a string representing the address of this server.
	// format: <ip addr>:<port>
	// ie: 192.168.1.10:6590
	virtual char *GetAddress(void) = 0;

	// return a connection with a client.
	virtual Connection *AcceptClient(bool block = true) = 0;
};

#endif
