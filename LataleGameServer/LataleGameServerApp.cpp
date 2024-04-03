#include "StdAfx.h"
#include "ServerTemplate2.h"
#include <time.h>

#include "../LataleMapLoader/LataleVersionDef.h"

#include "BattleSystem.h"

#include "latalegameserverapp.h"

#include "LTMap.h"
#include "MapManager.h"

#include "PCManager.h"

//#ifdef XXX_JP
	#include "../common/Connector2MW.h"
//#endif

// DBJob 관련 
//{
	#include "DBJobMsg.h"
	#include "DBJobQueueEx.h"
	#include "DBJobQueueThread.h"
//}
#include "./OSPEventLogConnector.h"

#include "../LataleGameLogic/LockPoolManager.h"
#include "../LataleGameLogic/ItemManager.h"
#include "../LataleGameLogic/MOBManager2.h"
#include "../LataleGameLogic/EventManager.h"
#include "../LataleGameLogic/DynamicObjectManager.h"
#include "../LataleGameLogic/SkillManager.h"
#include "../LataleGameLogic/MotionManager.h"
#include "../LataleGameLogic/KnockBack.h"
#include "../LataleGameLogic/TitleInfoList.h"
#include "../LataleGameLogic/QuestInfoList.h"
#include "../LataleGameLogic/QuestRewardInfoList.h"
#include "../LataleGameLogic/QuestGroupList.h"
#include "../LataleGameLogic/QuestDropItemInfoList.h"
#include "../LataleGameLogic/TeamManager.h"
#include "../LataleGameLogic/MobLvFactorList.h"
#include "../LataleGameLogic/TeamFactorList.h"
#include "../LataleGameLogic/TeamLvFactorList.h"
#include "../LataleGameLogic/FestivalManager.h"
#include "../LataleGameLogic/GiftManager.h"
#include "../LataleGameLogic/CreateAvatarInfoManager.h"
#include "../LataleGameLogic/EnchantInfoManager.h"
#include "../LataleGameLogic/ItemUpgradeInfoManager.h"
#include "../LataleGameLogic/FreeMarketInfoList.h"
#include "../LataleGameLogic/CashJobManager.h"
#include "../LataleGameLogic/CashShopInfoManager.h"
#include "../LataleGameLogic/BeautyShopInfoManager.h"
#include "../LataleGameLogic/WayPointInfoList.h"
#include "../LataleGameLogic/ItemAddTimeInfoList.h"
#include "../LataleMapLoader/LDPLoader.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/GuildInfoList.h"
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/IndunInfoList.h"
#include "../LataleGameLogic/LotteryManager.h"
#include "../LataleGameLogic/GuildAuthorityInfoList.h"
#include "../LataleGameLogic/CropInfoList.h"
#include "../LataleGameLogic/BoosterInfoList.h"
#include "../LataleGameLogic/IndunMissionInfoList.h"
#include "../LataleGameLogic/RecallInfoList.h"
#include "../LataleGameLogic/LootingInfoManager.h"
#include "../LataleGameLogic/GuildMarkInfoList.h"
#include "../LataleGameLogic/ItemMixManager.h"
#include "../LataleGameLogic/EventMissionManager.h"
#include "../LataleGameLogic/GambleManager.h"
#include "../LataleGameLogic/ClassInfoManager.h"
#include "../LataleGameLogic/PVPIndunManager.h"
#include "../LataleGameLogic/PVPIndunInfoList.h"
#include "../LataleGameLogic/PVPGloryManager.h"
#include "../LataleGameLogic/PVPPointInfoList.h"
#include "../LataleGameLogic/MapEventInfoList.h" // 2008.03.18 dhpark 채널내 맵이벤트 동적생성을 위해서 인포데이터풀을 추가합니다. LDT로딩은 CEventManager()->Init()에서 합니다.(기존구조따름)
#include "../LataleGameLogic/GlobalEventApplyManager.h"
#include "../LataleGameLogic/AuctionInfo.h"
#include "../LataleGameLogic/EventLogManager.h"
#include "../LataleGameLogic/BugleInfoList.h"
#include "../LataleGameLogic/quickbuyinfolist.h"
#include "../LataleGameLogic/EffectItemInfoList.h"		// add by zjp 2008-09-05
#include "../LataleGameLogic/BugleInfoList.h"
#include "../LataleGameLogic/MailNotifyList.h"
#include "../LataleGameLogic/gambleprobabiltymanagerch.h"
#include "../LataleGameLogic/gambleitemmanagerch.h"
#include "../LataleGameLogic/gambleitemsetmanager.h"
#include "../LataleGameLogic/ServerNotice.h"
#include "../LataleGameLogic/ItemUpgradeJew.h"
#include "../LataleGameLogic/petsspfoodmanager.h"
#include "../LataleGameLogic/petlevelmanager.h"
#include "../LataleGameLogic/WeddingMotion.h"
#include "../LataleGameLogic/WeddingLevel.h"


#include "SecurityManager.h"	// 2008.05.22 dhpark 보안툴 검증

#include "TimerQueue.h"
#include "TimerQueue64.h"

#include "EntityFactory.h"

#include "../LataleGameLogic/systemManager.h"

#include "./NPCManager.h"

#include "WaitingListManager.h"
#include "Util.h"
#include "LataleGameServerApp.h"

#include "../LataleMapLoader/LataleVersionDef.h"

//#include "../LataleMgmtServer/ODBC4MgmtServer.h"

#include "../LataleMapLoader/TerrainData.h"
#include "../LataleMapLoader/SPResourceDef.h"

#include "PCMain.h"
#include "../LataleCheatSystem/CheatCommandManager.h"
#include "../LataleGameLogic/UDFCommand.h"
#include "../LataleGameLogic/Localize.h"
#include "MsgBoard.h"
#include "../LataleGameLogic/FetchLevel.h"

#include "Thread_DynamicLoading.h"

#ifdef _LOG_TEST
#include "OSPTestLogConnector.h"
#endif

#include "WeddingManager.h"

CThread_DynamicLoading* g_pThread_DynamicLoading = NULL;

WORLD_ID g_WorldID = 1;
SERVER_ID g_ServerID = 0;
SERVER_PORT g_ServerPort = DEFAULT_GAME_SERVER_PORT;
//string g_sServerIP;

string g_sServerLocalIP;
string g_sServerPublicIP;

string g_sServerName;

TCHAR g_szRootPath[MAX_PATH] = "";
TCHAR g_szIniFilePath[MAX_PATH] = "";

TCHAR g_szRescourceDir[MAX_PATH] = RES_WORK_RESOURCE_PATH;
TCHAR g_szStageFileName[MAX_PATH] = RES_FNAME_STAGE;

UINT16 g_uiVersionMajor = VER_MAJOR;
UINT16 g_uiVersionMinor = VER_MINOR;

string g_sMS_IP;
SERVER_PORT g_usMS_Port = DEFAULT_GAME_SERVER_PORT;

string g_sBS_IP;
SERVER_PORT g_usBS_Port = DEFAULT_GAME_SERVER_PORT;

string g_sRS_IP;
SERVER_PORT g_usRS_Port = DEFAULT_GAME_SERVER_PORT;

int GAMBLE_PERSONAL_POINT = 0;

// OSP 
//{
	int g_iOSPMode = 0;
	string g_sOSPServerIP = "10.20.40.38";
	SERVER_PORT g_OSPServerPort = 5206;

//#ifdef _OSP_LOGGING			// Logging only
	int g_iOSPLogging= 0;
	string g_sOSPLogServerIP = "10.20.40.19";
	SERVER_PORT g_OSPLogServerPort = 12001;
	DWORD g_dwOSPLog_Period = 600000;
//#endif

//#ifdef _OSP_EVENTLOGGING			// Logging only
	int g_iOSPEventLogging	= 0;
	string g_sOSPEventLogServerIP = "10.20.40.19";
	SERVER_PORT g_OSPEventLogServerPort = 12001;
//#endif

// Cashshop
//{
	int			g_iOSPCashShopMode = 0;
	string		g_sOSPCashServerIP = "10.20.40.231";
	SERVER_PORT g_OSPCashServerPort = 5207;

	//20080415 mijin 추천상품 블로킹 여부
	int			g_iHotCashShopMode = 0; 
	//}


// Monster::MSA와의 연동
//{
	#include "../MonsterAPI/MonsterAPI.h"
//}


extern int g_bDebug;
//extern string g_sCheatPassword;
extern void CheckCommandLine();


#ifdef VTUNEAPI
	#include "vtuneapi.h"
	//#pragma comment(lib,"vtuneapi.lib")
#endif

#include "../Common/ServerLog.h"


#include "ServerStatisticsManager.h"
#include "../Common/ServerStatistics.h"
#include "../Common/MakeDSNString.h"

extern DWORD g_dwMaxClientCounts;
extern DWORD g_dwDefaultIOContextCount;

#ifdef _USING_NPROTECT
//#pragma pack(push,1)
	#include "nProtect/ggsrv.h"
//#pragma pack( pop )
	#pragma comment(lib,"ggsrvlib.lib")

	// 실시간으로 변경 가능하게 하여 NProtect에 대한 문제 발생시, bypass토록 한다.
	int g_iCheckNProtectAuthAnswer = 0;

#endif

#include "LataleCipherDefines.h"
#include "../LataleCipher/LataleCipher.h"

// Debug 모드에서 MOB 수를 제한함.
//#ifdef _DEBUG
	int g_iMaxMOB = 0;		//0(제한안함), >0(최대 몹 수 제한값)
//#endif

// IPFiltering.ini [cheat_allowed] 적용
#include "IPFilteringList.h"
extern CIPFilteringList g_IPFilteringList;

// 기본값은 500
extern int g_iSendPacketQueue_Len;


// 현재 목적은 필드와 인던용 게임 서버의 구분에만 사용됨. 차후 확장 예정
//0(Field Server,default),1(Indun Server)[,2(PvP Server),...]
int g_iGSType = 0;
int g_iServerType = PEERTYPE_SERVER_GS;

// 2008.05.22 dhpark 보안툴 검사
int g_iSecurityMode = 0;
char g_szSecurityPath[MAX_PATH] = {0,};


// 친구 목록 상태 갱신 주기 설정값(초단위) : 기본값은 2초
DWORD g_dwRefreshPeriod_FriendStatus = 2;

#ifdef _LOG_TEST
extern int g_iTestLogConnector ;
extern int g_iTestLogTime ;
extern int g_iTestLogCount ;
#endif

//bool DumpServerStatistics(LPVOID pData,UINT64 uiTimerID,LPVOID pExtraData)
//{
//	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)pExtraData;
//	if(!pTimer)
//		return false;
//
//	if(uiTimerID)
//	{
//		GetServerStatisticsManager()->WriteLog("","GameServer");
//	}
//	return true;
//}

//////////////////////////////////////////////////////////////////////////
// For Logic
//////////////////////////////////////////////////////////////////////////
int g_GlobalLogicValue[LOGIC_VALUE_MAX];

CLataleGameServerApp::CLataleGameServerApp(void)
{
	g_bUseEncryption = true;

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	g_bUseEncryption = true;
	g_iCipherLibMode = LATALE_SECURITY_KEY;
}

CLataleGameServerApp::~CLataleGameServerApp(void)
{
	delete GetDBJobQueueEx();

	delete GetFetchLvlMgr();
	delete GetTimerQueue();
	delete GetTimerQueue64();
	delete GetMapManager();
	delete GetBattleSystem();
	delete GetLevelUpMgr();
	delete GetNPCMgr();
	delete GetEventManager();
	delete GetDynamicObjectManager();
	delete GetCheatCommandManager();
	delete GetCommandManager();
	delete GetSystemManager();
	delete GetMobManager2();
	delete GetItemInfoManager();
	delete GetLootingInfoManager();
	delete GetItemManager();
	delete GetItemUpgradeManager();
	delete GetEnchantInfoManager();
	delete GetItemMixManager();
	delete GetGiftInfoManager();
	delete GetCashJobManager();
	delete GetCashShopInfoManager();
	delete GetBeautyShopInfoManager();
	delete GetFestivalMgr();
	delete GetSynchManager();
	delete GetWaitingListManager();
	delete GetEntityFactory();
	delete GetLockPoolManager();
	delete GetEffectManager();
	delete GetSkillMgr();
	delete GetMotionMgr();
	delete GetTitleInfoList();
	delete GetQuestInfoList();
	delete GetQuestRewardInfoList();
	delete GetQuestGroupList();
	delete GetQuestDropItemInfoList();
	delete GetTeamMgr();
	delete GetMobLvFactorList();
	delete GetTeamFactorList();
	delete GetTeamLvFactorList();
	delete GetFreeMarketInfoList();
	delete GetWayPointInfoList();
	delete GetItemAddTimeInfoList();
	delete GetLocalizationManager();
	delete GetGuildInfoList();
	delete GetIndunMgr();
	delete GetIndunInfoList();
	delete GetLotteryManager();
	delete GetGuildAuthorityInfoList();
	delete GetCropInfoList();
	delete GetBoosterInfoList();
	delete GetIndunMissionInfoList();
	delete GetRecallInfoList();
	delete GetPortalInfoManager();
	delete GetGuildMarkInfoList();
	delete GetEventMissionManager();
	delete GetGambleManager();
	delete GetClassChangeManager();
	delete GetCreateAvatarInfoManager();
	delete GetPVPIndunMgr();
	delete GetPVPIndunInfoList();
	delete GetPvpGloryManager();
	delete GetPVPPointInfoList();
	delete GetBugleInfoList();			// add by zjp 2008-08-18
	delete GetMapEventInfoList();
	delete GetGlobalEventApplyMgr();
	delete GetAuctionInfoManager();
	delete GetDBJobQueueThread();
	delete GetEffectItemInfoList();
	delete GetCashEffectMgr();
	delete GetMailNotifyList();
	delete GetServerNoticeList();
	delete GetUpgradeJewInfoList();
	delete GetWeddingMotion();
	delete GetWeddingLevel();
	delete GetWeddingManager();

	// 2008.05.22 보안툴 검증
	delete GetSecurityMgr();

	//delete GetServerStatistics();
	delete GetServerStatisticsManager();
	delete GetEventLogManager();
	delete GetMsgBoardManager();

	CKnockBack::Release();

	GetOSPLogConnector()->Exit();
#ifdef __EVENT_LOG
	GetOSPEventLogConnector()->Exit();
	delete GetOSPEventLogConnector();
#endif

#ifdef _LOG_TEST
	//GetOSPTestLogConnector()->Exit();
	delete GetOSPTestLogConnector();
#endif

	delete GetOSPLogConnector();
	delete GetSessionMgr2();
	delete GetQuickBuyInfoList();

	SAFE_DELETE(g_pThread_DynamicLoading);
	Exit_LogManager2();
}

bool CLataleGameServerApp::OnStartup()
{
	SetThreadName(-1,"GS_APP");

#ifdef _USING_NPROTECT
	DWORD dwRet = InitGameguardAuth(g_szRootPath,50);
#endif

	// App 시작 관련 로깅 초기화
	Init_LogManager2();

	bool bOK = LoadConfigure(g_szIniFilePath);
	if(!bOK) return false;

	


	TCHAR szServerName[100] = {0,};

	if(g_iGSType == 1)
	{
		g_iServerType = PEERTYPE_SERVER_IDS;
		_stprintf(szServerName,"IDS_%02d",g_ServerID % 100);		
	}
	else if(g_iGSType == 2)
	{
		g_iServerType = PEERTYPE_SERVER_PS;
		_stprintf(szServerName,"PS_%02d",g_ServerID % 100);		
	}
	else
	{
		g_iServerType = PEERTYPE_SERVER_GS;
		_stprintf(szServerName,"CH_%02d",g_ServerID % 100);			
	}

	g_sServerName = szServerName;

	// INI 파일보다 실행 인자에 우선권을 줄려면 주석 해제
	//CheckCommandLine();

	// App 빌드타임
	TCHAR szBuf[500] = {0,};
	_stprintf( szBuf,  TEXT("[%s] [%s] Build Time : %s %s\n"), STRING_SERVERNAME,
#ifdef _DEBUG
				TEXT("DEBUG"),
#else
				TEXT("RELEASE"),
#endif
				__DATE__, __TIME__);

	Log_WriteToFile(CLogManager2::LOG_START,szBuf);

	// App 시작 로그 메세지 
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleGameServerApp::OnStartup(%d)\n",GetCurrentThreadId());

	// IPFiltering 관련 초기화
	//{
		TCHAR szIPFilteringFile[MAX_PATH];
		_stprintf(szIPFilteringFile,"%s%s",g_szRootPath,"IPFiltering.ini");

		if(!g_IPFilteringList.Init(szIPFilteringFile))
		{
			// 필터링 파일 초기화 실패
			Log_WriteToFile(CLogManager2::LOG_START,"g_IPFilteringList.Init(%s) failed.\n",szIPFilteringFile);
			return false;
		}
	//}

	if(!GetSessionMgr2()->Init(g_dwMaxClientCounts,g_dwMaxClientCounts,g_dwDefaultIOContextCount))
	{
		return false;
	}

	// System 관련 초기화
	//{
		//#ifdef _OSP_LOGGING
		// OSP Log Receiver와의 연동 관리자 초기화
		if(g_iOSPLogging & COSPLogConnector::LOGGING_MODE::TO_OSP)
		{
			DebugPrint("OSP Logging : Connecting to [%s:%d]\n",g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
			if(!GetOSPLogConnector()->Init((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort,g_iOSPLogging)) 
				return false;
		}

		GetOSPLogConnector()->SetLogginMode(g_iOSPLogging);

#ifdef __EVENT_LOG
		//#ifdef __EVENT_LOG
		if(g_iOSPEventLogging & COSPLogConnector::LOGGING_MODE::TO_OSP)
		{
			TCHAR szError[512] = {0,};
			sprintf(szError, "OSP Event Logging : Connecting to [%s:%d]\n",g_sOSPEventLogServerIP.c_str(),g_OSPEventLogServerPort);
			SC_ERROR(szError);
			if(!GetOSPEventLogConnector()->Init((TCHAR*)g_sOSPEventLogServerIP.c_str(),g_OSPEventLogServerPort,g_iOSPEventLogging)) 
				return false;
		}

		GetOSPEventLogConnector()->SetLogginMode(g_iOSPEventLogging);
#endif

#ifdef _LOG_TEST
		TCHAR szError[512] = {0,};
		sprintf(szError, "OSP Test Logging : Connecting to [%s:%d]\n",g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
		SC_ERROR(szError);
		if(!GetOSPTestLogConnector()->Init((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort,1)) 
			return false;
#endif
		//#endif


		// Lock Pool 초기화
		if(!GetLockPoolManager()->Init()) return false;

		// Entity Factory 초기화
		if(!GetEntityFactory()->Init()) return false;

		// DynamicObjectManager 초기화
		if(!GetDynamicObjectManager()->Init()) return false;

		// TimerQueue 초기화
		if(!GetTimerQueue()->Init()) return false;

		//// TimerQueue 초기화
		//if(!GetTimerQueue64()->Init()) return false;


		// DBJobQueueEx 초기화
		if(!GetDBJobQueueEx()->Init())
		{
			assert(false && "GetDBJobQueueEx()->Init() : FAILED");
			return false;
		}

		// 결혼 초기화
		if(!GetWeddingManager()->Init()) return false;

	//}

#if 1

	// 2008.05.22 dhpark 보안툴 검증
	if(!GetSecurityMgr()->Init((UINT8)g_iSecurityMode, g_szSecurityPath))
	{
		printf("GetSecurityMgr()->Init() : FAILED -- g_iSecurityMode = %d, g_szSecurityPath = %s \n", g_iSecurityMode, g_szSecurityPath);
		Log_WriteToFile(CLogManager2::LOG_START,"GetSecurityMgr()->Init() : %s",STRING_FAILED);
		return false;
	}
	printf("SecurityMode = %d, SecurityPath = %s \n", g_iSecurityMode, g_szSecurityPath);

	// 대기자 목록 관리자 초기화
	if(!GetWaitingListManager()->Init()) return false;

	// 월드 맵 관리자 초기화
	if(!GetMapManager()->Init()) return false;

	printf("Map Loading...");

	// 월드 맵 로딩
	if(!GetMapManager()->LoadMaps(g_szRescourceDir,g_szStageFileName)) return false;

	printf("OK!!! \n Battle System Loading...");

	// Battle Table Loading
	if(!GetBattleSystem()->Init()) return false;

	printf("OK!!! \n Effect Information Loading...");

	// Command
	if(!GetCommandManager()->Init((USER_COMMAND *)SettingCommands))
	{
		assert(false && "GetCommandManager()->Init() : FAILED");
		return false;
	}

	// Localize
	if(!GetLocalizationManager()->Init())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CLocalizationManager::Init() : %s",STRING_FAILED);
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CLocalizationManager::Init() : %s",STRING_OK);

	// Logic Global 변수
	if(!LoadGlobalSysLDT(RES_FNAME_LDT_GLOBAL_SYS)) 
	{
		Log_WriteToFile(CLogManager2::LOG_START,"GlobalSys::Init() : %s",STRING_FAILED);
		return false;
	}
	else 
		Log_WriteToFile(CLogManager2::LOG_START,"GlobalSys::Init() : %s",STRING_OK);

	// Effect
	if(!GetEffectManager()->Init())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CEffectManager::Init() : %s",STRING_FAILED);
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CEffectManager::Init() : %s",STRING_OK);


	printf("OK!!! \n Skill Information Loading...");

	// Skill
	if(!GetSkillMgr()->Init())
	{
		Log_WriteToFile(CLogManager2::LOG_START,"CSkillManager::Init() : %s",STRING_FAILED);
		return false;
	}
	else
		Log_WriteToFile(CLogManager2::LOG_START,"CSkillManager::Init() : %s",STRING_OK);


	//printf("OK!!! \n Motion Information Loading...");

	// Motion
	if(!GetMotionMgr()->Init()) return false;

	//printf("OK!!! \n KnockBack Information Loading...");

	// KnockBack
	if( !CKnockBack::GetInstance()->Init() )
		return false;

	//printf("OK!!! \n Avatar Creation Information Loading...");

	if(!GetCreateAvatarInfoManager()->Init()) return false;

	printf("OK!!! \n");

	// CheatSystem 초기화 
	//{
		if(GetCheatCommandManager()->Init())
		{
			CPCMain::RegisterCheatCommand();
		}
	//}


	// Static Data 초기화 (DB로부터 로딩)
	//{
		//CODBC4GameDB gameDB;

		//CMakeDSNString sDSN;
		//sDSN.LoadConfigure(g_szRootPath);

		// 캐릭터 경험치/성장 테이블 
		printf(" Level Table Loading...");
		if(!GetLevelUpMgr()->Init())
		{
			return false;
		}
		printf(" OK!!! \n");

		// Item Info Manager  초기화
		printf(" Item Info Loading...");
		if(!GetItemInfoManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CItemInfoManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else 
			Log_WriteToFile(CLogManager2::LOG_START,"CItemInfoManager::Init() : %s",STRING_OK);

		printf(" OK!!! \n");

		printf(" Item Looting Set Loading...");
		if(!GetLootingInfoManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CLootingInfoManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else 
			Log_WriteToFile(CLogManager2::LOG_START,"CLootingInfoManager::Init() : %s",STRING_OK);

		// Item Manager 
		if(!GetItemManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		// 
		printf(" Item Enchant Info Loading...");
		if(!GetEnchantInfoManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetEnchantInfoManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetEnchantInfoManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		printf(" Item Upgrade Info Loading...");
		if(!GetItemUpgradeManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemUpgradeManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemUpgradeManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");


		printf(" Item Mix Info Loading...");
		if(!GetItemMixManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemMixManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemMixManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		printf(" EventMission Info Loading...");
		if(!GetEventMissionManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetEventMissionManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetEventMissionManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		printf(" Gamble Info Loading...");
		if(!GetGambleManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetGambleManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetGambleManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		printf(" ClassChange Info Loading...");
		if(!GetClassChangeManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetClassChangeManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetClassChangeManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		// Cash Shop Info Manager
		printf(" Cash Shop Info Loading...");
		if(!GetCashShopInfoManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetCashShopInfoManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetCashShopInfoManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");


		// Beauty Shop Info Manager
		printf(" Beauty Shop Info Loading...");
		if(!GetBeautyShopInfoManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetBeautyShopInfoManager()::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GetBeautyShopInfoManager()::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		// Festival Info Manager
		//printf(" Festival Info Loading...");
		if(!GetFestivalMgr()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CFestivalManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else 
			Log_WriteToFile(CLogManager2::LOG_START,"CFestivalManager::Init() : %s",STRING_OK);
		//printf(" OK!!! \n");

		// Portal Manager
		printf(" Portal Info Loading...");
		if(!GetPortalInfoManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CPortalInfoManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else 
			Log_WriteToFile(CLogManager2::LOG_START,"CPortalInfoManager::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		// MapEvent 초기화
		printf(" MapEvent Info Loading...");
		if(!GetEventManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CEventManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else 
			Log_WriteToFile(CLogManager2::LOG_START,"CEventManager::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		// NPC 
		printf(" NPC Info Loading...");
		if(!GetNPCMgr()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CNPCManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else 
			Log_WriteToFile(CLogManager2::LOG_START,"CNPCManager::Init() : %s",STRING_OK);
		printf(" OK!!! \n");

		// 2006.03.31 dhpark TitleInfo
		//printf(" Title Info Loading...");
		if(!GetTitleInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetTitleInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetTitleInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");

		// 2005.09.13 dhpark QuestInfo
		printf(" Quest Info Loading...");
		if(!GetQuestInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestInfoList::Init() : %s",STRING_OK);
		}

		// 2006.06.13 dhpark QuestRewardInfo
		if(!GetQuestRewardInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestRewardInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestRewardInfoList::Init() : %s",STRING_OK);
		}

		if(!GetQuestGroupList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestGroupList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestGroupList::Init() : %s",STRING_OK);
		}

		// 2006.06.01 dhpark QuestDropItemInfo
		if(!GetQuestDropItemInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestDropItemInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuestDropItemInfoList::Init() : %s",STRING_OK);
		}
		printf(" OK!!! \n");

		// 2005.11.18 dhpark Loot
		if(!GetMobLvFactorList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetMobLvFactorList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetMobLvFactorList::Init() : %s",STRING_OK);
		}

		if(!GetTeamFactorList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetTeamFactorList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetTeamFactorList::Init() : %s",STRING_OK);
		}

		if(!GetTeamLvFactorList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetTeamLvFactorList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetTeamLvFactorList::Init() : %s",STRING_OK);
		}

		// 2006.06.05 dhpark FreeMarketInfo
		if(!GetFreeMarketInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetFreeMarketInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetFreeMarketInfoList::Init() : %s",STRING_OK);
		}

		// 2006.08.29 dhpark	GetWayPointInfoList
		//printf(" WayPoint Info Loading...");
		if(!GetWayPointInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetWayPointInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetWayPointInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");

		// 2006.11.10 dhpark	GetItemAddTimeInfoList
		//printf(" Item AddTime Info Loading...");
		if(!GetItemAddTimeInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemAddTimeInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetItemAddTimeInfoList::Init() : %s",STRING_OK);
		}
		// add by zjp 2008-08-18
		if(!GetBugleInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetBugleInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetBugleInfoList::Init() : %s",STRING_OK);
		}

		//	侊價츰 우醵뭔찜，2008－8－26
		if (!GetQuickBuyInfoList()->LoadLDT())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuickBuyInfoList::LoadLDT() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetQuickBuyInfoList::LoadLDT() : %s",STRING_OK);
#ifdef _DEBUG
			GetQuickBuyInfoList()->Dump();
#endif
		}

		// {{{ add by zjp 2008-09-05
		if (!GetEffectItemInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetEffectItemInfoList()::Init() : %s", STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetEffectItemInfoList()::Init() : %s", STRING_OK);
		}
		// }}} add by zjp 2008-09-05
		// {{{ add by zjp 2008-11-26
		if (!GetUpgradeJewInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetUpgradeJewInfoList()::Init() : %s", STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetUpgradeJewInfoList()::Init() : %s", STRING_OK);
		}
		// }}} add by zjp 2008-11-26
		//	侊價츰 劤겟괜芎 2008－10－9
		if (!CGambleItemManagerCH::Instance()->LoadLDT() )
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CGambleItemManagerCH::LoadLDT() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CGambleItemManagerCH::LoadLDT() : %s",STRING_OK);
		}
		if (!CGambleProbabiltyManagerCH::Instance()->LoadLDT())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CGambleProbabiltyManagerCH::LoadLDT() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CGambleProbabiltyManagerCH::LoadLDT() : %s",STRING_OK);
		}
		if (!CGambleItemSetManager::Instance()->Initial())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CGambleItemSetManager::LoadLDT() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CGambleItemSetManager::LoadLDT() : %s",STRING_OK);
		}

		if (!CPetLevelManager::Instance()->LoadLdt())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CPetLevelManager::LoadLdt() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CPetLevelManager::LoadLdt() : %s",STRING_OK);
		}
		if (!CPetSSpFoodManager::Instance()->LoadFromLDT())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CPetSSpFoodManager::LoadFromLDT() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CPetSSpFoodManager::LoadFromLDT() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");


		if (!GetFetchLvlMgr()->Init(RES_FNAME_LDT_NEWPLAYER))
		{
			return false;
		}

		// {{{ add by zjp 2008-10-22
		if (!GetMailNotifyList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetMailNotifyList()::Init() : %s", STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetMailNotifyList()::Init() : %s", STRING_OK);
		}
		// }}} add by zjp 2008-10-22

		// {{{ add by zjp 2008-11-20
		if (!GetServerNoticeList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetServerNoticeList()::Init() : %s", STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START, "GetServerNoticeList()::Init() : %s", STRING_OK);
		}
		// }}} add by zjp 2008-11-20

#ifdef __ADD_GUILD
		// 2007.04.19 dhpark GuildInfo
		printf(" Guild Info Loading...");
		if(!GetGuildInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetGuildInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetGuildInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");
		//// 2007.06.07 dhpark GuildAuthorityInfo
		//printf(" GuildAuthority Info Loading...");
		if(!GetGuildAuthorityInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetGuildAuthorityInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetGuildAuthorityInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");
		//// 2007.06.07 dhpark CropInfo
		//printf(" Crop Info Loading...");
		if(!GetCropInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetCropInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetCropInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");
		//// 2007.06.07 dhpark BoosterInfo
		//printf(" Booster Info Loading...");
		if(!GetBoosterInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetBoosterInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetBoosterInfoList::Init() : %s",STRING_OK);
		}
		printf(" OK!!! \n");
#endif
#ifdef __ADD_GUILD_MARK
		// 2007.09.10 dhpark GuildMarkInfo
		printf(" GuildMark Info Loading...");
		if(!GetGuildMarkInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetGuildMarkInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetGuildMarkInfoList::Init() : %s",STRING_OK);
		}
		printf(" OK!!! \n");
#endif
#ifdef __ADD_INDUN
		// 2007.05.11 dhpark IndunInfo
		printf(" Indun Info Loading...");
		if(!GetIndunInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetIndunInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetIndunInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");
		//// 2007.07.04 dhpark IndunMissionInfo
		//printf(" IndunMission Info Loading...");
		if(!GetIndunMissionInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetIndunMissionInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetIndunMissionInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");
		//// 2007.07.09 dhpark RecallInfo
		//printf(" Recall Info Loading...");
		if(!GetRecallInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetRecallInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetRecallInfoList::Init() : %s",STRING_OK);
		}
		printf(" OK!!! \n");
#endif
#ifdef __ADD_PVP
		// 2007.11.21 dhpark PVPIndunInfo
		printf(" PVPIndun Info Loading...");
		if(!GetPVPIndunInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetPVPIndunInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetPVPIndunInfoList::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");

		// 2007.11.23 mijin PVPGloryInfo
		//printf(" PVP Glory Info Loading...");
		if(!GetPvpGloryManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CPVPGloryManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CPVPGloryManager::Init() : %s",STRING_OK);
		}
		//printf(" OK!!! \n");

		// 2007.11.26 dhpark PVPPointInfo
		//printf(" PVPPoint Info Loading...");
		if(!GetPVPPointInfoList()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetPVPPointInfoList::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetPVPPointInfoList::Init() : %s",STRING_OK);
		}
		printf(" OK!!! \n");
#endif

		if(!GetLotteryManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetLotteryManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetLotteryManager::Init() : %s",STRING_OK);
		}

		if(!GetAuctionInfoManager()->Init()) return false;
		//printf(" OK!!! \n");

#ifdef _ADD_WEDDING
		printf(" Wedding Info Loading...");
		if(!GetWeddingMotion()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetWeddingMotion::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetWeddingMotion::Init() : %s",STRING_OK);
		}

		if(!GetWeddingLevel()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetWeddingLevel::Init() : %s",STRING_FAILED);
			return false;
		}
		else
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GetWeddingLevel::Init() : %s",STRING_OK);
		}

		printf(" OK!!! \n");
#endif

		if(!GetPCMgr()->Init(50))
		{
			return false;
		}
        
		// MOB 초기화 및 배치
		printf(" Mob Creating...");
		if(!GetMobManager2()->Init()) 
		{
			Log_WriteToFile(CLogManager2::LOG_START,"MOBManager2::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"CNPCManager::Init() : %s",STRING_OK);

		if(!GetGiftInfoManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CGiftManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"CGiftManager::Init() : %s",STRING_OK);

		if(PEERTYPE_SERVER_GS == g_iServerType)
		{
			// Mob 배치 
			int nMOBCount = GetMobManager2()->ArrangeMOB();
			Log_WriteToFile(CLogManager2::LOG_START,"Arranged MOB : nMOBCount=[%d]\n",nMOBCount);
		}
		printf(" OK!!! \n");

#endif

		if(!GetEventLogManager()->Init())
		{
			Log_WriteToFile(CLogManager2::LOG_START,"CEventLogManager::Init() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"CEventLogManager::Init() : %s",STRING_OK);

		_tprintf("LataleGameServer was Started!!!\n");

	// 게임 로직을 구현하는 쓰레드
	//{

		if(!m_GameLogicThread.Create((LPVOID)&m_GameLogicThread))
		{
			Log_WriteToFile(CLogManager2::LOG_START,"GameLogicThread::Create() : %s",STRING_FAILED);
			return false;
		}
		else
			Log_WriteToFile(CLogManager2::LOG_START,"GameLogicThread::Create() : %s",STRING_OK);

		m_GameLogicThread.Run();
	//}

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
	
	if (!GetMsgBoardManager()->LoadMsgBoardInfoLDT(RES_FNAME_LDT_MESSAGEBPARD))
	{
		return false;
	}


#ifdef _DEBUG
	if(!OnTest()) return false;
#endif

#ifdef VTUNEAPI
	VTResume();
#endif

	// ServerStatisticsManager 초기화
	if(!GetServerStatisticsManager()->Init(100)) return false;

	time_t tms;
	time(&tms);
	GetServerStatisticsManager()->Global_SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),g_ServerPort,tms);

	//// 서버 통계 취합후 MServer에 전송
	//if(!GetServerStatistics()->Init(g_szIniFilePath)) 
	//	return false;

	//이시점부터 클라이언트 연결 가능
	CListenSocket::SetConnectable(true);

	return true;
}

// OnCleanup()시점에서 모든 IOCPWorkerThread들은 종료되어 클라이언트로부터의 패킷 수신은 없음
bool CLataleGameServerApp::OnCleanup()
{
	// 신규 연결 금지 처리
	CListenSocket::SetConnectable(false);

	// 게임 로직 쓰레드 종료
	//{
		m_GameLogicThread.Stop();
		m_GameLogicThread.WaitForStop(INFINITE);
	//}

	GetWaitingListManager()->Exit();

	// DBJob 쓰레드 종료
	//{
		GetDBJobQueueThread()->Stop();
		GetDBJobQueueThread()->WaitForStop(INFINITE);
	//}

	if(g_pThread_DynamicLoading)
	{
		g_pThread_DynamicLoading->Stop();
		g_pThread_DynamicLoading->WaitForStop(INFINITE);
	}
	// 서버 다운시, 모든 PC 정보 DB저장
	//{
		//CODBC4GameDB gameDB;
		//CMakeDSNString sDSN;
		//sDSN.LoadConfigure(g_szRootPath);
		//bool bOK = gameDB.DriverConnect(sDSN.GetGameDSN());
		//if(bOK) 
		//{
		//	GetPCMgr()->SaveDBAll(&gameDB);
		//}
	//}

	Sleep(500);

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleGameServerApp::OnCleanup(%d)\n",GetThreadID());
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_DELIMITER1);

	//GetServerStatisticsManager()->WriteLogPerPacketID("PacketID","GameServer");

#ifdef _USING_NPROTECT
	CleanupGameguardAuth();
#endif

	return true;
}

void CLataleGameServerApp::StopServer()
{
	CServerTemplate2<CLataleWorkerThreadWithMsgQ>::StopServer();
}

bool CLataleGameServerApp::LoadConfigure(TCHAR* pszConfigureFile)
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

#ifdef _USE_BSERVER
	// BServer에 대한 설정
	//{	
		TCHAR* pszBSSection = "LataleBayServer";
		TCHAR szTemp2[100];

		GetPrivateProfileString(pszBSSection,"LocalIP","",szTemp2,100,pszConfigureFile);
		g_sBS_IP = szTemp2;
		g_usBS_Port = (SERVER_PORT)GetPrivateProfileInt(pszBSSection,"port",0,pszConfigureFile);
	//}
#endif

#ifdef __ADD_CHATROOM
		// BServer에 대한 설정
		//{	
		TCHAR* pszRSSection = "LataleRoomServer";
		TCHAR szTemp3[100];

		GetPrivateProfileString(pszRSSection,"LocalIP","",szTemp3,100,pszConfigureFile);
		g_sRS_IP = szTemp3;
		g_usRS_Port = (SERVER_PORT)GetPrivateProfileInt(pszRSSection,"port",0,pszConfigureFile);
		//}
#endif

//#ifdef XXX_JP
#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
		// MW에 대한 설정
		if(!g_Connector2MW.LoadConfig(pszConfigureFile))
		{
			return false;
		}
#endif
//#endif

	// GameServer에 대한 기본 설정 처리
	//{
		// [LataleGameServer_%d] 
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

//#ifdef _DEBUG
		g_iMaxMOB = GetPrivateProfileInt(szSection,"MaxMOB_forDebug",g_iMaxMOB,pszConfigureFile);
//#endif

		TCHAR*	pszSection = szSection;
		DECLARE_VAR(TCHAR,szIP,20);

//#if 1
		GetPrivateProfileString(pszSection,"LocalIP",szIP,szIP,20,pszConfigureFile);
		g_sServerLocalIP = szIP;
		GetPrivateProfileString(pszSection,"PublicIP",szIP,szIP,20,pszConfigureFile);
		g_sServerPublicIP = szIP;
//#else
		//DECLARE_VAR(TCHAR,szLocalIP,LEN_IP);
		//DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);
//		GetIPs(szLocalIP,szPublicIP);
//		g_sServerLocalIP = szLocalIP;
//		g_sServerPublicIP = (szPublicIP[0] == 0)?szLocalIP:szPublicIP;
//
//#endif

		g_WorldID = (WORLD_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_WORLDID,g_WorldID,pszConfigureFile);
		g_ServerID = (SERVER_ID)GetPrivateProfileInt(pszSection,STRING_ENTRY_SERVERID,g_ServerID,pszConfigureFile);

		g_ServerPort = (SERVER_PORT)GetPrivateProfileInt(pszSection,STRING_ENTRY_PORT,g_ServerPort,pszConfigureFile);
		SetServerPort((const SERVER_PORT)g_ServerPort);

		int iTraceLevel = GetPrivateProfileInt(pszSection,STRING_ENTRY_TRACELEVEL,1,pszConfigureFile);
		::SetTraceLevel(iTraceLevel);

		GetPrivateProfileString(pszSection,STRING_ENTRY_RESOURCEDIR,g_szRescourceDir,g_szRescourceDir,MAX_PATH,pszConfigureFile);
		GetPrivateProfileString(pszSection,STRING_ENTRY_STAGEFILENAME,g_szStageFileName,g_szStageFileName,MAX_PATH,pszConfigureFile);

		int nWorkerThread = GetPrivateProfileInt(pszSection,STRING_ENTRY_WORKERTHREADCOUNT,0,pszConfigureFile);
		SetIOCPWorkerThreadCount(nWorkerThread);

		// 최대 동접 허용 인원 수 설정
		g_dwMaxClientCounts = GetPrivateProfileInt(pszSection,STRING_ENTRY_MAXCLIENTCOUNTS,g_dwMaxClientCounts,pszConfigureFile);
		g_dwDefaultIOContextCount  = GetPrivateProfileInt(pszSection,STRING_ENTRY_MAX_IOCONTEXT_COUNTS,g_dwDefaultIOContextCount,pszConfigureFile);

		// SessionContext상의 SendQueue 사이즈 제한값을 설정한다. 이 값을 넘어서면  해당 세션을 종료하게 된다.
		g_iSendPacketQueue_Len = GetPrivateProfileInt(pszSection,STRING_ENTRY_SENDPACKETQUEUE_LEN,g_iSendPacketQueue_Len,pszConfigureFile);

		// 친구 목록 상태 갱신 주기 설정값(초단위) : 기본값은 2초
		g_dwRefreshPeriod_FriendStatus = GetPrivateProfileInt(pszSection,STRING_ENTRY_REFRESHPERIOD_FRIENDSTATUS,g_dwRefreshPeriod_FriendStatus,pszConfigureFile);
		if(g_dwRefreshPeriod_FriendStatus < 2)
			g_dwRefreshPeriod_FriendStatus = 2;

		// Monster::MSA로부터의 M2G_COMMAND 수신용 포트
		g_usUDPPort4Monster = (USHORT)GetPrivateProfileInt(pszSection,"UDPPort4Monster",g_usUDPPort4Monster,pszConfigureFile);

		// GS의 타입 관련 설정 : 0(Field),1(indun)[,2(pvp),...]
		g_iGSType = GetPrivateProfileInt(pszSection,STRING_ENTRY_GSTYPE,g_iGSType,pszConfigureFile);

		// 보안툴 검사모드 설정 : 0(None), 1(XTrap), 2(nProtect)
		g_iSecurityMode = GetPrivateProfileInt(pszSection, STRING_ENTRY_SECURITYMODE, g_iSecurityMode, pszConfigureFile);
		// 보안툴 검사데이터 경로
		GetPrivateProfileString(pszSection, STRING_ENTRY_SECURITYPATH, g_szSecurityPath, g_szSecurityPath, MAX_PATH, pszConfigureFile);


		// KeepAlive Check
		{
			int iKeepAliveCheckMode = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_MODE,0,pszConfigureFile);
			DWORD dwTimeout = GetPrivateProfileInt(STRING_SECTION_KEEPALIVE,STRING_ENTRY_KEEPALIVE_TIMEOUT,20000,pszConfigureFile);
			GetSessionMgr2()->SetKeepAliveCheckMode(iKeepAliveCheckMode);
			GetSessionMgr2()->SetKeepAliveTimeout(dwTimeout);
		}

		// 2007.01.26 dhpark g_iOSPMode가 로딩되는 부분이 없어서 추가합니다.
		// OSP 
		//{
			g_iOSPMode = GetPrivateProfileInt(STRING_SECTION_OSP,STRING_ENTRY_OSP_MODE,g_iOSPMode,pszConfigureFile);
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
#ifdef _LOG_TEST
			g_iTestLogConnector = (SERVER_PORT)GetPrivateProfileInt(STRING_SECTION_OSPLOG,STRING_ENTRY_OSPLOG_TEST_CONN,g_iTestLogConnector,pszConfigureFile);
			g_iTestLogCount= GetPrivateProfileInt(STRING_SECTION_OSPLOG,STRING_ENTRY_OSPLOG_TEST_COUNT,g_iTestLogCount,pszConfigureFile);
			g_iTestLogTime= GetPrivateProfileInt(STRING_SECTION_OSPLOG,STRING_ENTRY_OSPLOG_TEST_PERIOD,g_iTestLogTime,pszConfigureFile);
#endif
			
		//}

		// OSPEventLog
		//{
			GetPrivateProfileString(STRING_SECTION_OSPEVENTLOG, STRING_ENTRY_OSPEVENTLOG_IP,g_sOSPEventLogServerIP.c_str(),szIP,20,pszConfigureFile);
			g_sOSPEventLogServerIP = szIP;
			g_OSPEventLogServerPort = (SERVER_PORT)GetPrivateProfileInt(STRING_SECTION_OSPEVENTLOG,STRING_ENTRY_OSPEVENTLOG_PORT,g_OSPEventLogServerPort,pszConfigureFile);
			g_iOSPEventLogging= GetPrivateProfileInt(STRING_SECTION_OSPEVENTLOG,STRING_ENTRY_OSPEVENTLOG_LOGGING,g_iOSPEventLogging,pszConfigureFile);
			//g_dwOSPEventLog_Period= GetPrivateProfileInt(STRING_SECTION_OSPEVENTLOG,STRING_ENTRY_OSPEVENTLOG_PERIOD,g_dwOSPEventLog_Period,pszConfigureFile);
			//if(g_dwOSPEventLog_Period < 10000)		// 10초 이하이면(자즌 전송 방지)
			//{
			//	g_dwOSPEventLog_Period = 600000;		// 10분으로 보정
			//}
		//}

		// Cashshop
		//{
			g_iOSPCashShopMode = GetPrivateProfileInt(STRING_SECTION_OSPCASHSHOP,STRING_ENTRY_OSPCASHSHOP_MODE,g_iOSPCashShopMode,pszConfigureFile);
			GetPrivateProfileString(STRING_SECTION_OSPCASHSHOP,STRING_ENTRY_OSPCASHSHOP_IP,g_sOSPCashServerIP.c_str(),szIP,20,pszConfigureFile);
			g_sOSPCashServerIP = szIP;
			g_OSPCashServerPort = (SERVER_PORT)GetPrivateProfileInt(STRING_SECTION_OSPCASHSHOP,STRING_ENTRY_OSPCASHSHOP_PORT,g_OSPCashServerPort,pszConfigureFile);

			// 20080415 mijin 서버시작시에는 캐쉬샵 모드를 추천상품모드랑 같게 셋팅한다
			g_iHotCashShopMode = g_iOSPCashShopMode;
		//}

		// nProtect
		//{
#ifdef _USING_NPROTECT
			// 실시간으로 변경 가능하게 하여 NProtect에 대한 문제 발생시, bypass토록 한다.
			g_iCheckNProtectAuthAnswer = GetPrivateProfileInt(STRING_SECTION_GS,STRING_ENTRY_NPROTECT,g_iCheckNProtectAuthAnswer,pszConfigureFile);
#endif
		//}

		if(GetServerMode() == SERVERMODE_DEBUG)
		{
			TCHAR szComputerName[MAX_PATH];
			GetComputerName(szComputerName);

#ifdef _USE_WORKERTHREAD_WITH_MQ
			_tprintf(TEXT("[ServerInfo] [W%dS%d] IP:PORT=[%s(%s):%d] ComputerName=[%s] MsgQ=[O]\n"),
				g_WorldID,g_ServerID,g_sServerLocalIP.c_str(),g_sServerPublicIP.c_str(),GetServerPort(),szComputerName);
#else
			_tprintf(TEXT("[ServerInfo] [W%dS%d] IP:PORT=[%s(%s):%d] ComputerName=[%s] MsgQ=[X]\n"),
				g_WorldID,g_ServerID,g_sServerLocalIP.c_str(),g_sServerPublicIP.c_str(),GetServerPort(),szComputerName);
#endif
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

			_tprintf("Version=[%d.%d] MaxClientCount=[%d]\n",VER_MAJOR,VER_MINOR,g_dwMaxClientCounts);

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
		_stprintf(serverName,TEXT("%s_%d"),STRING_SERVERNAME,g_ServerPort);

		SetServerMode((g_bDebug)?SERVERMODE_DEBUG:SERVERMODE_SERVICE);

		SetServerName(serverName);
	//}

	return true;
}

#ifdef _DEBUG
#include "PC.h"
#include "PCManager.h"

//#include "GeoObject.h"

//bool g_OnTimer(LPVOID lpData,UINT64 uiTimerID,LPVOID lpExtraData)
//{
//	PTIMER_ENTRY pTimer = (PTIMER_ENTRY)lpExtraData;
//	if(pTimer)
//	{
//		static int iCount = 0;
//
//		DebugPrint("timerID=[%I64d] [%d]+[%d]=[%d][%d] nCallCount=[%d] \n",uiTimerID,pTimer->dwCreateTime,pTimer->dwElapseTime
//			,GetTickCount(),GetTickCount()-pTimer->dwCreateTime,++iCount);
//	}
//
//	return true;
//}

//#include "MyStackWalker.h"

//bool g_Timer_1(LPVOID pData,UINT64 uiTimerID,LPVOID pExtraData)
//{
//
//
//	return true;
//}

bool CLataleGameServerApp::OnTest()
{
	//static CThread_DynamicLoading* pThread = new CThread_DynamicLoading;

	//if(pThread)
	//{
	//	if(!pThread->Create())
	//	{
	//		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create() : %s",STRING_FAILED);
	//		return false;
	//	}
	//	else
	//		Log_WriteToFile(CLogManager2::LOG_START,"CThread_DynamicLoading::Create(%d) : %s",pThread->GetThreadID(),STRING_OK);

	//	pThread->Run();
	//}

	//CODBC4UserDB* pDB= GetDBJobQueueThread()->GetUserDB();
	//if(!pDB)
	//{
	//	return false;
	//}

	//bool bOK;

	//USERID userID = 1000005026;
	//TCHAR szSSN[100];
	//int iGender = -1;
	//__int64 iDigitID = 0;

	//bOK = pDB->GetBirthdayAndGender(userID,szSSN,iGender);
	//bOK = pDB->GetDigitID(userID,iDigitID);

	//GetTimerQueue64()->SetTimer(1,0,0,g_Timer_1,NULL,1,1);
	//GetTimerQueue64()->SetTimer(2,0,0,g_Timer_1,NULL,6,7);


	//GetTimerQueue()->SetTimer(1,1,1,1000,NULL,(TIMER_CALLBACK)g_OnTimer,200,5000);


	//// GameOption
	////{
	//	UINT32 uiCharID = 1350;
	//	UINT16 uiGameOptions = -1;

	//	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	//	if(!pGameDB)
	//	{
	//		return false;
	//	}

	//	bool bOK;

	//	bOK = pGameDB->GameOption_Get(uiCharID,uiGameOptions);
	//	bOK = pGameDB->GameOption_Set(uiCharID,uiGameOptions);

	//	return false;
	////}

	//CMyStackWalker sw;
	//sw.ShowCallstack();



// GETLIST
	//DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	//_tcscpy(szCharName,"Receiver_X123456");

	//CPacketComposer packet(MAILBOX_CS_GETLIST);
	//packet.PushBack(szCharName,LEN_NAME+1);
// SEND
	//DECLARE_VAR(TCHAR,szSubject,MAILBOX_MAX_SUBJECT_LEN);
	//_tcscpy(szSubject,"subject_XX1234567890123456789012345678901234567890");
	//UINT8 uiSubjectLen = _tcslen(szSubject)+1;	

	//DECLARE_VAR(TCHAR,szMemo,MAILBOX_MAX_MEMO_LEN);
	//_tcscpy(szMemo,"Memo_XXXXX123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890");
	//UINT8 uiMemoLen = _tcslen(szMemo)+1;	

	//DECLARE_VAR(TCHAR,szReceiver,MAX_LEN_NAME);
	//_tcscpy(szReceiver,"Receiver_X123456");


	//MAIL_HEADER_ATTACHMENT	mailHeaderInfo;
	//memset(&mailHeaderInfo,0,sizeof(mailHeaderInfo));

	//_tcscpy(mailHeaderInfo.szSender,"sender_XXX123456");
	//mailHeaderInfo.uiEly = 100;
	//mailHeaderInfo.uiItemID = 101;
	//mailHeaderInfo.uiItemNo = 102;
	//mailHeaderInfo.uiItemCount = 103;


	//CPacketComposer packet(MAILBOX_CS_SEND);

	//packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT));
	//packet << uiSubjectLen;
	//packet.PushBack(szSubject,uiSubjectLen);
	//packet << uiMemoLen;
	//packet.PushBack(szMemo,uiMemoLen);
	//packet.PushBack(szReceiver,LEN_NAME+1);

// DELETE
	//CPacketComposer packet(MAILBOX_CS_DELETE);
	//UINT64	uiMailID = 1;
	//packet << uiMailID;

// GETBODY
	//CPacketComposer packet(MAILBOX_CS_GETBODY);
	//UINT64	uiMailID = 6;
	//packet << uiMailID;

// MOVEATTACHMENT
	//CPacketComposer packet(MAILBOX_CS_MOVEATTACHMENT);
	//UINT64	uiMailID = 1;
	//packet << uiMailID;

	return true;
}
//
//#define PRINT_PACKETID(X) {Log_WriteToFile(CLogManager2::LOG_TRACE,"\t%s=[0x%04X(%d)]\n",#X,X,X);}
//
//void CLataleGameServerApp::DumpPacketID()
//{
//	Log_WriteToFile(CLogManager2::LOG_TRACE,"\nPacketID : \n");
//
//	PRINT_PACKETID(AUTH_CS_LOGIN);
//	PRINT_PACKETID(AUTH_SC_LOGIN);
//	PRINT_PACKETID(AUTH_CS_LOGOUT);
//	PRINT_PACKETID(AUTH_SC_LOGOUT);
//	PRINT_PACKETID(WORLD_CS_GETLIST);
//	PRINT_PACKETID(WORLD_SC_GETLIST);
//	PRINT_PACKETID(WORLD_CS_SELECT);
//	PRINT_PACKETID(WORLD_SC_SELECT);
//	PRINT_PACKETID(WORLD_CS_CHANNELSTATUS);
//	PRINT_PACKETID(WORLD_SC_CHANNELSTATUS);
//	PRINT_PACKETID(CHANNEL_CS_SELECT);
//	PRINT_PACKETID(CHANNEL_SC_SELECT);
//
//	PRINT_PACKETID(USER_CS_IN);
//	PRINT_PACKETID(USER_SC_IN);
//	PRINT_PACKETID(USER_CS_MOVE);
//	PRINT_PACKETID(USER_SC_MOVE);
//
//	PRINT_PACKETID(WORLD_CS_ENTER);
//	PRINT_PACKETID(WORLD_SC_ENTER);
//	PRINT_PACKETID(WORLD_CS_LEAVE);
//	PRINT_PACKETID(WORLD_SC_LEAVE);
//	PRINT_PACKETID(GAME_CS_START);
//	PRINT_PACKETID(GAME_SC_START);
//	PRINT_PACKETID(CHAR_CS_CHECK_CHARNAME);
//	PRINT_PACKETID(CHAR_SC_CHECK_CHARNAME);
//	PRINT_PACKETID(CHAR_CS_GETLIST);
//	PRINT_PACKETID(CHAR_SC_GETLIST);
//	PRINT_PACKETID(CHAR_CS_CREATE);
//	PRINT_PACKETID(CHAR_SC_CREATE);
//	PRINT_PACKETID(CHAR_CS_DELETE);
//	PRINT_PACKETID(CHAR_SC_DELETE);
//	PRINT_PACKETID(CHAR_CS_SELECT);
//	PRINT_PACKETID(CHAR_SC_SELECT);
//	PRINT_PACKETID(CHAR_CS_CHARINFO);
//	PRINT_PACKETID(CHAR_SC_CHARINFO);
//	PRINT_PACKETID(CHAR_CS_POSINFO);
//	PRINT_PACKETID(CHAR_SC_POSINFO);
//	PRINT_PACKETID(CHAR_CS_STATUSINFO);
//	PRINT_PACKETID(CHAR_SC_STATUSINFO);
//	PRINT_PACKETID(CHAR_CS_ACTION);
//	PRINT_PACKETID(CHAR_SC_ACTION);
//	PRINT_PACKETID(CHAR_CS_FACING);
//	PRINT_PACKETID(CHAR_SC_FACING);
//	PRINT_PACKETID(CHAR_CS_SET_QUICK_SLOT);
//	PRINT_PACKETID(CHAR_SC_QUICK_SLOT);
//	PRINT_PACKETID(CHAR_CS_REVIVAL);
//	PRINT_PACKETID(STAT_SC_CHANGE);
//	PRINT_PACKETID(STAT_SC_CHANGE_EX);
//	PRINT_PACKETID(STAT_SC_LEVEL_UP);
//	PRINT_PACKETID(ACTION_CS_COMMAND);
//	PRINT_PACKETID(ACTION_SC_COMMAND);
//	PRINT_PACKETID(BATTLE_SC_ATTACKED);
//	PRINT_PACKETID(BATTLE_SC_HEALING);
//	PRINT_PACKETID(NAV_SC_INSIGHT);
//	PRINT_PACKETID(NAV_SC_OUTOFSIGHT);
//	PRINT_PACKETID(EVENT_CS_RAISE);
//	PRINT_PACKETID(EVENT_SC_RAISE);
//	PRINT_PACKETID(NAV_CS_ENTERSTAGE);
//	PRINT_PACKETID(WORLDENV_SC_DATETIME);
//	PRINT_PACKETID(WORLDENV_SC_WEATHER);
//	PRINT_PACKETID(CHAT_CS_MSG);
//	PRINT_PACKETID(CHAT_SC_MSG);
//	PRINT_PACKETID(MGMT_MG_BOOKING);
//	PRINT_PACKETID(MGMT_GM_BOOKING);
//	PRINT_PACKETID(MGMT_GM_CONNECT);
//	PRINT_PACKETID(MGMT_MG_CONNECT);
//	PRINT_PACKETID(MGMT_MG_CONNECT_REQ);
//	PRINT_PACKETID(MGMT_MG_STATUS);
//	PRINT_PACKETID(MGMT_GM_STATUS);
//	PRINT_PACKETID(CHEAT_CS_SETPOSITION);
//	PRINT_PACKETID(CHEAT_CS_COMMAND);
//	PRINT_PACKETID(ITEM_SC_CONTAINER_INFO);
//	PRINT_PACKETID(ITEM_SC_CONTAINER_INFOS );
//	PRINT_PACKETID(ITEM_CS_LOOTING);
//	PRINT_PACKETID(ITEM_SC_LOOTING);
//	PRINT_PACKETID(ITEM_CS_CHANGE_SLOT);
//	PRINT_PACKETID(ITEM_SC_CHANGE_SLOT);
//	PRINT_PACKETID(ITEM_CS_TRASH);
//	PRINT_PACKETID(ITEM_CS_DESTROY_BY_TIME);
//	PRINT_PACKETID(ITEM_CS_ENCHANT);
//	PRINT_PACKETID(ITEM_CS_UPGRADE);
//	PRINT_PACKETID(ITEM_CS_BASIC_FIGURE_CHANGE);
//	PRINT_PACKETID(ITEM_CS_ADDTIME);
//	PRINT_PACKETID(ITEM_SC_ADDTIME);
//	PRINT_PACKETID(ITEM_CS_ADDSP);
//	PRINT_PACKETID(ITEM_SC_ADDSP);
//	PRINT_PACKETID(ITEM_SC_TRASH);
//	PRINT_PACKETID(ITEM_CS_USING);
//	PRINT_PACKETID(ITEM_SC_USING);
//	PRINT_PACKETID(ITEM_SC_FIGURE_INFOS);
//	PRINT_PACKETID(ITEM_SC_FIGURE_ON);
//	PRINT_PACKETID(ITEM_SC_FIGURE_OFF);
//	PRINT_PACKETID(ITEM_CS_TOGGLE_USE_WEAPON_SET);
//	PRINT_PACKETID(ITEM_SC_TOGGLE_USE_WEAPON_SET);
//	PRINT_PACKETID(ITEM_CS_DIVIDE);
//	PRINT_PACKETID(ITEM_SC_DIVIDE);
//	PRINT_PACKETID(EFFECT_SC_INFOS);
//	PRINT_PACKETID(EFFECT_SC_DEL);
//	PRINT_PACKETID(NPC_SHOP_CS_BUY);
//	PRINT_PACKETID(NPC_SHOP_CS_SELL);
//	PRINT_PACKETID(STORAGE_CS_INMONEY);
//	PRINT_PACKETID(STORAGE_SC_INMONEY);
//	PRINT_PACKETID(STORAGE_CS_OUTMONEY);
//	PRINT_PACKETID(STORAGE_SC_OUTMONEY);
//	PRINT_PACKETID(TRADE_CS_REQUEST);
//	PRINT_PACKETID(TRADE_SC_REQUEST);
//	PRINT_PACKETID(TRADE_CS_RESPONSE);
//	PRINT_PACKETID(TRADE_SC_RESPONSE);
//	PRINT_PACKETID(TRADE_CS_PUSHMONEY);
//	PRINT_PACKETID(TRADE_SC_PUSHMONEY);
//	PRINT_PACKETID(TRADE_CS_PUSHITEM);
//	PRINT_PACKETID(TRADE_SC_PUSHITEM);
//	PRINT_PACKETID(TRADE_CS_POPITEM);
//	PRINT_PACKETID(TRADE_SC_POPITEM);
//	PRINT_PACKETID(TRADE_CS_ACCEPT);
//	PRINT_PACKETID(TRADE_SC_ACCEPT);
//	PRINT_PACKETID(TRADE_CS_CANCEL);
//	PRINT_PACKETID(TRADE_SC_CANCEL);
//	PRINT_PACKETID(QUEST_SC_LIST);
//	PRINT_PACKETID(QUEST_CS_ACCEPT);
//	PRINT_PACKETID(QUEST_SC_ACCEPT);
//	PRINT_PACKETID(QUEST_CS_CANCEL);
//	PRINT_PACKETID(QUEST_SC_CANCEL);
//	PRINT_PACKETID(QUEST_CS_FINISH);
//	PRINT_PACKETID(QUEST_SC_FINISH);
//	PRINT_PACKETID(MISSION_SC_LIST);
//	PRINT_PACKETID(CUTIN_CS_OPEN);
//	PRINT_PACKETID(CUTIN_SC_OPEN);
//	PRINT_PACKETID(CUTIN_CS_CLOSE);
//	PRINT_PACKETID(CUTIN_SC_CLOSE);
//	PRINT_PACKETID(SKILL_CS_USING);
//	PRINT_PACKETID(SKILL_SC_USING);
//	PRINT_PACKETID(ITEMSKILL_CS_USING);
//	PRINT_PACKETID(ITEMSKILL_SC_USING);
//	PRINT_PACKETID(ITEMSKILL_CS_SELL);
//	PRINT_PACKETID(SKILL_CS_LVUP);
//	PRINT_PACKETID(SKILL_SC_LVUP);
//	PRINT_PACKETID(SKILL_CS_OFFTOGGLE);
//	PRINT_PACKETID(TEAM_CS_REQUEST);
//	PRINT_PACKETID(TEAM_SC_REQUEST);
//	PRINT_PACKETID(TEAM_CS_JOIN);
//	PRINT_PACKETID(TEAM_SC_JOIN);
//	PRINT_PACKETID(TEAM_CS_SECEDE);
//	PRINT_PACKETID(TEAM_SC_SECEDE);
//	PRINT_PACKETID(TEAM_CS_EXPEL);
//	PRINT_PACKETID(TEAM_SC_EXPEL);
//	PRINT_PACKETID(TEAM_CS_CHANGECAPTAIN);
//	PRINT_PACKETID(TEAM_SC_CHANGECAPTAIN);
//	PRINT_PACKETID(TEAM_CS_CHANGELOOTINGRULE);
//	PRINT_PACKETID(TEAM_SC_CHANGELOOTINGRULE);
//	PRINT_PACKETID(TEAM_SC_UPDATEMEMBER);
//	PRINT_PACKETID(TEAM_CS_UPDATEMEMBER);
//	PRINT_PACKETID(GIFT_CS_LIST);
//	PRINT_PACKETID(GIFT_SC_LIST);
//	PRINT_PACKETID(GIFT_CS_GET);
//	PRINT_PACKETID(GIFT_SC_GET);
//	PRINT_PACKETID(TITLE_CS_CHANGE);
//	PRINT_PACKETID(FREEMARKET_CS_OPEN);
//	PRINT_PACKETID(FREEMARKET_SC_OPEN);
//	PRINT_PACKETID(FREEMARKET_CS_CLOSE);
//	PRINT_PACKETID(FREEMARKET_SC_CLOSE);
//	PRINT_PACKETID(FREEMARKET_CS_IN);
//	PRINT_PACKETID(FREEMARKET_SC_IN);
//	PRINT_PACKETID(FREEMARKET_CS_OUT);
//	PRINT_PACKETID(FREEMARKET_SC_OUT);
//	PRINT_PACKETID(FREEMARKET_CS_BUY);
//	PRINT_PACKETID(FREEMARKET_SC_BUY);
//	PRINT_PACKETID(WAYPOINT_SC_LIST);
//	PRINT_PACKETID(WAYPOINT_CS_FIND);
//	PRINT_PACKETID(WAYPOINT_SC_FIND);
//	PRINT_PACKETID(WAYPOINT_CS_MOVE);
//	PRINT_PACKETID(WAYPOINT_SC_MOVE);
//
//
//	Log_WriteToFile(CLogManager2::LOG_TRACE,"%s",STRING_DELIMITER1);
//
//}
//
#endif
