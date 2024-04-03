// LataleMgmtServerApp.h

#include "StdAfx.h"
#include "Util.h"

#include "LataleMgmtServerApp.h"
#include "ServerManager.h"

#include "DebugPrint.h"

#include "../LataleMapLoader/LataleVersionDef.h"
#include "GlobalDefines_Share.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "PVPWaitManager.h"
#include "PVPInManager.h"
#include "GlobalSys.h"

WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_MGMT_SERVER_PORT;

string g_sServerLocalIP;
string g_sServerPublicIP;


TCHAR g_szRootPath[MAX_PATH] = "";
TCHAR g_szIniFilePath[MAX_PATH] = "";

// 2007.06.07 dhpark MS에 LDT로드기능추가
TCHAR g_szRescourceDir[MAX_PATH] = RES_WORK_RESOURCE_PATH;

// 서버 상태 정보(10초마다 전송되어옴)를 파일에 쓸지 여부 결정
//	각 서버 상태 정보 로깅 모드 : 0(ignore(default)) 1(WriteFile) 2(DebugPrint) 3(dbLog)
int g_iStatisticsLoggingMode = 0;
int GAMBLE_SERVER_POINT_NUM = 0;

int g_GlobalLogicValue[LOGIC_VALUE_MAX];


// Monster::MSA와의 연동
//{
	#include "../MonsterAPI/MonsterAPI.h"
//}

//MGMT 서버에서 중복 로긴를 걸러낼지 설정 : 0(bypass to OSP) 1(OnlineUserList를 이용하여 중복 로긴 확인)
//{
	int g_iCheckDuplicationMode = 1;
//}

#include "../Common/ServerLog.h"
#include "../Common/ServerStatistics.h"

int g_iDelayForRelogin = TIMEOUT_CHECK_LOGOUT;

#include "LataleCipherDefines.h"
#include "../LataleCipher/LataleCipher.h"

#include "GuildManager.h"
#include "GuildNameManager.h"
#include "IndunInManager.h"
#include "DivisionInfoList.h"
#include "OnlineFriendManager.h"
#include "../LataleGameLogic/TeamManager.h"
#include "GuildInfoList.h"
#include "PVPDivisionInfoList.h"
#include "PVPMatchInfoList.h"
#include "GlobalSys.h"

#ifdef _AS_SUPPORTED
	string g_sAS_IP;
	SERVER_PORT g_usAS_Port = DEFAULT_AS_SERVER_PORT;
#endif


CLataleMgmtServerApp::CLataleMgmtServerApp(void) 
{
	g_bUseEncryption = false;
	g_iCipherLibMode = DEFAULT_SECURITY_KEY;
}

CLataleMgmtServerApp::~CLataleMgmtServerApp(void)
{
	delete GetTeamMgr();
	delete GetGuildMgr();
	delete GetGuildNameMgr();
	delete GetIndunInMgr();
	delete GetDivisionInfoList();
	delete GetGuildInfoList();
	delete GetPVPDivisionInfoList();
	delete GetPVPMatchInfoList();

	delete GetOnlineUserListManager();
	delete GetServerStatistics();

	delete GetServerManager();
	delete GetOnlineFriendManager();
	
	// 2008.05.23 dhpark 메모리릭이 발생하여 추가
	delete GetServerStatisticsManager();
	delete GetPVPWaitMgr();
	delete GetPVPInMgr();

	Exit_LogManager2();
}

bool CLataleMgmtServerApp::OnStartup()
{
	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

///////////////////////////////////////////////////////////////////////////////
// Load LDT

#ifdef __ADD_GUILD
	printf("\t GUILD infos loading...");
	if(!GetDivisionInfoList()->Init())
	{
		printf(" Division Failed!!! \n");
		getchar();
		return false;
	}
	if(!GetGuildInfoList()->Init())
	{
		printf(" Guild Failed!!! \n");
		getchar();
		return false;
	}
	printf(" OK!!! \n");
#endif

#ifdef __ADD_PVP
	printf("\t PVP infos loading...");
	if(!GetPVPDivisionInfoList()->Init())
	{
		printf(" PVPDivision Failed!!! \n");
		getchar();
		return false;
	}
	if(!GetPVPMatchInfoList()->Init())
	{
		printf(" PVPMatch Failed!!! \n");
		getchar();
		return false;
	}
	printf(" OK!!! \n");
#endif
	// Logic Global 변수
	if(!LoadGlobalSysLDT(RES_FNAME_LDT_GLOBAL_SYS)) 
	{
		Log_WriteToFile(CLogManager2::LOG_START,"GlobalSys::Init() : %s",STRING_FAILED);
		return false;
	}
	else 
		Log_WriteToFile(CLogManager2::LOG_START,"GlobalSys::Init() : %s",STRING_OK);
// Load LDT
///////////////////////////////////////////////////////////////////////////////

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleMgmtServerApp::OnStartup(%d)\n",GetThreadID());

	if(!GetSessionMgr2()->Init(500,500,500))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}

	// Server Manager 초기화
	//if(!GetServerManager()->Init()) return false;


	// 서버관리를 수행
	//{
		if(!m_ServerMainThread.Create((LPVOID)&m_ServerMainThread))
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::Create() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::Create() : %s",STRING_OK);

		m_ServerMainThread.Run();
	//}

#ifdef _DEBUG
	if(!OnTest()) return false;
#endif

	if(!GetOnlineUserListManager()->Init())
	{
		return false;
	}

	GetOnlineUserListManager()->SetTimeoutForCheckLogout(g_iDelayForRelogin);

	//이시점부터 클라이언트 연결 가능
	CListenSocket::SetConnectable(true);

	_tprintf("MGMTServer was Started!!!\n");

	return true;
}

bool CLataleMgmtServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);

	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(500L);

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleLoginServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	delete GetSessionMgr2();

	return true;
}

bool CLataleMgmtServerApp::LoadConfigure(TCHAR* pszConfigureFile)
{
	if(!pszConfigureFile)
		return false;

	// GameServer에 대한 기본 설정 처리
	//{
		// [LataleMGMTServer_%d] 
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

		Cipher_LoadConfig(g_szIniFilePath,szSection);

		TCHAR*	pszSection = szSection;
		DECLARE_VAR(TCHAR,szIP,LEN_IP);
		DECLARE_VAR(TCHAR,szLocalIP,LEN_IP);
		DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);

#if 1
		GetPrivateProfileString(pszSection,"LocalIP",szIP,szIP,20,pszConfigureFile);
		g_sServerLocalIP = szIP;
		GetPrivateProfileString(pszSection,"PublicIP",szIP,szIP,20,pszConfigureFile);
		g_sServerPublicIP = szIP;
#else
		GetIPs(szLocalIP,szPublicIP);
		g_sServerLocalIP = szLocalIP;
		g_sServerPublicIP = (szPublicIP[0] == 0)?szLocalIP:szPublicIP;

#endif

		g_WorldID = (WORLD_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_WORLDID,g_WorldID,pszConfigureFile);
		g_ServerID = (SERVER_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_SERVERID,g_ServerID,pszConfigureFile);

		g_ServerPort = (SERVER_PORT)GetPrivateProfileInt(pszSection,STRING_ENTRY_PORT,g_ServerPort,pszConfigureFile);
		SetServerPort((const SERVER_PORT)g_ServerPort);

		int iTraceLevel = GetPrivateProfileInt(pszSection,STRING_ENTRY_TRACELEVEL,1,pszConfigureFile);
		::SetTraceLevel(iTraceLevel);

		GetPrivateProfileString(pszSection,STRING_ENTRY_RESOURCEDIR,g_szRescourceDir,g_szRescourceDir,MAX_PATH,pszConfigureFile);

		g_iStatisticsLoggingMode = GetPrivateProfileInt(pszSection,STRING_ENTRY_STAT_LOG_MODE,g_iStatisticsLoggingMode,pszConfigureFile);

		int nWorkerThread = GetPrivateProfileInt(pszSection,STRING_ENTRY_WORKERTHREADCOUNT,0,pszConfigureFile);
		SetIOCPWorkerThreadCount(nWorkerThread);

		// MGMT 서버에서 중복 로긴 체크를 활성화할 건지 설정
		g_iCheckDuplicationMode = GetPrivateProfileInt(pszSection,STRING_ENTRY_CHECK_DUPLICATION,g_iCheckDuplicationMode,pszConfigureFile);
		// 재로긴까지 블럭되는 시간
		g_iDelayForRelogin = GetPrivateProfileInt(pszSection,STRING_ENTRY_DELAY_FOR_RELOGIN,g_iDelayForRelogin,pszConfigureFile);

		// Monster::MSA로부터의 M2G_COMMAND 수신용 포트
		g_usUDPPort4Monster = (USHORT)GetPrivateProfileInt(pszSection,"UDPPort4Monster",g_usUDPPort4Monster,pszConfigureFile);

		// KeepAlive Check
		{
			int iKeepAliveCheckMode = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_MODE,0,pszConfigureFile);
			GetSessionMgr2()->SetKeepAliveCheckMode(iKeepAliveCheckMode);
			DWORD dwTimeout = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_TIMEOUT,20000,pszConfigureFile);
			GetSessionMgr2()->SetKeepAliveTimeout(dwTimeout);
		}

#ifdef _AS_SUPPORTED
		// 
		//{
			pszSection = "LataleAS";
			GetPrivateProfileString(pszSection,"LocalIP","",szIP,20,pszConfigureFile);
			g_sAS_IP = szIP;
			g_usAS_Port = (SERVER_PORT)GetPrivateProfileInt(pszSection,"PORT",g_usAS_Port,pszConfigureFile);
		//}
#endif

		if(GetServerMode() == SERVERMODE_DEBUG)
		{
			TCHAR szComputerName[MAX_PATH];
			GetComputerName(szComputerName);

			_tprintf(TEXT("[ServerInfo] [W%dS%d] IP:PORT=[%s(%s):%d] ComputerName=[%s] \n"),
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
	//}

	//Server's Properties
	//{
		TCHAR serverName[MAX_PATH];
		_stprintf(serverName,"%s_%d",STRING_SERVERNAME,g_ServerPort);
		SetServerName(serverName);
	//}

	return true;
}


#ifdef _DEBUG
bool CLataleMgmtServerApp::OnTest()
{

	//GetServerManager()->UpdateCurUsers(1,2,3,4,5);
	//int nCurUsers = GetServerManager()->GetCurUsers(1,2,3,4);
	//GetServerManager()->UpdateCurUsers(1,2,3,4,15);
	//nCurUsers = GetServerManager()->GetCurUsers(1,2,3,4);

	return true;
}
#endif
