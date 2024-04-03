#include "StdAfx.h"
#include "Util.h"

//#include "../LataleMapLoader/LataleVersionDef.h"
#include "GlobalDefines_Share.h"

#include "LataleASServerApp.h"

#include "SessionManager2.h"
#include "StringTable.h"

#include "DBJobQueueThread.h"

WORLD_ID g_WorldID = 0;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_AS_SERVER_PORT;
string g_sServerLocalIP;
string g_sServerPublicIP;

TCHAR g_szRootPath[MAX_PATH] = "";
TCHAR g_szIniFilePath[MAX_PATH] = "";

string g_sMS_IP;
SERVER_PORT g_usMS_Port = DEFAULT_MGMT_SERVER_PORT;

// OSP
int g_iOSPMode = 0;
string g_sOSPServerIP = "10.20.40.38";
SERVER_PORT g_OSPServerPort = 5206;


#include "packetID4GM.h"

// Monster::MSA와의 연동
//{
	#include "../MonsterAPI/MonsterAPI.h"
//}

#include "LataleCipherDefines.h"
#include "../LataleCipher/LataleCipher.h"

#include "../LataleMapLoader/LataleVersionDef.h"

#include "../LataleFDSLib/LataleFDSLib.h"

extern int FCM_Callback_Notice(const char* pszUserID, const char* pszRoleID,int iOnlineMinutes,int iOfflineMinutes);
extern void FCM_Callback_QueryState(const char* pszUserID, const char* pszRoleID,int iState ,int iOnlineMinutes,int iOfflineMinutes);
extern void FCM_Callback_NeedFCM(int iNeedFCM);

CLataleASServerApp::CLataleASServerApp(void)
{
	g_bUseEncryption = false;
	g_iCipherLibMode = DEFAULT_SECURITY_KEY;
}

CLataleASServerApp::~CLataleASServerApp(void)
{
	delete GetDBJobQueueThread();
	delete GetSessionMgr2();

	Exit_LogManager2();
}

bool CLataleASServerApp::OnStartup()
{
	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleASServerApp::OnStartup(%d)\n",GetThreadID());

	// 피로도 시스템
	//{
		if(FDS_Init(FCM_Callback_NeedFCM,FCM_Callback_Notice,FCM_Callback_QueryState,g_szIniFilePath) != 0)
		{
			//assert(false && "FDS_Init() failed.\n");
			return false;
		}
	//}

	if(!GetSessionMgr2()->Init(200,200,200))
	{
		SC_ASSERT("GetSessionMgr2()->Init() == false");
		return false;
	}

	// DBJobQueueThread
	//{
		if(!GetDBJobQueueThread()->Create(DBJobQueueThreadProc_,(LPVOID)GetDBJobQueueThread()))
		{
			Log_WriteToFile(CLogManager2::LOG_START,"DBJobQueueThread::Create() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"DBJobQueueThread::Create() : %s",STRING_OK);

		GetDBJobQueueThread()->Run();
	//}

	if(!m_ServerMainThread.Create((LPVOID)&m_ServerMainThread))
		return false;

	m_ServerMainThread.Run();

	//이시점부터 클라이언트 연결 허용
	CListenSocket::SetConnectable(true);

	_tprintf("LataleAS was Started!!!\n");

	return true;
}

bool CLataleASServerApp::OnCleanup()
{
	CListenSocket::SetConnectable(false);


	FDS_Exit();

	m_ServerMainThread.Stop();
	m_ServerMainThread.WaitForStop(10000L);

	// DBJob 쓰레드 종료
	//{
		GetDBJobQueueThread()->Stop();
		GetDBJobQueueThread()->WaitForStop(5000);
	//}

	Sleep(100);

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleASServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	return true;
}

bool CLataleASServerApp::LoadConfigure(TCHAR* pszConfigureFile)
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
		// [LataleAS_%d] 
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

		GetPrivateProfileString(pszSection,"LocalIP",szIP,szIP,20,pszConfigureFile);
		g_sServerLocalIP = szIP;
		GetPrivateProfileString(pszSection,"PublicIP",szIP,szIP,20,pszConfigureFile);
		g_sServerPublicIP = szIP;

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


		// OSP
		//{
			pszSection = STRING_SECTION_OSP;
			GetPrivateProfileString(pszSection,STRING_ENTRY_OSP_IP,"",szIP,20,pszConfigureFile);
			g_sOSPServerIP = szIP;
			g_OSPServerPort = (SERVER_PORT)GetPrivateProfileInt(pszSection,STRING_ENTRY_OSP_PORT,g_ServerPort,pszConfigureFile);
			g_iOSPMode = GetPrivateProfileInt(pszSection,STRING_ENTRY_OSP_OSPMODE,g_iOSPMode,pszConfigureFile);
		//}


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

	//#ifdef USING_LATALE_CIPHER
			_tprintf("Version=[%d.%d] LC_MODE=[%d]\n",VER_MAJOR,VER_MINOR,Cipher_GetMode());
			//_tprintf("LC_MODE=[%d]\n",Cipher_GetMode());
	//#else
	//		_tprintf("Version=[%d.%d]\n",VER_MAJOR,VER_MINOR);
	//#endif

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
