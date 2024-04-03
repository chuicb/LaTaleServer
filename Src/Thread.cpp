// Thread.cpp: implementation of the CThread class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Thread.h"
#include "Timer.h"

#include <process.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CThread::CThread() : m_hThread(NULL),m_dwThreadID(0L),m_hStopEvent(NULL)
{
	m_dwFrames  = 0L;
	m_fLastTime = 0.f;
	m_fFPS = 0.f;
}

CThread::~CThread()
{
	SAFE_CLOSEHANDLE(m_hThread);
	SAFE_CLOSEHANDLE(m_hStopEvent);
}

bool CThread::Create(THREADPROC threadProc, LPVOID lpData)
{
	if(!threadProc) return false;

	m_hStopEvent = ::CreateEvent(NULL,FALSE,FALSE,NULL);
	if(m_hStopEvent == NULL)
	{
		SC_ERROR("CreateEvent failed.\n");
		return false;
	}

	// CreateThread 함수는 c runtime 함수 관련 초기화를 하지 않는다. strtok 같은 함수가 각 thread 단위 저장소에 
	//  파싱을 위한 문자열을 저장한다. 고로 _beginthreadex를 사용한다
	m_hThread = (HANDLE)_beginthreadex(NULL,0,(unsigned int (__stdcall *)(void*))threadProc,lpData,CREATE_SUSPENDED,(unsigned int*)&m_dwThreadID);
	//m_hThread = ::CreateThread(NULL,0,threadProc,lpData,CREATE_SUSPENDED,&m_dwThreadID);
	if(m_hThread == NULL)
	{
		SC_ERROR("CreateThread() failed\n");

		SAFE_CLOSEHANDLE(m_hStopEvent);
		return false;
	}

	return true;
}

HANDLE CThread::GetThreadHandle() const
{
	return m_hThread;
}

void CThread::Stop()
{
	::SetEvent(m_hStopEvent);
}

void CThread::Run() const
{
	::ResumeThread(m_hThread);
}

void CThread::Pause() const
{	
	::SuspendThread(m_hThread);
}

// Stop()에 의해 Thread가 중단될 때까지 대기용도
bool CThread::WaitForStop(DWORD dwTimeout) const
{
	if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hThread,dwTimeout))
	{
		return true;
	}
	return false;
}

DWORD CThread::GetThreadID() const
{
	return m_dwThreadID;
}

void CThread::SetPriorityClass(DWORD dwPriorityClass)
{
	// Scheduling Priorities : ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1042/dllproc/base/scheduling_priorities.htm
	//
	::SetPriorityClass(GetCurrentProcess(),dwPriorityClass);		// 이후의 모든 쓰레드에 영향을 미침
	//PrintPriorityInfo();
}

void CThread::SetThreadPriority(DWORD dwThreadPriority)
{
	::SetThreadPriority(GetThreadHandle(),dwThreadPriority);
	PrintPriorityInfo();
}

void CThread::PrintPriorityInfo()
{
	HANDLE hProcess = ::GetCurrentProcess();
	DWORD dwPriorityClass = ::GetPriorityClass(hProcess);
	DWORD dwThreadPriority = ::GetThreadPriority(GetThreadHandle());

	DebugPrint("CThread[%ld]::Priority Class(0x%x) : \n",GetThreadHandle(),dwPriorityClass);
	if(dwPriorityClass & NORMAL_PRIORITY_CLASS)
		DebugPrint("\tNORMAL_PRIORITY_CLASS\n");
	if(dwPriorityClass & IDLE_PRIORITY_CLASS)
		DebugPrint("\tIDLE_PRIORITY_CLASS\n");
	if(dwPriorityClass & HIGH_PRIORITY_CLASS)
		DebugPrint("\tHIGH_PRIORITY_CLASS\n");
	if(dwPriorityClass & REALTIME_PRIORITY_CLASS)
		DebugPrint("\tREALTIME_PRIORITY_CLASS\n");
	if(dwPriorityClass & BELOW_NORMAL_PRIORITY_CLASS)
		DebugPrint("\tBELOW_NORMAL_PRIORITY_CLASS\n");
	if(dwPriorityClass & ABOVE_NORMAL_PRIORITY_CLASS)
		DebugPrint("\tABOVE_NORMAL_PRIORITY_CLASS\n");

	DebugPrint("CThread[%ld]::Thread Priority(0x%x) : \n",GetThreadHandle(),dwThreadPriority);
	if(dwThreadPriority == THREAD_PRIORITY_LOWEST)
		DebugPrint("\tTHREAD_PRIORITY_LOWEST\n");
	else if(dwThreadPriority == THREAD_PRIORITY_BELOW_NORMAL)
		DebugPrint("\tTHREAD_PRIORITY_BELOW_NORMAL\n");
	else if(dwThreadPriority == THREAD_PRIORITY_NORMAL)
		DebugPrint("\tTHREAD_PRIORITY_NORMAL\n");
	else if(dwThreadPriority == THREAD_PRIORITY_HIGHEST)
		DebugPrint("\tTHREAD_PRIORITY_HIGHEST\n");
	else if(dwThreadPriority == THREAD_PRIORITY_ABOVE_NORMAL)
		DebugPrint("\tTHREAD_PRIORITY_ABOVE_NORMAL\n");
	else if(dwThreadPriority == THREAD_PRIORITY_ABOVE_NORMAL)
		DebugPrint("\tTHREAD_PRIORITY_ABOVE_NORMAL\n");
	else if(dwThreadPriority == THREAD_PRIORITY_ERROR_RETURN)
		DebugPrint("\tTHREAD_PRIORITY_ERROR_RETURN\n");
	else if(dwThreadPriority == THREAD_PRIORITY_TIME_CRITICAL)
		DebugPrint("\tTHREAD_PRIORITY_TIME_CRITICAL\n");
	else if(dwThreadPriority == THREAD_PRIORITY_IDLE)
		DebugPrint("\tTHREAD_PRIORITY_IDLE\n");
}

// Frame 계산
void CThread::CheckFPS(float fCurTime)
{
	++m_dwFrames;
	if((fCurTime-m_fLastTime) > 1.0f )					// 1초마다 Update
	{ 
		m_fFPS    = m_dwFrames / (fCurTime - m_fLastTime);
		m_fLastTime = fCurTime;
		m_dwFrames  = 0;
	}	
}
