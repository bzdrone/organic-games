#ifndef FILE_H
#define FILE_H

enum OpenMode {
	OPN_READ,
	OPN_WRITE
};

class File {
public:
	~File();
	int Read(char *buffer, int size);
	int Write(char *buffer, int size);
	int Seek(int offset);
	int GetSize(void);
	Close(void);
};

class Files {
public:
	static File *Open(char *name, OpenMode mode);
};

#endif
