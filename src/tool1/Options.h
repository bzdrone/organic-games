#ifndef OPTIONS_H
#define OPTIONS_H

#include "game.h"

class Options {
public:
	// load options from a file
	static void Load(char *file);

	// store options to a file
	static void Save(char *file);

	// get the value of an option of type integer
	static void Get(char *name, int &value, int defaultValue = 0);

	// get the value of an option of type string
	static void Get(char *name, char *&value, char *defaultValue = NULL);

	// set the value of an integer option
	static void Set(char *name, int value);

	// set the value of a string option
	static void Set(char *name, char *value);

	static void Clear(char * file);
};

void OptionsTest();

#endif
