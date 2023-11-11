#ifndef _WINUTIL_H_
#define _WINUTIL_H_

BOOL  GetLongFileName(LPCTSTR lpszShortFileName, LPTSTR lpszBuffer, DWORD dwBufferSize );
POINT *GetWindowPosCenter(long wW, long wH, BOOL topmost);
BOOL WINAPI ImeEnable(HWND hwnd, BOOL fEnable);
BOOL StrexchDBCS(char *pDst, char b, char *a, DWORD dstsize);
void SetAbsoluteForegroundWindow(HWND hWnd);

#endif /* _WINUTIL_H_ */

