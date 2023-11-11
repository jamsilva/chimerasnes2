#ifndef _CHEATDLG_H_
#define _CHEATDLG_H_

BOOL DisplaySNESCheatCodeWindow (HWND hWnd);
void ResetSNESCheatCodeWindow ();

extern HWND hSNESCheatStatusWnd;
extern BOOL SNESCheatMessageTimerActive;

#endif /* _CHEATDLG_H_ */

