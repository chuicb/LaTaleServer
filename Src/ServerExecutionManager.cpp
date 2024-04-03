// ServerExecutionManager.cpp

#include "StdAfx.h"
#include "ServerExecutionManager.h"

#include "GuardLock.h"

CServerExecutionManager::CServerExecutionManager(void) : m_nThreadCount(0),m_bBlockedNewConnection(false)
{
	memset(m_pThreadInfoList,0,sizeof(THREAD_INFO)*MAX_THREADS);
}

CServerExecutionManager::~CServerExecutionManager(void)
{
}

// 새로운 쓰레드를 등록
bool CServerExecutionManager::Register(DWORD dwThreadID,CThread* pThread,int eThreadType )
{
	if(dwThreadID <= 0 || pThread == NULL)
	{
		return false;
	}

	CGuardLock guard(&m_LockObject);

	if(m_nThreadCount+1 < MAX_THREADS)
	{
		++m_nThreadCount;
		m_pThreadInfoList[m_nThreadCount]->isActive = TRUE;
		m_pThreadInfoList[m_nThreadCount]->eThreadType = eThreadType;
		m_pThreadInfoList[m_nThreadCount]->dwThreadID = dwThreadID;
		m_pThreadInfoList[m_nThreadCount]->pThread = pThread;
	}

	return true;
}

// Unregister된 쓰레드의 종료는 책임지지 않는다. 별도의 방법으로 해당 쓰레드에 대한 종료를 수행 필요
bool CServerExecutionManager::Unregister(DWORD dwThreadID)
{
	if(dwThreadID <= 0)
	{
		return false;
	}

	CGuardLock guard(&m_LockObject);

	for(int i=0;i<MAX_THREADS;++i)
	{
		if(m_pThreadInfoList[i]->dwThreadID == dwThreadID)
		{
			m_pThreadInfoList[i]->isActive = FALSE;
		}
	}

	return true;
}


bool CServerExecutionManager::UnRegisterAll()
{
	CGuardLock guard(&m_LockObject);

	for(int i=0;i<MAX_THREADS;++i)
	{
		m_pThreadInfoList[i]->isActive = FALSE;
	}

	return true;
}

// 내부용 함수로만 사용 권장. Lock 미지원
CThread* CServerExecutionManager::FindThread(DWORD dwThreadID)
{
	for(int i=0;i<MAX_THREADS;++i)
	{
		if(m_pThreadInfoList[i]->dwThreadID == dwThreadID)
			return m_pThreadInfoList[i]->pThread;
	}
	return NULL;
}

// 등록된 모든 쓰레드 실행
void CServerExecutionManager::ResumeAll()
{
	CGuardLock guard(&m_LockObject);

	for(int i=0;i<MAX_THREADS;++i)
	{
		if(m_pThreadInfoList[i]->isActive && m_pThreadInfoList[i]->pThread)
			m_pThreadInfoList[i]->pThread->Run();
	}
}

// 특정 쓰레드만 실행
bool CServerExecutionManager::ResumeThread(DWORD dwThreadID)
{
	CGuardLock guard(&m_LockObject);

	CThread* pThread = FindThread(dwThreadID);
	if(!pThread)
		return false;

	pThread->Run();

	return true;
}

bool CServerExecutionManager::StopThread(DWORD dwThreadID,int eStopMethod)
{
	CGuardLock guard(&m_LockObject);

	CThread* pThread = FindThread(dwThreadID);
	if(!pThread)
		return false;

	switch(eStopMethod) 
	{
	case FORCE_TERMINATE:
		{
			return (::TerminateThread(pThread->GetThreadHandle(),0))?true:false;
		}
		break;
	case SET_STOPEVENT:
		{
			pThread->Stop();
			DWORD dwTimeout = 10000L;					// 최대 10초 대기

			return pThread->WaitForStop(dwTimeout);
		}
		break;
	case POSTSTATUS_IOCPTHREAD:
		{
			pThread->Stop();
			DWORD dwTimeout = 10000L;					// 최대 10초 대기

			return pThread->WaitForStop(dwTimeout);
		}
		break;
	default:
		break;
	}

	return false;
}

void CServerExecutionManager::StopAll(int eStopMethod)
{
	CGuardLock guard(&m_LockObject);

	bool bOK = false;
	for(int i=MAX_THREADS-1;i>=0;--i)
	{
		if(m_pThreadInfoList[i]->isActive && m_pThreadInfoList[i]->pThread)
			bOK = StopThread(m_pThreadInfoList[i]->dwThreadID,eStopMethod);
	}
}

void CServerExecutionManager::BlockReceivePacket()
{
	//CGuardLock guard(&m_LockObject);

	//for(int i=0;i<MAX_THREADS;++i)
	//{
	//	if(m_pThreadInfoList[i]->isActive && m_pThreadInfoList[i]->pThread
	//			&& m_pThreadInfoList[m_nThreadCount]->eThreadType == THREADTYPE_IOCPTHREAD)
	//		m_pThreadInfoList[m_nThreadCount]->pThread->Pause();
	//}	
}

void CServerExecutionManager::AllowReceivePacket()
{
	//CGuardLock guard(&m_LockObject);

	//for(int i=0;i<MAX_THREADS;++i)
	//{
	//	if(m_pThreadInfoList[i]->isActive && m_pThreadInfoList[i]->pThread
	//		&& m_pThreadInfoList[m_nThreadCount]->eThreadType == THREADTYPE_IOCPTHREAD)
	//		m_pThreadInfoList[m_nThreadCount]->pThread->Run();
	//}	
}
