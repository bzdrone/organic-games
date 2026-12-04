CFLAGS = -g -Wall

SRCS = \
	WinMain.cpp \
	App.cpp \
	Input.cpp \
	WinClock.cpp \
	WinVideo.cpp \
	Log.cpp \
	WinError.cpp \
	Random.cpp \
	Options.cpp \
	Image.cpp \
	ImageFile.cpp \
	Palette.cpp \
	Camera.cpp \
	World.cpp \
	Sprite.cpp \
	Object.cpp \
	Collision.cpp \
	Mission.cpp \
	Mission1.cpp \
	WinFont.cpp \
	Session.cpp \
	Player.cpp \
	Move.cpp \
	WinConnection.cpp \
	Server.cpp \
	StaticObject.cpp \
	Ship.cpp \
	Cargo.cpp \
	Tree.cpp \
	Bullet.cpp

OBJS  = $(SRCS:.cpp=.o)

game2.exe: $(OBJS)
	g++ -g -o game2.exe -mwindows $(OBJS)

.cpp.o:
	g++ -c $(CFLAGS) -o $@ $<
