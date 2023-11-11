#! /bin/sh
if [ -f configure.ac ]; then
	perl -pi -e "s|0\.1\.0-[0-9]{8}|0.1.0-`date +"%Y%m%d"`|;" configure.ac
fi
