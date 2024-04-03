// ServerExecutionManager.h

#pragma once

/*
 *	
		Global 하게 존재하며, 서버상의 모든 Thread 목록 관리 및 실행/종료 주관
		실행은 등록된 순서대로 시작되고, 종료는 역순으로 하나씩 차례대로 완전 종료시킨다
 */

#include "Thread.h"
#include "LockObject.h"

typedef struct _THREAD_INFO
{
	int			isActive;			// TRUE,FALSE
	int			eThreadType;		
	DWORD		dwThreadID;
	CThread*	pThread;
}THREAD_INFO,*PTHREAD_INFO;

class CServerExecutionManager
{
public:
	enum {FORCE_TERMINATE = 0,SET_STOPEVENT,POSTSTATUS_IOCPTHREAD};
	enum {THREADTYPE_NORMAL = 0,THREADTYPE_IOCPTHREAD};

	CServerExecutionManager(void);
	virtual ~CServerExecutionManager(void);


	bool Register(DWORD dwThreadID,CThread* pThread,int eThreadType = THREADTYPE_NORMAL);
	bool Unregister(DWORD dwThreadID);
	bool UnRegisterAll();

	void StopAll(int eStopMethod);
	bool StopThread(DWORD dwThreadID,int eStopMethod);

	void ResumeAll();
	bool ResumeThread(DWORD dwThreadID);

	// CListenSocket으로 부터의 새로운 세션 생성을 방지		
	virtual void BlockNewConnection(){m_bBlockedNewConnection = true;}
	virtual void AllowNewConnection(){m_bBlockedNewConnection = false;}
	virtual bool IsBlockedNewConnection(){return m_bBlockedNewConnection;}

	// 클라이언트로부터의 모든 수신 패킷이 무시됨			
	virtual void BlockReceivePacket();
	virtual void AllowReceivePacket();

private:

	enum{MAX_THREADS = 30};

	bool			m_bBlockedNewConnection;

	// Debugging 용이 도모 : array 사용
	PTHREAD_INFO	m_pThreadInfoList[MAX_THREADS];
	int				m_nThreadCount;

	CLockObject		m_LockObject;

private:
	CThread* FindThread(DWORD dwThreadID);
};
