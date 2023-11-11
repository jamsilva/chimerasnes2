#define STRICT
#include <windows.h>
#include <shlobj.h>
#include <commctrl.h>
#include "explorer.h"
#include "exview.h"
#include "cntmenu.h"
#include "fileview.h"
#include "pidl.h"
#include "common.h"

static BOOL ofne_Japanese;
static char TypeString[256];

//システムイメージリストの登録

static BOOL InitFileViewImageLists(HWND hWndFV)
{
	HIMAGELIST himlSmall;
	HIMAGELIST himlLarge;
	SHFILEINFO sfi;
	LPEVDATA lpEVData;
	
	if(!(lpEVData = (LPEVDATA)GetProp(hWndFV , "EVData")))
		return FALSE;

	//次のようにして、イメージリストのハンドルを得る
	himlSmall = (HIMAGELIST)SHGetFileInfo((LPCSTR)lpEVData->lpofne->SystemDriveString,
										  0,
										  &sfi, 
										  sizeof(SHFILEINFO), 
										  SHGFI_SYSICONINDEX | SHGFI_SMALLICON);

	himlLarge = (HIMAGELIST)SHGetFileInfo((LPCSTR)lpEVData->lpofne->SystemDriveString,
										  0,
										  &sfi, 
										  sizeof(SHFILEINFO), 
										  SHGFI_SYSICONINDEX | SHGFI_LARGEICON);

	if (himlSmall && himlLarge)
		{
			//リストビューにイメージリストを登録する
			ListView_SetImageList(hWndFV, himlSmall, LVSIL_SMALL);
			ListView_SetImageList(hWndFV, himlLarge, LVSIL_NORMAL);
		}
	else{
		return	FALSE;
	}

	return TRUE;
}

//ファイルビュー用データ領域の初期化

static void InitFileViewData(LPFVDATA lpFVData)
{
	//フォルダのアイテムＩＤリストのアドレス
	lpFVData->lpItemIDL=NULL;
	//フォルダのインターフェースのアドレス
	lpFVData->lpShellFolder=NULL;
	//ソート条件
	lpFVData->Sort=-1;
}

//ファイルビュー用データ領域内のデータの開放

static BOOL ReleaseFileViewData(LPFVDATA lpFVData)
{
	LPMALLOC		lpMalloc;
	HRESULT 		hr;

	//IMallocを取得
	//シェルインターフェースの場合のメモリ操作はこれを使う。GlobalAlloc等は使えない。
	hr=SHGetMalloc(&lpMalloc);
	if (FAILED(hr)) return FALSE;

	if(lpFVData){
		if(lpFVData->lpShellFolder){
			lpFVData->lpShellFolder->Release();
			lpFVData->lpShellFolder=NULL;
		}
		if(lpFVData->lpItemIDL){
			lpMalloc->Free(lpFVData->lpItemIDL);
			lpFVData->lpItemIDL=NULL;
		}
	}
	lpMalloc->Release();
	
	return	TRUE;
}

static BOOL FileExtensionFilter(LPFVITEMDATA lpFVItemData, HWND hFileView)
{
	static char path_buffer[1025];
	static char drive[_MAX_DRIVE + 1];
	static char dir[_MAX_DIR + 1];
	static char fname[_MAX_FNAME + 1];
	static char ext[_MAX_EXT + 1];
	LPEVDATA lpEVData;
	LPCSTR *filterstring;
	
	if(!(lpEVData = (LPEVDATA)GetProp(hFileView , "EVData")))
		return FALSE;

	if(!Pidl_GetName(lpFVItemData->lpFVData->lpShellFolder,lpFVItemData->lpItemIDL,SHGDN_FORPARSING, path_buffer)) {
		return FALSE;
	}

	_splitpath(path_buffer, drive, dir, fname, ext);

	for(filterstring = lpEVData->lpofne->FilterStrings; *filterstring; filterstring++) {
		if(!lstrcmpi(ext, *filterstring))
			return TRUE;
	}

	return FALSE;
}

//ファイルビューの作成

HWND CreateFileView(LPFVCREATE lpFVCreate, LPEVDATA lpEVData)
{
	HWND		hWndFV;
    LV_COLUMN	lvcol;
	int			width;

	ofne_Japanese = lpEVData->lpofne->Japanese;
	lstrcpy(TypeString, lpEVData->lpofne->Japanese ? "種類" : "Types");
	if(lpEVData->lpofne->FilterOn) {
		lstrcat(TypeString, " (");
		lstrcat(TypeString, lpEVData->lpofne->FilterTitle);
		lstrcat(TypeString, ")");
	}
	else {
		lstrcat(TypeString, lpEVData->lpofne->Japanese ? " (全てのファイル)" : " (All Files)");
	}

	//リストビューを作る
	//LVS_SHAREIMAGELISTSスタイルをつける以外は普通
	hWndFV = CreateWindowEx(lpFVCreate->exstyle,
							WC_LISTVIEW, "",
							lpFVCreate->style,
							lpFVCreate->rc.left,lpFVCreate->rc.top,
							lpFVCreate->rc.right-lpFVCreate->rc.left, lpFVCreate->rc.bottom-lpFVCreate->rc.top,
							lpFVCreate->hParent,
							(HMENU)IDD_FILEVIEW, 
							(HINSTANCE)GetWindowLong(lpFVCreate->hParent, GWL_HINSTANCE), 
							NULL);

	if(!hWndFV) return NULL;

	SetProp(hWndFV,"EVData",(HANDLE)lpEVData);

	width=lpFVCreate->rc.right-lpFVCreate->rc.left;

	//リストビューに、名前、サイズ、種類、更新日時の項目を追加
	lvcol.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvcol.fmt = LVCFMT_LEFT;
	lvcol.cx = lpFVCreate->width_name;
	lvcol.pszText = (CHAR *)(ofne_Japanese ? "名前" : "Name");
	lvcol.iSubItem = 0;
	ListView_InsertColumn(hWndFV, 0, &lvcol);

	lvcol.fmt = LVCFMT_RIGHT;
	lvcol.cx = lpFVCreate->width_size;
	lvcol.pszText = (CHAR *)(ofne_Japanese ? "サイズ" : "Size");
	lvcol.iSubItem = 1;
	ListView_InsertColumn(hWndFV, 1, &lvcol);

	lvcol.fmt = LVCFMT_LEFT;
	lvcol.cx = lpFVCreate->width_type;
	lvcol.pszText = (LPTSTR)TypeString;
	lvcol.iSubItem = 2;
	ListView_InsertColumn(hWndFV, 2, &lvcol);

	lvcol.fmt = LVCFMT_LEFT;
	lvcol.cx = lpFVCreate->width_time;
	lvcol.pszText = (CHAR *)(ofne_Japanese ? "更新日時" : "File Time");
	lvcol.iSubItem = 3;
	ListView_InsertColumn(hWndFV, 3, &lvcol);

	//データ領域の初期化
	InitFileViewData(&lpEVData->FVData);
	//システムイメージリストを使うように設定する。
	InitFileViewImageLists(hWndFV);

	return hWndFV;
}

//ファイルビューの破棄

void DestroyFileView(HWND hWndFV,LPFVDATA lpFVData)
{
	DestroyWindow(hWndFV);
	ReleaseFileViewData(lpFVData);
}

//アイテムＩＤリストからWIN32_FIND_DATAを得る

static BOOL GetWFDFromIDList(LPSHELLFOLDER lpShellFolder,LPITEMIDLIST lpItemIDL,
							 ULONG ulAttribs,WIN32_FIND_DATA *wfd)
{
	HANDLE	hFind;
	char	path[MAX_PATH];

	if((ulAttribs & (SFGAO_FILESYSTEM | SFGAO_CAPABILITYMASK))!=(SFGAO_FILESYSTEM | SFGAO_CAPABILITYMASK))
		return FALSE;
	Pidl_GetName(lpShellFolder,lpItemIDL,SHGDN_FORPARSING,path);
	hFind=FindFirstFile(path,wfd);
	if(hFind==INVALID_HANDLE_VALUE)
		return FALSE;
	FindClose(hFind);

	return TRUE;
}

//ファイルの種類名を得る
static BOOL GetFVTypeName(LPFVITEMDATA lpFVItemData,LPSTR TypeName)

{
	if(lpFVItemData->ulAttribs & SFGAO_FILESYSTEM){
		return	GetTypeName(lpFVItemData->lpFVData->lpItemIDL,lpFVItemData->lpItemIDL,TypeName);
	}else{
		lstrcpy(TypeName, ofne_Japanese ? "システムフォルダ" : "System Folder");
		return	TRUE;
	}
	return	TRUE;
}

//ソート用比較関数

static int CALLBACK ListViewCompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
#define	lpFVItemData1	((LPFVITEMDATA)lParam1)
#define	lpFVItemData2	((LPFVITEMDATA)lParam2)
#define	NORMFILEFLG	(SFGAO_CANCOPY|SFGAO_CANMOVE|SFGAO_CANLINK|			\
					 SFGAO_CANRENAME|SFGAO_CANDELETE|SFGAO_HASPROPSHEET)
#define	DRIVEFLG	(SFGAO_CANLINK|				\
					 SFGAO_HASPROPSHEET)

	LPSHELLFOLDER	lpShellFolder;
	HRESULT			hr;
	WIN32_FIND_DATA	wfd1,wfd2;
	char			TypeName1[MAX_PATH],TypeName2[MAX_PATH];
	int				Size1,Size2;
	int				Ret;

	if(lParamSort==SN_NONE) return -1;

	Ret=0;
	if(lpFVItemData1->ulAttribs & SFGAO_FOLDER) Ret-=10;
	switch(lpFVItemData1->ulAttribs & NORMFILEFLG){
	case NORMFILEFLG:	//普通のファイル	優先順位　３（低）
		break;
	case DRIVEFLG:		//ドライブ			優先順位　１（高）
		Ret-=30;
		break;
	default:			//その他			優先順位　２（中）
		Ret-=20;
		break;
	}
	if(lpFVItemData2->ulAttribs & SFGAO_FOLDER) Ret+=10;
	switch(lpFVItemData2->ulAttribs & NORMFILEFLG){
	case NORMFILEFLG:	//普通のファイル	優先順位　３（低）
		break;
	case DRIVEFLG:		//ドライブ			優先順位　１（高）
		Ret+=30;
		break;
	default:			//その他			優先順位　２（中）
		Ret+=20;
		break;
	}

	lpShellFolder=lpFVItemData1->lpFVData->lpShellFolder;
	if(Ret==0){
		switch(lParamSort & ~SF_REVERSE){
		case SN_NAME:
			Ret=0;
			break;
		case SN_SIZE:
			if(GetWFDFromIDList(lpShellFolder,lpFVItemData1->lpItemIDL,
								lpFVItemData1->ulAttribs,&wfd1)==FALSE) break;
			if(GetWFDFromIDList(lpShellFolder,lpFVItemData2->lpItemIDL,
								lpFVItemData2->ulAttribs,&wfd2)==FALSE) break;
			Size1=(wfd1.nFileSizeHigh << 16)+wfd1.nFileSizeLow;
			Size2=(wfd2.nFileSizeHigh << 16)+wfd2.nFileSizeLow;
			if(Size1<Size2) Ret=-1;
			else if(Size1>Size2) Ret= 1;
			else Ret=0;
			break;
		case SN_TYPE:
			GetFVTypeName(lpFVItemData1,TypeName1);
			GetFVTypeName(lpFVItemData2,TypeName2);

			Ret=lstrcmp(TypeName1,TypeName2);
			break;
		case SN_TIME:
			if(GetWFDFromIDList(lpShellFolder,lpFVItemData1->lpItemIDL,
								lpFVItemData1->ulAttribs,&wfd1)==FALSE) break;
			if(GetWFDFromIDList(lpShellFolder,lpFVItemData2->lpItemIDL,
								lpFVItemData2->ulAttribs,&wfd2)==FALSE) break;
			Ret=CompareFileTime(&wfd2.ftLastWriteTime,&wfd1.ftLastWriteTime);
			break;
		}
		if(Ret==0){
			hr = lpShellFolder->CompareIDs(0,
										   lpFVItemData1->lpItemIDL,
										   lpFVItemData2->lpItemIDL);

			if (SUCCEEDED(hr)){
				Ret=(short)SCODE_CODE(GetScode(hr));
			}
		}
		if(!(lParamSort & SF_REVERSE)) Ret=-Ret;
	}

	return	Ret;
}

//ファイルのソート

static void FileView_SortItem(HWND hWndFV,LPFVDATA lpFVData,int Sort)
{
	ListView_SortItems(hWndFV,&ListViewCompareFunc,Sort);
	lpFVData->Sort=Sort;
}

//ファイルをファイルビューに追加する
//この関数を呼び出した後、IShellFolderはReleaseし、
//lpFolderIDLを解放する（仕様変更）

BOOL SetFolderIDLToFileView(HWND hWndFV,LPEVDATA lpEVData,
							LPITEMIDLIST lpFolderIDL,
							LPSHELLFOLDER lpShellFolder)
{
	int 			iCtr;
	LV_ITEM 		LVItem;
	HRESULT 		hr;
	HWND			hWndParent;
	LPMALLOC		lpMalloc;
	LPITEMIDLIST	lpItem=NULL;
	LPENUMIDLIST	lpEnum=NULL;
	LPFVITEMDATA	lpFVItemData;
	ULONG			ulFetched, ulAttrs;
	BOOL			Error;

	LVItem.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;

	//IMallocを取得
	//シェルインターフェースの場合のメモリ操作はこれを使う。GlobalAlloc等は使えない。
	hr=SHGetMalloc(&lpMalloc);
	if (FAILED(hr)) return FALSE;

	ShowWindow(hWndFV, SW_HIDE);
	
	ListView_DeleteAllItems(hWndFV);
	if(!ReleaseFileViewData(&lpEVData->FVData)) {
		ShowWindow(hWndFV, SW_SHOW);
		return FALSE;
	}

	hWndParent=lpEVData->lpofne->hWnd;

	//マウスカーソルを砂時計に
	SetCapture(hWndParent);
	SetCursor(LoadCursor(NULL, IDC_WAIT));

	Error=TRUE;

	//リストビューのデータ領域に表示したフォルダのIShellFolderのアドレスを保存しておく
	lpEVData->FVData.lpShellFolder=lpShellFolder;
	lpShellFolder->AddRef();
	//リストビューのデータ領域に表示したフォルダのアイテムＩＤリストを保存しておく
	if(lpFolderIDL)
		lpEVData->FVData.lpItemIDL=CopyITEMIDL(lpMalloc,lpFolderIDL);


	//ファイル列挙するためのインターフェースを取得
	hr=lpShellFolder->EnumObjects(hWndParent, 
								  SHCONTF_FOLDERS | SHCONTF_NONFOLDERS | SHCONTF_INCLUDEHIDDEN,
								  &lpEnum);

	if (SUCCEEDED(hr)){
		iCtr = 0;

		//ファイルのアイテムＩＤリスト（ファイルのハンドルみたいなもの）を取得
		while (S_OK==lpEnum->Next(1,&lpItem,&ulFetched)){

			//ファイル情報を格納するための領域の確保
			lpFVItemData = (LPFVITEMDATA)lpMalloc->Alloc(sizeof(FVITEMDATA));
			if (!lpFVItemData) goto Done;

			ulAttrs=SFGAO_CAPABILITYMASK | SFGAO_GHOSTED | SFGAO_LINK |
				SFGAO_SHARE | SFGAO_FOLDER | SFGAO_FILESYSTEM | SFGAO_HASSUBFOLDER;
			//ulAttrs=0xffffffff;

			lpFVItemData->lpFVData=&lpEVData->FVData;
			//ファイル属性の取得
			lpShellFolder->GetAttributesOf(1, (LPCITEMIDLIST *)&lpItem, &ulAttrs);
			lpFVItemData->ulAttribs=ulAttrs;
			//ファイルのアイテムＩＤリストをコピー
			lpFVItemData->lpItemIDL=CopyITEMID(lpMalloc, lpItem);

			//シェルフォルダーインターフェースの使用中カウントを増やす
			lpShellFolder->AddRef();

			//拡張子フィルター
			if(lpEVData->lpofne->FilterOn &&
			   lpEVData->lpofne->FilterStrings &&
			   !(lpFVItemData->ulAttribs & SFGAO_FOLDER) &&
			   !FileExtensionFilter(lpFVItemData, hWndFV)) {
				//アイテムＩＤリストを解放
				//メモリの後始末を、忘れないようにする
				lpMalloc->Free(lpItem);
				lpItem=NULL;
				continue;
			}

			//リストビューへアイテムの挿入
			//アイテムメ名とアイコンはここでは設定しない
			//そうすると必要になるまで、それらを調べる必要がなくなるので、表示が速くなる。
			LVItem.iItem	   = iCtr++;
			LVItem.iSubItem    = 0;
			LVItem.pszText	   = LPSTR_TEXTCALLBACK;
			LVItem.cchTextMax  = MAX_PATH;
			LVItem.iImage	   = I_IMAGECALLBACK;
			LVItem.lParam	   = (LPARAM)lpFVItemData;

			hr=ListView_InsertItem(hWndFV, &LVItem);

			//アイテムＩＤリストを解放
			//メモリの後始末を、忘れないようにする
			lpMalloc->Free(lpItem);
			lpItem=NULL;

			if(hr==-1) goto Done;
		}
	}
	Error=FALSE;


 Done:

	//ソート
	FileView_SortItem(hWndFV,&lpEVData->FVData,lpEVData->FVData.Sort);

	//マウスカーソルを元に
	ReleaseCapture();
	SetCursor(LoadCursor(NULL, IDC_ARROW));

	//取得したインターフェースはちゃんと解放する。
	if (lpItem)  lpMalloc->Free(lpItem);
	if (lpEnum)  lpEnum->Release();
	if (lpMalloc) lpMalloc->Release();
 
	if(ListView_GetItemCount(hWndFV))
		ListView_SetItemState(hWndFV, 0, LVIS_FOCUSED, LVIS_FOCUSED);
	ShowWindow(hWndFV, SW_SHOW);
	return !Error;
}

/* ファイルビューの更新 */
static BOOL RefreshFileView(LPEVDATA lpEVData)
{
	return SetFolderIDLToFileView(lpEVData->hFileView, lpEVData, NULL, lpEVData->FVData.lpShellFolder);
}

//システム用の日時を文字列にする

static void TimeToString(FILETIME *FileTime,char *buf)
{
	FILETIME ft;
	SYSTEMTIME stWrite;

	FileTimeToLocalFileTime(FileTime, &ft);
	FileTimeToSystemTime(&ft, &stWrite);

	wsprintf(buf,"%04d/%02d/%02d %02d:%02d",
			 stWrite.wYear, stWrite.wMonth, stWrite.wDay,
			 stWrite.wHour, stWrite.wMinute);
}

//サイズを文字列にする

static void SizeToString(DWORD High,DWORD Low,char *buf)
{
	wsprintf(buf,"%dKB",((High << 6) +((Low +1023) >>10)));
}

#if 0
//ビュースタイルの変更
static void FileView_ChangeView(HWND hWndFV, DWORD dwView)
{
    DWORD dwStyle;

	dwStyle=GetWindowLong(hWndFV, GWL_STYLE);

    if ((dwStyle & LVS_TYPEMASK) != dwView){
		SetWindowLong(hWndFV, GWL_STYLE, (dwStyle & ~LVS_TYPEMASK) | dwView);
	}
}
#endif

#if 0
//ビュースタイルの変更（アイコン大->アイコン小->リスト->詳細）
static void FileView_ToggleView(HWND hWndFV)
{
    DWORD dwStyle,dwView;

	dwStyle=GetWindowLong(hWndFV, GWL_STYLE);

	switch(dwStyle & LVS_TYPEMASK){
	case LVS_ICON:
		dwView=LVS_SMALLICON;
		break;
	case LVS_SMALLICON:
		dwView=LVS_LIST;
		break;
	case LVS_LIST:
		dwView=LVS_REPORT;
		break;
	case LVS_REPORT:
		dwView=LVS_ICON;
		break;

	default:
		dwView=LVS_ICON;
		break;
	}

	SetWindowLong(hWndFV, GWL_STYLE, (dwStyle & ~LVS_TYPEMASK) | dwView);
}
#endif

BOOL FileView_GetFilename(LPFVITEMDATA lpFVItemData, HWND hFileView)
{
	char path_buffer[1025];
	char drive[_MAX_DRIVE + 1];
	char dir[_MAX_DIR + 1];
	char fname[_MAX_FNAME + 1];
	char ext[_MAX_EXT + 1];
	BOOL retresult;
	LPEVDATA lpEVData;
	
	if(!(lpEVData = (LPEVDATA)GetProp(hFileView , "EVData")))
		return FALSE;

	//シェルでアーカイブファイルをフォルダ扱いするか？
	if(!lpEVData->lpofne->DisableArchiveShellFolder && (lpFVItemData->ulAttribs & SFGAO_FOLDER))
		return FALSE;

	retresult = Pidl_GetName(lpFVItemData->lpFVData->lpShellFolder,lpFVItemData->lpItemIDL,SHGDN_FORPARSING, path_buffer);
	if(!retresult || lstrlen(path_buffer) >= (int)(lpEVData->lpofne->nMaxFile) || (GetFileAttributes(path_buffer) & FILE_ATTRIBUTE_DIRECTORY)) {
		retresult = FALSE;
	}
	else if(lpEVData->lpofne->lpstrFile) {
		lstrcpy(lpEVData->lpofne->lpstrFile, path_buffer);
		_splitpath( path_buffer, drive, dir, fname, ext );
		if(lpEVData->lpofne->lpstrFileTitle && (lstrlen(fname) + lstrlen(ext)) < (int)(lpEVData->lpofne->nMaxFileTitle)) {
			lstrcpy(lpEVData->lpofne->lpstrFileTitle, fname);
			lstrcat(lpEVData->lpofne->lpstrFileTitle, ext);
		}
	}
	return retresult;
}

static BOOL FileView_IsFile(LPFVITEMDATA lpFVItemData, HWND hFileView)
{
	char path_buffer[1025];
	LPEVDATA lpEVData;
	
	if(!(lpEVData = (LPEVDATA)GetProp(hFileView , "EVData")))
		return FALSE;

	//シェルでアーカイブファイルをフォルダ扱いするか？
	if(!lpEVData->lpofne->DisableArchiveShellFolder && (lpFVItemData->ulAttribs & SFGAO_FOLDER))
		return FALSE;

	if(!Pidl_GetName(lpFVItemData->lpFVData->lpShellFolder,lpFVItemData->lpItemIDL,SHGDN_FORPARSING, path_buffer) ||
	   (GetFileAttributes(path_buffer) & FILE_ATTRIBUTE_DIRECTORY))
		return FALSE;
	return TRUE;
}

//リストビューからのメッセージを処理する
LRESULT FileViewNotify(HWND hWnd,WPARAM wParam,LPARAM lParam, LPEVDATA lpEVData,LPMALLOC lpMalloc)
{
#define lpNMLV		((LPNM_LISTVIEW)lParam)
#define lpNMLVDISP	((NMLVDISPINFO*)lParam)

	HTREEITEM hTreeItem;
	HWND hTreeView;
	LV_ITEM LVItem;
	LPFVITEMDATA lpFVItemData;
	WIN32_FIND_DATA wfd;
	LV_HITTESTINFO lvhti;
	POINT pt;
	int Sort;
	int num;
	LPITEMIDLIST *lpIDLArray, *p;
	BOOL NeedSelectMenu;
	LV_COLUMN lvcol;

	switch(lpNMLV->hdr.code){
	case NM_DBLCLK:
		//カーソル位置から選択されたアイテムを探す
		GetCursorPos((LPPOINT)&pt);
		lvhti.pt=pt;
		ScreenToClient(lpNMLV->hdr.hwndFrom, &lvhti.pt);
		ListView_HitTest(lpNMLV->hdr.hwndFrom, &lvhti);
		if (lvhti.flags & LVHT_ONITEM){
			LVItem.mask = LVIF_PARAM;
			LVItem.iItem = lvhti.iItem;
			LVItem.iSubItem = 0;

			if (!ListView_GetItem(lpNMLV->hdr.hwndFrom, &LVItem)) break;
			PostMessage(lpEVData->lpofne->hWnd, WM_COMMAND, IDOK, 0);
		}
		break;

	case NM_RCLICK:
		//選択されているファイル数を取得する
		num=ListView_GetSelectedCount(lpNMLV->hdr.hwndFrom);
		//１つでも選択されていたら
		if(num){
			//アイテムＩＤリスト配列用のメモリ確保
			lpIDLArray=(LPITEMIDLIST*)lpMalloc->Alloc(sizeof(LPITEMIDLIST)*num);
			if(lpIDLArray){
				p=lpIDLArray;
				LVItem.mask = LVIF_PARAM;
				LVItem.iSubItem = 0;
				LVItem.iItem=-1;
				lpFVItemData=NULL;
				NeedSelectMenu = FALSE;
				//選択アイテムを順次列挙してアイテムＩＤリストの配列を作る
				while((LVItem.iItem=ListView_GetNextItem(lpNMLV->hdr.hwndFrom,
														 LVItem.iItem, LVNI_ALL | LVNI_SELECTED))!=-1){
					if(ListView_GetItem(lpNMLV->hdr.hwndFrom, &LVItem)){
						lpFVItemData=(LPFVITEMDATA)LVItem.lParam;
						if(ListView_GetItemState(lpNMLV->hdr.hwndFrom, LVItem.iItem, LVIS_FOCUSED) &&
						   FileView_IsFile(lpFVItemData, lpNMLV->hdr.hwndFrom))
							NeedSelectMenu = TRUE;
						*p++=lpFVItemData->lpItemIDL;
					}
				}
				if(lpFVItemData){
					GetCursorPos((LPPOINT)&pt);
					//メニューの実行
					DoTheMenuThing(lpEVData->lpofne->hWnd,
								   lpFVItemData->lpFVData->lpShellFolder,
								   lpIDLArray, num,
								   &pt, NeedSelectMenu, lpEVData->lpofne->Japanese);
				}
				lpMalloc->Free(lpIDLArray);
			}
		}
		break;

	case LVN_COLUMNCLICK:
		if(lpNMLV->iSubItem == 2) {
			lpEVData->lpofne->FilterOn = !lpEVData->lpofne->FilterOn;
			lstrcpy(TypeString, lpEVData->lpofne->Japanese ? "種類" : "Types");
			if(lpEVData->lpofne->FilterOn) {
				lstrcat(TypeString, " (");
				lstrcat(TypeString, lpEVData->lpofne->FilterTitle);
				lstrcat(TypeString, ")");
			}
			else {
				lstrcat(TypeString, lpEVData->lpofne->Japanese ? " (全て)" : " (All Files)");
			}
			lvcol.mask = LVCF_TEXT;
			lvcol.pszText = TypeString;
			ListView_SetColumn(lpNMLV->hdr.hwndFrom, 2, &lvcol);
			/* ファイルビュー更新 */
			RefreshFileView(lpEVData);
		}
		else {
			Sort=lpNMLV->iSubItem;
			if(lpEVData->FVData.Sort==Sort) Sort^=SF_REVERSE;	//昇順／降順入れ替え
			FileView_SortItem(lpNMLV->hdr.hwndFrom,&lpEVData->FVData,Sort);
		}
		break;

	case LVN_KEYDOWN:
		if((((LV_KEYDOWN *)lParam)->wVKey) == VK_BACK) {
			hTreeView = GetDlgItem(hWnd, IDD_FOLDERTREE);
			hTreeItem = TreeView_GetSelection(hTreeView);
			if(hTreeItem && (hTreeItem = TreeView_GetParent(hTreeView, hTreeItem))) {
				TreeView_SelectItem(hTreeView, hTreeItem);
			}
		}
		break;


	case LVN_DELETEITEM:

		LVItem.mask = LVIF_PARAM;
		LVItem.iItem = lpNMLV->iItem;
		LVItem.iSubItem = 0;

		if (!ListView_GetItem(lpNMLV->hdr.hwndFrom, &LVItem)) break;
		lpFVItemData=(LPFVITEMDATA)LVItem.lParam;

		//IShellFolderを解放する
		lpEVData->FVData.lpShellFolder->Release();
		lpMalloc->Free(lpFVItemData->lpItemIDL);  
		lpMalloc->Free(lpFVItemData);
		break;

	case LVN_GETDISPINFO:


		lpFVItemData = (LPFVITEMDATA)lpNMLVDISP->item.lParam;

		if (lpNMLVDISP->item.mask & LVIF_IMAGE){
			lpNMLVDISP->item.iImage=Pidl_GetIcon(lpFVItemData->lpFVData->lpItemIDL, lpFVItemData->lpItemIDL,
												 SHGFI_PIDL | 
												 SHGFI_SYSICONINDEX | 
												 SHGFI_SMALLICON);

			lpNMLVDISP->item.stateMask = 0;
			lpNMLVDISP->item.state = 0;

			//ショートカットファイルの場合はショートカットアイコンを重ねる
			if (lpFVItemData->ulAttribs & SFGAO_LINK){
				lpNMLVDISP->item.mask |= LVIF_STATE;
				lpNMLVDISP->item.stateMask = LVIS_OVERLAYMASK;
				lpNMLVDISP->item.state = INDEXTOOVERLAYMASK(2);
			}

			//共有ファイルの場合は共有アイコンを重ねる
			if (lpFVItemData->ulAttribs & SFGAO_SHARE){
				lpNMLVDISP->item.mask |= LVIF_STATE;
				lpNMLVDISP->item.stateMask = LVIS_OVERLAYMASK;
				lpNMLVDISP->item.state = INDEXTOOVERLAYMASK(1);
			}

			//隠しファイルの場合は薄くする
			if (lpFVItemData->ulAttribs & SFGAO_GHOSTED){
				lpNMLVDISP->item.mask |= LVIF_STATE;
				lpNMLVDISP->item.stateMask |= LVIS_CUT;
				lpNMLVDISP->item.state |= LVIS_CUT;
			}

		}

		if (lpNMLVDISP->item.mask & LVIF_TEXT){
			switch(lpNMLVDISP->item.iSubItem){
			case 0:
				Pidl_GetName(lpFVItemData->lpFVData->lpShellFolder,lpFVItemData->lpItemIDL, SHGDN_NORMAL,
							 lpNMLVDISP->item.pszText);
				break;
			case 1:
				if(lpFVItemData->ulAttribs & SFGAO_FOLDER) break;
				if(GetWFDFromIDList(lpFVItemData->lpFVData->lpShellFolder,lpFVItemData->lpItemIDL,
									lpFVItemData->ulAttribs,&wfd)==FALSE) break;
				SizeToString(wfd.nFileSizeHigh,wfd.nFileSizeLow,lpNMLVDISP->item.pszText);
				//						wsprintf(lpNMLVDISP->item.pszText,"%x",lpFVItemData->ulAttribs);
				break;
			case 2:
				GetFVTypeName(lpFVItemData,lpNMLVDISP->item.pszText);
				break;
			case 3:
				if(GetWFDFromIDList(lpFVItemData->lpFVData->lpShellFolder,lpFVItemData->lpItemIDL,
									lpFVItemData->ulAttribs,&wfd)==FALSE) break;
				TimeToString(&(wfd.ftLastWriteTime),lpNMLVDISP->item.pszText);
				break;
					
			default:
				break;
			}
		}
		break;

	default:
		break;
	}

	return FALSE;
}
