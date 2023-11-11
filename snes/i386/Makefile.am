NASM = @NASM@
NASMFLAGS = -I${top_srcdir}/snes/i386/ @NASMFLAGS@
NASMDEFS = @NASMDEFS@
SNES_NASMDEFS = @SNES_NASMDEFS@

lib_LIBRARIES = libsnes_x86.a

if ZSNES_FX
SNES_ZSNESFX_SOURCES =\
 fxemu2b.asm\
 fxemu2.asm\
 fxemu2c.asm\
 fxtable.asm\
 sfxproc.asm\
 zsnes.asm
endif

if ZSNES_C4
SNES_ZSNESC4_SOURCES =\
 c4.asm\
 zsnesc4.asm
endif

libsnes_x86_a_SOURCES =\
 $(SNES_ZSNESFX_SOURCES)\
 $(SNES_ZSNESC4_SOURCES)

.asm.o:
	$(NASM) $(NASMFLAGS) $(NASMDEFS) $(SNES_NASMDEFS) -o $@ $<

.ASM.o:
	$(NASM) $(NASMFLAGS) $(NASMDEFS) $(SNES_NASMDEFS) -o $@ $<

