#! /bin/sh

if [ ! -x ../DebuGU_configure.sh ]; then
	exit 1
fi

optcl="-pipe -O0 -g"

../configure --enable-snes_debugger\
 --prefix=/usr $@\
 CFLAGS="$optcl"\
 CXXFLAGS="$optcl"

