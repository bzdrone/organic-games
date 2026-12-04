CPP        = bcc32
CPP32      = cpp32
LIBRARIAN  = tlib /P128
LINKER     = ilink32
RC         = brc32

OBJS = \
	WinMain.obj \
	App.obj \
	Input.obj \
	WinClock.obj \
	WinVideo.obj \
	Log.obj \
	WinError.obj \
	Random.obj \
	Options.obj \
	Image.obj \
	ImageFile.obj \
	Palette.obj \
	Camera.obj \
	World.obj \
	Sprite.obj \
	Object.obj \
	Collision.obj \
	Mission.obj \
	Mission1.obj \
	WinFont.obj \
	Session.obj \
	Player.obj \
	Move.obj \
	WinConnection.obj \
	Server.obj \
	StaticObject.obj \
	Ship.obj \
	Cargo.obj \
	Tree.obj \
	Bullet.obj
	
game2.exe: $(OBJS)
	$(CC) -egame2.exe -W $(CPPFLAGS) $(OBJS)

.cpp.obj:
    $(CPP) $(CPPFLAGS) -c {$? }

.obj.exe:
    $(CPP) $(CPPFLAGS) $<
