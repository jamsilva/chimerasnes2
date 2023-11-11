#ifndef _RENDER_H
#define _RENDER_H

typedef struct
{
	uint8_t* Surface;
	uint32_t Pitch;
	uint32_t Width;
	uint32_t Height;
} SSurface;

typedef struct
{
	long left;
	long top;
	long right;
	long bottom;
} RECT;

typedef void (*TRenderMethod)(SSurface* Src, SSurface* Dst, RECT* srcRect, RECT* dstRect);

void                 ResetRenderMethod();
bool8                RenderInit(int filtermethod, int screendepth, int redshift, int greenshift, int blueshift);
void                 RenderDeinit();
int                  GetFilterScale(int FilterMethod);
extern TRenderMethod RenderMethod;
extern TRenderMethod OldRenderMethod;
extern bool8         DoubleHeight, DoubleWidth, ExtendHeight, ExtendHeight_previos;

#endif /* _RENDER_H */
