#pragma once

#include "CListenSocket.h"
#include "Thread.h"
#include "CIOCP.h"

#define MAX_WORKERTHREADS	10

class CSessionContext;

template<class T_IOCPThread> 
class CSimpleServerTemplate :
	public CListenSocket
	, public CThread
	, public CIOCP

{
public:
	CSimpleServerTemplate(void);
	virtual ~CSimpleServerTemplate(void);
	
	bool Init(int nWorkerThreadCount = 0);
	void Exit(void);

	virtual bool OnStartup(void) = 0;
	virtual void OnCleanup(void) = 0;
	int RunServer(void);

	static DWORD WINAPI ServerTemplateProc_(LPVOID lpData);

	int GetWorkerThreadCount(){return m_nWorkerThreadCount;}
	void SetWorkerThreadCount(int nThreads){m_nWorkerThreadCount = nThreads;}

	USHORT GetServerPort(){return m_usServerPort;}
	void SetServerPort(USHORT usPort){m_usServerPort = usPort;}

	CSessionContext* Associate(SOCKET newSocket);

private:

	USHORT	m_usServerPort;
	USHORT	m_usWorldID;
	USHORT	m_usServerID;

	int m_nWorkerThreadCount;
	HANDLE m_hWorkerThreads[MAX_WORKERTHREADS];
	T_IOCPThread m_WorkerThreads[MAX_WORKERTHREADS];

public:
	bool CreateWorkerThread();
};

#include "SimpleServerTemplate.inl"