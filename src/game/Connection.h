#ifndef CONNECTION_H
#define CONNECTION_H

// an interface class for communicating with a server
class Connection {
public:		
	// create a connection to a server at the given address
	static Connection *Build(const char *addr);

	// create a connection given a socket accepted by a Server object
	static Connection *Build(int sock);

	// destructor
	virtual ~Connection();

	// see if this connection closed
	virtual bool IsClosed(void) = 0;

	// see if a reply message is ready
	virtual bool HasReply(void) = 0;

	// send a request message across the connection
	virtual void MakeRequest(char *req) = 0;

	// receive a reply message across the connection
	virtual void GetReply(char *repl) = 0;
};

#endif
