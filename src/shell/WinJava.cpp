#include "java.h"

#include <windows.h>

#define PATH_SEPARATOR ';'
#define USER_CLASSPATH "."

typedef jint (*P_JNI_GetDefaultJavaVMInitArgs)(void *args);
typedef jint (*P_JNI_CreateJavaVM)(JavaVM **pvm, JNIEnv ** penv, void *args);

static HMODULE javaLib = NULL;
static JavaVM *jvm = NULL;

static HKEY MakeKey(char *keyName);

JNIEnv *Java::OpenVM(void)
{
	// find the dll
	HKEY jreKey = MakeKey("HKEY_LOCAL_MACHINE\\SOFTWARE\\JavaSoft\\Java Runtime Environment\\1.2");
	char javaRuntime[512];
	ULONG javaRuntimeSize = sizeof(javaRuntime);
	DWORD dType = REG_SZ;
	LONG status = RegQueryValueEx(jreKey, "RuntimeLib", NULL, &dType, (unsigned char *)javaRuntime, &javaRuntimeSize);
	RegCloseKey(jreKey);
	if (status != ERROR_SUCCESS)
	{
	//	FormatMessage();
		return NULL;
	}

    // load the library
    javaLib = LoadLibrary(javaRuntime);

    if (javaLib == NULL)
	{
        fprintf(stderr, "Unable to Load Library");
        return NULL;
    }

    /* Pointer to required functions */
    P_JNI_GetDefaultJavaVMInitArgs pfnGetDefaultJavaVMInitArgs = NULL;
    P_JNI_CreateJavaVM             pfnCreateJavaVM = NULL;

    /* Store the function pointer for getting default arguments */
    pfnGetDefaultJavaVMInitArgs = (P_JNI_GetDefaultJavaVMInitArgs)GetProcAddress(javaLib, "JNI_GetDefaultJavaVMInitArgs");

    /* IMPORTANT: specify vm_args version # if you use JDK1.1.2 and beyond */
    JDK1_1InitArgs  vm_args;        /* Initializing arguments */
    vm_args.version = 0x00010001;

    /* Get the default arguments */
    if(pfnGetDefaultJavaVMInitArgs != NULL)
        (*pfnGetDefaultJavaVMInitArgs)(&vm_args);

    char classpath[1024];           /* Class Path */

    /* Append USER_CLASSPATH to the end of default system class path */
    if(vm_args.classpath != NULL)
        sprintf(classpath, "%s%c%s", vm_args.classpath, PATH_SEPARATOR, USER_CLASSPATH);
    else 
        sprintf(classpath, "%s", USER_CLASSPATH);
    
    vm_args.classpath = classpath;

    /* Store the function pointer for creating the VM */
    pfnCreateJavaVM = (P_JNI_CreateJavaVM) GetProcAddress(javaLib, "JNI_CreateJavaVM");

    /* Create the Java VM */
    JNIEnv          *env = NULL;    /* Environment */
    jint            res = -1;

    if(pfnCreateJavaVM != NULL)
        res = (*pfnCreateJavaVM)(&jvm, &env, &vm_args);
    if (res < 0) {
        fprintf(stderr, "Can't create Java VM\n");
        return NULL;
    }

	return env;
}

void Java::CloseVM(void)
{
    jvm->DestroyJavaVM();
	FreeLibrary(javaLib);
}

static HKEY MakeKey(char *keyName)
{
	char buffer[512];
	strcpy(buffer, keyName);
	char *token = strtok(buffer, "\\");
	if (token == NULL)
		return 0;
	HKEY key = 0;
	if (stricmp(token, "HKEY_LOCAL_MACHINE") == 0)
		key = HKEY_LOCAL_MACHINE;
	while (true)
	{
		token = strtok(NULL, "\\");
		if (token == NULL)
			break;
		HKEY next;
		if (RegOpenKey(key, token, &next) != ERROR_SUCCESS)
			return 0;
		RegCloseKey(key);
		key = next;
	}
	return key;
}
