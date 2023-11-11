#ifndef _UOW_SOUND_H_
#define _UOW_SOUND_H_

bool8 uowSetupSound (long rate, bool8 sixteen_bit, bool8 stereo, HWND hWnd);
void uowReleaseSound ();
extern CRITICAL_SECTION ssmcs;

#endif /* _UOW_SOUND_H_ */
