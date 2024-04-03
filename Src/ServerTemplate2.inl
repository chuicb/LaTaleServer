// ServerTemplate2.inl

#include "CSystemInfo.h"
#include "IOCPThread2.h"
#include "SessionManager2.h"

#pragma comment(lib,"winmm.lib")

#ifdef USING_LATALE_CIPHER
	#include "PacketMsgQueue.h"
	#include "../LataleCipher/LataleCipher.h"
#ifdef LATALE_CIPHER_DLL
	#pragma comment(lib,"CSAuth_MD.lib")
#else
	//#pragma comment(lib,"LataleCipherLIb.lib")
#endif

extern int g_iCipherLibMode;

#endif

#pragma warning(disable : 4311 4201 4244)

#include <MMSystem.h>

template<class T_IOCPThread> 
inline CServerTemplate2<T_IOCPThread>::CServerTemplate2() : m_nIOCPWorkerThreadCount(0)
{

}

template<class T_IOCPThread> 
inline CServerTemplate2<T_IOCPThread>::~CServerTemplate2()
{

}

template<class T_IOCPThread> 
inline bool CServerTemplate2<T_IOCPThread>::Init(SERVER_MODE serverMode)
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

		if(!GetPacketMsgQueue()->Init(1024*10))
		{
			return false;
		}

		if(!OnStartup()) 
		{
			//::WSACleanup();
			return false;
		}


#ifdef USING_LATALE_CIPHER
		if(!Cipher_Init(g_iCipherLibMode))
			return false;
#endif

		//이시점부터 클라이언트 연결 허용
		CListenSocket::SetConnectable(true);

	//}

	return true;
}

template<class T_IOCPThread> 
inline bool CServerTemplate2<T_IOCPThread>::Exit()
{
	OnCleanup();

	GetPacketMsgQueue()->Reset();

#ifdef USING_LATALE_CIPHER
	Cipher_Exit();
#endif

	::WSACleanup();

	timeEndPeriod(1);

	return true;
}

//template<class T_IOCPThread> 
//inline bool CServerTemplate2<T_IOCPThread>::OnStartup()
//{
//	return true;
//}
//
//template<class T_IOCPThread> 
//inline bool CServerTemplate2<T_IOCPThread>::OnCleanup()
//{
//	return true;
//}

template<class T_IOCPThread> 
inline bool CServerTemplate2<T_IOCPThread>::CreateIOCPWorkerThread(int &nCount, T_IOCPThread** pThreads,HANDLE** pThreadHandles)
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
void CServerTemplate2<T_IOCPThread>::RunServer()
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
		if(CThread::Create(CServerTemplate2<T_IOCPThread>::_ServerThreadProc2,(CServerTemplate2<T_IOCPThread>*)this))
		{
			CThread::Run();
			CThread::WaitForStop(INFINITE);
		}
	}
}

template<class T_IOCPThread> 
void CServerTemplate2<T_IOCPThread>::SetIOCPWorkerThreadCount(int nCount)
{
	m_nIOCPWorkerThreadCount = nCount;
}

template<class T_IOCPThread> 
void CServerTemplate2<T_IOCPThread>::StopServer()
{
	CListenSocket::SetConnectable(false);
	CListenSocket::Close();
}

#pragma warning (disable : 4127)

template<class T_IOCPThread> 
DWORD WINAPI CServerTemplate2<T_IOCPThread>::_ServerThreadProc2(LPVOID lpData)
{
	CServerTemplate2* pThis = (CServerTemplate2*) lpData;
	if(!pThis) return 1;

	SOCKET newSocket;
	int nWorkerThreadCount = 0;
	T_IOCPThread* pIOCPThreads = NULL;
	HANDLE* pThreadHandles = NULL;
	CSessionContext* pSessionContext = NULL;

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
			pIOCPThreads[i].Create(IOCPThread2Proc_,(LPVOID)&pIOCPThreads[i]);
			pThreadHandles[i] = pIOCPThreads[i].GetThreadHandle();
			pIOCPThreads[i].Run();
		}

		if(!pThis->CListenSocket::Create(pThis->GetServerPort())) __leave;

		if(pThis->GetServerMode() == SERVERMODE_SERVICE)
			pThis->SetServiceStatus(SERVICE_RUNNING,0);

		while(true)
		{
			newSocket = pThis->CListenSocket::Accept();
			if(INVALID_SOCKET == newSocket)
			{
				DWORD dwError = WSAGetLastError();
				ErrorLog("Accept() failed. dwError == [%d]\n",dwError);

				if(dwError == WSAEINTR)
				{
					// ^C or ^Break
					//SC_WSAERROR("CServerTemplate2<T_IOCPThread>::CListenSocket_accept() was failed\n");
					__leave; 

				}
				else if(dwError == WSAECONNREFUSED)
				{
					//ConditionFunc()'s return value == CF_REJECT일 때도 들어옴.
					ErrorLog("pThis->CListenSocket::Accept() failed. dwError == [WSAECONNREFUSED] newSocket=[%d]\n",newSocket);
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
				//int nSize = 100000;

				//if(ERRORCHECK(::setsockopt(newSocket,SOL_SOCKET,SO_SNDBUF,(char*)&nSize,sizeof(nSize))) )
				//{
				//	SC_WSAERROR(setsockopt_sndbuf);
				//	continue;
				//}

				//int nLen = sizeof(nSize);

				//if(ERRORCHECK(::getsockopt(newSocket,SOL_SOCKET,SO_SNDBUF,(char*)&nSize,&nLen)) )
				//{
				//	SC_WSAERROR(setsockopt_sndbuf);
				//	continue;
				//}

				//if(ERRORCHECK(::getsockopt(newSocket,SOL_SOCKET,SO_RCVBUF,(char*)&nSize,&nLen)) )
				//{
				//	SC_WSAERROR(setsockopt_sndbuf);
				//	continue;
				//}

				pSessionContext = pThis->Associate(newSocket);
				if(!pSessionContext)
				{
					//__leave;
					continue;
				}
			}

#ifdef USING_LATALE_CIPHER
			//Cipher_SetInfo(pSessionContext->GetCSAuthPtr(),pSessionContext->GetCSAuthDataLen());
			Cipher_SetInfo(NULL,0);
#endif
			// post accept status
			if(pSessionContext)
			{
				pSessionContext->SetIOOperation(IO_ACCEPT);
				GetIOCPMgr().PostStatus(1,(DWORD)pSessionContext->GetSessionID(),pSessionContext->GetOverlapped());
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
			::WaitForMultipleObjects(nWorkerThreadCount,pThreadHandles,TRUE,INFINITE);
			delete[] pThreadHandles;	
		}

		GetSessionMgr2()->CloseAllSessions();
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
inline CSessionContext* CServerTemplate2<T_IOCPThread>::Associate(SOCKET newSocket)
{
	UINT uiInstanceID = 0;
	UINT uiSessionID = 0;
	CSessionContext* pSessionContext =  GetSessionMgr2()->NewSession(newSocket,uiInstanceID);
	if(!pSessionContext)
	{
		SC_ERROR("CSessionManager::AddSession() was failed\n");
		::closesocket(newSocket);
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
/*

template<class T_IOCPThread>
inline DWORD CServerTemplate2<T_IOCPThread>::OnServiceCtrlStop()
{
SetServiceStatus(SERVICE_STOP_PENDING);
CThread::Stop();

return NO_ERROR;
}

template<class T_IOCPThread>
inline DWORD CServerTemplate2<T_IOCPThread>::OnServiceCtrlShutdown()
{
return OnServiceCtrlStop();
}


*/

#pragma warning(default : 4311 4201 4244)
