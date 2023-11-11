#ifndef _FOLDTREE_H
#define _FOLDTREE_H

HWND CreateFolderTree(LPFTCREATE lpFTCreate, LPEVDATA lpEVData);
void DestroyFolderTree(HWND hWndFT,LPFTDATA lpFTData);
LRESULT FolderTreeNotify(HWND hWnd,WPARAM wParam,LPARAM lParam,LPEVDATA lpEVData,LPMALLOC lpMalloc);
HTREEITEM FindFolderIDL(HWND hWndFT,HTREEITEM hParent,LPITEMIDLIST lpItemIDL);

#endif

