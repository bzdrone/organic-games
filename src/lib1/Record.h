#ifndef RECORD_H
#define RECORD_H

// written by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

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

	static bool IsPlaying(void) { return mode == REC_READ; }
};

template <class T>
void RecordData(T &v)
{
	switch (Record::mode) {
	case REC_NONE:
		break;
	case REC_WRITE:
		Record::Write(&v, sizeof(v));
		break;
	case REC_READ:
		Record::Read(&v, sizeof(v));
		break;
	}
}

inline void RecordData(void *data, int size)
{
	switch (Record::mode) {
	case REC_READ:
		Record::Read(data, size);
		break;
	case REC_WRITE:
		Record::Write(data, size);
		break;
	default:
		break;
	}
}

#endif
