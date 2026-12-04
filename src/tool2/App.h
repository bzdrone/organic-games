#ifndef _App_
#define _App_

class App {
public:
	static void Init(void);
	static void Clean(void);

	static bool IsDone(void);
	static void Update(void);

	static void Quit(void);
};

#endif
