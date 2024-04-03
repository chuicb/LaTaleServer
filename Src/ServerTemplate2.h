// CServerTemplate2.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CServerTemplate2
// Comment     : Server Template ver 2
//
// Creation    : hoshim 2005-04-26 ¿ÀÈÄ 22:57:00
//***************************************************************************


#pragma once

#include "CListenSocket.h"
#include "CServerBase.h"
#include "Thread.h"
#include "CIOCP.h"
#include "CNTService.h"

class CSessionContext;

template<class T_IOCPThread> 
class CServerTemplate2 : 
	public CServerBase 
	, public CListenSocket
	, public CThread
	, public CIOCP
	, public CNTService
{
public:
	CSessionContext* Associate(SOCKET newSocket);
	bool CreateIOCPWorkerThread(int& nCount,T_IOCPThread** pThreads,HANDLE** pHandles);
	CServerTemplate2();
	virtual ~CServerTemplate2();

	virtual bool OnCleanup() = 0;
	virtual bool OnStartup() = 0;

	bool Init(SERVER_MODE serverMode = SERVERMODE_SERVICE);
	bool Exit();

	void RunServer();
	void StopServer();

	static DWORD WINAPI _ServerThreadProc2(LPVOID lpData);

	static void WINAPI ServerMain(DWORD argc,LPTSTR argv[]);

	void SetIOCPWorkerThreadCount(int nCount);
	int GetIOCPWorkerThreadCount() {return m_nIOCPWorkerThreadCount;};

	// for service control
	//	virtual DWORD OnServiceCtrlStop();
	//	virtual DWORD OnServiceCtrlShutdown();

private:
	int m_nIOCPWorkerThreadCount;
};

#define DEBUGPRINT(x) DebugPrint("CServerTemplate2<T_IOCPThread>::%s() failed. Error=[%d]\n",#x,WSAGetLastError())

#include "ServerTemplate2.inl"
