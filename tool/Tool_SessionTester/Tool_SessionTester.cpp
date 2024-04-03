#include "stdafx.h"
#include "ServerApp.h"

#include "cmdlineargs.h"
#include "Util.h"


#pragma comment(lib,"CSAuth_MD.lib")

CServerApp g_app;

string g_sServerIP = "";
SERVER_PORT g_ServerPort = 0;
int g_nSessionCount = 0;

DWORD g_dwConnectGap = 5;					// session 간의 connect 시도 간격
DWORD g_dwSessionLifeTime = 100;			// 한 session의 LifeTime (ms)

TCHAR g_szRootPath[MAX_PATH];

int ServerMain(int argc, char* argv[]);


//Parameters : /IP hoshim /PORT 10000 /SC 1000

int main(int argc, char* argv[])
{
	g_app.SetServiceName("tool_SessionTester"); 

	GetCurrentDir(g_szRootPath);

	DebugInit();

	return ServerMain(argc,argv);
}

void StopServer()
{
	g_app.StopServer();
}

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

	g_app.RegisterServiceHandler((TCHAR*)g_app.GetServiceName(),Service_Ctrl);

	g_app.SetServiceStatus(SERVICE_START_PENDING,0);

	CServerTemplate2<CmyWorkerThread>::_ServerThreadProc2(&g_app);

	g_app.SetServiceStatus(SERVICE_STOPPED,0);

	DebugPrint("Server_main() end\n");
}

int CheckCommandLine()
{
	CmdLineArgs args;
#ifdef _DEBUG
	args.DebugPrint();
#endif

	int index = 0;
	TCHAR* pOption = NULL;

	// IP
	pOption = "/IP";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_sServerIP = args[index+1];
	}

	// Server Port
	pOption = "/Port";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_ServerPort = (SERVER_PORT)_ttoi(args[index+1]);
	}

	// SessionCount
	pOption = "/SC";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_nSessionCount = _ttoi(args[index+1]);
	}

	// T1 (g_dwConnectGap)
	pOption = "/T1";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_dwConnectGap = _ttoi(args[index+1]);
	}

	// T2 (g_dwSessionLifeTime)
	pOption = "/T2";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_dwSessionLifeTime = _ttoi(args[index+1]);
	}

	return 1;
}

int ServerMain(int /*argc*/, char* /*argv*/[])
{
	if(CheckCommandLine() < 1)
		return 0;

	if(g_app.IsDebugMode())
	{
		BOOL fSuccess; 

		fSuccess = SetConsoleCtrlHandler( 
			(PHANDLER_ROUTINE) CtrlHandler,  // handler function 
			TRUE);                           // add to list 
		if (! fSuccess) 
			DebugPrint("Could not set control handler"); 
	}

	//#if 0
	//	// unique server instance 확인
	//	if(g_app.IsRunning(g_app.GetServerName()))
	//	{
	//		assert(!"Already the server is running...");
	//		return 0;
	//	}
	//#endif

	if(g_app.Init(g_app.GetServerMode()))
	{
		g_app.RunServer();
	}
	g_app.Exit();

	return 0;
}
