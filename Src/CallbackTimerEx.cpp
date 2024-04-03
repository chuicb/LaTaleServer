// CallbackTimerEx.cpp

#include "StdAfx.h"
#include "CallbackTimerEx.h"

CCallbackTimerEx::CCallbackTimerEx(void) : m_hTimer(NULL),m_hWaitObject(NULL)
{
}

CCallbackTimerEx::~CCallbackTimerEx(void)
{
	ClearTimer();
}

void CCallbackTimerEx::ClearTimer(void)
{
	if(m_hTimer) 
	{
		::CancelWaitableTimer(m_hTimer);
		::CloseHandle(m_hTimer);
		m_hTimer = NULL;
	}

	BOOL bOK = UnregisterWait(m_hWaitObject);
	m_hWaitObject = NULL;
}

VOID CALLBACK TimerRoutineEx_(PVOID lpParam, BOOL TimerOrWaitFired)
{
#ifdef _DEBUG
	DebugPrint("TimerRoutine_() was called. [%ld] Internal Timer Status=[%d,%s] \n",GetTickCount(),
		TimerOrWaitFired,TimerOrWaitFired?"TimeOut":"Signaled");
#endif

	CALLBACKTIMEREX_CONTEXT* pContext= (CALLBACKTIMEREX_CONTEXT*) lpParam;
	if(pContext)
	{
		pContext->dwFlag = FALSE;
		if(pContext->hEvent)
			SetEvent(pContext->hEvent);
	}

	// ....

	if(TimerOrWaitFired)
	{
		// Start(...,dwMilliseconds) : dwMilliseconds 시간 도달
	}
	else
	{
		// SetWaitableTimer(...,&m_liDueTime,...) : m_liDueTime 시간 도달
	}
}

//bool CCallbackTimerEx::Start(WAITORTIMERCALLBACK timerRoutine,LPVOID pContext,DWORD dwMilliseconds,bool bOnce/* = true*/)
//{
//	if(!timerRoutine) 
//		timerRoutine = (WAITORTIMERCALLBACK)TimerRoutineEx_;
//
//	// auto reset 
//	m_hTimer = CreateWaitableTimer(NULL,FALSE,NULL);
//	if(!m_hTimer)
//	{
//		SC_ERROR("CreateWaitableTimer() failed.\n");
//		return false;
//	}
//
//	//m_liDueTime.QuadPart = 3 * -10000000;	// 3 sec
//	m_liDueTime.QuadPart = dwMilliseconds * -10000;	
//
//	if (!SetWaitableTimer(m_hTimer, &m_liDueTime, 0, NULL, NULL, 0))
//	{
//		SC_ERROR("SetWaitableTimer() failed.\n");
//		ClearTimer();
//		return false;
//	}
//
//	DWORD dwFlag = bOnce?WT_EXECUTEONLYONCE:WT_EXECUTEDEFAULT;
//
//	if(!RegisterWaitForSingleObject(&m_hWaitObject,m_hTimer,timerRoutine,pContext,dwMilliseconds,dwFlag))
//	{
//		SC_ERROR("RegisterWaitForSingleObject() failed.\n");
//		ClearTimer();
//		return false;
//	}
//
//#ifdef _DEBUG
//	DebugPrint("Start Time = [%ld]\n",GetTickCount());
//#endif
//
//	return true;
//}

bool CCallbackTimerEx::Stop()
{
	if(!m_hTimer)
		return false;

	::CancelWaitableTimer(m_hTimer);

	return true;
}

/*
 *	
	Internal timer의 timeout 값을 dwSeconds 의 2배의 값으로 설정하고,
	WT_EXECUTEONLYONCE 플래그를 사용하므로서 TimerRoutineEx_ 루틴이 
	RegisterWaitForSingleObject()의 timeout(TimerOrWaitFired==1)한번만 실행되게 한다.
 */
bool CCallbackTimerEx::CallOnce(WAITORTIMERCALLBACK timerRoutine,LPVOID pContext,DWORD dwSeconds)
{
	if(!timerRoutine) 
		timerRoutine = (WAITORTIMERCALLBACK)TimerRoutineEx_;

	// auto reset 
	m_hTimer = CreateWaitableTimer(NULL,FALSE,NULL);
	if(!m_hTimer)
	{
		SC_ERROR("CreateWaitableTimer() failed.\n");
		return false;
	}

	ULONG ulMilliSeconds = dwSeconds * 1000;

	m_liDueTime.QuadPart = (int)(2*ulMilliSeconds) * -10000;	

	if (!SetWaitableTimer(m_hTimer, &m_liDueTime, 0, NULL, NULL, 0))
	{
		SC_ERROR("SetWaitableTimer() failed.\n");
		ClearTimer();
		return false;
	}

	DWORD dwFlag = WT_EXECUTEONLYONCE;

	if(!RegisterWaitForSingleObject(&m_hWaitObject,m_hTimer,timerRoutine,pContext,ulMilliSeconds,dwFlag))
	{
		SC_ERROR("RegisterWaitForSingleObject() failed.\n");
		ClearTimer();
		return false;
	}

#ifdef _DEBUG
	DebugPrint("Start Time = [%ld]\n",GetTickCount());
#endif

	return true;
}