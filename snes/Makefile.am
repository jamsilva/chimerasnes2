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
 apu_orig.cpp\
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
 gfxutil.cpp\
 memmap.cpp\
 clip.cpp\
 ppu.cpp\
 dma.cpp\
 snapshot.cpp\
 movie.cpp\
 screenshot.cpp\
 controls.cpp\
 controls2.cpp\
 crosshairs.cpp\
 cheats.cpp\
 cheats2.cpp\
 globals.cpp\
 loadzip.cpp\
 romsextra.cpp\
 bsx.cpp\
 spcplay.cpp\
 replay.cpp\
 code.cpp\
 code_j_s.cpp\
 code_j_n.cpp\
 code_j_r.cpp\
 code_u_s.cpp\
 code_u_n.cpp\
 code_u_r.cpp\
 s9xutil.cpp\
 cpuexec.cpp\
 cpuops.cpp\
 sa1cpu.cpp\
 filter/2xsai.cpp\
 filter/blit.cpp\
 filter/epx.cpp\
 filter/hq2x.cpp\
 filter/snes_ntsc.c\
 filter/tvmode.cpp\
 filter/hq2x_old.cpp

if SNES_DEBUGGER
libsnes_a_SOURCES += debug.cpp apudebug.cpp
endif

####################
# x86 port

if ARCH_X86
libsnes_a_SOURCES += snes9x_x86.S
endif

#
####################

if JMA_SUPPORT
libsnes_a_SOURCES +=\
 jma/7zlzma.cpp\
 jma/crc32.cpp\
 jma/iiostrm.cpp\
 jma/inbyte.cpp\
 jma/jma.cpp\
 jma/lzma.cpp\
 jma/lzmadec.cpp\
 jma/s9x-jma.cpp\
 jma/winout.cpp
endif

if !ZSNES_FX
libsnes_a_SOURCES += fxemu.cpp fxinst.cpp

if SNES_DEBUGGER
# C core only "fxdbg.cpp"
libsnes_a_SOURCES += fxdbg.cpp
endif

endif

if !ZSNES_C4
libsnes_a_SOURCES += c4emu.cpp
endif

