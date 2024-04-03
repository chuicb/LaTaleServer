// LataleMgmtServer.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"
#include "cmdlineargs.h"
#include "LataleMgmtServerApp.h"
#include "LataleWorkerThread4MGMT.h"
#include "../LataleAtzChecker/LataleAtzChecker.h"

//#include "ConsoleInputThread.h"
//#include "OnlineUserListDlg.h"

CLataleMgmtServerApp g_app;

int g_bDebug = 1;

extern TCHAR g_szRootPath[MAX_PATH];
extern TCHAR g_szIniFilePath[MAX_PATH];

extern SERVER_ID g_ServerID;

int ServerMain(int argc, char* argv[]);

int _tmain(int argc, _TCHAR* argv[])
{
	if(!Latale_AtzCheck())
	{
		return -1;
	}

	//ShowDlg();

	GetCurrentDir(g_szRootPath);
	_tcscpy(g_szIniFilePath,g_szRootPath);
	_tcscat(g_szIniFilePath,STRING_INI_FILE);

	DebugInit();

	return ServerMain(argc,argv);
}


void StopServer()
{
	g_app.StopServer();
}

#if 1
BOOL CtrlHandler(DWORD fdwCtrlType) 
{ 
	bool bServerStop = false;

	switch (fdwCtrlType) 
	{ 
		// Handle the CTRL+C signal. 
	case CTRL_C_EVENT: 
		bServerStop = true;
		break; 

		// CTRL+CLOSE: confirm that the user wants to exit. 
	case CTRL_CLOSE_EVENT: 
		bServerStop = true;
		break; 

		// Pass other signals to the next handler. 
	case CTRL_BREAK_EVENT: 
	case CTRL_LOGOFF_EVENT: 
	case CTRL_SHUTDOWN_EVENT: 
		bServerStop = true;
		break;
	default: 
		return FALSE; 
	} 

	if(bServerStop)
	{
		StopServer();
		return TRUE;
	}

	return FALSE;
} 

void WINAPI Service_Ctrl(DWORD dwCtrlCode)
{
	DebugPrint("Service_Ctrl(%ld) start\n",dwCtrlCode);

	DWORD dwState = SERVICE_RUNNING;

	switch(dwCtrlCode)
	{
	case SERVICE_CONTROL_STOP:
		dwState = SERVICE_STOP_PENDING;
		break;

	case SERVICE_CONTROL_SHUTDOWN:
		dwState = SERVICE_STOP_PENDING;
		break;

	case SERVICE_CONTROL_INTERROGATE:
		break;

	default:
		break;
	}

	// Set the status of the service.
	g_app.SetServiceStatus(dwState,NO_ERROR);

	// Tell service_main thread to stop.
	if ((dwCtrlCode == SERVICE_CONTROL_STOP) || (dwCtrlCode == SERVICE_CONTROL_SHUTDOWN))
	{
		StopServer();
	}
	DebugPrint("Service_Ctrl() end\n");
}

void WINAPI Service_Main(DWORD /*dwArgc*/, LPTSTR * /*lpszArgv*/)
{
	DebugPrint("Server_main() start\n");

	g_app.RegisterServiceHandler((TCHAR*)g_app.GetServerName(),Service_Ctrl);

	// The service has started.
	g_app.SetServiceStatus(SERVICE_RUNNING,0);

	DebugPrint(TEXT("SetTheServiceStatus, SERVICE_RUNNING\n"));

	// Main loop for the service.
	//{
	g_app.RunServer();
	//}

	g_app.Exit();

	g_app.SetServiceStatus(SERVICE_STOPPED,0);

	DebugPrint("Server_main() end\n");
}

void CheckCommandLine()
{
	CmdLineArgs args;
#ifdef _DEBUG
	args.DebugPrint();
#endif

	TCHAR* pOption = "/Debug";
	int index = args.Find(pOption);
	if(index != -1)
	{
		g_bDebug = _ttoi(args[index+1]);
	}

	// Server ID (Channel#)
	pOption = "/ServerID";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_ServerID = (SERVER_ID)_ttoi(args[index+1]);
	}

	// INI File Path
	pOption = "/IniFilePath";
	index = args.Find(pOption);
	if(index != -1)
	{
		_tcscpy(g_szIniFilePath,args[index+1]);
	}
}

int ServerMain(int /*argc*/, char* /*argv*/[])
{
	CheckCommandLine();

	if(g_app.IsDebugMode())
	{
		BOOL fSuccess; 

		fSuccess = SetConsoleCtrlHandler( 
			(PHANDLER_ROUTINE) CtrlHandler,  // handler function 
			TRUE);                           // add to list 
		if (! fSuccess) 
			DebugPrint("Could not set control handler"); 
	}

	//CConsoleInputThread threadConsoleInput;
	//if(!threadConsoleInput.Create(_ConsoleInputProc,NULL))
	//{
	//	return 0;
	//}

	//threadConsoleInput.Run();

	if(g_app.Init(g_app.GetServerMode()))
	{
		g_app.RunServer();
	}
	g_app.Exit();


	//threadConsoleInput.Stop();

	return 0;
}
#endif
