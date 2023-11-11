lib_LIBRARIES = libsnes.a

AM_CPPFLAGS =\
 -I$(top_srcdir)/src\
 -I$(top_srcdir)/common\
 -I$(top_srcdir)/common/unzip\
 -I$(top_srcdir)/snes/apu\
 @UOSNES_PORT_INCLUDES@\
 @PORT_CPPFLAGS@ @UOSNES_CPPFLAGS@ @SNES_CPPFLAGS@

AM_CCASFLAGS =\
 -x assembler-with-cpp\
 -I${top_srcdir}/snes -I.\
 @PORT_CPPFLAGS@ @UOSNES_CPPFLAGS@ @SNES_CPPFLAGS@

libsnes_a_SOURCES =\
 snes9x.cpp\
 c4.cpp\
 dsp.cpp\
 dsp1.cpp\
 dsp2.cpp\
 dsp3.cpp\
 dsp4.cpp\
 spc700.cpp\
 soundux.cpp\
 snesapu.cpp\
 apu.cpp\
 apuexec.cpp\
 cpu.cpp\
 cpuevent.cpp\
 sa1.cpp\
 sdd1.cpp\
 tile.cpp\
 srtc.cpp\
 spc7110.cpp\
 obc1.cpp\
 xband.cpp\
 seta.cpp\
 seta010.cpp\
 seta011.cpp\
 seta018.cpp\
 sdd1emu.cpp\
 gfx.cpp\
 memmap.cpp\
 clip.cpp\
 ppu.cpp\
 dma.cpp\
 snapshot.cpp\
 controls.cpp\
 controls2.cpp\
 crosshairs.cpp\
 cheats.cpp\
 cheats2.cpp\
 globals.cpp\
 bsx.cpp\
 cpuexec.cpp\
 cpuops.cpp\
 sa1cpu.cpp

libsnes_a_SOURCES += fxemu.cpp fxinst.cpp

libsnes_a_SOURCES += c4emu.cpp

