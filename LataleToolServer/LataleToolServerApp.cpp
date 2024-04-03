// LataleToolServerApp.cpp

#include "StdAfx.h"
#include "Util.h"

#include "../LataleMapLoader/LataleVersionDef.h"
#include "GlobalDefines_Share.h"
#include "../LataleMapLoader/SPResourceDef.h"

#include "LataleToolServerApp.h"

#include "SessionManager2.h"

#include "GlobalEventInfoList.h"
#include "GlobalEventManager.h"


WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_TOOL_SERVER_PORT;
string g_sServerLocalIP;
string g_sServerPublicIP;

#ifdef _AS_SUPPORTED
	string g_sMS_IP;
	SERVER_PORT g_usMS_Port = DEFAULT_AS_SERVER_PORT;
#else
	string g_sMS_IP;
	SERVER_PORT g_usMS_Port = DEFAULT_MGMT_SERVER_PORT;
#endif

TCHAR g_szRootPath[MAX_PATH] = "";
TCHAR g_szIniFilePath[MAX_PATH] = "";

TCHAR g_szRescourceDir[MAX_PATH] = "";


// Monster::MSA와의 연동
//{
	#include "../MonsterAPI/MonsterAPI.h"
//}

#include "../Common/ServerLog.h"

CLataleToolServerApp::CLataleToolServerApp(void)
{
}

CLataleToolServerApp::~CLataleToolServerApp(void)
{
	delete GetGlobalEventInfoList();
	delete GetGlobalEventMgr();

	Exit_LogManager2();
}

bool CLataleToolServerApp::OnStartup()
{
	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

///////////////////////////////////////////////////////////////////////////////
// Load LDT

#ifdef __ADD_GLOBALEVENT
	printf("\t GLOBALEVENT infos loading...");
	if(!GetGlobalEventInfoList()->Init())
	{
		printf(" GetGlobalEventInfoList()->Init() Failed!!! \n");
		getchar();
		return false;
	}
	printf(" OK!!! \n");
#endif

// Load LDT
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
// Init Manager

#ifdef __ADD_GLOBALEVENT
	if(!GetGlobalEventMgr()->Init())
	{
		printf(" GetGlobalEventMgr()->Init() Failed!!! \n");
		getchar();
		return false;
	}
#endif

// Init Manager
///////////////////////////////////////////////////////////////////////////////

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleToolServerApp::OnStartup(%d)\n",GetThreadID());

	if(!GetSessionMgr2()->Init(MAX_CLIENT_SESSION,MAX_CLIENT_SESSION,MAX_CLIENT_SESSION))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}

	if(!m_ServerMainThread.Create((LPVOID)&m_ServerMainThread))
		return false;

	m_ServerMainThread.Run();

	//이시점부터 클라이언트 연결 허용
	CListenSocket::SetConnectable(true);

	_tprintf("TOOLServer was Started!!!\n");

	return true;
}

bool CLataleToolServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);

	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(10000);

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleToolServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	delete GetSessionMgr2();

	return true;
}

bool CLataleToolServerApp::LoadConfigure(TCHAR* pszConfigureFile)
{
	if(!pszConfigureFile)
		return false;

	TCHAR*	pszSection = NULL;
	DECLARE_VAR(TCHAR,szIP,LEN_IP);

#ifdef _AS_SUPPORTED

	// LS --> AS
	//{
		pszSection = "LataleAS";
		GetPrivateProfileString(pszSection,"LocalIP","",szIP,20,pszConfigureFile);
		g_sMS_IP = szIP;
		g_usMS_Port = (SERVER_PORT)GetPrivateProfileInt(pszSection,"PORT",g_usMS_Port,pszConfigureFile);
	//}
#else
	// LS --> MS
	//{	
		TCHAR* pszMSSection = "MS";
		TCHAR szTemp[100];

		GetPrivateProfileString(pszMSSection,"IP","",szTemp,100,pszConfigureFile);
		g_sMS_IP = szTemp;
		g_usMS_Port = (SERVER_PORT)GetPrivateProfileInt(pszMSSection,"Port",0,pszConfigureFile);
	//}
#endif

	// Server에 대한 기본 설정 처리
	//{
		// [LataleToolServer_%d] 
		TCHAR szSection[50] = {0,};

		if(g_ServerID == 0)
			_stprintf(szSection,"%s",STRING_SERVERNAME);					// Default Section
		else
			_stprintf(szSection,"%s_%d",STRING_SERVERNAME,g_ServerID);

		// Checking Server Information Section
		{
			g_ServerID = (SERVER_ID)GetPrivateProfileInt(szSection,STRING_ENTRY_SERVERID,0,pszConfigureFile);
			if(0 == g_ServerID)
			{
				_tprintf("INVALID SECTION INFO : INI_FILE=[%s] SECTION=[%s]\n",pszConfigureFile,szSection);
				return false;
			}
		}

		pszSection = szSection;
		DECLARE_VAR(TCHAR,szLocalIP,LEN_IP);
		DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);

		GetIPs(szLocalIP,szPublicIP);
		g_sServerLocalIP = szLocalIP;
		g_sServerPublicIP = (szPublicIP[0] == 0)?szLocalIP:szPublicIP;

		g_WorldID = (WORLD_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_WORLDID,g_WorldID,pszConfigureFile);
		g_ServerID = (SERVER_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_SERVERID,g_ServerID,pszConfigureFile);
		g_ServerPort = (SERVER_PORT)GetPrivateProfileInt(pszSection,STRING_ENTRY_PORT,g_ServerPort,pszConfigureFile);
		SetServerPort((const SERVER_PORT)g_ServerPort);

		int iTraceLevel = GetPrivateProfileInt(pszSection,STRING_ENTRY_TRACELEVEL,1,pszConfigureFile);
		::SetTraceLevel(iTraceLevel);

		GetPrivateProfileString(pszSection,STRING_ENTRY_RESOURCEDIR,g_szRescourceDir,g_szRescourceDir,MAX_PATH,pszConfigureFile);

		int nWorkerThread = GetPrivateProfileInt(pszSection,STRING_ENTRY_WORKERTHREADCOUNT,0,pszConfigureFile);
		SetIOCPWorkerThreadCount(nWorkerThread);

		// Monster::MSA로부터의 M2G_COMMAND 수신용 포트
		g_usUDPPort4Monster = (USHORT)GetPrivateProfileInt(pszSection,"UDPPort4Monster",g_usUDPPort4Monster,pszConfigureFile);


		// KeepAlive Check
		{
			int iKeepAliveCheckMode = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_MODE,0,pszConfigureFile);
			GetSessionMgr2()->SetKeepAliveCheckMode(iKeepAliveCheckMode);
			DWORD dwTimeout = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_TIMEOUT,20000,pszConfigureFile);
			GetSessionMgr2()->SetKeepAliveTimeout(dwTimeout);
		}

		if(GetServerMode() == SERVERMODE_DEBUG)
		{
			TCHAR szComputerName[MAX_PATH];
			GetComputerName(szComputerName);

			_tprintf(TEXT("[ServerInfo] [W%dS%d] IP:PORT=[%s(%s):%d] ComputerName=[%s] MsgQ=[O]\n"),
				g_WorldID,g_ServerID,g_sServerLocalIP.c_str(),g_sServerPublicIP.c_str(),GetServerPort(),szComputerName);
			char szBuf[MAX_PATH];

			_stprintf( szBuf,  TEXT("[%s] [%s] Build Time : %s %s\n"), STRING_SERVERNAME,
	#ifdef _DEBUG
				TEXT("DEBUG"),
	#else
				TEXT("RELEASE"),
	#endif
				__DATE__, __TIME__);

			_tprintf(szBuf);

#ifdef _USING_ATZCHECKER
			_stprintf( szBuf,  TEXT("ServerKey = [O] MSA_UDPPort=[%d]\n"),g_usUDPPort4Monster);
#else
			_stprintf( szBuf,  TEXT("ServerKey = [X] MSA_UDPPort=[%d]\n"),g_usUDPPort4Monster);		// AtzChecker 적용 안함
#endif
			_tprintf(szBuf);

			_tprintf("Version=[%d.%d]\n",VER_MAJOR,VER_MINOR);
			_tprintf("Tool Version=[%d]\n",TOOL_VERSION);

			time_t tms;
			DECLARE_VAR(TCHAR,szCurDateTime,20);
			FormattingDateTime(time(&tms),szCurDateTime);
			_tprintf("Start DateTime=[%s]\n",szCurDateTime);

#ifdef _BIG_MONSTER
			BigMonster_SetAdditionalInfo(GetCurrentProcessId(),VER_MAJOR,VER_MINOR);
			BigMonster_Desc_Init();
			BigMonster_Desc_Add("SID",g_ServerID);
			BigMonster_Desc_Add("S",szCurDateTime);
			BigMonster_Desc_Add("BD",__DATE__);
			BigMonster_Desc_Add("BT",__TIME__);
#endif
		}	

		TCHAR serverName[MAX_PATH];
		_stprintf(serverName,"%s_%d",STRING_SERVERNAME,g_ServerPort);
		SetServerName(serverName);

	//}

#if 0
	// DB관련 설정 처리
	//{
		TCHAR szDSN[MAX_PATH],szDBID[MAX_PATH],szDBPW[MAX_PATH];

		GetPrivateProfileString(STRING_SECTION_DB,STRING_ENTRY_ACCOUNTDB_DSN,"",szDSN,sizeof(szDSN),pszConfigureFile);
		GetPrivateProfileString(STRING_SECTION_DB,STRING_ENTRY_ACCOUNTDB_ID,"",szDBID,sizeof(szDBID),pszConfigureFile);
		GetPrivateProfileString(STRING_SECTION_DB,STRING_ENTRY_ACCOUNTDB_PW,"",szDBPW,sizeof(szDBPW),pszConfigureFile);

		g_sAccountDBDSN = szDSN;
		g_sAccountDBID = szDBID;
		g_sAccountDBPW = szDBPW;
		DebugPrint("ODBC::AccountDSN=[%s] ID=[%s] \n",g_sAccountDBDSN.c_str(),g_sAccountDBID.c_str());

		GetPrivateProfileString(STRING_SECTION_DB,STRING_ENTRY_GAMEDB_DSN,"",szDSN,sizeof(szDSN),pszConfigureFile);
		GetPrivateProfileString(STRING_SECTION_DB,STRING_ENTRY_GAMEDB_ID,"",szDBID,sizeof(szDBID),pszConfigureFile);
		GetPrivateProfileString(STRING_SECTION_DB,STRING_ENTRY_GAMEDB_PW,"",szDBPW,sizeof(szDBPW),pszConfigureFile);

		g_sGameDBDSN = szDSN;
		g_sGameDBID = szDBID;
		g_sGameDBPW = szDBPW;

		DebugPrint("ODBC::GameDSN=[%s] ID=[%s] \n",g_sGameDBDSN.c_str(),g_sGameDBID.c_str());
	//}
#endif
	return true;
}