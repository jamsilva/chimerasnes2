#ifndef _EXPLORERLIB_H
#define _EXPLORERLIB_H

#define OFNE_ENABLEHOOK 32
#define EXP_SETCLIENTSPACE WM_APP + 5

#pragma pack(push, 4)
typedef struct tagOFNEPOS {
	RECT WindowRect;
	BOOL Maximize;
	BOOL Minimize;
	int VSplitBarPos0;
	int ColumnWidth0;
	int ColumnWidth1;
	int ColumnWidth2;
	int ColumnWidth3;
} OPENFILENAMEEXPLORERPOS, *LPOPENFILENAMEEXPLORERPOS;

typedef struct tagOFNE {
   DWORD        lStructSize;
   HWND         hwndOwner;
   HINSTANCE    hInstance;
   LPCSTR       *FilterStrings;
   LPCSTR       FilterTitle;
   BOOL         FilterOn;
   LPSTR        lpstrFile;
   DWORD        nMaxFile;
   LPSTR        lpstrFileTitle;
   DWORD        nMaxFileTitle;
   LPCSTR       lpstrInitialDir;
   LPCSTR       lpstrTitle;
   HICON        hIcon;
   HICON        hIconSm;
   DWORD        Flags;
   WORD         nFileOffset;
   WORD         nFileExtension;
   LPCSTR       lpstrDefExt;
   LPARAM       lCustData;
   LRESULT      (CALLBACK *lpfnHook)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
   LPCSTR       lpTemplateName;
   BOOL         Japanese;
   LONG         MinWidth;
   LONG         MinHeight;
   LPOPENFILENAMEEXPLORERPOS lpOfnePos;
   HWND         hWnd;
   CHAR         SystemDriveString[MAX_PATH + 1];
   BOOL         DisableArchiveShellFolder;
   BOOL         ReturnValue;
} OPENFILENAMEEXPLORER, *LPOPENFILENAMEEXPLORER;
#pragma pack(pop)

#ifdef __cplusplus
extern "C" {
#endif
BOOL GetOpenFileNameExplorer(LPOPENFILENAMEEXPLORER);
#ifdef __cplusplus
}
#endif
#endif
