#include "StdAfx.h"
#include ".\waitabletimer.h"

CWaitableTimer::CWaitableTimer(void) : m_hTimer(NULL)
{
}

CWaitableTimer::~CWaitableTimer(void)
{
}

bool CWaitableTimer::Create(TCHAR* pszTimerName)
{
	m_hTimer = CreateWaitableTimer(NULL,FALSE,(LPCTSTR)pszTimerName);
	if(!m_hTimer)
	{
		SC_ERROR3("CWaitableTimer::Create(",pszTimerName,") failed.\n");
		return false;
	}

	m_liDueTime.QuadPart=-100000000;	// 10 sec

	return true;
}

void CWaitableTimer::Destroy()
{
	if(m_hTimer) ::CloseHandle(m_hTimer);
}

void CWaitableTimer::Pause()
{
	CancelWaitableTimer(m_hTimer);
}

bool CWaitableTimer::Start(LARGE_INTEGER liDueTime)
{
	m_liDueTime = liDueTime;

	// Set a timer to wait for liDueTime seconds.
	if (!SetWaitableTimer(m_hTimer, &liDueTime, 0, NULL, NULL, 0))
	{
		SC_ERROR("CWaitableTimer::Start() failed.\n");
		return false;
	}
	return true;
}

void CWaitableTimer::Wait()
{
	if(::WaitForSingleObject(m_hTimer,INFINITE) != WAIT_OBJECT_0)
	{
		SC_ERROR("CWaitableTimer::Wait() failed.\n");
	}

	DebugPrint("CWaitableTimer(%ld) was signaled.\n",m_hTimer);
}