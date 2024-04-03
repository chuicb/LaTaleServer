// Thread_Base.cpp: implementation of the CThread_Base class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Thread_Base.h"
#include "Timer.h"

//#include "LockObject.h"
//#include "GuardLock.h"
//
//#include "myAutoPtr.h"

//#include "CPacketProcManager.h"
//#include "SessionManager2.h"
//#include "PacketProcDefines.h"

#include "PacketMsgQueue.h"

#include <process.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CThread_Base::CThread_Base() : m_hThread(NULL),m_dwThreadID(0L),m_hStopEvent(NULL)
{
	m_dwFrames  = 0L;
	m_fLastTime = 0.f;
	m_fFPS = 0.f;
}

CThread_Base::~CThread_Base()
{
	SAFE_CLOSEHANDLE(m_hThread);
	SAFE_CLOSEHANDLE(m_hStopEvent);
}

bool CThread_Base::Create(LPVOID lpData)
{
	m_hStopEvent = ::CreateEvent(NULL,FALSE,FALSE,NULL);
	if(m_hStopEvent == NULL)
	{
		SC_ERROR("CreateEvent failed.\n");
		return false;
	}

	// CreateThread 함수는 c runtime 함수 관련 초기화를 하지 않는다. strtok 같은 함수가 각 thread 단위 저장소에 
	//  파싱을 위한 문자열을 저장한다. 고로 _beginthreadex를 사용한다
	//m_hThread = ::CreateThread(NULL,0,threadProc,lpData,CREATE_SUSPENDED,&m_dwThreadID);

	m_hThread = (HANDLE)_beginthreadex(NULL,0,
		(unsigned int (__stdcall *)(void*))CThread_Base::ThreadProc,lpData,CREATE_SUSPENDED,(unsigned int*)&m_dwThreadID);

	if(m_hThread == NULL)
	{
		SC_ERROR("CreateThread() failed\n");

		SAFE_CLOSEHANDLE(m_hStopEvent);
		return false;
	}

	return true;
}

HANDLE CThread_Base::GetThreadHandle() const
{
	return m_hThread;
}

void CThread_Base::Stop()
{
	::SetEvent(m_hStopEvent);
}

void CThread_Base::Run() const
{
	::ResumeThread(m_hThread);
}

void CThread_Base::Pause() const
{	
	::SuspendThread(m_hThread);
}

// Stop()에 의해 Thread가 중단될 때까지 대기용도
bool CThread_Base::WaitForStop(DWORD dwTimeout) const
{
	if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hThread,dwTimeout))
	{
		return true;
	}
	return false;
}

DWORD CThread_Base::GetThreadID() const
{
	return m_dwThreadID;
}

void CThread_Base::SetPriorityClass(DWORD dwPriorityClass)
{
	// Scheduling Priorities : ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1042/dllproc/base/scheduling_priorities.htm
	//
	::SetPriorityClass(GetCurrentProcess(),dwPriorityClass);		// 이후의 모든 쓰레드에 영향을 미침
	//PrintPriorityInfo();
}

void CThread_Base::SetThreadPriority(DWORD dwThreadPriority)
{
	::SetThreadPriority(GetThreadHandle(),dwThreadPriority);
	PrintPriorityInfo();
}

void CThread_Base::PrintPriorityInfo()
{
	HANDLE hProcess = ::GetCurrentProcess();
	DWORD dwPriorityClass = ::GetPriorityClass(hProcess);
	DWORD dwThreadPriority = ::GetThreadPriority(GetThreadHandle());

	DebugPrint("CThread_Base[%ld]::Priority Class(0x%x) : \n",GetThreadHandle(),dwPriorityClass);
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

	DebugPrint("CThread_Base[%ld]::Thread Priority(0x%x) : \n",GetThreadHandle(),dwThreadPriority);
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
void CThread_Base::CheckFPS(float fCurTime)
{
	++m_dwFrames;
	if((fCurTime-m_fLastTime) > 1.0f )					// 1초마다 Update
	{ 
		m_fFPS    = m_dwFrames / (fCurTime - m_fLastTime);
		m_fLastTime = fCurTime;
		m_dwFrames  = 0;
	}	
}

#pragma warning (disable : 4127)

DWORD WINAPI CThread_Base::ThreadProc(LPVOID lpData)
{
	CThread_Base* pThis = (CThread_Base*) lpData;
	if(!pThis)
		return 1L;

	if(pThis->OnStartup())
	{
		float fCurTime = 0.f;

		while(true)
		{
			fCurTime = DXUtil_Timer(TIMER_GETABSOLUTETIME);

			if(!pThis->Input(fCurTime)) break;

			if(WAIT_OBJECT_0 == ::WaitForSingleObject(pThis->m_hStopEvent,1)) break;

			if(!pThis->Update(fCurTime)) break;
		}
	}

	pThis->OnCleanup();

	return 0L;
}
#pragma warning (default : 4127)
//
//bool CThread_Base::ProcessMsg(CPacketMsg* pMsg)
//{
//	if(!pMsg)
//		return false;
//
//#ifdef _DEBUG
//	static DWORD dwProcessed = 0;
//	DebugPrint("CServerMainThread_Tool::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
//		pMsg->GetLength(),pMsg->GetKey(),pMsg->GetPacketID(),GetFPS());
//#endif	
//
//	LPPACKET_PROC pPacketProc = GetPacketProcManager(LPPACKET_PROC)->FindProc(pMsg->GetPacketID());
//	if(pPacketProc)
//	{
//		CSessionContext* pSessionContext = GetSessionMgr2()->Find(pMsg->GetSessionID());
//		if(!pSessionContext)
//		{
//			//if(pMsg->GetPacketID() != O2G_OSP_PACKET && pMsg->GetPacketID() != WORLD_SS_LEAVE)
//			//	return false;
//
//			// 이하...  pSessionContext에 대한 NULL 체크 필수 !!!
//		}
//
//		CmyAutoPtr<CSessionContext> apSessionContext(pSessionContext);
//		pPacketProc(GetThis(),pSessionContext,pMsg);
//	}
//
//	return true;
//}

bool CThread_Base::Input(float fCurTime)
{
	UNREFERENCED_PARAMETER(fCurTime);

//	USHORT usMsgEntryCount = (USHORT)GetPacketMsgQueue()->Size();
//	if(usMsgEntryCount > 0)
//	{
//#ifdef _DEBUG
//		DebugPrint("MsgQueue size=[%d]\n",usMsgEntryCount);
//#else
//		if(usMsgEntryCount > 100)
//			DebugPrint("MsgQueue size=[%d]\n",usMsgEntryCount);
//#endif
//#endif		
//		CPacketMsg* pMsg = NULL;
//		if(GetPacketMsgQueue()->PopHead(&pMsg))
//		{
//			ProcessMsg(pMsg);
//			GetPacketMsgQueue()->Free(pMsg);
//		}
//	}

	return true;
}

bool CThread_Base::Update(float fCurTime)
{
	CheckFPS(fCurTime);

	return true;
}