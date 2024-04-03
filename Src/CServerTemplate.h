// CServerTemplate.h: interface for the CServerTemplate class.
//
//////////////////////////////////////////////////////////////////////

#error "NOT SUPPORT!!!"

#pragma once

#include "CListenSocket.h"
#include "CServerBase.h"
#include "Thread.h"
#include "CIOCP.h"
#include "CNTService.h"

template<class T_IOCPThread> 
class CServerTemplate : 
	public CServerBase 
	, public CListenSocket
	, public CThread
	, public CIOCP
	, public CNTService
{
public:
	LPSOCKET_CONTEXT Associate(SOCKET newSocket,IO_OPERATION ioType);
	bool CreateIOCPWorkerThread(int& nCount,T_IOCPThread** pThreads,HANDLE** pHandles);
	CServerTemplate();
	virtual ~CServerTemplate();

	virtual bool OnCleanup() = 0;
	virtual bool OnStartup() = 0;

	bool Init(SERVER_MODE serverMode = SERVERMODE_SERVICE);
	bool Exit();
	
	void RunServer();
	void StopServer();

	static DWORD WINAPI _ServerThreadProc(LPVOID lpData);

	static void WINAPI ServerMain(DWORD argc,LPTSTR argv[]);

	void SetIOCPWorkerThreadCount(int nCount);
	int GetIOCPWorkerThreadCount() {return m_nIOCPWorkerThreadCount;};

	// for service control
//	virtual DWORD OnServiceCtrlStop();
//	virtual DWORD OnServiceCtrlShutdown();

private:
	int m_nIOCPWorkerThreadCount;
};

#define DEBUGPRINT(x) DebugPrint("CServerTemplate<T_IOCPThread>::%s() failed. Error=[%d]\n",#x,WSAGetLastError())

#include "CServerTemplate.inl"
