#include "stdafx.h"
#include "LataleBayServerApp.h"
#include "ServerStatisticsManager.h"
#include "../MonsterAPI/MonsterAPI.h"
#include "../Common/MakeDSNString.h"

#include "../LataleMapLoader/SPResourceDef.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "GlobalAuctionManager.h"
#include "DBJobQueueEx.h"
#include "DBJobQueueThread.h"
#include "DBJobMsg.h"
#include "../LataleGameLogic/CashJobManager.h"
#include "./ConnectorBS2MS.h"
#include "ItemInfo.h"
#include "../LataleMapLoader/LataleVersionDef.h"

extern CConnectorBS2MS g_Connector2MS;

WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_BAY_SERVER_PORT;
string g_sServerName;

string g_sMS_IP;
SERVER_PORT g_usMS_Port = DEFAULT_BAY_SERVER_PORT;


string g_sServerLocalIP;
string g_sServerPublicIP;

TCHAR g_szRescourceDir[MAX_PATH] = RES_WORK_RESOURCE_PATH;

extern TCHAR g_szRootPath[MAX_PATH] ;
extern TCHAR g_szIniFilePath[MAX_PATH]; 

float g_fFPS_Tdb = 0.f;

//TCHAR g_szRescourceDir[MAX_PATH] = RES_WORK_RESOURCE_PATH;

// 서버 상태 정보(10초마다 전송되어옴)를 파일에 쓸지 여부 결정
//	각 서버 상태 정보 로깅 모드 : 0(ignore(default)) 1(WriteFile) 2(DebugPrint) 3(dbLog)
int g_iStatisticsLoggingMode = 0;

// Cashshop
//{
	int			g_iOSPCashShopMode = 0;
	string		g_sOSPCashServerIP = "10.20.40.231";
	SERVER_PORT g_OSPCashServerPort = 5207;
//}

//#ifdef _OSP_LOGGING			// Logging only
	int g_iOSPLogging= 0;
	string g_sOSPLogServerIP = "10.20.40.19";
	SERVER_PORT g_OSPLogServerPort = 12001;
	DWORD g_dwOSPLog_Period = 600000;
//#endif

CLataleBayServerApp::CLataleBayServerApp()
{

}
CLataleBayServerApp::~CLataleBayServerApp()
{
	delete GetServerManager();
	delete GetDBJobQueueThread();
	delete GetCashJobManager();
	delete GetAuctionManager();
	delete GetLocalizationManager();
	delete GetItemInfoManager();

	Exit_LogManager2();
}

bool CLataleBayServerApp::OnStartup()
{
	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

	TCHAR szServerName[100] = "BS";
	g_sServerName = szServerName;

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleBayServerApp::OnStartup(%d)\n",GetThreadID());

	if(!GetSessionMgr2()->Init(100,100,500))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}

	if(g_iOSPLogging & COSPLogConnector::LOGGING_MODE::TO_OSP)
	{
		DebugPrint("OSP Logging : Connecting to [%s:%d]\n",g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
		if(!GetOSPLogConnector()->Init((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort,g_iOSPLogging)) 
			return false;
	}

	GetOSPLogConnector()->SetLogginMode(g_iOSPLogging);

	// Localize
	if(!GetLocalizationManager()->Init())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CLocalizationManager::Init() : %s",STRING_FAILED);
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CLocalizationManager::Init() : %s",STRING_OK);

	// Item
	if(!GetItemInfoManager()->Init())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CItemInfoManager::Init() : %s",STRING_FAILED);
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CItemInfoManager::Init() : %s",STRING_OK);

	//-------------------------------------------------------------------------
	// Auction Manager
	if(!GetAuctionManager()->Init())
	{
		SC_ASSERT("GetAuctionManager()->Init()");
		return false;
	}

	if(!GetCashJobManager()->Init())
	{
		SC_ASSERT("GetCashJobManager()->Init()");
		return false;
	}

	//DBJobQueue 스레드 
	{
		CMakeDSNString sDSN;
		sDSN.LoadConfigure(g_szRootPath);
		bOK = m_GameDB.DriverConnect(sDSN.GetGameDSN());
		if(!bOK) 
		{
			Log_WriteToFile(CLogManager2::LOG_START,"m_GameDB.DriverConnect : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"m_GameDB.DriverConnect : %s",STRING_OK);


		GetDBJobQueueThread()->SetGameDB(&m_GameDB);

		if(!GetDBJobQueueThread()->Create(DBJobQueueThreadProc_,(LPVOID)GetDBJobQueueThread()))
		{
			Log_WriteToFile(CLogManager2::LOG_START,"DBJobQueueThread::Create() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"DBJobQueueThread::Create() : %s",STRING_OK);

		GetDBJobQueueThread()->Run();

		// Loading Packet 보내기

		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return false;

		pMsg->Init(AUCTION_SD_START);
		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return false;
		}
	}

	// MainJogic Thread
	{
		if(!m_ServerMainThread.Create((LPVOID)&m_ServerMainThread))
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::Create() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::Create() : %s",STRING_OK);

		m_ServerMainThread.Run();
	}

	// OSPConnectorThread : CashShop
	if(g_iOSPCashShopMode > 0)
	{
		if(!m_OSPConnectorThread.Create(OSPConnectorThreadProc_,(LPVOID)&m_OSPConnectorThread))
		{
			Log_WriteToFile(CLogManager2::LOG_START,"OSPConnectorThread::Create() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"OSPConnectorThread::Create() : %s",STRING_OK);

		m_OSPConnectorThread.Run();
	}

	printf(" OK!!! \n");
	//이시점부터 클라이언트 연결 가능
	CListenSocket::SetConnectable(true);

	_tprintf("BAY Server was Started!!!\n");
	return true;
}

bool CLataleBayServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);

	// 게임 로직 쓰레드 종료
	//{
	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(INFINITE);
	//}

	g_Connector2MS.Exit();

	// DBJob 쓰레드 종료
	//{
	GetDBJobQueueThread()->Stop();
	GetDBJobQueueThread()->WaitForStop(INFINITE);
	//}

	// DB 연결 종료
	m_GameDB.Disconnect();

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleBayServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	GetOSPLogConnector()->Exit();
	delete GetOSPLogConnector();
	delete GetSessionMgr2();
	return false;
}


bool CLataleBayServerApp::LoadConfigure(TCHAR* pszConfigureFile)
{
	if(!pszConfigureFile)
		return false;

	// MServer에 대한 설정
	//{	
		TCHAR* pszMSSection = "MS";
		TCHAR szTemp[100];

		GetPrivateProfileString(pszMSSection,"IP","",szTemp,100,pszConfigureFile);
		g_sMS_IP = szTemp;
		g_usMS_Port = (SERVER_PORT)GetPrivateProfileInt(pszMSSection,"Port",0,pszConfigureFile);
	//}

	TCHAR szSection[50] = {0,};

	if(g_ServerID == 0)
		_stprintf(szSection,"%s",STRING_SERVERNAME);					// Default Section
	else
		_stprintf(szSection,"%s_%d",STRING_SERVERNAME,g_ServerID);

	// Checking Server Information Section
	{
		g_WorldID = (WORLD_ID)GetPrivateProfileInt(szSection,STRING_ENTRY_WORLDID,g_WorldID,pszConfigureFile);
	
		g_ServerID = (SERVER_ID)GetPrivateProfileInt(szSection,STRING_ENTRY_SERVERID,0,pszConfigureFile);
		if(0 == g_ServerID)
		{
			_tprintf("INVALID SECTION INFO : INI_FILE=[%s] SECTION=[%s]\n",pszConfigureFile,szSection);
			return false;
		}
	
	}

	// 외부/내부 아이피 관련
	TCHAR*	pszSection = szSection;
	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	DECLARE_VAR(TCHAR,szLocalIP,LEN_IP);
	DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);

	GetPrivateProfileString(pszSection,"LocalIP",szIP,szIP,20,pszConfigureFile);
	g_sServerLocalIP = szIP;
	GetPrivateProfileString(pszSection,"PublicIP",szIP,szIP,20,pszConfigureFile);
	g_sServerPublicIP = szIP;

	g_ServerPort = (SERVER_PORT)GetPrivateProfileInt(pszSection,STRING_ENTRY_PORT,g_ServerPort,pszConfigureFile);
	SetServerPort((const SERVER_PORT)g_ServerPort);

	int iTraceLevel = GetPrivateProfileInt(pszSection,STRING_ENTRY_TRACELEVEL,1,pszConfigureFile);
	::SetTraceLevel(iTraceLevel);

	GetPrivateProfileString(pszSection,STRING_ENTRY_RESOURCEDIR,g_szRescourceDir,g_szRescourceDir,MAX_PATH,pszConfigureFile);

	int nWorkerThread = GetPrivateProfileInt(pszSection,STRING_ENTRY_WORKERTHREADCOUNT,0,pszConfigureFile);
	SetIOCPWorkerThreadCount(nWorkerThread);

	// Cashshop
	//{
		g_iOSPCashShopMode = GetPrivateProfileInt(STRING_SECTION_OSPCASHSHOP,STRING_ENTRY_OSPCASHSHOP_MODE,g_iOSPCashShopMode,pszConfigureFile);
		GetPrivateProfileString(STRING_SECTION_OSPCASHSHOP,STRING_ENTRY_OSPCASHSHOP_IP,g_sOSPCashServerIP.c_str(),szIP,20,pszConfigureFile);
		g_sOSPCashServerIP = szIP;
		g_OSPCashServerPort = (SERVER_PORT)GetPrivateProfileInt(STRING_SECTION_OSPCASHSHOP,STRING_ENTRY_OSPCASHSHOP_PORT,g_OSPCashServerPort,pszConfigureFile);
	//}

	// OSPLog
	//{
		GetPrivateProfileString(STRING_SECTION_OSPLOG,STRING_ENTRY_OSPLOG_IP,g_sOSPLogServerIP.c_str(),szIP,20,pszConfigureFile);
		g_sOSPLogServerIP = szIP;
		g_OSPLogServerPort = (SERVER_PORT)GetPrivateProfileInt(STRING_SECTION_OSPLOG,STRING_ENTRY_OSPLOG_PORT,g_OSPLogServerPort,pszConfigureFile);
		g_iOSPLogging= GetPrivateProfileInt(STRING_SECTION_OSPLOG,STRING_ENTRY_OSPLOG_LOGGING,g_iOSPLogging,pszConfigureFile);
		g_dwOSPLog_Period= GetPrivateProfileInt(STRING_SECTION_OSPLOG,STRING_ENTRY_OSPLOG_PERIOD,g_dwOSPLog_Period,pszConfigureFile);
		if(g_dwOSPLog_Period < 10000)		// 10초 이하이면(자즌 전송 방지)
		{
			g_dwOSPLog_Period = 600000;		// 10분으로 보정
		}
	//}

		// Monster::MSA로부터의 M2G_COMMAND 수신용 포트
		g_usUDPPort4Monster = (USHORT)GetPrivateProfileInt(pszSection,"UDPPort4Monster",g_usUDPPort4Monster,pszConfigureFile);

	//
		if(GetServerMode() == SERVERMODE_DEBUG)
		{
			TCHAR szComputerName[MAX_PATH];
			GetComputerName(szComputerName);

			_tprintf(TEXT("[ServerInfo] [W%dS%d] IP:PORT=[%s(%s):%d] ComputerName=[%s] MsgQ=[X]\n"),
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

	return true;

}