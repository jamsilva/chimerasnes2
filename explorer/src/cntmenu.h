#ifndef _CNTMENU_H
#define _CNTMENU_H
BOOL DoTheMenuThing(HWND hWnd,
					LPSHELLFOLDER lpShellFolder,
					LPITEMIDLIST  *lpIDLArray,
					int num,
					LPPOINT lppt,
					BOOL NeedSelectMenu,
					BOOL jap);

HRESULT DoHandleMenuMsg(UINT wMessage,
						WPARAM wParam,
						LPARAM lParam);
#endif

