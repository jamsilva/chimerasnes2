#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ(2.59)
AC_INIT(explorer,
		0.1.0-20041004,
		URL:http://toriniku.sourceforge.net/,
		explorer)

# This macro must be placed after AC_INIT
AC_CANONICAL_SYSTEM

AM_INIT_AUTOMAKE([foreign])
AC_CONFIG_SRCDIR([src/explorer.h])
AC_CONFIG_HEADER([config.h])

# build *.dll on windows
AC_LIBTOOL_WIN32_DLL

# Checks for programs.
AC_PROG_CC
AC_PROG_CXX
AC_PROG_INSTALL
AC_PROG_LIBTOOL

AC_CHECK_TOOL(LD, ld, ld)
AC_CHECK_TOOL(AR, ar, ar)
AC_CHECK_TOOL(NM, nm, nm)
AC_CHECK_TOOL(RANLIB, ranlib, ranlib)
AC_CHECK_TOOL(DLLTOOL, dlltool, dlltool)
AC_CHECK_TOOL(DLLWRAP, dllwrap, dllwrap)
AC_CHECK_TOOL(WINDRES, windres, windres)

AC_CONFIG_FILES([Makefile
				 src/Makefile])

# subdirectory
configdirs="\
 src"

# PORT_CPPFLAGS
PORT_CPPFLAGS=

case "${host}" in
	 *-mingw32*)
	 ;;
	 *)
	 ;;
esac

case "${target_cpu}" in
	 i?86)
	 ;;
	 *)
	 ;;
esac

case "${target}" in
	 *-mingw32*)

	 PORT_CPPFLAGS="\
 -DWIN32_LEAN_AND_MEAN\
 -D_WIN32_IE=0x0200\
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

	 PORT_LDFLAGS="-mthreads -mno-cygwin -mwindows $PORT_LDFLAGS"

	 # add windows libraries
	 LIBS="-lgdi32 -lole32 -lcomctl32 $LIBS"
	 ;;
	 *)
	 echo "\"--target=${target}\" isn't supported." 1>&2
	 exit 1
	 ;;
esac

AC_SUBST(configdirs)
AC_SUBST(PORT_CPPFLAGS)
AC_SUBST(PORT_LDFLAGS)

AC_SUBST(LIBTOOL_DEPS)

AC_OUTPUT

