#ifndef JAVA_H
#define JAVA_H

#include <jni.h>

class Java {
public:
	static JNIEnv *OpenVM(void);
	static void CloseVM(void);
};

#endif
