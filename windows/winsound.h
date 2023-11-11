#ifndef _WINSOUND_H_
#define _WINSOUND_H_

//sound
BOOL WinSetupSound (long rate, BOOL sixteen_bit, BOOL stereo,
		    int SoundBufferSize, int SoundMixInterval,
		    void (*SoundCallback) (void *buff, int len),
		    WAVEFORMATEX * wfx, DWORD * buffersize,
		    HWND hWnd, BOOL DSuse,
		    BOOL SoundGlobalFocus, BOOL DirectSoundNotify);

void WinSoundDeinit ();

#endif /* _WINSOUND_H_ */
