// SimpleServerTemplate.inl

#include "StdAfx.h"
#include ".\simpleservertemplate.h"
#include "SessionManager2.h"

template<class T_IOCPThread> 
CSimpleServerTemplate<T_IOCPThread>::CSimpleServerTemplate(void) : 
m_nWorkerThreadCount(0)
,m_usServerPort(10000)
,m_usWorldID(0)
,m_usServerID(0)
{
}

template<class T_IOCPThread> 
CSimpleServerTemplate<T_IOCPThread>::~CSimpleServerTemplate(void)
{
}

template<class T_IOCPThread>
bool CSimpleServerTemplate<T_IOCPThread>::Init(int nWorkerThreadCount)
{
	WSADATA wsaData;
	if(::WSAStartup(MAKEWORD(2,2),&wsaData) == SOCKET_ERROR)
	{
		SC_WSAERROR("WSAStartup was failed\n");
		return false;
	}

	// Scheduling Priorities : ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1042/dllproc/base/scheduling_priorities.htm
	//Set PriorityClass & ThreadPriority
	//{
		::SetPriorityClass(GetCurrentProcess(),NORMAL_PRIORITY_CLASS);	// 모든 쓰레드에 영향을 줌
	//}

	if(!GetIOCPMgr().Create())
	{
		return false;
	}

	if(!OnStartup()) 
	{
		return false;
	}

	m_nWorkerThreadCount = nWorkerThreadCount;

	return true;
}

template<class T_IOCPThread>
void CSimpleServerTemplate<T_IOCPThread>::Exit(void)
{
	OnCleanup();

	::WSACleanup();
}

template<class T_IOCPThread>
int CSimpleServerTemplate<T_IOCPThread>::RunServer(void)
{
	if(CThread::Create(CSimpleServerTemplate<T_IOCPThread>::ServerTemplateProc_,(CSimpleServerTemplate<T_IOCPThread>*)this))
	{
		CThread::Run();
		//CThread::WaitForStop(INFINITE);
		return 0;
	}
	return -1;
}

#pragma warning (disable : 4127)

template<class T_IOCPThread> 
DWORD WINAPI CSimpleServerTemplate<T_IOCPThread>::ServerTemplateProc_(LPVOID lpData)
{
	CSimpleServerTemplate* pThis = (CSimpleServerTemplate*) lpData;
	if(!pThis) return 1;

	SOCKET newSocket;

	CSessionContext* pSessionContext = NULL;

	//if(!pThis->CreateIOCPWorkerThread()) 
	//	return 1L;

	int nWorkerThreadCount = pThis->GetWorkerThreadCount();

	if(pThis->CListenSocket::Create(pThis->GetServerPort()))
	{
		for(int i=0;i<nWorkerThreadCount;++i)
		{
			pThis->m_WorkerThreads[i].SetIOCPHandle(GetIOCPMgr().GetHandle());
			pThis->m_WorkerThreads[i].Create(IOCPThread2Proc_,(LPVOID)&(pThis->m_WorkerThreads[i]));
			pThis->m_hWorkerThreads[i] = pThis->m_WorkerThreads[i].GetThreadHandle();
			pThis->m_WorkerThreads[i].Run();
		}

		while(true)
		{
			newSocket = pThis->CListenSocket::Accept();
			if(INVALID_SOCKET == newSocket)
			{
				DWORD dwError = WSAGetLastError();

				TRACE("Accept() failed. dwError == [%d]\n",dwError);

				if(dwError == WSAEINTR)
				{
					// ^C or ^Break
					break; 

				}
				continue;
			}
			else
			{
				pSessionContext = pThis->Associate(newSocket);
				if(!pSessionContext)
				{
					//__leave;
					continue;
				}
			}

			if(WAIT_OBJECT_0 == ::WaitForSingleObject(pThis->GetThreadHandle(),0)) break;

			// post accept status
			if(pSessionContext)
			{
				pSessionContext->SetIOOperation(IO_ACCEPT);

				//lpSocketContext ==> SessionID 로 대체
				//GetIOCPMgr().PostStatus(1,(DWORD)lpSocketContext,&lpSocketContext->ioContextForRecv.overlapped);
				GetIOCPMgr().PostStatus(1,(DWORD)pSessionContext->GetSessionID(),pSessionContext->GetOverlapped());
			}
		}

		if(GetIOCPMgr().GetHandle())
		{
			// Cause worker threads to exit
			for(int i=0;i<nWorkerThreadCount;++i)
			{
				GetIOCPMgr().PostStatus(0,0,NULL);
			}
		}

		if(pThis)
		{
			::WaitForMultipleObjects(nWorkerThreadCount,pThis->m_hWorkerThreads,TRUE,1000);
		}

		for(int i=0;i<nWorkerThreadCount;++i)
		{
			CloseHandle(pThis->m_hWorkerThreads[i]);
		}
	}

	return 0L;
}
#pragma warning (default : 4127)


template<class T_IOCPThread>
bool CSimpleServerTemplate<T_IOCPThread>::CreateWorkerThread()
{
	CSystemInfo systemInfo;
	if(m_nWorkerThreadCount < 1)
	{
		m_nWorkerThreadCount = systemInfo.GetCPUCount() * 2;
	}

	ZeroMemory(m_hWorkerThreads,sizeof(m_hWorkerThreads));

	return true;
}

template<class T_IOCPThread> 
CSessionContext* CSimpleServerTemplate<T_IOCPThread>::Associate(SOCKET newSocket)
{
	UINT uiInstanceID = 0;
	UINT uiSessionID = 0;
	CSessionContext* pSessionContext =  GetSessionMgr2()->NewSession(newSocket,uiInstanceID);
	if(!pSessionContext)
	{
		SC_ERROR("CSessionManager::AddSession() was failed\n");
		GetSessionMgr2()->CloseSession(pSessionContext);
		return NULL;
	}
	uiSessionID = pSessionContext->GetSessionID();

	if(!GetIOCPMgr().Associate((HANDLE)newSocket,(DWORD)uiSessionID))
	{
		SC_ERROR("CIOCP::Associate() was failed\n");
		GetSessionMgr2()->CloseSession(pSessionContext);
		GetSessionMgr2()->DeleteSession(uiSessionID);
		return NULL;
	}
	return pSessionContext;
}
#pragma warning(default : 4311)
