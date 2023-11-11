#ifndef _WINTIMER_H_
#define _WINTIMER_H_

//timer
BOOL SetupFrameTimer(DWORD ms,
		     void (*FrameTimerProc)(void *tParams),
		     void *tParams);
extern BOOL PerformanceCounterExist;
extern LARGE_INTEGER PerfTicksPerSecond;

#endif /* _WINTIMER_H_ */

