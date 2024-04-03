#include "StdAfx.h"
#include ".\callbacktimer.h"

CCallbackTimer::CCallbackTimer(void) : m_hTimer(NULL),m_hTimerQueue(NULL)
{
}

CCallbackTimer::~CCallbackTimer(void)
{
	if(m_hTimerQueue != 0 && !DeleteTimerQueueEx(m_hTimerQueue,NULL))
	{
		SC_ERROR("CCallbackTimer::DeleteTimerQueue() failed.\n");
	}
}

bool CCallbackTimer::CreateDoneEvent(HANDLE& hDoneEvent)
{
	hDoneEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if(hDoneEvent == NULL)
	{
		SC_ERROR("CCallbackTimer::CreateDoneEvent() failed.\n");
		return false;
	}
	return true;
}



VOID CALLBACK TimerRoutine_(PVOID lpParam, BOOL /*TimerOrWaitFired*/)
{
	PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
	if(pTQParam && pTQParam->hDoneEvent)
	{
		SetEvent(pTQParam->hDoneEvent);			// hDoneEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	}

	// ....

	DebugPrint("TimerRoutine_() was called. [%ld]\n",GetTickCount());
}


bool CCallbackTimer::Create()
{
	m_hTimerQueue = CreateTimerQueue();
	if(!m_hTimerQueue)
	{
		SC_ERROR("CCallbackTimer::Create() failed\n");
		return false;
	}

	return true;
}

// dwDueTime : millisecond
//
bool CCallbackTimer::Start(WAITORTIMERCALLBACK timerRountine,PTIMERQUEUE_PARAM pTQParam,DWORD dwDueTime,DWORD dwPeriod)
{
	if(!m_hTimerQueue) 
		return false;

	if(!timerRountine) timerRountine = (WAITORTIMERCALLBACK)TimerRoutine_;

	if(!CreateTimerQueueTimer(&m_hTimer,m_hTimerQueue,timerRountine,pTQParam,dwDueTime,dwPeriod,0))
	{
		SC_ERROR("CCallbackTimer::Start() failed\n");
		return false;
	}
	return true;
}

bool CCallbackTimer::Cancel()
{
	if(!m_hTimerQueue || !m_hTimer)
		return false;

	if(!DeleteTimerQueueTimer(m_hTimerQueue,m_hTimer,NULL))
	{
		SC_ERROR("CCallbackTimer::DeleteTimerQueueTimer() failed.\n");
		return false;
	}
	return true;
}

