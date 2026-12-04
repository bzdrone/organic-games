#ifndef COMPRESS_H
#define COMPRESS_H

// created by Drone <uubp@earthlink.net> and placed in the public domain
// modified by <Name> <Address> and placed in the public domain

enum CompressType {
	CT_MATCH,
	CT_HUFFMAN,
	CT_RANGE,
	CT_DELTA
};

class Compress {
public:

	class Stream {
	public:
		virtual int Read(char *buffer, int size)
		{
			return 0;
		}

		virtual int Write(char *buffer, int size)
		{
			return 0;
		}

		virtual void Flush(void) {}
	};

	static Stream *GetInputStream(CompressType type, Stream *src);
	static Stream *GetOutputStream(CompressType type, Stream *dst);
};

#endif
