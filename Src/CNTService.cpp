// CNTService.cpp: implementation of the CNTService class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DefaultServerDefines.h"

#include "CNTService.h"

#pragma comment(lib,"advapi32.lib")
#pragma comment(lib,"user32.lib")


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CNTService::CNTService() : m_hServiceStatus(0)
{
	memset(&m_szServiceName,0,sizeof(m_szServiceName));
}

CNTService::CNTService(TCHAR* pServiceName)
{
	SetServiceName(pServiceName);
}

CNTService::~CNTService()
{

}

void CNTService::SetServiceName(TCHAR *pServiceName)
{
	_tcsncpy(m_szServiceName,pServiceName,min(MAX_PATH,_tcslen(pServiceName)));
}

TCHAR* CNTService::GetServiceName() const
{
	return (TCHAR*)m_szServiceName;
}

bool CNTService::IsInstalled()
{
	SC_HANDLE hSCM = ::OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);

	if (!hSCM)
		return false;

	SC_HANDLE hService = ::OpenService(hSCM, GetServiceName(), SERVICE_QUERY_CONFIG);

	if (!hService)
	{
		::CloseServiceHandle(hSCM);
		return false;
	}

	::CloseServiceHandle(hService);
	::CloseServiceHandle(hSCM);

	return true;
}

bool CNTService::Install(TCHAR* pFilePath)
{
	if (IsInstalled() || pFilePath == NULL) return false;

	SC_HANDLE hSCM = ::OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
	if (!hSCM)
	{
		DWORD dwError = GetLastError();
		MessageBox(NULL, "Couldn't open service manager", GetServiceName(), MB_OK);
		return false;
	}

	SC_HANDLE hService = ::CreateService(
		hSCM, 
		GetServiceName(), 
		GetServiceName(),
		SERVICE_ALL_ACCESS, 
		SERVICE_WIN32_OWN_PROCESS,
		SERVICE_DEMAND_START, 
		SERVICE_ERROR_NORMAL,
		pFilePath, 
		NULL, 
		NULL, 
		NULL, 
		NULL, 
		NULL);

	if (!hService)
	{
		DWORD dwError = GetLastError();

		::CloseServiceHandle(hSCM);
		MessageBox(NULL, "Couldn't create service", GetServiceName(), MB_OK);

		return false;
	}
	
	::CloseServiceHandle(hService);
	::CloseServiceHandle(hSCM);

	return true;
}

bool CNTService::Uninstall()
{
	if (!IsInstalled() || m_szServiceName[0] == NULL)
		return true;

	SC_HANDLE hSCM = ::OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
	if (!hSCM)
	{
		MessageBox(NULL, "Couldn't open service manager", GetServiceName(), MB_OK);
		return false;
	}

	SC_HANDLE hService = ::OpenService(hSCM, GetServiceName(), SERVICE_STOP | DELETE);
	if (!hService)
	{
		::CloseServiceHandle(hSCM);
		MessageBox(NULL, "Couldn't open service", GetServiceName(), MB_OK);
		return false;
	}

	SERVICE_STATUS status;
	::ControlService(hService, SERVICE_CONTROL_STOP, &status);

	BOOL bDelete = ::DeleteService(hService);
	if(!bDelete)
	{
		DWORD dwError = GetLastError();


		dwError = dwError;
	}

	::CloseServiceHandle(hService);
	::CloseServiceHandle(hSCM);

	if (!bDelete)
	{
		MessageBox(NULL, "Service could not be deleted", GetServiceName(), MB_OK);
	}

	return (bDelete)?true:false;
}

bool CNTService::StopService()
{
	if (!IsInstalled() || m_szServiceName[0] == NULL)
		return true;

	SC_HANDLE hSCM = ::OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
	if (!hSCM)
	{
		MessageBox(NULL, "Couldn't open service manager", GetServiceName(), MB_OK);
		return false;
	}

	SC_HANDLE hService = ::OpenService(hSCM, GetServiceName(), SERVICE_STOP);
	if (!hService)
	{
		::CloseServiceHandle(hSCM);
		MessageBox(NULL, "Couldn't open service", GetServiceName(), MB_OK);
		return false;
	}

	SERVICE_STATUS status;
	::ControlService(hService, SERVICE_CONTROL_STOP, &status);

	::CloseServiceHandle(hService);
	::CloseServiceHandle(hSCM);

	return true;
}

bool CNTService::StartService()
{
	if (!IsInstalled() || m_szServiceName[0] == NULL)
		return true;

	SC_HANDLE hSCM = ::OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
	if (!hSCM)
	{
		MessageBox(NULL, "Couldn't open service manager", GetServiceName(), MB_OK);
		return false;
	}

	SC_HANDLE hService = ::OpenService(hSCM, GetServiceName(), SERVICE_START);
	if (!hService)
	{
		::CloseServiceHandle(hSCM);
		MessageBox(NULL, "Couldn't open service", GetServiceName(), MB_OK);
		return false;
	}

	BOOL bStarted = ::StartService(hService,0,NULL);

	::CloseServiceHandle(hService);
	::CloseServiceHandle(hSCM);

	if (!bStarted)
	{
		MessageBox(NULL, "Service could not be started", GetServiceName(), MB_OK);
	}

	return (bStarted)?true:false;
}

TCHAR* CNTService::GetModuleName(TCHAR* pFilePath,int nLen)
{
	::GetModuleFileName(NULL, pFilePath, nLen);
	return pFilePath;
}

bool CNTService::RegisterServiceMain(TCHAR* pServiceName,LPSERVICE_MAIN_FUNCTION svcProc)
{
	if(!pServiceName || !svcProc) return false;

	SERVICE_TABLE_ENTRY dispatcherEntry[] =
	{
		// serviceName,serviceMain
		{pServiceName,svcProc},
		{NULL,NULL}
	};

	SC_TRACE("CNTService::RegisterServiceMain() was called.\n"); 

    if(!::StartServiceCtrlDispatcher(dispatcherEntry))		// 서비스가 멈추기 전까지 대기???
    { 
		DebugPrint("CNTService::RegisterServiceMain(%s) : FAILED. Error=[%d]\n",pServiceName,GetLastError()); 
		return false;
    } 

	return true;
}

bool CNTService::RegisterServiceHandler(TCHAR* pServiceName, LPHANDLER_FUNCTION ctrlHandler)
{
	m_hServiceStatus = ::RegisterServiceCtrlHandler(pServiceName,ctrlHandler);
	if(!m_hServiceStatus)
	{
		DebugPrint("CNTService::RegisterServiceCtrlHandler(%s) : FAILED. Error=[%d]\n",pServiceName,GetLastError()); 
		return false;
	}
	
	DebugPrint("Service=[%s] is started!!!\n",pServiceName);

	return true;
}

void CNTService::SetServiceStatus(DWORD dwCurrentState,DWORD dwLastErrorCode)
{
	SERVICE_STATUS serviceStatus;

	serviceStatus.dwServiceType        = SERVICE_WIN32_SHARE_PROCESS; 
	serviceStatus.dwCurrentState       = dwCurrentState; 
	serviceStatus.dwControlsAccepted   = SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN; 
	serviceStatus.dwWin32ExitCode      = dwLastErrorCode; 
	serviceStatus.dwServiceSpecificExitCode = 0; 
	serviceStatus.dwCheckPoint         = 0; 
	serviceStatus.dwWaitHint           = 0; 
 
	if(!::SetServiceStatus(m_hServiceStatus,&serviceStatus))
	{
		DebugPrint("CNTService::SetServiceStatus() : FAILED. Error=[%d]\n",GetLastError()); 
	}
}


void WINAPI CNTService::_ServiceCtrlHandler(DWORD /*dwControl*/)
{
	DWORD dwError = ERROR_CALL_NOT_IMPLEMENTED;

#if 1
	dwError;
#else
	if(dwControl >= 128 && dwControl <=255)
	{
		dwError = g_pServer->OnServiceCtrlCustomHandler(dwControl);
		return;
	}

	switch (dwControl)
	{
		case SERVICE_CONTROL_SHUTDOWN:
			dwError = g_pServer->OnServiceCtrlShutdown();
			break;
		case SERVICE_CONTROL_STOP:
			dwError = g_pServer->OnServiceCtrlStop();
			break;
		case SERVICE_CONTROL_PAUSE:
			dwError = g_pServer->OnServiceCtrlPause();
			break;
		case SERVICE_CONTROL_CONTINUE:
			dwError = g_pServer->OnServiceCtrlContinue();
			break;
		case SERVICE_CONTROL_INTERROGATE:
			dwError = g_pServer->OnServiceCtrlInterrogate();
			break;
		default:
			//DebugPrint("Bad service request");
			break;
	}
#endif
}
