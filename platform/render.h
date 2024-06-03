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
	int32_t left;
	int32_t top;
	int32_t right;
	int32_t bottom;
} RECT;

typedef void (*TRenderMethod)(SSurface* Src, SSurface* Dst, RECT* srcRect, RECT* dstRect);
extern TRenderMethod RenderMethod;
extern bool DoubleHeight, DoubleWidth, ExtendHeight;

void    ResetRenderMethod();
bool    RenderInit(int32_t filtermethod, int32_t screendepth, int32_t redshift, int32_t greenshift, int32_t blueshift);
void    RenderDeinit();
int32_t GetFilterScale(int32_t FilterMethod);
#endif /* _RENDER_H */
