#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ(2.59)
AC_INIT(uosnes,
	0.1.0-20100816,
	URL:http://toriniku.sourceforge.net/,
	uosnes)

# This macro must be placed after AC_INIT
AC_CANONICAL_SYSTEM

AM_INIT_AUTOMAKE([foreign])
AC_CONFIG_SRCDIR([src/uosnes.h])
AC_CONFIG_HEADER([config.h])

AC_PROG_LIBTOOL

# Checks for programs.
AC_PROG_CC
AC_PROG_CXX
AC_PROG_INSTALL

# CCAS
AM_PROG_AS

AC_CHECK_TOOL(AS, as, as)
AC_CHECK_TOOL(LD, ld, ld)
AC_CHECK_TOOL(AR, ar, ar)
AC_CHECK_TOOL(RANLIB, ranlib, ranlib)
AC_CHECK_TOOL(DLLTOOL, dlltool, dlltool)
AC_CHECK_TOOL(DLLWRAP, dllwrap, dllwrap)
AC_CHECK_TOOL(WINDRES, windres, windres)

# check headers
AC_CHECK_HEADERS([strings.h sys/ioctl.h iconv.h libcharset.h langinfo.h])

AC_CHECK_HEADER([io.h],[
	AC_DEFINE(HAVE_IO_H, [1], [Define to 1 if you have the <io.h> header file.])
	],[
	AC_CHECK_HEADER([sys/io.h],[
		AC_DEFINE(HAVE_SYS_IO_H, [1], [Define to 1 if you have the <sys/io.h> header file.])
		],[
		AC_MSG_ERROR("io.h not found.")
	])
])


# In the below, the strings @<:@ and @:>@ expand to [ and ]

# ZSNES_FX
AC_ARG_ENABLE(zsnes_fx,
	AC_HELP_STRING([--enable-zsnes_fx], [@<:@default disable@:>@]))

# ZSNES_C4
AC_ARG_ENABLE(zsnes_c4,
	AC_HELP_STRING([--enable-zsnes_c4], [@<:@default disable@:>@]))

# NEW_COLOUR_BLENDING
AC_ARG_ENABLE(new_colour_blending,
	AC_HELP_STRING([--disable-new_colour_blending], [@<:@default enable@:>@]))

# OLD_COLOUR_BLENDING
AC_ARG_ENABLE(old_colour_blending,
	AC_HELP_STRING([--enable-old_colour_blending], [@<:@default disable@:>@]))

# New Snes9x's ONE_APU_CYCLE
AC_ARG_ENABLE(new_snes9x_ONE_APU_CYCLE,
	AC_HELP_STRING([--enable-new_snes9x_ONE_APU_CYCLE], [@<:@default disable@:>@]))

# SNES debugger & tracer code
AC_ARG_ENABLE(snes_debugger,
	AC_HELP_STRING([--enable-snes_debugger], [@<:@default disable@:>@]))

# JMA_SUPPORT
AC_ARG_ENABLE(jma_support,
	AC_HELP_STRING([--disable-jma_support], [@<:@default enable@:>@]))

# DMA_EXECUTE_PER_EVENT
AC_ARG_ENABLE(dma_execute_per_event,
	AC_HELP_STRING([--enable-dma_execute_per_event], [@<:@default disable@:>@]))

##################
# check libraries

AC_LANG_SAVE

# switch to conftest.C
AC_LANG_CPLUSPLUS

AC_CHECK_LIB(m, main,,[
	AC_MSG_ERROR("m library not found.")
])

AC_CHECK_LIB(stdc++, main,,[
	AC_MSG_ERROR("stdc++ library not found.")
])

# restore
AC_LANG_RESTORE

AC_CHECK_LIB(z, gzopen,,[
	AC_MSG_ERROR("z library not found.")
])

AC_CHECK_LIB(png, png_get_libpng_ver,,[
	AC_MSG_ERROR("png library not found.")
])

AC_CONFIG_FILES([Makefile
		 src/Makefile
		 common/Makefile
		 common/unzip/Makefile
		 snes/Makefile])

# subdirectory
configdirs="\
 src\
 common\
 common/unzip\
 snes"

# compiled binaries
UOSNES_LDADD="\
 src/*.\$(OBJEXT)\
 common/*.\$(OBJEXT)\
 common/unzip/*.\$(OBJEXT)\
 snes/*.\$(OBJEXT)"

# PORT_CPPFLAGS
PORT_CPPFLAGS=

# UOSNES_CPPFLAGS
UOSNES_CPPFLAGS="-D__UOSNES__"

# SNES_CPPFLAGS
SNES_CPPFLAGS="\
 -DCPU_SHUTDOWN\
 -DZLIB\
 -DSDD1_DECOMP\
 -DCORRECT_VRAM_READS\
 -DJP_FIX\
 -DHAVE_LIBPNG\
 -DUNZIP_SUPPORT\
 -DSPC700_C\
 -DEXECUTE_SUPERFX_PER_LINE\
 -DJOYSTICK_SUPPORT\
 -DNEW_COLOUR_BLENDING\
 -DNO_SNES_SRAMMASK_WORDWRAP"

# UOSNES_PORT_INCLUDES, $(top_srcdir)/windows unix etc
UOSNES_PORT_INCLUDES=

# New Snes9x's ONE_APU_CYCLE
if test "$enable_new_snes9x_ONE_APU_CYCLE" = "yes"; then
	SNES_CPPFLAGS="-DNEW_SNES9X_ONE_APU_CYCLE $SNES_CPPFLAGS"
fi

# JMA_SUPPORT
if test "$enable_jma_support" != "no"; then
	SNES_CPPFLAGS="-DJMA_SUPPORT $SNES_CPPFLAGS"
fi

# New Snes9x's ONE_APU_CYCLE
if test "$enable_new_snes9x_ONE_APU_CYCLE" = "yes"; then
	SNES_CPPFLAGS="-DNEW_SNES9X_ONE_APU_CYCLE $SNES_CPPFLAGS"
fi

# NEW_COLOUR_BLENDING
if test x$enable_new_colour_blending != xno ; then
   SNES_CPPFLAGS="-DNEW_COLOUR_BLENDING $SNES_CPPFLAGS"
fi

# OLD_COLOUR_BLENDING
if test "$enable_old_colour_blending" = "yes"; then
   SNES_CPPFLAGS="-DOLD_COLOUR_BLENDING $SNES_CPPFLAGS"
fi

# SNES debugger & tracer code
if test "$enable_snes_debugger" = "yes"; then
	SNES_CPPFLAGS="-DDEBUGGER $SNES_CPPFLAGS"
fi

# DMA_EXECUTE_PER_EVENT
if test "$enable_dma_execute_per_event" = "yes"; then
	SNES_CPPFLAGS="-DDMA_EXECUTE_PER_EVENT $SNES_CPPFLAGS"
fi

case "${host}" in
	i[[3456789]]86-*-linux* | x86_64-*-linux*)
	;;
	i[[3456789]]86-*-mingw32*)
	;;
	*)
	;;
esac

case "${target_cpu}" in
	i?86)
	have_x86=yes

	AC_CONFIG_FILES([snes/i386/Makefile])
	configdirs="$configdirs snes/i386"
	AC_CHECK_PROG(NASM, nasm, nasm, no)
	if test x$NASM = xno ; then
		AC_MSG_ERROR("nasm are required")
	fi

	# ZSNES_FX
	if test x$enable_zsnes_fx = xyes ; then
		SNES_CPPFLAGS="-DZSNES_FX $SNES_CPPFLAGS"
		SNES_NASMDEFS="-dZSNES_FX=1 $SNES_NASMDEFS"
	fi

	# ZSNES_C4
	if test x$enable_zsnes_c4 = xyes ; then
		SNES_CPPFLAGS="-DZSNES_C4 $SNES_CPPFLAGS"
	fi

	if test x$enable_zsnes_fx = xyes -o x$enable_zsnes_c4 = xyes ; then
		UOSNES_LDADD="snes/i386/*.\$(OBJEXT) $UOSNES_LDADD"
	fi

	# -DMMX
	SNES_CPPFLAGS="-DMMX $SNES_CPPFLAGS"
	;;


	x86_64)
	have_x86_64=yes

	# -DMMX
	SNES_CPPFLAGS="-DMMX $SNES_CPPFLAGS"
	;;


	*)
	enable_zsnes_fx=no
	enable_zsnes_c4=no
	;;
esac

case "${target}" in
	i[[3456789]]86-*-linux* | x86_64-*-linux*)
	target_linux=yes
	AC_CONFIG_FILES([unix/Makefile])
	configdirs="$configdirs unix"

	# check X11
	AC_PATH_X
	if test xyes = x$no_x ; then
		AC_MSG_ERROR("X is normally required to build on Unix.")
	fi

	if test x$x_includes != x ; then
		X_INCLUDE="-I$x_includes $X_INCLUDE"
	fi
	if test x$x_libraries != x ; then
		PORT_LDFLAGS="-L$x_libraries $PORT_LDFLAGS"
	fi

	LIBS="-lX11 -lXext $LIBS"

	# add Linux libraries
	LIBS="-lpthread $LIBS"
    
	UOSNES_PORT_INCLUDES="-I\$(top_srcdir)/unix $UOSNES_PORT_INCLUDES"

	PORT_LDFLAGS="$PORT_LDFLAGS"

	UOSNES_LDADD="unix/*.\$(OBJEXT) $UOSNES_LDADD"

	# NASMFLAGS
	NASMFLAGS="$NASMFLAGS -f elf -w-orphan-labels"
	# NASMDEFS
	SNES_NASMDEFS="-dLSB_FIRST=1 $SNES_NASMDEFS"

	AC_CHECK_LIB(avutil, avutil_version,,[
		AC_MSG_ERROR("avutil library not found.")
	])
	AC_CHECK_LIB(avcodec, avcodec_version,,[
		AC_MSG_ERROR("avcodec library not found.")
	])
	AC_CHECK_LIB(avformat, avformat_version,,[
		AC_MSG_ERROR("avformat library not found.")
	])
	;;


	# target MinGW win32
	i[[3456789]]86-*-mingw32*)
	target_win32=yes
	AC_CONFIG_FILES([windows/Makefile resource/Makefile])
	configdirs="$configdirs windows resource"

	PORT_CPPFLAGS="\
 -DWIN32_LEAN_AND_MEAN\
 -D_WIN32_IE=0x0300\
 -DWINVER=0x0400\
 -D_WIN32_WINNT=0x0400\
 -DDIRECTSOUND_VERSION=0x0300\
 -DDIRECTDRAW_VERSION=0x0300\
 -DDIRECTINPUT_VERSION=0x0500\
 -DWIN32\
 -D_WINDOWS\
 -D_WIN32\
 -D__WIN32__\
 -D_MBCS\
 -D_MT\
 $PORT_CPPFLAGS"

 	UOSNES_PORT_INCLUDES="-I\$(top_srcdir)/windows -I\$(top_srcdir)/resource $UOSNES_PORT_INCLUDES"

	PORT_LDFLAGS="-L\$(top_srcdir)/windows -L\$(top_srcdir)/windows/directx/lib -L\$(top_srcdir)/ffmpeg -mthreads -mno-cygwin -mwindows $PORT_LDFLAGS"

	UOSNES_LDADD="windows/*.\$(OBJEXT) resource/*.\$(OBJEXT) $UOSNES_LDADD"

	# add windows libraries
	LIBS="-lole32 -lcomctl32 -lwinmm -lvfw32 -limm32 $LIBS"
	tmp_CPPFLAGS=$CPPFLAGS
	CPPFLAGS="$PORT_CPPFLAGS $CPPFLAGS"

	# NASMFLAGS
	NASMFLAGS="$NASMFLAGS -f win32 -w-orphan-labels"
	# NASMDEFS
	SNES_NASMDEFS="-d__DJGPP__=1 -dLSB_FIRST=1 $SNES_NASMDEFS"

	# add DirectX libraries
	LIBS="-lddraw -ldsound -ldinput -ldxguid $LIBS"

	# libiconv
	AC_CHECK_LIB(iconv, libiconv_open,,[
		AC_MSG_ERROR("iconv library not found.")
	])
	AC_CHECK_LIB(charset, locale_charset,,[
		AC_MSG_ERROR("charset library not found.")
	])

	# add ffmpeg
	LIBS="-lavformat -lavcodec -lavutil $LIBS"
	
	# add libuoexp
	LIBS="-luoexp $LIBS"
	;;


	*)
	echo "\"--target=${target}\" isn't supported." 1>&2
	exit 1
	;;
esac

AC_SUBST(configdirs)
AC_SUBST(UOSNES_LDADD)
AC_SUBST(PORT_CPPFLAGS)
AC_SUBST(UOSNES_CPPFLAGS)
AC_SUBST(SNES_CPPFLAGS)
AC_SUBST(UOSNES_PORT_INCLUDES)
AC_SUBST(X_INCLUDE)
AC_SUBST(PORT_LDFLAGS)
AC_SUBST(NASM)
AC_SUBST(NASMFLAGS)
AC_SUBST(NASMDEFS)
AC_SUBST(SNES_NASMDEFS)

AM_CONDITIONAL(ARCH_X86, test "$have_x86" = "yes")
AM_CONDITIONAL(ARCH_X86_64, test "$have_x86_64" = "yes")
AM_CONDITIONAL(TARGET_WIN32, test "$target_win32" = "yes")
AM_CONDITIONAL(TARGET_LINUX, test "$target_linux" = "yes")
AM_CONDITIONAL(ZSNES_FX, test "$enable_zsnes_fx" = "yes")
AM_CONDITIONAL(ZSNES_C4, test "$enable_zsnes_c4" = "yes")
AM_CONDITIONAL(JMA_SUPPORT, test "$enable_jma_support" != "no")

# SNES debugger & tracer code
AM_CONDITIONAL(SNES_DEBUGGER, test "$enable_snes_debugger" = "yes")

AC_OUTPUT

