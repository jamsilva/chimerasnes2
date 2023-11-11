#define STRICT
#include <windows.h>

//日本語対応strrchr()
LPSTR
StrRChrDBCS (LPSTR pSrc, char ch)
{
  LPSTR pHit = NULL;		// Set search error
  for (; *pSrc; pSrc++)
    {
      if (IsDBCSLeadByte (*pSrc))
	{
	  pSrc++;
	  continue;
	}
      if (*pSrc == ch)
	{
	  pHit = pSrc;
	}
    }
  return pHit;
}


//  ショートファイル名からロングファイル名の取得
BOOL
GetLongFileName (LPCTSTR lpszShortFileName, LPTSTR lpszBuffer,
		 DWORD dwBufferSize)
{
  WIN32_FIND_DATA wfd;
  HANDLE hFind;
  char szTmpShortFile[MAX_PATH];
  char szLongFile[MAX_PATH];
  char szTmp[MAX_PATH];
  LPTSTR lpYen;
  int nPos;
  szLongFile[0] = '\0';
  lstrcpy (szTmpShortFile, lpszShortFileName);
  hFind = FindFirstFile (szTmpShortFile, &wfd);
  if (hFind == INVALID_HANDLE_VALUE)
    {
      return FALSE;
    }
  FindClose (hFind);

  do

    {

      // 全角コードに「\」のアスキーコードが含まれていた場合に不具合が合ったので
      // 下記の関数を追加
      lpYen = StrRChrDBCS (szTmpShortFile, '\\');
      if (lpYen != NULL)

	{
	  nPos = lpYen - szTmpShortFile;
	  if (lstrlen (szLongFile) == 0)
	    lstrcpy (szLongFile, wfd.cFileName);

	  else

	    {
	      wsprintf (szTmp, "%s\\%s", wfd.cFileName, szLongFile);
	      lstrcpy (szLongFile, szTmp);
	    }
	  szTmpShortFile[nPos] = '\0';
	  hFind = FindFirstFile (szTmpShortFile, &wfd);
	  if (hFind == INVALID_HANDLE_VALUE)
	    {

	      // この処理を追加すればネットワーク先のファイルも変換できます
	      wsprintf (szTmp, "%s\\%s", szTmpShortFile, szLongFile);
	      lstrcpy (szLongFile, szTmp);
	      break;
	    }
	  FindClose (hFind);
	}

      else

	{
	  wsprintf (szTmp, "%s\\%s", szTmpShortFile, szLongFile);
	  lstrcpy (szLongFile, szTmp);
	}
    }
  while (lpYen != NULL);
  if ((DWORD) lstrlen (szLongFile) >= dwBufferSize)
    return FALSE;
  lstrcpy (lpszBuffer, szLongFile);
  return TRUE;
}

POINT *
GetWindowPosCenter (long wW, long wH, BOOL topmost)
{
  static POINT pt;
  RECT rcWork;
  if (topmost)
    {
      rcWork.left = 0;
      rcWork.top = 0;
      rcWork.right = GetSystemMetrics (SM_CXSCREEN);
      rcWork.bottom = GetSystemMetrics (SM_CYSCREEN);
    }

  else
    {
      SystemParametersInfo (SPI_GETWORKAREA, 0, &rcWork, 0);
    }

  /* ウインドウが領域に収まる場合 */
  if (wW <= (rcWork.right - rcWork.left)
      && wH <= (rcWork.bottom - rcWork.top))
    {
      pt.x = rcWork.left + (((rcWork.right - rcWork.left) - wW) / 2);
      pt.y = rcWork.top + (((rcWork.bottom - rcWork.top) - wH) / 2);
      return &pt;
    }

  /* ウインドウが領域に収まらない場合 */
  else if (wW > (rcWork.right - rcWork.left)
	   && wH > (rcWork.bottom - rcWork.top))
    {
      pt.x = rcWork.left;
      pt.y = rcWork.top;
      return &pt;
    }

  else if (wW > (rcWork.right - rcWork.left))
    {
      pt.x = rcWork.left;
      pt.y = rcWork.top + (((rcWork.bottom - rcWork.top) - wH) / 2);
      return &pt;
    }

  else
    {
      pt.x = rcWork.left + (((rcWork.right - rcWork.left) - wW) / 2);
      pt.y = rcWork.top;
      return &pt;
    }
}


//IME有効、無効化関数
BOOL WINAPI
ImeEnable (HWND hwnd, BOOL fEnable)
{
  static HINSTANCE hwinnls;
  static BOOL (WINAPI * WINNLSEnableIME) (HWND, BOOL);
  BOOL retresult;
  if (hwinnls == NULL)
    {
      hwinnls = LoadLibrary ("WINNLS32.DLL");
      if (hwinnls)
	WINNLSEnableIME =
	  (BOOL (WINAPI *) (HWND, BOOL)) GetProcAddress ((HMODULE) hwinnls,
							 "WINNLS32EnableIME");
    }
  if (WINNLSEnableIME)
    retresult = WINNLSEnableIME (hwnd, fEnable);

  else
    retresult = TRUE;
  if (hwinnls)
    {
      FreeLibrary (hwinnls);
      hwinnls = NULL;
      WINNLSEnableIME = NULL;
    }
  return retresult;
}


//日本語対応文字置換
BOOL
StrexchDBCS (char *pDst, char b, char *a, DWORD dstsize)
{
  if (!b)
    return FALSE;

  DWORD dsize = lstrlen (pDst);

  for (; *pDst; pDst++)
    {
      if (IsDBCSLeadByte (*pDst))
	{
	  pDst++;
	  continue;
	}
      if (*pDst == b)
	{
	  if (dsize + lstrlen (a) - 1 >= dstsize)
	    {
	      return FALSE;
	    }

	  else
	    {
	      MoveMemory (pDst + lstrlen (a), pDst + 1,
			  lstrlen (pDst + 1) + 1);
	      MoveMemory (pDst, a, lstrlen (a));
	      pDst += (lstrlen (a) - 1);
	    }
	}
    }
  return TRUE;
}

void
SetAbsoluteForegroundWindow (HWND hWnd)
{

  //#define SPI_GETFOREGROUNDLOCKTIMEOUT        0x2000
  //#define SPI_SETFOREGROUNDLOCKTIMEOUT        0x2001
  int nTargetID, nForegroundID;
  DWORD sp_time;

  // フォアグラウンドウィンドウを作成したスレッドのIDを取得
  nForegroundID = GetWindowThreadProcessId (GetForegroundWindow (), NULL);

  // 目的のウィンドウを作成したスレッドのIDを取得
  nTargetID = GetWindowThreadProcessId (hWnd, NULL);

  // スレッドのインプット状態を結び付ける
  AttachThreadInput (nTargetID, nForegroundID, TRUE);	// TRUE で結び付け

  // 現在の設定を sp_time に保存
  SystemParametersInfo (0x2000, 0, &sp_time, 0);

  // ウィンドウの切り替え時間を 0ms にする
  SystemParametersInfo (0x2001, 0, (LPVOID) 0, 0);

  // ウィンドウをフォアグラウンドに持ってくる
  SetForegroundWindow (hWnd);

  // 設定を元に戻す
  SystemParametersInfo (0x2001, 0, (LPVOID) sp_time, 0);

  // スレッドのインプット状態を切り離す
  AttachThreadInput (nTargetID, nForegroundID, FALSE);	// FALSE で切り離し
}
