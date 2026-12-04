#ifndef SYSTEM_H
#define SYSTEM_H

class System {
public:
	static void Sleep(int ms);

	static void Break(void)
	{
#if defined(_WIN32) && defined(_MSC_VER)
		_asm {
			int 3;
		}
#endif
	}

	static void Nop(void)
	{
	}
};

#endif
