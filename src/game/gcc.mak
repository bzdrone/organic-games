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
	Bullet.cpp \
	Sync.cpp \
	Bomb.cpp \
	Missile.cpp \
	PurchaseDisplay.cpp \
	ImpulseDecoder.cpp \
	Storage.cpp \
	Interface.cpp \
	Record.cpp \
	WinSystem.cpp \
	Display.cpp \
	Base.cpp \
	Truck.cpp \
	WinSound.cpp \
	Quit.cpp \
	Escape.cpp \
	Shell.cpp \
	Game.cpp \
	Team.cpp \
	Menu.cpp \
	Radar.cpp \
	PlayerDisplay.cpp

OBJS  = $(SRCS:.cpp=.o)

LIBS = -lwsock32

game1.exe: $(OBJS)
	g++ -g -o game1.exe -mwindows $(OBJS) $(LIBS)

.cpp.o:
	g++ -c $(CFLAGS) -o $@ $<
