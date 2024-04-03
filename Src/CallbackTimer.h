#pragma once

typedef VOID (NTAPI * WAITORTIMERCALLBACK) (PVOID, BOOLEAN );   

typedef struct _TIMERQUEUE_PARAM
{
	HANDLE hDoneEvent;
	LPVOID pData;

}TIMERQUEUE_PARAM,*PTIMERQUEUE_PARAM;

class CCallbackTimer
{
public:
	CCallbackTimer(void);
	virtual ~CCallbackTimer(void);

	bool Create();
	bool Start(WAITORTIMERCALLBACK timerRountine,PTIMERQUEUE_PARAM pTQParam,DWORD dwDueTime,DWORD dwPeriod);
	bool Cancel();

	bool CreateDoneEvent(HANDLE& hDoneEvent);

private:
	HANDLE m_hTimerQueue;
	HANDLE m_hTimer;
};



/*

VOID CALLBACK TimerRoutine_(PVOID lpParam, BOOL TimerOrWaitFired)
{
	PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
	if(pTQParam && pTQParam->m_hDoneEvent)
	{
		SetEvent(pTQParam->m_hDoneEvent);			// hDoneEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	}

	// ....

	SC_TRACE("TimerRoutine_() was called.\n");

}

int main()
{
	CCallbackTimer timerQueue;

	timerQueue.Create();

	PTIMERQUEUE_PARAM pTQParam = new TIMERQUEUE_PARAM;
	if(!pTQParam)
	return 0;
	pTQParam->m_hDoneEvent = CreateEvent(NULL,TRUE,FALSE,NULL);

	timerQueue.Start(TimerRountine,pTQParam,10000,0,0);

	_tprintf(TEXT("Call timer routine in 10 seconds...\n"));

	// Wait for the timer-queue thread to complete using an event 
	// object. The thread will signal the event at that time.

	if (WaitForSingleObject(pTQParam->m_hDoneEvent, INFINITE) != WAIT_OBJECT_0)
	{
	SC_ERROR("WaitForSingleObject failed.\n");
	}

	return 0;
}


	// TimerQueue를 생성하고 3초간 대기하다고 나서 서버를 시작한다.
	if(!m_CallbackTimer.Create()) return false;

	m_pTQParam = new TIMERQUEUE_PARAM;
	if(m_pTQParam == NULL)
		return false;

	m_CallbackTimer.CreateDoneEvent(m_pTQParam->m_hDoneEvent);

	if(!m_CallbackTimer.Start(NULL,m_pTQParam,3000,1000)) return false;

	DWORD dwRet = WaitForSingleObject(m_pTQParam->m_hDoneEvent,INFINITE);

*/