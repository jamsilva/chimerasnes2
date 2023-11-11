#! /bin/sh

if [ ! -x ../DebuGW_configure.sh ]; then
	exit 1
fi

optcl="-pipe -O0 -g"

../configure --enable-snes_debugger\
 --host=i686-pc-mingw32\
 --target=i686-pc-mingw32 $@\
 CFLAGS="$optcl"\
 CXXFLAGS="$optcl"

