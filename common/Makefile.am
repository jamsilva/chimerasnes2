NASM = @NASM@
NASMFLAGS = @NASMFLAGS@
NASMDEFS = @NASMDEFS@

lib_LIBRARIES = libcommon.a

AM_CPPFLAGS =\
 -I${top_srcdir}/common/lha\
 -I${top_srcdir}/snes\
 -I${top_srcdir}/src\
 @UOSNES_PORT_INCLUDES@\
 @PORT_CPPFLAGS@ @UOSNES_CPPFLAGS@ @SNES_CPPFLAGS@

libcommon_a_SOURCES =\
 cfgfile.cpp\
 commutil.c\
 lha/decode.c\
 printstr.cpp\
 bmp2gif.cpp\
 bmp2pcx.cpp\
 bmp2png.cpp\
 bmpfutil.cpp\
 cabexlib.c\
 loadarch.cpp\
 urarlib.c

if ARCH_X86
libcommon_a_SOURCES +=\
 _commutil.asm

.asm.o:
	$(NASM) $(NASMFLAGS) $(NASMDEFS) -o $@ $<

.ASM.o:
	$(NASM) $(NASMFLAGS) $(NASMDEFS) -o $@ $<
endif

