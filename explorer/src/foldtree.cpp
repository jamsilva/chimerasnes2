#define STRICT
#include <windows.h>
#include <shlobj.h>
#include <commctrl.h>
#include "explorer.h"
#include "exview.h"
#include "cntmenu.h"
#include "foldtree.h"
#include "pidl.h"

static BOOL InsertDesktop(HWND hWndFT, LPEVDATA lpEVData);

//システムイメージリストの登録

static BOOL InitFolderTreeImageLists(HWND hWndFT)
{
	HIMAGELIST himlSmall;
	SHFILEINFO sfi;
	LPEVDATA lpEVData;
	
	if(!(lpEVData = (LPEVDATA)GetProp(hWndFT , "EVData")))
		return FALSE;


	//次のようにして、イメージリストのハンドルを得る
	himlSmall = (HIMAGELIST)SHGetFileInfo((LPCSTR)lpEVData->lpofne->SystemDriveString, 
										   0,
										   &sfi, 
										   sizeof(SHFILEINFO), 
										   SHGFI_SYSICONINDEX | SHGFI_SMALLICON);

	if (himlSmall)
	{
		//リストビューにイメージリストを登録する
		TreeView_SetImageList(hWndFT, himlSmall, 0);
	}
	else{
		return	FALSE;
	}

	return TRUE;
}

//フォルダツリー用データ領域の初期化

static void InitFolderTreeData(LPFTDATA lpFTData)
{
}

//フォルダツリー用データ領域内のデータの開放

static BOOL ReleaseFolderTreeData(LPFTDATA lpFTData)
{
	return	TRUE;
}

//フォルダツリーの作成

HWND CreateFolderTree(LPFTCREATE lpFTCreate, LPEVDATA lpEVData)
{
	HWND	hWndFT;

	hWndFT = CreateWindowEx(lpFTCreate->exstyle,
							WC_TREEVIEW, "",
							lpFTCreate->style,
							lpFTCreate->rc.left,lpFTCreate->rc.top,
							lpFTCreate->rc.right-lpFTCreate->rc.left, lpFTCreate->rc.bottom-lpFTCreate->rc.top,
							lpFTCreate->hParent,
							(HMENU)IDD_FOLDERTREE, 
							(HINSTANCE)GetWindowLong(lpFTCreate->hParent, GWL_HINSTANCE), 
							NULL);

	if(!hWndFT) return NULL;

	SetProp(hWndFT,"EVData",(HANDLE)lpEVData);

	//データ領域の初期化
	InitFolderTreeData(&lpEVData->FTData);
	//システムイメージリストを使うように設定する。
	InitFolderTreeImageLists(hWndFT);
	//デスクトップをフォルダツリーに追加する。
	InsertDesktop(hWndFT,lpEVData);

	return hWndFT;
}

//フォルダツリーの破棄

void DestroyFolderTree(HWND hWndFT,LPFTDATA lpFTData)
{
	DestroyWindow(hWndFT);
	ReleaseFolderTreeData(lpFTData);
}

//アイコンの取得

static void GetNormalAndSelectedIcons(LPITEMIDLIST lpItemAll,LPTV_ITEM lptvitem)
{
	SHFILEINFO	  sfi;

	SHGetFileInfo((LPCSTR)lpItemAll,0,&sfi, sizeof(SHFILEINFO), 
				 SHGFI_PIDL | SHGFI_SYSICONINDEX | SHGFI_SMALLICON);

	lptvitem->iImage=sfi.iIcon;

	SHGetFileInfo((LPCSTR)lpItemAll,0,&sfi, sizeof(SHFILEINFO), 
				 SHGFI_PIDL | SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_OPENICON);

	lptvitem->iSelectedImage=sfi.iIcon;

	return;
}

//ツリービューにアイテムＩＤリストを追加
static HTREEITEM InsertItemIDLToFolderTree(HWND hWndFT,LPEVDATA lpEVData,
						LPITEMIDLIST lpFolderIDL,LPITEMIDLIST lpItem,
						LPSHELLFOLDER lpShellFolder,HTREEITEM hParent,HTREEITEM hPrev,LPMALLOC lpMalloc)
{
	TV_ITEM 		tvi;
	TV_INSERTSTRUCT tvins;
	HRESULT 		hr;
	LPITEMIDLIST	lpItemAll;
	LPFTITEMDATA	lpFTItemData;
	ULONG			ulAttrs;
	char			szBuff[MAX_PATH];

	lpItemAll=NULL;
	lpFTItemData=NULL;

	ulAttrs = SFGAO_CAPABILITYMASK | SFGAO_HASSUBFOLDER | SFGAO_SHARE | SFGAO_FOLDER | SFGAO_FILESYSTEM;

	//ファイル属性の取得
	lpShellFolder->GetAttributesOf(1, (LPCITEMIDLIST *)&lpItem, (PULONG)&ulAttrs);

	//フォルダか？
	if(!(ulAttrs & SFGAO_FOLDER))
		return hPrev;

	tvi.mask=TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_PARAM;
	
	//その中にフォルダがあるか？
	if(ulAttrs & SFGAO_HASSUBFOLDER){
		 tvi.cChildren=1;
		 tvi.mask |= TVIF_CHILDREN;
	}

	//フォルダ情報を格納するための領域の確保
	lpFTItemData = (LPFTITEMDATA)lpMalloc->Alloc(sizeof(FTITEMDATA));
	if (!lpFTItemData) goto Error;

	if (!Pidl_GetName(lpShellFolder, lpItem, SHGDN_NORMAL, szBuff))
		goto Error;

	lpFTItemData->ulAttribs=ulAttrs;

	tvi.pszText    = szBuff;
	tvi.cchTextMax = MAX_PATH;

	lpItemAll=ConcatPidls(lpFolderIDL, lpItem);

	lpFTItemData->lpItemIDL=CopyITEMID(lpMalloc, lpItem);

	GetNormalAndSelectedIcons(lpItemAll, &tvi);

	//共有ファイルの場合は共有アイコンを重ねる
	if (ulAttrs & SFGAO_SHARE){
		tvi.mask |= LVIF_STATE;
		tvi.stateMask = LVIS_OVERLAYMASK;
		tvi.state = INDEXTOOVERLAYMASK(1);
	}

	if(lpFolderIDL==NULL){
		lpFTItemData->lpShellFolder=lpShellFolder;
		lpShellFolder->AddRef();
		hr=0;
	}else{
		hr=lpShellFolder->BindToObject(lpItem,
									   0,
									   IID_IShellFolder,
									   (LPVOID *)&lpFTItemData->lpShellFolder);
	}

	if(!SUCCEEDED(hr)) goto Error;

	lpFTItemData->lpItemAllIDL=lpItemAll;

	tvi.lParam=(LPARAM)lpFTItemData;

	tvins.item		   = tvi;
	tvins.hInsertAfter = hPrev;
	tvins.hParent	   = hParent;

	hPrev=TreeView_InsertItem(hWndFT, &tvins);

	lpFTItemData=NULL;

Error:

	if(lpFTItemData){
		lpMalloc->Free(lpFTItemData);
		lpFTItemData=NULL;
	}

	return hPrev;
}

//デスクトップをフォルダツリーに追加

static BOOL InsertDesktop(HWND hWndFT, LPEVDATA lpEVData)
{
	LPMALLOC		lpMalloc;
	LPSHELLFOLDER	lpShellFolder;
	LPITEMIDLIST	lpDesktopIDL;
	HRESULT 		hr;

	//IMallocを取得
	//シェルインターフェースの場合のメモリ操作はこれを使う。GlobalAlloc等は使えない。
	hr=SHGetMalloc(&lpMalloc);
	if (FAILED(hr)) return FALSE;

	SHGetDesktopFolder(&lpShellFolder);
	SHGetSpecialFolderLocation(lpEVData->lpofne->hWnd,CSIDL_DESKTOP,&lpDesktopIDL);

	InsertItemIDLToFolderTree(hWndFT,lpEVData,NULL,lpDesktopIDL,lpShellFolder,TVI_ROOT,TVI_LAST,lpMalloc);

	lpShellFolder->Release();
	lpMalloc->Free(lpDesktopIDL);
	lpMalloc->Release();

	return	TRUE;
}

//フォルダをフォルダツリーに追加する
//この関数を呼び出した後、IShellFolderはReleaseし、
//lpFolderIDLを解放する。

static BOOL SetFolderIDLToFolderTree(HWND hWndFT,LPEVDATA lpEVData,
						LPITEMIDLIST lpFolderIDL,
						LPSHELLFOLDER lpShellFolder,HTREEITEM hParent)
{
	int 			iCtr;
	HTREEITEM		hPrev;
	HTREEITEM		hNext; 
	HRESULT 		hr;
	HWND			hWndParent;
	LPMALLOC		lpMalloc;
	LPITEMIDLIST	lpItem;
	LPENUMIDLIST	lpEnum;
	TV_ITEM			tvi;
	ULONG			ulFetched;
	BOOL			bHasFolder;

	hPrev = NULL;
	lpItem = NULL;
	lpEnum = NULL;

	//IMallocを取得
	//シェルインターフェースの場合のメモリ操作はこれを使う。GlobalAlloc等は使えない。
	hr=SHGetMalloc(&lpMalloc);
	if (FAILED(hr)) return FALSE;

	if(!ReleaseFolderTreeData(&lpEVData->FTData)) return FALSE;
	
	hWndParent=lpEVData->lpofne->hWnd;

	//マウスカーソルを砂時計に
	SetCapture(hWndParent);
	SetCursor(LoadCursor(NULL, IDC_WAIT));

	//ファイル列挙するためのインターフェースを取得
	hr=lpShellFolder->EnumObjects(hWndParent, 
								  SHCONTF_FOLDERS |
								  (lpEVData->lpofne->DisableArchiveShellFolder ? 0 :
								   SHCONTF_NONFOLDERS) | SHCONTF_INCLUDEHIDDEN,
								  &lpEnum);

	if (SUCCEEDED(hr)){
		iCtr = 0;

		bHasFolder=FALSE;
		//ファイルのアイテムＩＤリスト（ファイルのハンドルみたいなもの）を取得
		while (S_OK==lpEnum->Next(1,&lpItem,&ulFetched)){
			hNext=InsertItemIDLToFolderTree(hWndFT,lpEVData,lpFolderIDL,lpItem,lpShellFolder,
											hParent,hPrev,lpMalloc);
			if(hNext!=hPrev){
				bHasFolder=TRUE;
				hPrev=hNext;
			}
			lpMalloc->Free(lpItem);
		}
		
		//フォルダが１つもなかった場合　＋印を消す
		if(!bHasFolder){
			tvi.hItem=hParent;
			tvi.mask=TVIF_CHILDREN;
			tvi.cChildren=0;
			TreeView_SetItem(hWndFT, &tvi);
		}
	}

	//マウスカーソルを元に
	ReleaseCapture();
	SetCursor(LoadCursor(NULL, IDC_ARROW));

	//取得したインターフェースはちゃんと解放する。
	if (lpEnum)  lpEnum->Release();
	if (lpMalloc) lpMalloc->Release();
 
	return TRUE;
}

//比較関数

static int CALLBACK TreeViewCompareProc(LPARAM lparam1, 
								 LPARAM lparam2,
								 LPARAM lparamSort)
{
	#define lpFTItemData1	((LPFTITEMDATA)lparam1)
	#define lpFTItemData2	((LPFTITEMDATA)lparam2)

	HRESULT   hr;

	hr = ((LPSHELLFOLDER)lparamSort)->CompareIDs(0,
												 lpFTItemData1->lpItemIDL,
												 lpFTItemData2->lpItemIDL);
	
	if (FAILED(hr)){
		return 0;
	}

	return (short)SCODE_CODE(GetScode(hr));
}

//ツリービューからのメッセージを処理する

LRESULT FolderTreeNotify(HWND hWnd,WPARAM wParam,LPARAM lParam, LPEVDATA lpEVData, LPMALLOC lpMalloc)
{
	#define lpNMTV		((LPNMTREEVIEW)lParam)

	LPFTITEMDATA lpFTItemData;
	LPFTITEMDATA lpFTItemDataP;
	TV_SORTCB tvscb;
	POINT pt;
	TV_HITTESTINFO tvhti;
	TV_ITEM tvi;

	switch(lpNMTV->hdr.code){
		case NM_RCLICK:
			//カーソル位置から選択されたアイテムを探す
			GetCursorPos(&pt);
			tvhti.pt=pt;
			ScreenToClient(lpNMTV->hdr.hwndFrom, &tvhti.pt);

			if ((TreeView_HitTest(lpNMTV->hdr.hwndFrom, &tvhti))){
				//選択アイテムの情報を得る
				tvi.mask=TVIF_PARAM;
				tvi.hItem=tvhti.hItem;

				if(!TreeView_GetItem(lpNMTV->hdr.hwndFrom, &tvi)) break;

				lpFTItemData=(LPFTITEMDATA)tvi.lParam;

				//その１つ上のアイテムの情報を得る
				//親フォルダのIShellFolderが必要になったのでこうした
				//アイテム情報の中に親フォルダのIShellFolderも入れておく方がいいかもしれない
				tvi.hItem=TreeView_GetParent(lpNMTV->hdr.hwndFrom,tvi.hItem);
				if(tvi.hItem==NULL) break;

				if(!TreeView_GetItem(lpNMTV->hdr.hwndFrom, &tvi)) break;

				lpFTItemDataP=(LPFTITEMDATA)tvi.lParam;

				//メニューの実行
				DoTheMenuThing(lpEVData->lpofne->hWnd,
								lpFTItemDataP->lpShellFolder,
								&lpFTItemData->lpItemIDL, 1,
								&pt, FALSE, lpEVData->lpofne->Japanese);
			}
			break;

		case TVN_SELCHANGED:
			lpFTItemData=(LPFTITEMDATA)lpNMTV->itemNew.lParam;
			ExplorerView_ChangeTreeItem(lpNMTV->hdr.hwndFrom,lpFTItemData,
														lpNMTV->itemNew.hItem);
			break;

		case TVN_DELETEITEM:

			lpFTItemData=(LPFTITEMDATA)lpNMTV->itemOld.lParam;

			//IShellFolderを解放する
			lpFTItemData->lpShellFolder->Release();
			lpMalloc->Free(lpFTItemData->lpItemIDL);  
			lpMalloc->Free(lpFTItemData->lpItemAllIDL);  
			lpMalloc->Free(lpFTItemData);  
			break;

		case TVN_ITEMEXPANDING:

			if ((lpNMTV->itemNew.state & TVIS_EXPANDEDONCE)) break;

			lpFTItemData=(LPFTITEMDATA)lpNMTV->itemNew.lParam;

			SetFolderIDLToFolderTree(lpNMTV->hdr.hwndFrom,lpEVData,lpFTItemData->lpItemAllIDL,
									lpFTItemData->lpShellFolder,lpNMTV->itemNew.hItem);

			tvscb.hParent     = lpNMTV->itemNew.hItem;
			tvscb.lpfnCompare = TreeViewCompareProc;
			tvscb.lParam      = (LPARAM)lpFTItemData->lpShellFolder;

			TreeView_SortChildrenCB(lpNMTV->hdr.hwndFrom, &tvscb, 0);

			break;

		default:
			break;
		
	}
	return FALSE;
}

//子アイテムを列挙して、同じものを探す

static HTREEITEM FindChild(HWND hWndFT,HTREEITEM hParent,LPITEMIDLIST lpItemIDL)
{
	HRESULT			hr;
	HTREEITEM		hItem;
	TVITEM			TVItem;
	LPFTITEMDATA	lpFTParentData,lpFTItemData;

	//探すアイテムのフォルダ情報を取得
	TVItem.mask=TVIF_PARAM;
	TVItem.hItem=hParent;
	if(!TreeView_GetItem(hWndFT,&TVItem)) return NULL;
	
	lpFTParentData=(LPFTITEMDATA)TVItem.lParam;

	//探すアイテム内の子アイテムを列挙しておく
	TreeView_Expand(hWndFT,hParent,TVE_EXPAND);

	//１つ目の子アイテムを取得
	hItem=TreeView_GetChild(hWndFT,hParent);
	while(hItem!=NULL){
		//子アイテムのフォルダ情報を取得
		TVItem.mask=TVIF_PARAM;
		TVItem.hItem=hItem;
		if(TreeView_GetItem(hWndFT,&TVItem)){
			lpFTItemData=(LPFTITEMDATA)TVItem.lParam;
			//比較
			hr=lpFTParentData->lpShellFolder->CompareIDs(0,
														 lpFTItemData->lpItemIDL,
														 lpItemIDL);
			if(FAILED(hr)) break;

			if(SCODE_CODE(GetScode(hr))==0) break;
		}
		//次の子アイテムを取得
		hItem=TreeView_GetNextSibling(hWndFT,hItem);
	}

	return	hItem;
}


//指定されたItemIDLを探す

HTREEITEM FindFolderIDL(HWND hWndFT,HTREEITEM hParent,LPITEMIDLIST lpItemIDL)
{
	LPMALLOC		lpMalloc;
	HRESULT			hr;
	LPITEMIDLIST	lpItemOneID;

	hr=SHGetMalloc(&lpMalloc);
	if (FAILED(hr)) return FALSE;

	if(hParent==TVI_ROOT){
		hParent=TreeView_GetRoot(hWndFT);
	}

	while(hParent){
		if(lpItemIDL->mkid.cb==0) break;
		//アイテムＩＤを１つだけ取り出す。
		lpItemOneID=CopyITEMID(lpMalloc,lpItemIDL);
		//アイテムの中を探す、あったらそれを親としてさらに探し続ける。
		hParent=FindChild(hWndFT,hParent,lpItemOneID);
		lpMalloc->Free(lpItemOneID);
		//次のアイテムＩＤに移動する。
		lpItemIDL=GetNextIDL(lpItemIDL);
	}
	
	lpMalloc->Release();

	return	hParent;
}
