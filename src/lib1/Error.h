#ifndef ERROR_H
#define ERROR_H

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

class Error {
public:
	static void Info(char *msg, ...);
	static void Warn(char *msg, ...);
	static void Fatal(char *msg, ...);
};

#define Assert(e) if (!(e)) Error::Fatal("assertFail", __FILE__, __LINE__);

#endif
