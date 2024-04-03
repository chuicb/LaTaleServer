// CMSServerApp.cpp

#include "StdAfx.h"
#include "Util.h"

#include "../LataleMapLoader/LataleVersionDef.h"

#include "CMSServerApp.h"

#include "SessionManager2.h"

WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_CM_SERVER_PORT;
string g_sServerLocalIP;
string g_sServerPublicIP;

string g_sMS_IP;
SERVER_PORT g_usMS_Port = DEFAULT_MGMT_SERVER_PORT;

TCHAR g_szRootPath[MAX_PATH] = "";
TCHAR g_szIniFilePath[MAX_PATH] = "";
TCHAR g_szRescourceDir[MAX_PATH] = "";


// Monster::MSA와의 연동
//{
	#include "../MonsterAPI/MonsterAPI.h"
//}

#include "../Common/ServerLog.h"
#include "../Common/ServerStatistics.h"

//// 10분마다 전송
//bool Log_CurrentUsers(int iCurUsers)
//{
//	return false;
//}

CCMSServerApp::CCMSServerApp(void)
{
}

CCMSServerApp::~CCMSServerApp(void)
{
	delete GetMsgQueue();

	Exit_LogManager2();
}

bool CCMSServerApp::OnStartup()
{
	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CCMSServerApp::OnStartup(%d)\n",GetThreadID());

	if(!GetSessionMgr2()->Init(MAX_CLIENT_SESSION,10000))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}

	if(!GetMsgQueue()->Init())
	{
		SC_ASSERT("GetMsgQueue()->Init() == false");
		return false;
	}

	if(!m_ServerMainThread.Create(ServerMainThreadProc_,(LPVOID)&m_ServerMainThread))
		return false;

	m_ServerMainThread.Run();

	//이시점부터 클라이언트 연결 허용
	CListenSocket::SetConnectable(true);

	//_tprintf("CMServer was Started!!!\n");

	return true;
}

void CCMSServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);

	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(10000);

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"CCMSServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	delete GetSessionMgr2();
}

bool CCMSServerApp::LoadConfigure(TCHAR* pszConfigureFile)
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
		// Checking Server Information Section
		{
			g_ServerID = (SERVER_ID)GetPrivateProfileInt(STRING_SERVERNAME,STRING_ENTRY_SERVERID,0,pszConfigureFile);
			if(0 == g_ServerID)
			{
				ErrorLog("INVALID SECTION INFO : INI_FILE=[%s] SECTION=[%s]\n",pszConfigureFile,STRING_SERVERNAME);
				return false;
			}
		}

	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	DECLARE_VAR(TCHAR,szLocalIP,LEN_IP);
	DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);

	GetIPs(szLocalIP,szPublicIP);
	g_sServerLocalIP = szLocalIP;
	g_sServerPublicIP = (szPublicIP[0] == 0)?szLocalIP:szPublicIP;

	g_WorldID = (WORLD_ID)GetPrivateProfileInt(STRING_SERVERNAME,STRING_ENTRY_WORLDID,g_WorldID,pszConfigureFile);
	g_ServerID = (SERVER_ID)GetPrivateProfileInt(STRING_SERVERNAME,STRING_ENTRY_SERVERID,g_ServerID,pszConfigureFile);
	g_ServerPort = (SERVER_PORT)GetPrivateProfileInt(STRING_SERVERNAME,STRING_ENTRY_PORT,g_ServerPort,pszConfigureFile);
	SetServerPort((const SERVER_PORT)g_ServerPort);

	int iTraceLevel = GetPrivateProfileInt(STRING_SERVERNAME,STRING_ENTRY_TRACELEVEL,1,pszConfigureFile);
	::SetTraceLevel(iTraceLevel);

	GetPrivateProfileString(STRING_SERVERNAME,STRING_ENTRY_RESOURCEDIR,g_szRescourceDir,g_szRescourceDir,MAX_PATH,pszConfigureFile);

	int nWorkerThread = GetPrivateProfileInt(STRING_SERVERNAME,STRING_ENTRY_WORKERTHREADCOUNT,0,pszConfigureFile);
	SetWorkerThreadCount(nWorkerThread);

	// Monster::MSA로부터의 M2G_COMMAND 수신용 포트
	g_usUDPPort4Monster = (USHORT)GetPrivateProfileInt(STRING_SERVERNAME,"UDPPort4Monster",g_usUDPPort4Monster,pszConfigureFile);

	// KeepAlive Check
	{
		int iKeepAliveCheckMode = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_MODE,0,pszConfigureFile);
		GetSessionMgr2()->SetKeepAliveCheckMode(iKeepAliveCheckMode);
		DWORD dwTimeout = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_TIMEOUT,20000,pszConfigureFile);
		GetSessionMgr2()->SetKeepAliveTimeout(dwTimeout);
	}



	g_WorldID;
	g_ServerID;
	g_sServerLocalIP.c_str();
	g_sServerPublicIP.c_str();
	GetServerPort();


	{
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
	}	

	return true;
}