#ifndef WORLD_H
#define WORLD_H

class Timer;
class Player;

// meters to centimeters
inline int M2CM(int m)
{
	int cm = m * 100;
	return cm;
}

class World {
public:
	static void Init(void);
	static void Clean(void);
	static void Update(int dt);
	static void Draw(void);

	static void Save(void);
	static void Load(void);

	static void Join(Player *p);
	static void Leave(Player *p);

	static Timer *timer;
	static int turn;
};

#endif
