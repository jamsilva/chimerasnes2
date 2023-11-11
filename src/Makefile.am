lib_LIBRARIES = libuosnes.a

AM_CPPFLAGS =\
 -I${top_srcdir}/snes\
 -I${top_srcdir}/snes/filter\
 -I${top_srcdir}/common\
 -I${top_srcdir}/ffmpeg\
 @UOSNES_PORT_INCLUDES@\
 @PORT_CPPFLAGS@ @UOSNES_CPPFLAGS@ @SNES_CPPFLAGS@

libuosnes_a_SOURCES =\
 uosnes.cpp\
 config.cpp\
 render.cpp\
 uosnes_avcodec.cpp
