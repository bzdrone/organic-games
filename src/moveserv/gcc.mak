CFLAGS = -g -Wall

SRCS = \
	Game.cpp \
	GameController.cpp \
	Log.cpp \
	main.cpp \
	MoveDB.cpp \
	MoveServer.cpp \
	Options.cpp \
	Player.cpp \
	WinConnection.cpp \
	WinServer.cpp

OBJS  = $(SRCS:.cpp=.o)

moveserv.exe: $(OBJS)
	g++ -g -o moveserv.exe -mwindows $(OBJS)

.cpp.o:
	g++ -c $(CFLAGS) -o $@ $<
