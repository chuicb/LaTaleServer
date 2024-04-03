//CallbackTimerEx.h

#pragma once


typedef VOID (NTAPI * WAITORTIMERCALLBACK) (PVOID, BOOLEAN );   

typedef struct CALLBACKTIMEREX_CONTEXT
{
	HANDLE	hEvent;
	DWORD	dwFlag;
	LPVOID	pData;
};


class CCallbackTimerEx
{
public:
	CCallbackTimerEx(void);
	virtual ~CCallbackTimerEx(void);

	//bool Start(WAITORTIMERCALLBACK timerRoutine,LPVOID pContext,DWORD dwMilliseconds,bool bOnce = true);
	bool Stop();

	// 한번만 실행 보장
	bool CallOnce(WAITORTIMERCALLBACK timerRoutine,LPVOID pContext,DWORD dwSeconds);

private:
	HANDLE m_hWaitObject;

	HANDLE m_hTimer;
	LARGE_INTEGER m_liDueTime;

	void ClearTimer();

};


/*
 *	

int _tmain(int argc, _TCHAR* argv[])
{
	CCallbackTimerEx   one;

	HANDLE hEvent = CreateEvent(NULL,TRUE,FALSE,NULL);


	CALLBACKTIMEREX_CONTEXT context = {0,};
	context.hEvent = hEvent;

	bool bOK = one.CallOnce(NULL,&context,2);


	DWORD dwRet = WaitForSingleObject(hEvent,INFINITE);

	return 0;
}




 */