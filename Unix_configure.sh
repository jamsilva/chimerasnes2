#! /bin/sh

if [ ! -x ../Unix_configure.sh ]; then
	exit 1
fi

optcl="-pipe -O3 -funroll-loops -fforce-addr -fno-optimize-sibling-calls -fomit-frame-pointer -ffast-math"

../configure\
 --prefix=/usr $@\
 CFLAGS="$optcl"\
 CXXFLAGS="$optcl"\
 CPPFLAGS="-DNDEBUG"

# --enable-dma_execute_per_event\

