#include "Common.h"
#include "Compress.h"
#include "Hooks.h"

class MatchWriteStream : public Compress::Stream {
public:
	MatchWriteStream(Compress::Stream *dst0)
	{
		dst = dst0;
		memset(window, 0, sizeof(window));
	}

	int Write(char *buffer, int size)
	{
		int total = size;
		while (size > 0)
		{
			// make room in packed
			// make room in window
			// copy buffer into window
		}
		return total;
	}

	Compress::Stream *dst;
	char window[1024];
};

Compress::Stream *Compress::GetInputStream(CompressType type, Compress::Stream *src)
{
	return NULL;
}

Compress::Stream *Compress::GetOutputStream(CompressType type, Compress::Stream *dst)
{
	Stream *stream = NULL;
	switch (type) {
	case CT_MATCH:
		stream = new MatchWriteStream(dst);
		break;
	}
	return stream;
}

#define TEST 0

#if TEST
class FileWriteStream : public Compress::Stream {
public:
	FileWriteStream(FILE *f0)
	{
		f = f0;
	}

	virtual int Write(char *buffer, int size)
	{
		return fwrite(buffer, 1, size, f);
	}

	FILE *f;
};

void TestCompress(void)
{
	FILE *in = fopen("movie1.rec", "rb");
	FILE *out = fopen("movie1.bin", "wb");
	FileWriteStream fs(out);
	Compress::Stream *outStream = Compress::GetOutputStream(CT_MATCH, &fs);
	while (true)
	{
		char buffer[1024];
		int n = fread(buffer, 1, sizeof(buffer), in);
		if (n <= 0)
			break;
		n = outStream->Write(buffer, n);
		if (n <= 0)
			break;
	}
}

class TestCompressClass {
public:
	TestCompressClass()
	{
		AddHook(HT_INIT, TestCompress);
	}
};

TestCompressClass testCompressClass;

#endif
