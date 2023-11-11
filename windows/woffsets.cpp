#include "snes9x.h"
#include "ppu.h"
#include <stdio.h>
#include "uosnesw.h"
#include "windraw.h"
#include "render.h"

#define OFFSET(N,F,S) \
printf ("%%define " #N " %d\n", (int) &((S *) 0)->F);

int main()
{
	OFFSET(i_RECT_left, left, RECT)
	OFFSET(i_RECT_top, top, RECT)
	OFFSET(i_RECT_right, right, RECT)
	OFFSET(i_RECT_bottom, bottom, RECT)
	OFFSET(i_SSURFACE_Surface, Surface, struct SSurface)
	OFFSET(i_SSURFACE_Pitch, Pitch, struct SSurface)
	OFFSET(i_SSURFACE_Width, Width, struct SSurface)
	OFFSET(i_SSURFACE_Height, Height, struct SSurface)
	OFFSET(i_GUI_RedShift, RedShift, sGUI)
	OFFSET(i_GUI_GreenShift, GreenShift, sGUI)
	OFFSET(i_GUI_BlueShift, BlueShift, sGUI)
	return 0;
}
