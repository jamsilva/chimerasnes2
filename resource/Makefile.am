lib_LIBRARIES = libwindowsr.a

libwindowsr_a_SOURCES =\
 uosnesw.rc

.rc.o:
	$(WINDRES) -J rc --language=0411 --codepage=932 -I${top_srcdir}/windows -I${top_srcdir}/resource -i $< -o $@
