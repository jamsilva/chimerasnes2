#ifndef _SPLIT_H
#define _SPLIT_H

#define SPL_GETPOS  WM_APP + 0
#define SPL_SETPOS  WM_APP + 1
#define SPL_MOVE    WM_APP + 2
#define SPL_SIZE    WM_APP + 3
#define SPL_GETTYPE WM_APP + 4

#define SPT_STATIC_VERTICAL    -2
#define SPT_STATIC_HORIZONTAL  -1
#define SPT_HORIZONTAL          1
#define SPT_VERTICAL            2

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

BOOL RegisterSplitBar(HINSTANCE hInst, BOOL (*GetClientRectProc)(HWND hWnd, LPRECT lprc));
HWND CreateSplitBar(HWND parent,int type, int pos, unsigned char noframelength);
void SetSplitWindowPos(HWND split, HWND twnd, HWND bwnd, int pos);

#ifdef __cplusplus
} 
#endif /* __cplusplus */
#endif

