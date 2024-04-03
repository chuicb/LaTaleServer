// CNTService.h: interface for the CNTService class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "basetypes.h"
#include <winsvc.h>

class CNTService  
{
public:
	bool RegisterServiceMain(TCHAR* pServiceName, LPSERVICE_MAIN_FUNCTION svcProc);
	bool RegisterServiceHandler(TCHAR* pServiceName, LPHANDLER_FUNCTION ctrlHandler);
	
	void SetServiceStatus(DWORD dwCurrentState,DWORD dwLastErrorCode = NO_ERROR);

	bool IsInstalled();
	bool StartService();
	bool StopService();
	bool Uninstall();
	bool Install(TCHAR* pFilePath = NULL);

	TCHAR* GetServiceName() const;
	void SetServiceName(TCHAR* pServiceName);
	TCHAR* GetModuleName(TCHAR* lpFilePath,int nLen);

	CNTService();
	CNTService(TCHAR* pServiceName);
	virtual ~CNTService();

	virtual DWORD OnServiceCtrlContinue();
	virtual DWORD OnServiceCtrlInterrogate();
	virtual DWORD OnServiceCtrlPause();
	virtual DWORD OnServiceCtrlShutdown();
	virtual DWORD OnServiceCtrlStop();
	virtual DWORD OnServiceCtrlCustomHandler(DWORD dwControl);

	static void WINAPI _ServiceCtrlHandler(DWORD dwControl);

private:
	TCHAR m_szServiceName[MAX_PATH];
	SERVICE_STATUS_HANDLE m_hServiceStatus;
};

#include "CNTService.inl"