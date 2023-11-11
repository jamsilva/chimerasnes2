/*-------------------------------------------------------------------*
	Split.c   簡易分割バーライブラリ   2000/8/15     空白＠みらい


	公開関数

		BOOL RegisterSplitBar(HINSTANCE hInst)

			引数  
	
				HINSTANCE	hInst		WinMainで取得するインスタンスハンドルを渡してください

			説明

				分割バーウインドウの登録と初期化を行います。分割バーを使用する場合は
				必ずこの関数を呼ぶ必要があります


			例(WinMain内)

				int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPreInst, LPSTR lpszCmdLine, int nCmdShow)
			    {
				                                 ・
												 ・
						(分割バーの初期化)
						if(!RegisterSplitBar(hInstance)) return FALSE;
						                         ・
												 ・
				}





		HWND CreateSplitBar(HWND parent,int type, int pos)

			引数
			
				HWND	parent		親となるウインドウを指定します。この指定がないと分割バーは作られません。
				int		type		分割バーのタイプを指定します。種類は後述。
				int		pos			分割バーの初期の位置を指定します。

			説明

				分割バーウインドウを作ります。分割バーの種類は
				
				SPT_HORIZONTAL			縦分割
				SPT_VERTICAL			横分割
				SPT_STATIC_VERTICAL		静的縦分割
				SPT_STATIC_HORIZONTAL	静的横分割

				の4つで、静的縦分割および静的横分割とはマウス操作によって
				分割バーの位置を変更できないことを表しています。
				静的分割でバーを移動するには分割バーウインドウにSendMessageで
				メッセージを送信する必要があります。

			例(プロシージャ内)

				case WM_CREATE:  (親ウインドウが作成された)
					(分割バーウインドウをつくる)
					barwnd = CreateSplitBar(hWnd, SPT_VERTICAL, 200);
					(左側のウインドウ)
					edit1 = CreateWindow("EDIT", "テスト2", WS_BORDER | WS_CHILD | WS_VISIBLE | ES_MULTILINE, 0, 0, 0, 0, hWnd, NULL, NULL, 0);
					(右側のウインドウ)
					edit2 = CreateWindow("EDIT", "テスト3", WS_BORDER | WS_CHILD | WS_VISIBLE | ES_MULTILINE, 0, 0, 0, 0, hWnd, NULL, NULL, 0);
					break;




		void SetSplitWindowPos(HWND split, HWND twnd, HWND bwnd, UINT msg)

			引数

				HWND	split		分割バーウインドウのハンドルを指定します
				HWND	twnd		左側(縦分割の場合)、上側(横分割の場合)のウインドウを指定します
				HWND	bwnd		右側(縦分割の場合)、下側(横分割の場合)のウインドウを指定します
				UINT	msg			ウインドウメッセージを指定します

			説明

				現在の分割バーの位置にあわせて各ウインドウのサイズを変更します
				WM_SIZE(ウインドウのサイズが変更された)、または分割バーが移動した場合などに
				使います。

			例(プロシージャ内)

				case WM_SIZE:    (ウインドウのサイズが変更された)
				case SPL_MOVE:   (分割バーが移動した)
					(ウインドウ位置の変更)
					SetSplitWindowPos(barwnd, edit1, edit2, msg);
					break;



	メッセージ

		送信メッセージ

			SPL_GETPOS		分割バーの位置を取得できます
			SPL_SETPOS		分割バーの位置を設定します
			SPL_SIZE		親ウインドウにWM_SIZEメッセージが発生したことを知らせるために使います
			SPL_GETTYPE		分割バーの種類を取得できます

		受信メッセージ

			SPL_MOVE		分割バーが移動した場合に親ウインドウに送られるメッセージです


 *-------------------------------------------------------------------*/

/*-----------------------*
       インクルード
 *-----------------------*/

#define STRICT
#include <windows.h>
#include "split.h"


/*-----------------------*
       プロトタイプ
 *-----------------------*/

/*分割バーのプロシージャー*/
static LRESULT CALLBACK VSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
static LRESULT CALLBACK HSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
static LRESULT CALLBACK VStaticSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
static LRESULT CALLBACK HStaticSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
static BOOL (*GetClientRectForSplitBar)(HWND hWnd, LPRECT lprc);

/*-----------------------*
      グローバル変数
 *-----------------------*/
static HINSTANCE splitinst = NULL;   /* インスタンス */ 
static OSVERSIONINFO osVersionInfo;  /* OSのバージョンの取得するための構造体 */
static HCURSOR VSplitCursor, HSplitCursor, StaticSplitCursor; /* カーソル */
static WORD grayPattern[8]; /* ブラシパターン */
static unsigned char NoFrameLength;

/*-----------------------*
           初期化
 *-----------------------*/

/* 分割バーウインドウの登録 */
BOOL RegisterSplitBar(HINSTANCE hInst, BOOL (*GetClientRectProc)(HWND hWnd, LPRECT lprc))
{
	static BOOL SplitBarRegistered = FALSE;
	int i;
	WNDCLASSEX vwc, hwc, vswc, hswc;

	GetClientRectForSplitBar = GetClientRectProc;

	if(SplitBarRegistered)
		return TRUE;

	/* 縦分割バー */
    vwc.cbSize = sizeof(WNDCLASSEX);
    vwc.style = CS_HREDRAW | CS_VREDRAW;
    vwc.lpfnWndProc = VSplitProc;
    vwc.cbClsExtra = 0;
    vwc.cbWndExtra = 0;
    vwc.hInstance = hInst;
    vwc.hIcon = NULL;
    vwc.hCursor = NULL;
    vwc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    vwc.lpszMenuName = NULL;
    vwc.lpszClassName = (LPCSTR)"VSplitbar";
    vwc.hIconSm = NULL;
    if(!RegisterClassEx(&vwc)) return FALSE;

	/* 横分割バー */
    hwc.cbSize = sizeof(WNDCLASSEX);
    hwc.style = CS_HREDRAW | CS_VREDRAW;
    hwc.lpfnWndProc = HSplitProc;
    hwc.cbClsExtra = 0;
    hwc.cbWndExtra = 0;
    hwc.hInstance = hInst;
    hwc.hIcon = NULL;
    hwc.hCursor = NULL;
    hwc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    hwc.lpszMenuName = NULL;
    hwc.lpszClassName = (LPCSTR)"HSplitbar";
    hwc.hIconSm = NULL;
    if(!RegisterClassEx(&hwc)) return FALSE;

	/* 縦静的分割バー */
    vswc.cbSize = sizeof(WNDCLASSEX);
    vswc.style = CS_HREDRAW | CS_VREDRAW;
    vswc.lpfnWndProc = VStaticSplitProc;
    vswc.cbClsExtra = 0;
    vswc.cbWndExtra = 0;
    vswc.hInstance = hInst;
    vswc.hIcon = NULL;
    vswc.hCursor = NULL;
    vswc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    vswc.lpszMenuName = NULL;
    vswc.lpszClassName = (LPCSTR)"VStaticSplitbar";
    vswc.hIconSm = NULL;
    if(!RegisterClassEx(&vswc)) return FALSE;

	/* 横静的分割バー */
    hswc.cbSize = sizeof(WNDCLASSEX);
    hswc.style = CS_HREDRAW | CS_VREDRAW;
    hswc.lpfnWndProc = HStaticSplitProc;
    hswc.cbClsExtra = 0;
    hswc.cbWndExtra = 0;
    hswc.hInstance = hInst;
    hswc.hIcon = NULL;
    hswc.hCursor = NULL;
    hswc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    hswc.lpszMenuName = NULL;
    hswc.lpszClassName = (LPCSTR)"HStaticSplitbar";
    hswc.hIconSm = NULL;
    if(!RegisterClassEx(&hswc)) return FALSE;

	/* OSのバージョンを取得しておく */
	osVersionInfo.dwOSVersionInfoSize=sizeof(OSVERSIONINFO);
	GetVersionEx(&osVersionInfo);

	VSplitCursor = LoadCursor(NULL, IDC_SIZEWE);
	HSplitCursor = LoadCursor(NULL, IDC_SIZENS);
	StaticSplitCursor = LoadCursor(NULL, IDC_ARROW);

	/* ウインドウのインスタンスを記憶しておく */
	splitinst = hInst;

	/* ブラシのパターンをつくっておく(ハーフトーン) */
	for (i = 0; i < 8; i++)
		grayPattern[i] = (WORD)(0x5555 << (i & 1));

	SplitBarRegistered = TRUE;
	return TRUE;
}

/* 分割バーウインドウの作成 */
HWND CreateSplitBar(HWND parent,int type, int pos, unsigned char noframelength)
{
	HWND ret;

	/* 親ウインドウの指定がない場合は作らない */
	if(parent == NULL) return NULL;

	switch(type){
		case SPT_VERTICAL: /* 縦分割 */
			ret = CreateWindowEx(0,
								 "VSplitbar",
								 "",
								 WS_CHILD | WS_THICKFRAME | WS_CLIPSIBLINGS | WS_VISIBLE,
								 0,
								 (GetSystemMetrics(SM_CYSIZEFRAME) * -1), 0, 0,
								 parent, NULL, splitinst, 0);
			break;
		
		case SPT_STATIC_VERTICAL: /* 縦静的分割 */
			ret = CreateWindowEx(0,
								 "VStaticSplitbar",
								 "",
								 WS_CHILD | WS_THICKFRAME | WS_CLIPSIBLINGS | WS_VISIBLE,
								 0,
								 (GetSystemMetrics(SM_CYSIZEFRAME) * -1), 0, 0,
								 parent, NULL, splitinst, 0);
			break;

		case SPT_HORIZONTAL: /* 横分割 */
			ret = CreateWindowEx(0,
								 "HSplitbar",
								 "",
								 WS_CHILD | WS_THICKFRAME | WS_CLIPSIBLINGS | WS_VISIBLE,
								 (GetSystemMetrics(SM_CXSIZEFRAME) * -1), 0, 0, 0,
								 parent, NULL, splitinst, 0);
			break;
		
		case SPT_STATIC_HORIZONTAL: /* 横静的分割 */
			ret = CreateWindowEx(0,
								 "HStaticSplitbar",
								 "",
								 WS_CHILD | WS_THICKFRAME | WS_CLIPSIBLINGS | WS_VISIBLE,
								 (GetSystemMetrics(SM_CXSIZEFRAME) * -1), 0, 0, 0,
								 parent, NULL, splitinst, 0);
			break;

		default:  /* 上記以外の指定があった場合 */
			return NULL;
	}

	if(ret != NULL) {
		/* 位置の設定 */
		SendMessage(ret, SPL_SETPOS, pos, 0);
	}

	NoFrameLength = noframelength;

	return ret;
}

/*-----------------------*
     ウインドウ調整
 *-----------------------*/

/* 分割時の各ウインドウ領域の取得 */
static void GetSplitRect(HWND split, LPRECT rc1, LPRECT rc2, int splitpos)
{
	int pos, frame, type;
	RECT rc;

	/* 分割位置の取得 */
//	pos = SendMessage(split, SPL_GETPOS, 0, 0);
	pos = splitpos;

	/* 親ウインドウの領域の取得 */
	GetClientRectForSplitBar(GetParent(split), &rc);

	/* フレームサイズの取得 */
	frame = GetSystemMetrics(SM_CXSIZEFRAME);

	/* 分割の種類を取得 */
	type = SendMessage(split, SPL_GETTYPE, 0, 0);

	switch(type){
		case SPT_VERTICAL: /* 縦分割 */
		case SPT_STATIC_VERTICAL:

			/* フレームサイズの取得 */
			frame = GetSystemMetrics(SM_CXSIZEFRAME);

			rc1->top = rc.top;
			rc1->left = rc.left;
			rc1->right = pos;
			rc1->bottom = rc.bottom;

			rc2->top = rc.top;
			rc2->left = pos + (frame-1) * 2;
			rc2->right = rc.right;
			rc2->bottom = rc.bottom;
			break;

		case SPT_HORIZONTAL: /* 横分割 */
		case SPT_STATIC_HORIZONTAL:

			/* フレームサイズの取得 */
			frame = GetSystemMetrics(SM_CYSIZEFRAME);

			rc1->top = rc.top;
			rc1->left = rc.left;
			rc1->right = rc.right;
			rc1->bottom = pos;

			rc2->top = pos + (frame-1) * 2;
			rc2->left = rc.left;
			rc2->right = rc.right;
			rc2->bottom = rc.bottom;
			break;
	}
}

/* 分割後の両ウインドウのサイズの調整 */
void SetSplitWindowPos(HWND split, HWND wnd1, HWND wnd2, int pos)
{
	int type;
	RECT rc, rc1, rc2;
	HDWP hdwp;
	int frame;

	/* 分割時の各ウインドウ領域の取得 */
	GetSplitRect(split, &rc1, &rc2, pos);

	/* 分割タイプの取得 */
	type = SendMessage(split, SPL_GETTYPE, 0, 0);

	switch(type){
		case SPT_VERTICAL: /* 縦分割 */
			/* 親ウインドウのサイズが変更された */
			frame = NoFrameLength ? 0 : GetSystemMetrics(SM_CYSIZEFRAME); /* フレームサイズの取得 */
			GetClientRectForSplitBar(GetParent(split), &rc);      /* 親ウインドウの領域の取得 */
			
			hdwp = BeginDeferWindowPos(3);
			/* 分割バーのサイズ変更 */
			DeferWindowPos(hdwp, split, NULL, pos, rc.top - frame, 0, (rc.bottom - rc.top) + frame * 2, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd1, NULL, rc1.left, rc1.top, rc1.right - rc1.left, rc1.bottom - rc1.top, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd2, NULL, rc2.left, rc2.top, rc2.right - rc2.left, rc2.bottom - rc2.top, SWP_NOACTIVATE | SWP_NOZORDER);
			EndDeferWindowPos(hdwp);
			break;

		case SPT_STATIC_VERTICAL:
			frame = GetSystemMetrics(SM_CYSIZEFRAME);
			GetClientRectForSplitBar(GetParent(split), &rc);
			
			hdwp = BeginDeferWindowPos(3);
			DeferWindowPos(hdwp, split, NULL, pos, rc.top - frame, 0, (rc.bottom - rc.top) + frame * 2, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd1, NULL, rc1.left, rc1.top, rc1.right - rc1.left, rc1.bottom - rc1.top, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd2, NULL, rc2.left, rc2.top, rc2.right - rc2.left, rc2.bottom - rc2.top, SWP_NOACTIVATE | SWP_NOZORDER);
			EndDeferWindowPos(hdwp);
			break;

		case SPT_HORIZONTAL: /* 横分割 */
			frame = GetSystemMetrics(SM_CXSIZEFRAME);
			GetClientRectForSplitBar(GetParent(split), &rc);
			
			hdwp = BeginDeferWindowPos(3);
			DeferWindowPos(hdwp, split, NULL, rc.left - frame, pos, (rc.right - rc.left) + frame * 2, 0, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd1, NULL, rc1.left, rc1.top, rc1.right - rc1.left, rc1.bottom - rc1.top, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd2, NULL, rc2.left, rc2.top, rc2.right - rc2.left, rc2.bottom - rc2.top, SWP_NOACTIVATE | SWP_NOZORDER);
			EndDeferWindowPos(hdwp);
			break;

		case SPT_STATIC_HORIZONTAL:
			frame = GetSystemMetrics(SM_CXSIZEFRAME);
			GetClientRectForSplitBar(GetParent(split), &rc);
			
			hdwp = BeginDeferWindowPos(3);
			DeferWindowPos(hdwp, split, NULL, rc.left - frame, pos, (rc.right - rc.left) + frame * 2, 0, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd1, NULL, rc1.left, rc1.top, rc1.right - rc1.left, rc1.bottom - rc1.top, SWP_NOACTIVATE | SWP_NOZORDER);
			DeferWindowPos(hdwp, wnd2, NULL, rc2.left, rc2.top, rc2.right - rc2.left, rc2.bottom - rc2.top, SWP_NOACTIVATE | SWP_NOZORDER);
			EndDeferWindowPos(hdwp);
			break;
	}
}


/*-----------------------*
   ラバーバンド描画
*-----------------------*/

/* ラバーバンドの描画 */
static int DrawMoveBar(HWND barwnd, UINT msg, int oldpos, int delonly)
{
	HBRUSH brush, oldbrush;
	HBITMAP grayBitmap;
	HDC hdc;
	POINT pint;
	int frame, retpos = 0, type;
	RECT rc;

	type = SendMessage(barwnd, SPL_GETTYPE, 0, 0);  /* 分割タイプの取得 */
	if(type != SPT_VERTICAL && type != SPT_HORIZONTAL) return -1;
	
	/* デスクトップのデバイスコンテキストを取得。OSにより指定が違うので振り分ける */
	if(osVersionInfo.dwPlatformId == VER_PLATFORM_WIN32_NT){
		hdc = GetDCEx(GetDesktopWindow(),NULL,DCX_LOCKWINDOWUPDATE); 
	}else{
		hdc = GetDCEx(GetDesktopWindow(),NULL,DCX_PARENTCLIP|DCX_LOCKWINDOWUPDATE);
	}
	
	/* ブラシの作成 */
	grayBitmap = CreateBitmap(8, 8, 1, 1, &grayPattern);
	if(grayBitmap == NULL) return -1;
	brush = CreatePatternBrush(grayBitmap);
	DeleteObject(grayBitmap);
	oldbrush = (HBRUSH)SelectObject(hdc, brush);
	
	frame = GetSystemMetrics(SM_CXSIZEFRAME); /*フレームの幅の取得 */
	GetClientRectForSplitBar(GetParent(barwnd), &rc);    /* 親ウインドウの領域を取得 */
	
	if(msg == WM_NCLBUTTONDOWN){
		/* クリック時はカーソル位置ではなく分割バーの位置を取得 */
		GetClientRectForSplitBar(GetParent(barwnd), &rc);
		pint.x = 0;
		pint.y = 0;
		ClientToScreen(barwnd, &pint);
	}else{
		/* それ以外の状況ではカーソル位置を取得 */
		GetCursorPos(&pint); 
	}

	ScreenToClient(GetParent(barwnd), &pint); /* デスクトップ座標から親ウインドウの座標に変換 */

	/* 親ウインドウからはみ出さないように調整し、ラバーバンドを描画 */
	switch(type){
		case SPT_VERTICAL: /* 縦分割 */
			frame = GetSystemMetrics(SM_CXSIZEFRAME); /*フレームの幅の取得 */

			pint.y = rc.top;

			if(msg == WM_NCLBUTTONDOWN) pint.x = pint.x - frame + 1;

			if(pint.x < 0) pint.x = 0;
			if(pint.x > rc.right - frame) pint.x = rc.right - frame;
			
			ClientToScreen(GetParent(barwnd), &pint);    /* 親ウインドウの座標からデスクトップ座標に変換 */

			if(oldpos >= 0) PatBlt(hdc, oldpos, pint.y, frame * 2, rc.bottom - rc.top, PATINVERT);
			if(!delonly)    PatBlt(hdc, pint.x, pint.y, frame * 2, rc.bottom - rc.top, PATINVERT);

			retpos = pint.x;

			break;

		case SPT_HORIZONTAL: /* 横分割 */
			frame = GetSystemMetrics(SM_CYSIZEFRAME); /*フレームの幅の取得 */

			pint.x= rc.left;

			if(msg == WM_NCLBUTTONDOWN) pint.y = pint.y - frame + 1;

			if(pint.y < 0) pint.y = 0;
			if(pint.y > rc.bottom - frame) pint.y = rc.bottom - frame;

			ClientToScreen(GetParent(barwnd), &pint);    /* 親ウインドウの座標からデスクトップ座標に変換 */

			if(oldpos >= 0) PatBlt(hdc, pint.x, oldpos, rc.right - rc.left, frame * 2, PATINVERT);
			if(!delonly)    PatBlt(hdc, pint.x, pint.y, rc.right - rc.left, frame * 2, PATINVERT);
			
			retpos = pint.y;
			
			break;
	}

	/* 後始末 */
	DeleteObject(brush);
	SelectObject(hdc, oldbrush);
	ReleaseDC(GetDesktopWindow(),hdc);

	return retpos;
}


/*-----------------------*
     プロシージャー
*-----------------------*/

static LRESULT CALLBACK VSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static int oldx, moving;
	
	POINT pint;
	int framex, framey;
	RECT rc;

    switch (msg) {

		case WM_MOUSEACTIVATE:
		case WM_NCLBUTTONDBLCLK:
		case WM_NCMOUSEMOVE:
			/* 常に同じカーソルを表示させるために必要な処理 */
			SetCursor(VSplitCursor);
			break;

		case WM_NCLBUTTONDOWN:
			/* 分割バーがクリックされた */
			SetCursor(VSplitCursor);
			SetCapture(hWnd);  /* マウスのキャプチャー */
			oldx = DrawMoveBar(hWnd, msg, -1, 0);
			moving = 0;
			break;

		case WM_PAINT:
			break;

		case WM_NCPAINT:
			break;

		case WM_MOUSEMOVE:
			/* 分割バーをドラッグしている */
			if(GetCapture() == hWnd){ /* キャプチャーされているか確認 */
				/* カーソルの設定 */
				SetCursor(VSplitCursor);
				/* ラバーバンドの描画 */
				oldx = DrawMoveBar(hWnd, msg, oldx, 0);
				moving = 1;
			}
			break;

		case WM_LBUTTONUP:
			/* 分割バーをドロップした */
			if(GetCapture() == hWnd){  /* キャプチャーされているかどうか確認 */
				ReleaseCapture();  /* キャプチャーの解除 */
				framex = GetSystemMetrics(SM_CXSIZEFRAME); /* フレームサイズの取得 */

				/* ラバーバンドの消去 */
				DrawMoveBar(hWnd, msg, oldx, 1);

				if(!moving) break;

				/* 分割バーの移動 */
				GetCursorPos(&pint);
				pint.y = 0;
				GetClientRectForSplitBar(GetParent(hWnd), &rc);
				ScreenToClient(GetParent(hWnd), &pint);
				if(pint.x < 0) pint.x = 0;
				if(pint.x > rc.right - framex) pint.x = rc.right - framex;

				/* 分割バーが移動したことを親ウインドウに通知 */
				SendMessage(GetParent(hWnd), SPL_MOVE, pint.x, 0);
			}
			break;

		case SPL_SIZE:
			/* 親ウインドウのサイズが変更された */
			framex = GetSystemMetrics(SM_CXSIZEFRAME); /* フレームサイズの取得 */
			framey = NoFrameLength ? 0 : GetSystemMetrics(SM_CYSIZEFRAME); /* フレームサイズの取得 */
			GetClientRectForSplitBar(GetParent(hWnd), &rc);      /* 親ウインドウの領域の取得 */

			/* 分割位置の取得 */
			pint.x = 0; /* 分割バーの座標を0,0に設定 */
			pint.y = 0; 
			ClientToScreen(hWnd, &pint);             /* デスクトップの座標に変換 */
			ScreenToClient(GetParent(hWnd), &pint);  /* 親ウインドウの座標に変換 */

			/* 分割バーのサイズ変更 */
			MoveWindow(hWnd, pint.x - framex + 1, rc.top - framey, 0, (rc.bottom - rc.top) + framey * 2, TRUE);
			break;

		case SPL_SETPOS:
			/* メッセージによる分割バーの移動 */
			framex = GetSystemMetrics(SM_CXSIZEFRAME);  /* フレームサイズの取得 */
			GetClientRectForSplitBar(GetParent(hWnd), &rc);       /* 親ウインドウの領域の取得 */

			/* 座標の設定 */
			pint.x = wParam;
			pint.y = 0;

			/* マイナスの指定を無効にする */
			if(pint.x < 0) pint.x = 0;

			/* 分割バーが移動したことを親ウインドウに通知 */
			SendMessage(GetParent(hWnd), SPL_MOVE, pint.x, 0);
			break;

		case SPL_GETPOS:
			/* 分割バーの位置を取得するメッセージ */
			framex = GetSystemMetrics(SM_CXSIZEFRAME);  /* フレームサイズの取得 */
			GetClientRectForSplitBar(GetParent(hWnd), &rc);       /* 親ウインドウの領域の取得 */

			/* 分割位置の取得 */
			pint.x = 0; /* 座標を0,0に設定 */
			pint.y = 0;
			ClientToScreen(hWnd, &pint);  /* デスクトップの座標に変換 */
			ScreenToClient(GetParent(hWnd), &pint);  /* 親ウインドウの座標に変換 */

			return pint.x - framex + 1;    /* 分割バーの位置を返す */

		case SPL_GETTYPE:
			/* 分割バーのタイプを取得するメッセージ */
			return SPT_VERTICAL;

		default:
			break;
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}


static LRESULT CALLBACK HSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static int oldy, moving;
	
	POINT pint;
	int framex, framey;
	RECT rc;

    switch (msg) {
		case WM_CREATE:
			break;

		case WM_NCMOUSEMOVE:
		case WM_MOUSEACTIVATE:
		case WM_NCLBUTTONDBLCLK:
			SetCursor(HSplitCursor);
			break;

		case WM_NCLBUTTONDOWN:
			SetCursor(HSplitCursor);
			SetCapture(hWnd);
			oldy = DrawMoveBar(hWnd, msg, -1, 0);
			moving = 0;
			break;

		case WM_MOUSEMOVE:
			if(GetCapture() == hWnd){
				SetCursor(HSplitCursor);                   
				oldy = DrawMoveBar(hWnd, msg, oldy, 0);
				moving = 1;
			}
			break;

		case WM_PAINT:
			break;

		case WM_LBUTTONUP:
			if(GetCapture() == hWnd){
				ReleaseCapture();
				framey = GetSystemMetrics(SM_CYSIZEFRAME); 

				DrawMoveBar(hWnd, msg, oldy, 1);

				if(!moving) break;

				GetCursorPos(&pint);
				pint.x = 0;
				GetClientRectForSplitBar(GetParent(hWnd), &rc);
				ScreenToClient(GetParent(hWnd), &pint);
				if(pint.y < 0) pint.y = 0;
				if(pint.y > rc.bottom - framey) pint.y = rc.bottom - framey;

				SendMessage(GetParent(hWnd), SPL_MOVE, pint.x, 0);
			}
			break;

		case SPL_SIZE:
			framex = NoFrameLength ? 0 : GetSystemMetrics(SM_CXSIZEFRAME);
			framey = GetSystemMetrics(SM_CYSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = 0;
			ClientToScreen(hWnd, &pint);
			ScreenToClient(GetParent(hWnd), &pint);
			MoveWindow(hWnd, rc.left - framex, pint.y - framey + 1, (rc.right - rc.left) + framex * 2, 0, TRUE);
			break;

		case SPL_SETPOS:
			framex = GetSystemMetrics(SM_CXSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = wParam;
			if(pint.y < 0) pint.y = 0;
			SendMessage(GetParent(hWnd), SPL_MOVE, pint.y, 0);
			break;

		case SPL_GETPOS:
			framey = GetSystemMetrics(SM_CYSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = 0;
			ClientToScreen(hWnd, &pint);
			ScreenToClient(GetParent(hWnd), &pint);
			return pint.y - framey + 1;

		case SPL_GETTYPE:
			return SPT_HORIZONTAL;

		default:
			break;
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}


static LRESULT CALLBACK VStaticSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	POINT pint;
	int framex, framey;
	RECT rc;

    switch (msg) {
		case WM_CREATE:
			break;

		case WM_NCMOUSEMOVE:
		case WM_MOUSEACTIVATE:
		case WM_NCLBUTTONDBLCLK:
		case WM_NCLBUTTONDOWN:
		case WM_NCLBUTTONUP:
			SetCursor(StaticSplitCursor);
			break;

		case WM_PAINT:
			break;

		case SPL_SIZE:
			framex = GetSystemMetrics(SM_CXSIZEFRAME);
			framey = NoFrameLength ? 0 : GetSystemMetrics(SM_CYSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = 0;
			ClientToScreen(hWnd, &pint);
			ScreenToClient(GetParent(hWnd), &pint);
			MoveWindow(hWnd, pint.x - framex + 1, rc.top - framey, 0, (rc.bottom - rc.top) + framey * 2, TRUE);
			break;

		case SPL_SETPOS:
			framex = GetSystemMetrics(SM_CXSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = wParam;
			pint.y = 0;
			if(pint.x < 0) pint.x = 0;
			SendMessage(GetParent(hWnd), SPL_MOVE, pint.x, 0);
			break;

		case SPL_GETPOS:
			framex = GetSystemMetrics(SM_CXSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = 0;
			ClientToScreen(hWnd, &pint);
			ScreenToClient(GetParent(hWnd), &pint);
			return pint.x - framex + 1;

		case SPL_GETTYPE:
			return SPT_STATIC_VERTICAL;

		default:
			break;
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}

static LRESULT CALLBACK HStaticSplitProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	POINT pint;
	int framex, framey;
	RECT rc;

    switch (msg) {
		case WM_CREATE:
			break;

		case WM_NCMOUSEMOVE:
		case WM_MOUSEACTIVATE:
		case WM_NCLBUTTONDBLCLK:
		case WM_NCLBUTTONDOWN:
		case WM_NCLBUTTONUP:
			SetCursor(StaticSplitCursor);
			break;

		case WM_PAINT:
			return 0;

		case WM_NCPAINT:
			return 0;

		case SPL_SIZE:
			framex = NoFrameLength ? 0 : GetSystemMetrics(SM_CXSIZEFRAME);
			framey = GetSystemMetrics(SM_CYSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = 0;
			ClientToScreen(hWnd, &pint);
			ScreenToClient(GetParent(hWnd), &pint);
			MoveWindow(hWnd, rc.left - framex, pint.y - framey + 1, (rc.right - rc.left) + framex * 2, 0, TRUE);
			break;

		case SPL_SETPOS:
			framex = GetSystemMetrics(SM_CXSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = wParam;
			if(pint.y < 0) pint.y = 0;
			SendMessage(GetParent(hWnd), SPL_MOVE, pint.y, 0);
			break;

		case SPL_GETPOS:
			framey = GetSystemMetrics(SM_CYSIZEFRAME);
			GetClientRectForSplitBar(GetParent(hWnd), &rc);
			pint.x = 0;
			pint.y = 0;
			ClientToScreen(hWnd, &pint);
			ScreenToClient(GetParent(hWnd), &pint);
			return pint.y - framey + 1;

		case SPL_GETTYPE:
			return SPT_STATIC_HORIZONTAL;

		default:
			break;
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}

