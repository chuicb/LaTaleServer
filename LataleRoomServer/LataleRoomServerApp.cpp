#include "stdafx.h"
#include "LataleRoomServerApp.h"
#include "ServerStatisticsManager.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "../MonsterAPI/MonsterAPI.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "../Common/MakeDSNString.h"
#include "../LataleMapLoader/LataleVersionDef.h"

#include "ChatRoomListManager.h"
#include "UserListManager.h"


WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_ROOM_SERVER_PORT;

string g_sServerLocalIP;
string g_sServerPublicIP;

TCHAR g_szRescourceDir[MAX_PATH] = RES_WORK_RESOURCE_PATH;

extern TCHAR g_szRootPath[MAX_PATH] ;
extern TCHAR g_szIniFilePath[MAX_PATH]; 

//TCHAR g_szRescourceDir[MAX_PATH] = RES_WORK_RESOURCE_PATH;

// 서버 상태 정보(10초마다 전송되어옴)를 파일에 쓸지 여부 결정
//	각 서버 상태 정보 로깅 모드 : 0(ignore(default)) 1(WriteFile) 2(DebugPrint) 3(dbLog)
int g_iStatisticsLoggingMode = 0;




CLataleRoomServerApp::CLataleRoomServerApp()
{

}
CLataleRoomServerApp::~CLataleRoomServerApp()
{
	delete GetChatRoomListMgr();
	delete GetUserListMgr();
	//delete GetServerStatistics();
	delete GetOnlineUserListManager();

	delete GetServerManager();
	delete GetServerStatisticsManager();

	Exit_LogManager2();
}

bool CLataleRoomServerApp::OnStartup()
{
	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"LataleRoomServerApp::OnStartup(%d)\n",GetThreadID());

	if(!GetSessionMgr2()->Init(100,100,500))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}


	//Main Logic 스레드 
	{
		/* // DB 연결 삭제
		CMakeDSNString sDSN;
		sDSN.LoadConfigure(g_szRootPath);
		bool bOK = m_UserDB.DriverConnect(sDSN.GetAccountDSN());
		if(!bOK) 
		{
			Log_WriteToFile(CLogManager2::LOG_START,"m_UserDB.DriverConnect : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"m_UserDB.DriverConnect : %s",STRING_OK);

		bOK = m_GameDB.DriverConnect(sDSN.GetGameDSN());
		if(!bOK) 
		{
			Log_WriteToFile(CLogManager2::LOG_START,"m_GameDB.DriverConnect : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"m_GameDB.DriverConnect : %s",STRING_OK);

		m_ServerMainThread.SetUserDB(&m_UserDB);
		m_ServerMainThread.SetGameDB(&m_GameDB);	*/	

		if(!m_ServerMainThread.Create((LPVOID)&m_ServerMainThread))
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::Create() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::Create() : %s",STRING_OK);

		m_ServerMainThread.Run();
	}

//#ifdef _DEBUG
//	if(!OnTest()) return false;
//#endif

	/*if(!GetOnlineUserListManager()->Init())
	{
		return false;
	}
	GetOnlineUserListManager()->SetTimeoutForCheckLogout();*/


	//이시점부터 클라이언트 연결 가능
	CListenSocket::SetConnectable(true);

	_tprintf("Room Server was Started!!!\n");
	return true;
}

bool CLataleRoomServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);

	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(500L);

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"LataleRoomServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	delete GetSessionMgr2();
	return false;
}


bool CLataleRoomServerApp::LoadConfigure(TCHAR* pszConfigureFile)
{
	if(!pszConfigureFile)
		return false;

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

	// Monster::MSA로부터의 M2G_COMMAND 수신용 포트
	g_usUDPPort4Monster = (USHORT)GetPrivateProfileInt(pszSection,"UDPPort4Monster",g_usUDPPort4Monster,pszConfigureFile);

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