// CServerTemplate.cpp: implementation of the CServerTemplate class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CServerTemplate.h"
#include "CSystemInfo.h"

#include "CSessionManager.h"


//template<class T_IOCPThread> 
//CServerTemplate<T_IOCPThread>* g_pServer = NULL;

////////////////////////////////////////////////////////////////////////////////////

/*
void WINAPI ServerMain_(DWORD argc,LPTSTR argv[])
{
	g_pServer->ServerMain(argc,argv);
}

template<class T_IOCPThread>
void WINAPI CServerTemplate<T_IOCPThread>::ServerMain(DWORD argc,LPTSTR argv[])
{
	TCHAR* pServiceName = "";

	// 서비스 핸들러 등록
	if(!CNTService::RegisterServiceHandler(pServiceName,CNTService::_ServiceCtrlHandler)) return;


//	g_pServer->SetServiceStatus(SERVICE_START_PENDING);

	// Initialzation Part
	//{
		if(Init())
		{
			SetServiceStatus(SERVICE_RUNNING);
			Run();
		}
		SetServiceStatus(SERVICE_STOPPING);
		
		Exit();
		
		SetServiceStatus(SERVICE_STOPPED);

	//}
}

*/