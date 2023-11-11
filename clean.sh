#! /bin/sh

if [ ! -x ./clean.sh ]; then
	exit 1
fi

rm -rf build
rm -rf autom4te.cache
find . -name "*~" -exec rm {} \;
