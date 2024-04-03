// CServerTemplate.inl: implementation of the CServerTemplate class.
//
//////////////////////////////////////////////////////////////////////

#include "CSystemInfo.h"
#include "CSessionManager.h"

#pragma warning(disable : 4311 4201 4244)

#include <MMSystem.h>


#ifdef USING_LATALE_CIPHER
	#include "../LataleCipher/LataleCipher.h"
#ifdef LATALE_CIPHER_DLL
	#pragma comment(lib,"CSAuth_MD.lib")
#else
	//#pragma comment(lib,"LataleCipherLIbD.lib")
#endif

#endif


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

template<class T_IOCPThread> 
inline CServerTemplate<T_IOCPThread>::CServerTemplate() : m_nIOCPWorkerThreadCount(0)
{

}

template<class T_IOCPThread> 
inline CServerTemplate<T_IOCPThread>::~CServerTemplate()
{

}

template<class T_IOCPThread> 
inline bool CServerTemplate<T_IOCPThread>::Init(SERVER_MODE serverMode)
{
	// CNTService 관련 설정
	//{
		SetServerMode(serverMode);

		if(GetServerMode() == SERVERMODE_SERVICE)
		{
		}
	//}

	// Sleep(1)  : 16ms ==> 2ms
	timeBeginPeriod(1);

	// Server 설정(SessionManager,WinSock,IOCP)
	//{
		// LataleGameServerApp::OnStartup()으로 이동
		//GetSessionMgr()->Init(m_MaxClientCount);

		WSADATA wsaData;
		if(::WSAStartup(MAKEWORD(2,2),&wsaData) == SOCKET_ERROR)
		{
			SC_WSAERROR("WSAStartup was failed\n");
			return false;
		}

		if(!GetIOCPMgr().Create())
		{
			//::WSACleanup();
			return false;
		}

		// Scheduling Priorities : ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1042/dllproc/base/scheduling_priorities.htm
		//Set PriorityClass & ThreadPriority
		//{
			::SetPriorityClass(GetCurrentProcess(),NORMAL_PRIORITY_CLASS);	// 모든 쓰레드에 영향을 줌
		//}

		if(!OnStartup()) 
		{
			//::WSACleanup();
			return false;
		}


#ifdef USING_LATALE_CIPHER
		if(!Cipher_Init())
			return false;
		Cipher_SetMode(1);
#endif
	//}

	return true;
}

template<class T_IOCPThread> 
inline bool CServerTemplate<T_IOCPThread>::Exit()
{
	OnCleanup();

#ifdef USING_LATALE_CIPHER
	Cipher_Exit();
#endif

	::WSACleanup();

	timeEndPeriod(1);

	return true;
}

//template<class T_IOCPThread> 
//inline bool CServerTemplate<T_IOCPThread>::OnStartup()
//{
//	return true;
//}
//
//template<class T_IOCPThread> 
//inline bool CServerTemplate<T_IOCPThread>::OnCleanup()
//{
//	return true;
//}

template<class T_IOCPThread> 
inline bool CServerTemplate<T_IOCPThread>::CreateIOCPWorkerThread(int &nCount, T_IOCPThread** pThreads,HANDLE** pThreadHandles)
{
	CSystemInfo systemInfo;
	if(nCount < 1)
		nCount = systemInfo.GetCPUCount() * 2;

	*pThreadHandles = (HANDLE*)new HANDLE[nCount];
	if(!*pThreadHandles) return false;

	ZeroMemory(*pThreadHandles,sizeof(HANDLE)*nCount);

	// create worker threads
	*pThreads = (T_IOCPThread*) new T_IOCPThread[nCount];
	if(!*pThreads) return false;

	return true;
}



extern void WINAPI Service_Main(DWORD argc,LPTSTR argv[]);

template<class T_IOCPThread> 
void CServerTemplate<T_IOCPThread>::RunServer()
{
	if(GetServerMode() == SERVERMODE_SERVICE)
	{
		if(!CNTService::RegisterServiceMain((TCHAR*)GetServiceName(),Service_Main))
		{
			return;
		}
	}
	else
	{
		if(CThread::Create(CServerTemplate<T_IOCPThread>::_ServerThreadProc,(CServerTemplate<T_IOCPThread>*)this))
		{
			CThread::Run();
			CThread::WaitForStop(INFINITE);
		}
	}
}

template<class T_IOCPThread> 
void CServerTemplate<T_IOCPThread>::SetIOCPWorkerThreadCount(int nCount)
{
	m_nIOCPWorkerThreadCount = nCount;
}

template<class T_IOCPThread> 
void CServerTemplate<T_IOCPThread>::StopServer()
{
	CListenSocket::SetConnectable(false);
	CListenSocket::Close();
}

#pragma warning (disable : 4127)

template<class T_IOCPThread> 
DWORD WINAPI CServerTemplate<T_IOCPThread>::_ServerThreadProc(LPVOID lpData)
{
	CServerTemplate* pThis = (CServerTemplate*) lpData;
	if(!pThis) return 1;

	SOCKET newSocket;
	int nWorkerThreadCount = 0;
	T_IOCPThread* pIOCPThreads = NULL;
	HANDLE* pThreadHandles = NULL;
	LPSOCKET_CONTEXT lpSocketContext = NULL;

	nWorkerThreadCount = pThis->GetIOCPWorkerThreadCount();

	if(!pThis->CreateIOCPWorkerThread(nWorkerThreadCount,&pIOCPThreads,&pThreadHandles)) return 1L;

	pThis->SetIOCPWorkerThreadCount(nWorkerThreadCount);

	if(pThis->GetServerMode() == SERVERMODE_SERVICE)
		pThis->SetServiceStatus(SERVICE_START_PENDING);

	__try
	{
		for(int i=0;i<nWorkerThreadCount;++i)
		{
			pIOCPThreads[i].SetIOCPHandle(GetIOCPMgr().GetHandle());
			//pIOCPThreads[i].Create(pIOCPThreads[i].ThreadProc,(LPVOID)&pIOCPThreads[i]);
			pIOCPThreads[i].Create(IOCPThreadProc_,(LPVOID)&pIOCPThreads[i]);
			pThreadHandles[i] = pIOCPThreads[i].GetThreadHandle();
			pIOCPThreads[i].Run();
		}

		if(!pThis->CListenSocket::Create(pThis->GetServerPort())) __leave;

		while(true)
		{
			newSocket = pThis->CListenSocket::Accept();
			if(INVALID_SOCKET == newSocket)
			{
				DWORD dwError = WSAGetLastError();

				TCHAR szBuf[128];
				_stprintf(szBuf,"Accept() failed. dwError == [%d]\n",dwError);
				OutputDebugString(szBuf);

				if(dwError == WSAEINTR)
				{
					// ^C or ^Break
					//SC_WSAERROR("CServerTemplate<T_IOCPThread>::CListenSocket_accept() was failed\n");
					__leave; 

				}
				else if(dwError == WSAECONNREFUSED)
				{
					//ConditionFunc()'s return value == CF_REJECT일 때도 들어옴.
					_stprintf(szBuf,"pThis->CListenSocket::Accept() failed. dwError == [WSAECONNREFUSED] newSocket=[%d]\n",newSocket);
					SC_ERROR(szBuf);
					continue;
				}
				else
				{
					SC_WSAERROR("Accept() was failed\n");
					continue;
				}
			}
			else
			{
				lpSocketContext = pThis->Associate(newSocket,IO_READ);
				if(!lpSocketContext)
				{
					//__leave;
					continue;
				}
			}

			// post accept status
			if(lpSocketContext)
			{
				lpSocketContext->ioContextForRecv.ioOperation = IO_ACCEPT;
				GetIOCPMgr().PostStatus(1,(DWORD)lpSocketContext->uiSessionID,&lpSocketContext->ioContextForRecv.overlapped);
			}

			if(WAIT_OBJECT_0 == ::WaitForSingleObject(pThis->GetThreadHandle(),0)) __leave;
		}
	}
	__finally
	{
		if(GetIOCPMgr().GetHandle())
		{
			// Cause worker threads to exit
			for(int i=0;i<nWorkerThreadCount;++i)
			{
				GetIOCPMgr().PostStatus(0,0,NULL);
			}
		}

		if(pThreadHandles)
		{
			//DWORD dwReturn = 
			::WaitForMultipleObjects(nWorkerThreadCount,pThreadHandles,TRUE,INFINITE);
			//if(dwReturn == WAIT_TIMEOUT)
			//{
			//	Sleep(1000);
			//}
			delete[] pThreadHandles;	
		}

		GetSessionMgr()->CloseAllSessions();
	}


	if(pIOCPThreads)
	{
		Sleep(500);
		delete[] pIOCPThreads;
	}

	if(pThis->GetServerMode() == SERVERMODE_SERVICE)
		pThis->CNTService::SetServiceStatus(SERVICE_STOPPED);

	return 0L;
}
#pragma warning (default : 4127)


////////////////////////////////////////////////////////////////////////////////////


template<class T_IOCPThread> 
inline LPSOCKET_CONTEXT CServerTemplate<T_IOCPThread>::Associate(SOCKET newSocket, IO_OPERATION ioType)
{
	LPSOCKET_CONTEXT lpSocketContext =  GetSessionMgr()->AddSession(newSocket,ioType);
	if(!lpSocketContext)
	{
		SC_ERROR("CSessionManager::AddSession() was failed\n");
		::closesocket(newSocket);
		return NULL;
	}

	// for test
	static int s_iNewCnt = 0;
	DebugPrint("Context New Cnt = %d, SessionID = %d, Socket = %d\n", ++s_iNewCnt, lpSocketContext->uiSessionID, lpSocketContext->socket);
	// --------------- end
	
	if(!GetIOCPMgr().Associate((HANDLE)newSocket,(DWORD)lpSocketContext->uiSessionID))
	{
		SC_ERROR("CIOCP::Associate() was failed\n");
		GetSessionMgr()->CloseSession(lpSocketContext);
		GetSessionMgr()->DeleteSession(lpSocketContext);
		return NULL;
	}
	return lpSocketContext;
}
/*

template<class T_IOCPThread>
inline DWORD CServerTemplate<T_IOCPThread>::OnServiceCtrlStop()
{
	SetServiceStatus(SERVICE_STOP_PENDING);
	CThread::Stop();

	return NO_ERROR;
}

template<class T_IOCPThread>
inline DWORD CServerTemplate<T_IOCPThread>::OnServiceCtrlShutdown()
{
	return OnServiceCtrlStop();
}


*/

#pragma warning(default : 4311 4201 4244)
