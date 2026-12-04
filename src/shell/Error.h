#ifndef ERROR_H
#define ERROR_H

class Error {
public:
	static void Info(char *msg, ...);
	static void Warn(char *msg, ...);
	static void Fatal(char *msg, ...);
};

#define Assert(e) if (!(e)) Error::Fatal("assertFail", __FILE__, __LINE__);

#endif
