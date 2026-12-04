#ifndef APP_H
#define APP_H

class Player;

class App {
public:
	static void Init(void);
	static void Clean(void);

	static bool IsDone(void);
	static void Update(void);

	static void Quit(void);

	// a new player joined
	static void Join(Player *p);

	// a player left
	static void Leave(Player *p);
};

#endif
