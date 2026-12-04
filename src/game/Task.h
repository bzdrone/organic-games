#ifndef TASK_H
#define TASK_H

class Task {
public:
	Task(void) { isDone = true; }
	virtual ~Task() {}
	virtual bool IsDone(void) { return isDone; }
	virtual void Update(void) {}
	bool isDone;
};

class Tasks : public list<Task *> {
public:
	void Add(Task *t);
	void Remove(Task *t);
	void Update(void);
};

#endif
