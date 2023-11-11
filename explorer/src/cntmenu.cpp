#define STRICT
#include <windows.h>
#include <shlobj.h>
#include "cntmenu.h"

//ICONTEXTMENU2
static LPCONTEXTMENU2	g_lpcm2 = NULL;

//コンテキストメニューの表示とコマンドの実行

BOOL DoTheMenuThing(HWND hWnd, 
                    LPSHELLFOLDER lpShellFolder,
                    LPITEMIDLIST  *lpIDLArray,
					int			  num,
                    LPPOINT lppt,BOOL NeedSelectMenu, BOOL jap)
{
	LPCONTEXTMENU lpcm = NULL;
	LPCONTEXTMENU2 lpcm2 = NULL;
	HRESULT       hr;
	CMINVOKECOMMANDINFO cmi;
	int                 idCmd;
	HMENU               hMenu;
	BOOL                bSuccess = FALSE;

	//IContextMenuを取得します。
	//第四引数に、ファイルの数
	//第五引数に、ファイルのアイテムＩＤリスト配列のアドレスをいれます。
	hr = lpShellFolder->GetUIObjectOf(hWnd,
									  num,
									  (LPCITEMIDLIST *)lpIDLArray,
									  IID_IContextMenu,
									  0,
									  (LPVOID *)&lpcm);

	if(FAILED(hr)) return FALSE;

	hr = lpcm->QueryInterface(IID_IContextMenu2, (void **)&lpcm2);
	lpcm->Release();

	if(SUCCEEDED(hr)){
		hMenu = CreatePopupMenu();

		if(hMenu){
			//これでメニューを作る。詳細は不明
			//#define CMF_CANRENAME           0x00000010
			hr = lpcm2->QueryContextMenu(hMenu,
										 0,
										 1,
										 0x7fff,
										 CMF_EXPLORE/* | 0x00000010*/);

			if (SUCCEEDED(hr)){

				if(NeedSelectMenu) {
					/* 選択メニュー追加 */
					InsertMenu(hMenu, 0, MF_BYPOSITION | MFT_SEPARATOR, 0, 0);
					InsertMenu(hMenu, 0, MF_BYPOSITION, IDOK, jap ? "選択(&L)" : "Se&lect");
					/* 選択メニューをデフォルト（太字）に */
					SetMenuDefaultItem(hMenu, IDOK, FALSE);
				}

				bSuccess = TRUE;
				g_lpcm2 = lpcm2;
				idCmd = TrackPopupMenu(hMenu, 
									   TPM_LEFTALIGN | TPM_RETURNCMD | TPM_RIGHTBUTTON, 
									   lppt->x, 
									   lppt->y,
									   0,
									   hWnd,
									   NULL);
				g_lpcm2 = NULL;

				if (idCmd && idCmd != IDOK){
					//開くファイルのオプションとか表示サイズとかの設定です。
					cmi.cbSize = sizeof(CMINVOKECOMMANDINFO);
					cmi.fMask  = 0;
					cmi.hwnd   = hWnd;
					cmi.lpVerb = MAKEINTRESOURCE(idCmd-1);
					cmi.lpParameters = NULL;
					cmi.lpDirectory  = NULL;
					cmi.nShow        = SW_SHOWNORMAL;
					cmi.dwHotKey     = 0;
					cmi.hIcon        = NULL;
					//次のコマンドで実行します
					hr = lpcm2->InvokeCommand(&cmi);
					if (!SUCCEEDED(hr))  bSuccess = FALSE;
				}
				else if(idCmd == IDOK) {
					PostMessage(hWnd, WM_COMMAND, IDOK, 0);
				}
			}
	
			DestroyMenu(hMenu);
		}

		lpcm2->Release();
	}

	return bSuccess;
}

//WM_INITMENUPOPUP,WM_DRAWITEM,WM_MEASUREITEMの処理

HRESULT DoHandleMenuMsg(UINT wMessage, WPARAM wParam, LPARAM lParam)
{
	if(g_lpcm2){
		return g_lpcm2->HandleMenuMsg(wMessage, wParam, lParam);
	}else{
		return -1;
	}
}

