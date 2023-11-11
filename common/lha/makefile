#   makefile  for High-C|386 V1.7
#

flag : lister.exp lzhcat3.exp lzhcat.exp lzhcat2.exp
#	echo ファイルの生成終了
	echo . >flag

lister.exp : lister.obj lhaccess.lib
	386 386linkp lister -lib e:\hc386\lib\hce lhaccess -symbol

lzhcat.exp : lzhcat.obj lhaccess.lib
	386 386linkp lzhcat -lib e:\hc386\lib\hce lhaccess -symbol

lzhcat2.exp : lzhcat2.obj lhaccess.lib
	386 386linkp lzhcat2 -lib e:\hc386\lib\hce lhaccess -symbol

lzhcat3.exp : lzhcat3.obj lhaccess.lib
	386 386linkp lzhcat3 -lib e:\hc386\lib\hce lhaccess -symbol

lister.obj : lister.c
	386 hcd386p lister

lzhcat.obj : lzhcat.c
	386 hcd386p lzhcat

lzhcat2.obj : lzhcat2.c
	386 hcd386p lzhcat2

lzhcat3.obj : lzhcat3.c
	386 hcd386p lzhcat3

lhaccess.lib : decode.obj
	386lib lhaccess.lib -r decode.obj

decode.obj : decode.c crcio.c extract.c larc.c shuf.c dhuf.c huf.c maketbl.c \
			 header.c decode1.h decode2.h lhaccess.h
	386 hcd386p decode
