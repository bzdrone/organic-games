CC=gcc

SRCS = \
	Vector.cpp \
	Matrix.cpp

S = \
	WinMain.cpp \
	WinVideo.cpp

OBJS  = $(SRCS:.cpp=.o)

tool2.exe: $(OBJS)
	g++ -o tool2.exe -mwindows $(OBJS) -lopengl32 -lglu32

.cpp.o:
	g++ -c $(CFLAGS) -o $@ $<

