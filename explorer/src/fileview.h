#ifndef _FILEVIEW_H
#define _FILEVIEW_H

#define	SF_REVERSE	0x8000
#define	SN_NAME		0
#define	SN_SIZE		1
#define	SN_TYPE		2
#define	SN_TIME		3
#define	SN_NONE		999

HWND CreateFileView(LPFVCREATE lpEWInfo, LPEVDATA lpEVData);
void DestroyFileView(HWND hWndFV,LPFVDATA lpFVData);
BOOL SetFolderIDLToFileView(HWND hWndFV,LPEVDATA lpEVData,
						LPITEMIDLIST lpFolderIDL,
						LPSHELLFOLDER lpShellFolder);
LRESULT FileViewNotify(HWND hWnd,WPARAM wParam,LPARAM lParam, LPEVDATA lpEVData, LPMALLOC lpMalloc);

#endif

