#ifndef STORAGE_H
#define STORAGE_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

/*
  This module is used for storing/restoring the state of the a game.
*/

class Storage {
public:
	// start storing in a given mode
	static void Begin(char *buffer, unsigned int size, bool readMode);

	// end storing
	static void *End(void);

	// store size bytes of data and return a pointer to the storage location
	static void *Store(void *data, unsigned int size);

	// skip over size bytes of storage space but return the start location
	static void *Skip(unsigned int size);

	static bool readMode;
};

template <class T>
void *StoreData(T &data)
{
	return Storage::Store(&data, sizeof(data));
}

#endif
