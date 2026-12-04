#ifndef FILESET_H
#define FILESET_H

// this code is public domain - Drone <uubp@earthlink.net>

class FileSet {
public:
	// create a FileSet
	static FileSet *Build(void);

	// destructor
	virtual ~FileSet() {}

	// add a file to the set
	virtual void Set(int file) = 0;

	// wait for data to be available on any file in the set
	virtual void Wait(void) = 0;
};

#endif
