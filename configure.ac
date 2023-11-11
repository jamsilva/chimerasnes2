#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.71])
AC_INIT([uosnes],[0.1.0-20100816],[URL:http://toriniku.sourceforge.net/],[uosnes])

# This macro must be placed after AC_INIT
AC_CANONICAL_TARGET

AM_INIT_AUTOMAKE([foreign])
AC_CONFIG_SRCDIR([src/uosnes.h])
AC_CONFIG_HEADERS([config.h])

LT_INIT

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

# NEW_COLOUR_BLENDING
AC_ARG_ENABLE(new_colour_blending,
	AS_HELP_STRING([--disable-new_colour_blending],[@<:@default enable@:>@]))

# OLD_COLOUR_BLENDING
AC_ARG_ENABLE(old_colour_blending,
	AS_HELP_STRING([--enable-old_colour_blending],[@<:@default disable@:>@]))

# New Snes9x's ONE_APU_CYCLE
AC_ARG_ENABLE(new_snes9x_ONE_APU_CYCLE,
	AS_HELP_STRING([--enable-new_snes9x_ONE_APU_CYCLE],[@<:@default disable@:>@]))

# SNES debugger & tracer code
AC_ARG_ENABLE(snes_debugger,
	AS_HELP_STRING([--enable-snes_debugger],[@<:@default disable@:>@]))

# DMA_EXECUTE_PER_EVENT
AC_ARG_ENABLE(dma_execute_per_event,
	AS_HELP_STRING([--enable-dma_execute_per_event],[@<:@default disable@:>@]))

##################
# check libraries

AC_LANG_SAVE

# switch to conftest.C
AC_LANG([C++])

AC_CHECK_LIB(m, main,,[
	AC_MSG_ERROR("m library not found.")
])

AC_CHECK_LIB(stdc++, main,,[
	AC_MSG_ERROR("stdc++ library not found.")
])

# restore
AC_LANG_RESTORE

AC_CONFIG_FILES([Makefile
		 src/Makefile
		 snes/Makefile])

# subdirectory
configdirs="\
 src\
 snes"

# compiled binaries
UOSNES_LDADD="\
 src/*.\$(OBJEXT)\
 snes/*.\$(OBJEXT)"

# PORT_CPPFLAGS
PORT_CPPFLAGS=

# UOSNES_CPPFLAGS
UOSNES_CPPFLAGS="-D__UOSNES__"

# SNES_CPPFLAGS
SNES_CPPFLAGS="\
 -DCPU_SHUTDOWN\
 -DSDD1_DECOMP\
 -DCORRECT_VRAM_READS\
 -DJP_FIX\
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

AM_CONDITIONAL(TARGET_LINUX, test "$target_linux" = "yes")

# SNES debugger & tracer code
AM_CONDITIONAL(SNES_DEBUGGER, test "$enable_snes_debugger" = "yes")

AC_OUTPUT

