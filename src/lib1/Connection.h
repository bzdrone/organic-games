#ifndef CONNECTION_H
#define CONNECTION_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class FileSet;

// an interface class for communicating with a server
class Connection {
public:		
	// create a connection to a server at the given address
	static Connection *Build(const char *addr);

	// create a connection given a socket accepted by a Server object
	static Connection *Build(int sock);

	// destructor
	virtual ~Connection();

	// return a pointer to a string representing the address of this server.
	// format: <ip addr>:<port>
	// ie: 192.168.1.10:6590
	virtual char *GetLocalAddress(void) = 0;

	// return a pointer to the remote address
	virtual char *GetRemoteAddress(void) = 0;

	// see if this connection closed
	virtual bool IsClosed(void) = 0;

	// see if a reply message is ready
	virtual bool HasReply(void) = 0;

	// send a request message across the connection
	virtual void MakeRequest(char *req) = 0;

	// receive a reply message across the connection
	virtual void GetReply(char *repl) = 0;

	// add files that we need to wait for to the file set
	virtual void Add(FileSet *fs) = 0;
};

#endif
