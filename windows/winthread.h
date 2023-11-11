#ifndef _WINTHREAD_H_
#define _WINTHREAD_H_

int AddThread(void (*ThreadProc)(void *tParams, HANDLE hThread, HANDLE hThreadInitEvent, BOOL *init_success, BOOL *exit),
		 void *tParams);
void RemoveThread (int h);

#endif /* _WINTHREAD_H_ */

