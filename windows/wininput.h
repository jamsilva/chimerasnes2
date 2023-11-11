#ifndef _WININPUT_H_
#define _WININPUT_H_

//input
BOOL WinInputInitialize(HWND hWnd, BOOL DIuse);
void WinInputDeinitialize();
extern WORD (*GetJoyButtonCode)();
extern WORD (*GetKeyButtonCode)();
extern void (*GetJoybuttonStates)();
extern void (*GetKeybuttonStates)();
extern BOOL (*GetJoyKeybuttonState)(WORD KeyIdent);
extern BOOL (*GetJoyKeybuttonString)(WORD KeyIdent, char *strbuf, int strbuflen);

#endif /* _WININPUT_H_ */

