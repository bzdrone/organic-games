#ifndef _World_
#define _World_

class Timer;

class World
{
public:
	static void Init(void);
	static void Clean(void);
	static void Update(void);
	static void Draw(void);

	static void Save(void);
	static void Load(void);

	static Timer *timer;
};

#endif
