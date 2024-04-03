#include "StdAfx.h"
#include "Util.h"

#include "../LataleMapLoader/LataleVersionDef.h"
#include "GlobalDefines_Share.h"

#include "LataleLoginServerApp.h"
#include "LataleCallbackTimer_Login.h"

#include "SessionManager2.h"
#include "StringTable.h"

#include "VersionCheckForResourceData.h"

CVersionCheckForResourceData g_VersionCheck;

WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_LOGIN_SERVER_PORT;
string g_sServerLocalIP;
string g_sServerPublicIP;

TCHAR g_szRootPath[MAX_PATH] = "";
TCHAR g_szIniFilePath[MAX_PATH] = "";
TCHAR g_szRescourceDir[MAX_PATH] = "";

extern int g_iServerOption;

string g_sMS_IP;
SERVER_PORT g_usMS_Port = DEFAULT_AS_SERVER_PORT;

#include "packetID4GM.h"
#include "ConnectorLS2MS.h"
extern CConnectorLS2MS g_Connector2AS;
VOID CALLBACK TimerRoutine_RecvWorldStatus(PVOID lpParam, BOOL /*TimerOrWaitFired*/);

#if 0
// world List
//{
	const TCHAR* WORLDLIST_FILE = "WorldList.txt";
	#include "WorldListManager.h"
//}
#endif

int g_iOSPMode = SITE_LOCAL;

// OSP
string g_sOSPServerIP = "10.20.40.38";
SERVER_PORT g_OSPServerPort = 5206;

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

extern int g_IsLoggingForConnect;

// 월드 혼잡도 팩터
//{
	extern float g_fLoadStep1;
	extern float g_fLoadStep2;
	extern float g_fLoadStep3;
//}

CLataleLoginServerApp::CLataleLoginServerApp(void)
{
	memset(&m_TQParam,0,sizeof(m_TQParam));

	g_bUseEncryption = true;
	g_iCipherLibMode = CIPHER_LIB_NONE;
}

CLataleLoginServerApp::~CLataleLoginServerApp(void)
{
	m_CallbackTimer.Cancel();
	CloseHandle(m_TQParam.hDoneEvent);

	if(g_iOSPMode > SITE_LOCAL)
		GetOSPConnector()->Exit();
	if(g_iOSPLogging > 0)
		GetOSPLogConnector()->Exit();

	delete GetUserManager();
	delete GetOSPConnector();
	delete GetOSPLogConnector();

	//delete GetServerStatistics();
	delete GetServerStatisticsManager();

	Exit_LogManager2();
}

bool CLataleLoginServerApp::OnStartup()
{
	// App 시작 관련 로깅 초기화
	Init_LogManager2(g_IsLoggingForConnect);

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleLoginServerApp::OnStartup(%d)\n",GetThreadID());

	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;


	if(!GetSessionMgr2()->Init(MAX_CLIENT_SESSION,10000,10000))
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

	if(g_iOSPMode > SITE_LOCAL)
	{
		if(!GetOSPConnector()->Init((TCHAR*)g_sOSPServerIP.c_str(),g_OSPServerPort))
		{
			SC_ASSERT("GetOSPConnector()->Init() == false");
			return false;
		}
		GetOSPConnector()->SetOSPMode(g_iOSPMode);
	}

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

	//// 서버 통계 취합후 MServer에 전송
	//if(!GetServerStatistics()->Init(g_szIniFilePath)) 
	//	return false;

	// MServer에 로긴서버 등록
	//RegisterServerToMGMTServer();


	// TimerQueue를 생성하고 3초간 대기하다고 나서 서버를 시작한다.
	if(!m_CallbackTimer.Create()) 
	{
		return false;
	}

	if(!m_CallbackTimer.Start((WAITORTIMERCALLBACK)TimerRoutine_RecvWorldStatus,&m_TQParam,10000,10000))			// 10초 대기후, 10마다 요청
	{
		return false;
	}

	_tprintf("LOGINServer was Started!!!\n");

	return true;
}

bool CLataleLoginServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);

	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(10000L);

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleLoginServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	delete GetSessionMgr2();

	return true;
}

bool CLataleLoginServerApp::LoadConfigure(TCHAR* pszConfigureFile)
{
	if(!pszConfigureFile)
		return false;

	TCHAR*	pszSection = NULL;
	DECLARE_VAR(TCHAR,szIP,LEN_IP);

	// LS --> AS
	//{
		pszSection = "LataleAS";
		GetPrivateProfileString(pszSection,"LocalIP","",szIP,20,pszConfigureFile);
		g_sMS_IP = szIP;
		g_usMS_Port = (SERVER_PORT)GetPrivateProfileInt(pszSection,"PORT",g_usMS_Port,pszConfigureFile);
	//}

//#ifdef XXX_JP
		// MW에 대한 설정
#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
		if(!g_Connector2MW.LoadConfig(pszConfigureFile))
		{
			return false;
		}
#endif
//#endif

	// Server에 대한 기본 설정 처리
	//{
		// [LataleLoginServer_%d] 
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

		pszSection = szSection;
		DECLARE_VAR(TCHAR,szLocalIP,LEN_IP);
		DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);

		GetPrivateProfileString(pszSection,"LocalIP",szIP,szIP,20,pszConfigureFile);
		g_sServerLocalIP = szIP;
		GetPrivateProfileString(pszSection,"PublicIP",szIP,szIP,20,pszConfigureFile);
		g_sServerPublicIP = szIP;

		g_WorldID = (WORLD_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_WORLDID,g_WorldID,pszConfigureFile);
		g_ServerID = (SERVER_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_SERVERID,g_ServerID,pszConfigureFile);
		g_ServerPort = (SERVER_PORT)GetPrivateProfileInt(pszSection,STRING_ENTRY_PORT,g_ServerPort,pszConfigureFile);
		SetServerPort((const SERVER_PORT)g_ServerPort);

		g_iServerOption = GetPrivateProfileInt(pszSection,STRING_ENTRY_SERVEROPTION,g_iServerOption,pszConfigureFile);

		int iTraceLevel = GetPrivateProfileInt(pszSection,STRING_ENTRY_TRACELEVEL,1,pszConfigureFile);
		::SetTraceLevel(iTraceLevel);


		// Resource Folder for ResData Version Information(UPDATE.NFO)
		//{
			GetPrivateProfileString(pszSection,STRING_ENTRY_RESOURCEDIR,g_szRescourceDir,g_szRescourceDir,MAX_PATH,pszConfigureFile);
		//}

		int nWorkerThread = GetPrivateProfileInt(pszSection,STRING_ENTRY_WORKERTHREADCOUNT,0,pszConfigureFile);
		SetIOCPWorkerThreadCount(nWorkerThread);

		// Monster::MSA로부터의 M2G_COMMAND 수신용 포트
		g_usUDPPort4Monster = (USHORT)GetPrivateProfileInt(pszSection,"UDPPort4Monster",g_usUDPPort4Monster,pszConfigureFile);

		g_IsLoggingForConnect = GetPrivateProfileInt(pszSection,"LogForConnect",g_IsLoggingForConnect,pszConfigureFile);

// 월드 혼잡도 팩터
//{
		DECLARE_VAR(TCHAR,szLoadFactor,50);
		GetPrivateProfileString(pszSection,"LoadStep1","",szLoadFactor,50,pszConfigureFile);
		if(szLoadFactor[0] != '\0')
			g_fLoadStep1 = (float)_tstof(szLoadFactor);
		GetPrivateProfileString(pszSection,"LoadStep2","",szLoadFactor,50,pszConfigureFile);
		if(szLoadFactor[0] != '\0')
			g_fLoadStep2 = (float)_tstof(szLoadFactor);
		GetPrivateProfileString(pszSection,"LoadStep3","",szLoadFactor,50,pszConfigureFile);
		if(szLoadFactor[0] != '\0')
			g_fLoadStep3 = (float)_tstof(szLoadFactor);

		if(g_fLoadStep3 > g_fLoadStep2 && g_fLoadStep2 > g_fLoadStep1)
		{
		}
		else
		{
			ErrorLog("[LS] The factor of LoadStep is invalid. [%f] < [%f] < [%f] \n",g_fLoadStep1,g_fLoadStep2,g_fLoadStep3);
			return false;
		}

//}


		// OSP
		//{
			pszSection = STRING_SECTION_OSP;
			GetPrivateProfileString(pszSection,STRING_ENTRY_OSP_IP,"",szIP,20,pszConfigureFile);
			g_sOSPServerIP = szIP;
			g_OSPServerPort = (SERVER_PORT)GetPrivateProfileInt(pszSection,STRING_ENTRY_OSP_PORT,g_ServerPort,pszConfigureFile);
			g_iOSPMode = GetPrivateProfileInt(pszSection,STRING_ENTRY_OSP_OSPMODE,g_iOSPMode,pszConfigureFile);
		//}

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


		// Resource Version 정보 파일 로딩
		//
		//	default Folder : %ROOT%
		//	추가 설정 가능 : ResourceDir=Z:/Latale/Resource/
		//{
			if(g_szRescourceDir[0] == '\0')
			{
				_tcsncpy(g_szRescourceDir,g_szRootPath,MAX_PATH);
			}

			if(!g_VersionCheck.LoadVersionInfo(g_szRescourceDir))
			{
				// default Folder나 지정된 폴더에 update.nfo 파일이 없거나 잘못된 형식일 경우
				Log_WriteToFile(CLogManager2::LOG_START,"LoadResourceDataVersion() failed. Path=[%s]\n",g_szRescourceDir);
				//return false;
			}
		//}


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

			_tprintf("Version=[%d.%d] ResVerInfo=[%c:%d][%d.%d]\n",VER_MAJOR,VER_MINOR,
				g_VersionCheck.IsEnable()?'O':'X',g_VersionCheck.GetResourceFileCount(),
				g_VersionCheck.GetClientVersion_Major(),g_VersionCheck.GetClientVersion_Minor());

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

	if(g_Connector2AS.IsConnected())
	{
		CPacketComposer packet(GM_WORLDSTATUS);
		g_Connector2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}

#if 0
	UINT32 option = 0;		
	UINT16 major = VER_MAJOR;
	UINT16 minor = VER_MINOR;
	UINT8 lenParam1 = 0;
	TCHAR szParam1[MAX_LEN_ID] = "hoshim";
	UINT8 lenParam2 = 0;	
	TCHAR szParam2[MAX_LEN_PW] = "tlagnsdhr";

	lenParam1 = _tcslen(szParam1) +1;
	lenParam2 = _tcslen(szParam2) +1;

	CPacketComposer packet(AUTH_CS_LOGIN_EX);
	packet << option << major << minor;
	packet << lenParam1;
	packet.PushBack(szParam1,lenParam1);
	packet << lenParam2;
	packet.PushBack(szParam2,lenParam2);

	packet.SetKey(CIPHER_LIB_NONE);

	if(!GetPacketMsgQueue()->AddTail_PlainText(1,(BYTE*)packet.GetBuffer(),packet.GetLength()))
	{
		// error 
	}
#endif
}
