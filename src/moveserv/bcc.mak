CPP        = bcc32
CPP32      = cpp32
LIBRARIAN  = tlib /P128
LINKER     = ilink32
RC         = brc32

OBJS = \
	Game.obj \
	GameController.obj \
	Log.obj \
	main.obj \
	MoveDB.obj \
	MoveServer.obj \
	Options.obj \
	Player.obj \
	WinConnection.obj \
	WinServer.obj

moveserv.exe: $(OBJS)
	$(CC) -emoveserv.exe -W $(CPPFLAGS) $(OBJS)

.cpp.obj:
    $(CPP) $(CPPFLAGS) -c {$? }

.obj.exe:
    $(CPP) $(CPPFLAGS) $<
