SUBDIRS = @configdirs@
AM_LDFLAGS = @PORT_LDFLAGS@

if TARGET_WIN32
bin_PROGRAMS = uosnesw
uosnesw_LDADD = @UOSNES_LDADD@
uosnesw_DEPENDENCIES = @UOSNES_LDADD@
uosnesw_SOURCES =
else
bin_PROGRAMS = uosnes
uosnes_LDADD = @UOSNES_LDADD@
uosnes_DEPENDENCIES = @UOSNES_LDADD@
uosnes_SOURCES =
endif

