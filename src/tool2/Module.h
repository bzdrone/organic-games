#ifndef _Module_
#define _Module_

class Module {
public:
	static void InitAll(int phase);
	static void CleanAll(int phase);
	static void UpdateAll(int phase);

	Module(void);

	virtual void Init(void);
	virtual void Clean(void);
	virtual void Update(void);

	int initPhase;
	int cleanPhase;
	int updatePhase;
};

#endif
