#ifndef _UOW_DRAW_H_
#define _UOW_DRAW_H_

void S9xSetWinPixelFormat ();
void uowScreenRedraw(HWND hWnd);
void GetRenderedRect(LPRECT lpRect);
BOOL uowRender(int Width, int Height);
void VsyncTimerProc(void *tParams);
bool8 CheckRenderRectChanged();
extern PBYTE ScreenBuf1;
extern PBYTE ScreenBuffer;
extern BOOL sb_avail;

#endif /* _UOW_DRAW_H_ */

