#include "Common.h"

#include "Options.h"
#include "Java.h"

static void RunShell(void)
{
	JNIEnv *env = Java::OpenVM();
	if (env == NULL)
		return;

	jclass cls;
	jmethodID mid;
	jstring jstr;
	jobjectArray args;

    cls = env->FindClass("Shell");
	if (cls == NULL)
		goto close;
 
    mid = env->GetStaticMethodID(cls, "main", "([Ljava/lang/String;)V");
    if (mid == NULL)
		goto close;

    jstr = env->NewStringUTF("Game 1 Phase 2");
    if (jstr == NULL)
		goto close;

    args = env->NewObjectArray(1, env->FindClass("java/lang/String"), jstr);
	if (args == NULL)
		goto close;

    env->CallStaticVoidMethod(cls, mid, args);

close:
	Java::CloseVM();
}

static void RunGame(void)
{
}

HWND mainWnd;

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR lpCmdLine, int nShowCmd)
{
	Options::Load("options");

	while (true)
	{
		RunShell();
		RunGame();
	}

	return 0;
}
