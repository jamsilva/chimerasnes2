lib_LIBRARIES = libwindows.a

AM_CPPFLAGS =\
 -I${top_srcdir}/src\
 -I${top_srcdir}/common\
 -I${top_srcdir}/snes\
 -I${top_srcdir}/resource\
 -I$(top_srcdir)/windows/directx/include\
 -I${top_srcdir}/explorer/src\
 @PORT_CPPFLAGS@ @UOSNES_CPPFLAGS@ @SNES_CPPFLAGS@

libwindows_a_SOURCES =\
 win32.cpp\
 windraw.cpp\
 uosnesw.cpp\
 uow_menu.cpp\
 uow_draw.cpp\
 uow_sound.cpp\
 uow_input.cpp\
 uow_config.cpp\
 cfgdlg.cpp\
 dirdlg.cpp\
 snesedlg.cpp\
 joydlg.cpp\
 otherdlg.cpp\
 cheatdlg.cpp\
 memview.cpp\
 openfile.cpp\
 setdlg.cpp\
 winutil.cpp\
 wininput.cpp\
 winsound.cpp\
 wintimer.cpp\
 winthread.cpp\
 voicer.cpp\
 cdda.cpp\
 cddaplay.cpp

BUILT_SOURCES =\
 woffsets.h

CLEANFILES = woffsets.h woffsets$(EXEEXT)

# woffsets$(EXEEXT) requires wine on Linux.
woffsets.h: woffsets$(EXEEXT)
	./$< > $@

woffsets$(EXEEXT): woffsets.cpp
	$(CXXCOMPILE) -o $@ $<

