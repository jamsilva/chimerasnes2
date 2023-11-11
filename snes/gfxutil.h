#ifndef _GFXUTIL_H_
#define _GFXUTIL_H_

bool8 S9xTakeScreenShot(const char *filename,
			b8 ReduceTheColorTo256,
			b8 ReduceTheColorTo256IfWithin,
			b8 ImagefileHiresStretch,
			b8 RLEcompression256bitmap);

void S9xDrawScreenData();

#endif
