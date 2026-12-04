#ifndef RECORD_H
#define RECORD_H

enum RecMode {
	REC_NONE,
	REC_WRITE,
	REC_READ
};

class Record {
public:
	static RecMode mode;

	static void Init(void);
	static void Clean(void);

	static void Write(void *data, int size);
	static void Read(void *data, int size);

	template <class T>
	static void RW(T &data)
	{
		if (mode == REC_READ)
			Read(&data, sizeof(data));
		else if (mode == REC_WRITE)
			Write(&data, sizeof(data));
	}
};

#endif
