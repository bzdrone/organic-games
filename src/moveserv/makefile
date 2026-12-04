RM = del
RMDIR = deltree /Y

gcc:
	make -f gcc.mak

bcc:
	make -fbcc.mak

clean:
	$(RM) *.o
	$(RM) *.obj
	$(RM) moveserv.exe
	$(RM) *.ncb
	$(RM) *.plg
	$(RM) *.opt
	$(RMDIR) debug

