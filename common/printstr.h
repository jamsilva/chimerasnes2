#ifndef _PRINTSTRING_H_
#define _PRINTSTRING_H_

#include "common.h"

int PrintString(void(*putfontpixelproc)(int x, int y),
		void(*putblankpixelproc)(int x, int y),
		int sx, int sy,
		b8 from_end,
		const char *string);

#endif

