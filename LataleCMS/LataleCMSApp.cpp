#include "StdAfx.h"
#include "Util.h"

#include "../LataleMapLoader/LataleVersionDef.h"

#include "LataleCMSApp.h"

#include "SessionManager2.h"
#include "StringTable.h"

WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_CM_SERVER_PORT;
string g_sServerLocalIP;
string g_sServerPublicIP;

TCHAR g_szRootPath[MAX_PATH] = "";
TCHAR g_szIniFilePath[MAX_PATH] = "";

string g_sMS_IP;
SERVER_PORT g_usMS_Port = DEFAULT_MGMT_SERVER_PORT;

#include "packetID4GM.h"
#include "ConnectorCMS2MS.h"
extern CConnectorCMS2MS g_Connector2MS;
VOID CALLBACK TimerRoutine_RecvWorldStatus(PVOID lpParam, BOOL /*TimerOrWaitFired*/);

//#ifdef _OSP_LOGGING			// Logging only
	int g_iOSPLogging= 0;
	string g_sOSPLogServerIP = "10.20.40.19";
	SERVER_PORT g_OSPLogServerPort = 12001;
	DWORD g_dwOSPLog_Period = 600000;
//#endif

// Monster::MSA와의 연동
//{
	#include "../MonsterAPI/MonsterAPI.h"
//}

#include "../Common/ServerStatistics.h"

#include "LataleCipherDefines.h"
#include "../LataleCipher/LataleCipher.h"

CLataleCMSApp::CLataleCMSApp(void)
{
	memset(&m_TQParam,0,sizeof(m_TQParam));

	g_bUseEncryption = true;
	g_iCipherLibMode = LATALE_SECURITY_KEY;
}

CLataleCMSApp::~CLataleCMSApp(void)
{
	m_CallbackTimer.Cancel();
	CloseHandle(m_TQParam.hDoneEvent);

	if(g_iOSPLogging > 0)
		GetOSPLogConnector()->Exit();

	delete GetUserManager();
	delete GetOSPLogConnector();

	delete GetServerStatistics();
	delete GetServerStatisticsManager();

	Exit_LogManager2();
}

bool CLataleCMSApp::OnStartup()
{
	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleCMSApp::OnStartup(%d)\n",GetThreadID());

	if(!GetSessionMgr2()->Init(MAX_CLIENT_SESSION,10000))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}

	if(!GetUserManager()->Init())
	{
		return false;
	}

	if(!m_ServerMainThread.Create((LPVOID)&m_ServerMainThread))
		return false;

	m_ServerMainThread.Run();

	//#ifdef _OSP_LOGGING
	// OSP Log Receiver와의 연동 관리자 초기화
	if(g_iOSPLogging > 0)
	{
		DebugPrint("OSP Logging : Connecting to [%s:%d]\n",g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
		if(!GetOSPLogConnector()->Init((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort,g_iOSPLogging)) 
			return false;

		GetOSPLogConnector()->SetLogginMode(g_iOSPLogging);
	}
	//#endif

	// ServerStatisticsManager 초기화
	if(!GetServerStatisticsManager()->Init(100)) return false;

	time_t tms;
	time(&tms);
	GetServerStatisticsManager()->Global_SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),g_ServerPort,tms);

	// 서버 통계 취합후 MServer에 전송
	if(!GetServerStatistics()->Init(g_szIniFilePath)) 
		return false;


	// TimerQueue를 생성하고 3초간 대기하다고 나서 서버를 시작한다.
	if(!m_CallbackTimer.Create()) 
	{
		return false;
	}

	if(!m_CallbackTimer.Start((WAITORTIMERCALLBACK)TimerRoutine_RecvWorldStatus,&m_TQParam,10000,10000))			// 10초 대기후, 10마다 요청
	{
		return false;
	}


	//이시점부터 클라이언트 연결 허용
	CListenSocket::SetConnectable(true);

	_tprintf("CMServer was Started!!!\n");

	return true;
}

bool CLataleCMSApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);

	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(10000L);

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleCMSApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	delete GetSessionMgr2();

	return true;
}

bool CLataleCMSApp::LoadConfigure(TCHAR* pszConfigureFile)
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


	// Server에 대한 기본 설정 처리
	//{
		// [LataleCMS_%d] 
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

		//#ifdef _OSP_LOGGING
		// OSP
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
		//#endif

		if(GetServerMode() == SERVERMODE_DEBUG)
		{
			TCHAR szComputerName[MAX_PATH];
			GetComputerName(szComputerName);

			_tprintf(TEXT("[ServerInfo] [W%dS%d] IP:PORT=[%s(%s):%d] ComputerName=[%s] MsgQ=[O] OSP=[O]\n"),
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

#ifdef USING_LATALE_CIPHER
			_tprintf("Version=[%d.%d] LC_MODE=[%d]\n",VER_MAJOR,VER_MINOR,Cipher_GetMode());
#else
			_tprintf("Version=[%d.%d]\n",VER_MAJOR,VER_MINOR);
#endif

			time_t tms;
			DECLARE_VAR(TCHAR,szCurDateTime,20);
			FormattingDateTime(time(&tms),szCurDateTime);
			_tprintf("Start DateTime=[%s]\n",szCurDateTime);
		}

		TCHAR serverName[MAX_PATH];
		_stprintf(serverName,"%s_%d",STRING_SERVERNAME,g_ServerPort);
		SetServerName(serverName);

	//}

	return true;
}

VOID CALLBACK TimerRoutine_RecvWorldStatus(PVOID lpParam, BOOL /*TimerOrWaitFired*/)
{
	PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
	if(!pTQParam )
	{
		SC_ERROR("TimerRoutine_RecvWorldStatus() was called.\n");
		assert(false && "pTQParam == NULL");
		return;
	}

	if(g_Connector2MS.IsConnected())
	{
		CPacketComposer packet(GM_WORLDSTATUS);
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}
