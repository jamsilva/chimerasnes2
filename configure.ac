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

# UOSNES_PORT_INCLUDES, $(top_srcdir)/windows unix etc
UOSNES_PORT_INCLUDES=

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
AC_SUBST(UOSNES_PORT_INCLUDES)
AC_SUBST(X_INCLUDE)
AC_SUBST(PORT_LDFLAGS)

AM_CONDITIONAL(TARGET_LINUX, test "$target_linux" = "yes")

AC_OUTPUT

