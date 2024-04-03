// LataleGameServer.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

/*
	LataleGameServer Execure Command Paramter :

		/WorldID		<worldID>			: world ID
		/ServerID		<channelID>			: channel ID
		/Port			<Port#>				: 5001
		/ResourceDir	<path>				: //belos/client/
		/StageFileName	<stageFileName>		: stage_one.txt
		/IniFilePath	<iniFilePath>		: ./configure.ini
		/TraceLevel		<value>				: 0 or 1..
		
		EX) LataleGameServer.exe /wordlid 1 /serverid 1 /port 10000 /resourcedir ./bin/data/ /inifilepath ./configure.ini /tracelevel 1
	
*/


#include "stdafx.h"
#include "cmdlineargs.h"

#include "Util.h"
#include "LataleGameServerApp.h"

#include "../LataleAtzChecker/LataleAtzChecker.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CLataleGameServerApp g_app;

int g_bDebug = 1;

extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;
extern SERVER_PORT g_ServerPort;

extern TCHAR g_szRootPath[MAX_PATH];
extern TCHAR g_szIniFilePath[MAX_PATH];

extern TCHAR g_szRescourceDir[MAX_PATH];
extern TCHAR g_szStageFileName[MAX_PATH];


int ServerMain(int argc, char* argv[]);

#include <float.h>


#ifdef VTUNEAPI
	#include "vtuneapi.h"
	#pragma comment(lib,"vtuneapi.lib")
#endif


int main(int argc, char* argv[])
{
	if(!Latale_AtzCheck())
	{
		return -1;
	}

#ifdef VTUNEAPI
	VTPause();
#endif

	// float 연산의 precesion 재설정

	//_controlfp(_CW_DEFAULT,0xfffff);
	//unsigned int uu = _controlfp( 0, 0 );
	//uu = _controlfp( _PC_24, MCW_PC );

	//INT64 ItemPrice = 100;
	//INT64 ItemCnt = 1;
	////int ItemPrice = 100;
	////int ItemCnt = 1;
	//int ShopSellPercent = 20;
	//int PCBuyPercent = 100;

	//float fTemp = ItemPrice*((ShopSellPercent*0.01f)*(PCBuyPercent*0.01f));

	//int iBuyPrice = ((ItemPrice*((ShopSellPercent*0.01f)*(PCBuyPercent*0.01f)))*ItemCnt);


	GetCurrentDir(g_szRootPath);
	_tcscpy(g_szIniFilePath,g_szRootPath);
	_tcscat(g_szIniFilePath,STRING_INI_FILE);

	DebugInit();

	// for testing MiniDumper
	// *(int*)0 = 12;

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

	int index = 0;
	TCHAR* pOption = NULL;

	// World ID
	pOption = "/WorldID";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_WorldID = (WORLD_ID)_ttoi(args[index+1]);
	}
	// Server ID (Channel#)
	pOption = "/ServerID";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_ServerID = (SERVER_ID)_ttoi(args[index+1]);
	}
	// Server Port
	pOption = "/Port";
	index = args.Find(pOption);
	if(index != -1)
	{
		g_ServerPort = (SERVER_PORT)_ttoi(args[index+1]);
	}

	// Trace Level
	pOption = "/TraceLevel";
	index = args.Find(pOption);
	if(index != -1)
	{
		int iTraceMsgLevel = _ttoi(args[index+1]);
		SetTraceLevel(iTraceMsgLevel);
	}

	// Resource Dir
	pOption = "/ResourceDir";
	index = args.Find(pOption);
	if(index != -1)
	{
		_tcscpy(g_szRescourceDir,args[index+1]);
	}

	// Stage File Name
	pOption = "/StageFileName";
	index = args.Find(pOption);
	if(index != -1)
	{
		_tcscpy(g_szStageFileName,args[index+1]);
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
