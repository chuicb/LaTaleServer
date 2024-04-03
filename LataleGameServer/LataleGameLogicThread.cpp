#include "StdAfx.h"
#include ".\latalegamelogicthread.h"

#include "Timer.h"
#include "Util_Console.h"

#include "PCManager.h"
#include "../LataleGameLogic/MOBManager2.h"
#include "../LataleGameLogic/DynamicObjectManager.h"
#include "./OSPEventLogConnector.h"

#include "TimerQueue.h"
#include "TimerQueue64.h"

#include "myAutoPtr.h"

#include "../common/ServerStatistics.h"
#include "PCMain.h"

#include "ConnectorGS2MS.h"
#include "ConnectorGS2BS.h"
#include "ConnectorGS2RS.h"
#include "Connector2OSP.h"

#include "../common/Connector2MW.h"

#include "../LataleCipher/LataleCipher.h"

// 2007.05.22 dhpark ÀÎ´øÇÁ·Î¼¼½º
#include "../LataleGameLogic/IndunManager.h"
#include "../LataleGameLogic/LotteryManager.h"
#include "../LataleGameLogic/PVPIndunManager.h"
#include "../LataleGameLogic/gamblemanagerch.h"
#include "./PetShopManager.h"
#include "../LataleGameLogic/WeddingManagerCH.h"

// 2008.05.23 dhpark º¸¾ÈÅø °ËÁõ
#include "SecurityManager.h"
#include "MsgBoard.h"
#include "MapManager.h"


float g_fFPS_Tm = 0.f;
float g_fFPS_Tdb = 0.f;

extern TCHAR g_szIniFilePath[MAX_PATH];


extern int g_iOSPMode;
extern SERVER_PORT g_ServerPort;
extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;


extern string g_sOSPLogServerIP;
extern SERVER_PORT g_OSPLogServerPort;
extern DWORD g_dwOSPLog_Period;

extern string g_sServerLocalIP;
extern string g_sServerPublicIP;

extern string g_sMS_IP;
extern SERVER_PORT g_usMS_Port;

extern string g_sBS_IP;
extern SERVER_PORT g_usBS_Port ;

extern string g_sRS_IP;
extern SERVER_PORT g_usRS_Port ;

#include "CPacketProcManager.h"
CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

// MONSTER ¿¬µ¿
#include "../MonsterAPI/MonsterAPI.h"

#include "LT_Error.h"
//#include "WaitingListManager.h"

// MGMT ¼­¹ö¿¡ ÀçÁ¢¼Ó¸¦ ½ÃµµÇÏ´Â ÁÖ±â
DWORD g_dwRetryPeriod = 3000L;

CConnectorGS2MS	g_Connector2MS;
CConnectorGS2BS	g_Connector2BS;
CConnectorGS2RS	g_Connector2RS;
CConnector2OSP g_Connector2OSP;

DWORD g_dwMaxClientCounts = MAX_CLIENT_SESSION;
DWORD g_dwDefaultIOContextCount = 0;

extern int g_iServerType;

// 2008.05.22 dhpark º¸¾ÈÅø °Ë»ç
extern int g_iSecurityMode;
extern char g_szSecurityPath[MAX_PATH];


#ifdef _LOG_TEST
#include "./OSPTestLogConnector.h"
#endif

#include "WeddingManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif


/////////////////////////////////////////////////////////////////////////////
// Global Function

CPacketMsg* g_pMsg = NULL;
CSessionContext* g_pSessionContext = NULL;
int filter(unsigned int code, struct _EXCEPTION_POINTERS *ep);
CPacketMsg* TestReadPacket(CPacketMsg* pMsg);

// for MonsterAPI
int GetCurUserCount()
{
	return GetPCMgr()->GetCount();
}

// Providerº° PCCount
int GetCurUserCount(INT32 iProviderNo)
{
	return GetPCMgr()->GetCount(iProviderNo);
}

// ½ÇÁ¦ Á¢¼Ó ÀÎ¿ø + Á¢¼Ó ¿¹¾à ´ë±âÀÚ ÀÎ¿ø : ÃÖ´ë Á¢¼ÓÀÚ Á¦ÇÑ ¿ëµµ (Booking or WorldEnter½Ã Á¢¼ÓÀÚ Á¦ÇÑ ¿ëµµ)
//
// 2006/6/7		: ÃÖ´ë Á¢¼Ó ÀÎ¿ø¿¡ 10%±îÁö Ãß°¡·Î Çã¿ëÄÉ ¼öÁ¤
// 2007/4/25	: 10% ÃÊ°ú ºÒÇãµÊ
//
// 
RESULTCODE CheckVacancy()
{
	// updated by hoshim at 2007/4/25 : 10% ÃÊ°ú ºÒÇãµÊ
	//int nAdditionalAllowCount = (int)(g_dwMaxClientCounts*0.1f);
	int nAdditionalAllowCount = (int)(g_dwMaxClientCounts);

	RESULTCODE resultCode = LT_NO_ERROR;

	int nCurUsers = GetCurUserCount();
	if(nCurUsers >= (g_dwMaxClientCounts+nAdditionalAllowCount))
	{
		resultCode = LT_ERROR_USERFULL;
	}
	return resultCode;
}

/////////////////////////////////////////////////////////////////////////////
// Constructor / Destructor

CLataleGameLogicThread::CLataleGameLogicThread(void) : m_dwFrameCount(0),m_fCurTime(0.f),m_pDynamicLoadingThread(NULL)
{
	time_t tms;
	time(&tms);
	srand((unsigned int)tms);
}

CLataleGameLogicThread::~CLataleGameLogicThread(void)
{
	SAFE_DELETE(m_pDynamicLoadingThread);
}

bool CLataleGameLogicThread::OnStartup()
{
	SetThreadName(-1,"MAINLOGIC_T");

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleGameLogicThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	// register packetProcs
	//{
		REGISTER_PACKET_PROC(PROTOCOL_CS_START_RES);
		REGISTER_PACKET_PROC(PROTOCOL_CS_CHECK_CLIENT_VALIDATION_RES);

		REGISTER_PACKET_PROC(CHAR_CS_CHARINFO);
		REGISTER_PACKET_PROC(CHAR_CS_STATUSINFO);
		REGISTER_PACKET_PROC(CHAR_CS_ACTION);
		REGISTER_PACKET_PROC(CHAR_CS_SET_QUICK_SLOT);
		REGISTER_PACKET_PROC(CHAR_CS_FACING);
		REGISTER_PACKET_PROC(CHAR_CS_REVIVAL);
		REGISTER_PACKET_PROC(CHAR_CS_CHANGE_CLASS);
		REGISTER_PACKET_PROC(CHAR_DS_CHANGE_CLASS);
		REGISTER_PACKET_PROC(CHAR_CS_PVP_REVIVAL);

		REGISTER_PACKET_PROC(CHANNEL_CS_IN);
		REGISTER_PACKET_PROC(CHANNEL_CS_OUT);

		// Ã¤³Î º¯°æ
		REGISTER_PACKET_PROC(WORLD_CS_CHANNELSTATUS);
		REGISTER_PACKET_PROC(GAME_CS_CHANGE_CHANNEL);

		REGISTER_PACKET_PROC(USER_CS_IN);
		REGISTER_PACKET_PROC(USER_CS_MOVE);

		REGISTER_PACKET_PROC(WORLD_CS_ENTER);

		REGISTER_PACKET_PROC(WORLD_CS_LEAVE);
		REGISTER_PACKET_PROC(WORLD_SS_LEAVE);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_BASIC);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_SLOT);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_ITEM);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_CASH_ITEM);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_SKILL);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_WORLDSHARED);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_FESTIVAL);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_QUEST);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_MISSION);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_EFFECT);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_QUICKSLOT);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER);
		REGISTER_PACKET_PROC(PCSTATUS_DS_LOGOUT);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_TITLE);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_WISH);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_WAYPOINT);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_GUILD);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_ADDITIONAL_INFO);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_PROFESSION);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_EVENTMISSION);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_PCPVP);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_PROVIDERNO);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_COOLTIME);
#ifdef _ADD_WEDDING
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_PCWEDDING);
#endif
#ifdef __ADD_WEDDING
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_MARRIAGE);
		REGISTER_PACKET_PROC(WORLD_DS_ENTER_DIVORCE);
#endif
		REGISTER_PACKET_PROC(EVENT_CS_RAISE);
		REGISTER_PACKET_PROC(NAV_CS_ENTERSTAGE);

		REGISTER_PACKET_PROC(ACTION_CS_COMMAND);

		REGISTER_PACKET_PROC(MG_REGISTER_SERVER_REQ);
		REGISTER_PACKET_PROC(MGMT_MG_STATUS);

		REGISTER_PACKET_PROC(GAME_CS_START);

		REGISTER_PACKET_PROC(GAME_CS_SETOPTION);

		REGISTER_PACKET_PROC(CHEAT_CS_SETPOSITION);
		REGISTER_PACKET_PROC(CHEAT_CS_COMMAND);
		REGISTER_PACKET_PROC(CHEAT_CS_CHANGE_CHANNEL);

		REGISTER_PACKET_PROC(CHAT_CS_MSG);
		REGISTER_PACKET_PROC(MSG_CS_NOTICE);

		//REGISTER_PACKET_PROC(GM_CS_GETSESSIONLIST);
		//REGISTER_PACKET_PROC(GM_CS_DISCONNECT_BY_NAME);
		//REGISTER_PACKET_PROC(GM_CS_DISCONNECT_BY_CHARID);


		REGISTER_PACKET_PROC(ITEM_CS_TRASH);
		REGISTER_PACKET_PROC(ITEM_CS_CHANGE_SLOT);
		REGISTER_PACKET_PROC(ITEM_CS_LOOTING);
		REGISTER_PACKET_PROC(ITEM_CS_TOGGLE_USE_WEAPON_SET);
		REGISTER_PACKET_PROC(ITEM_CS_USING);
		REGISTER_PACKET_PROC(ITEM_CS_CONTAINER_INFOS);
		REGISTER_PACKET_PROC(ITEM_CS_FIGURE_INFOS_FOR_SINGLE);
		REGISTER_PACKET_PROC(ITEM_CS_DIVIDE);
		REGISTER_PACKET_PROC(ITEM_CS_ENCHANT);
		REGISTER_PACKET_PROC(ITEM_CS_UPGRADE);
		REGISTER_PACKET_PROC(ITEM_CS_DESTROY_BY_TIME);
		REGISTER_PACKET_PROC(ITEM_CS_BASIC_FIGURE_CHANGE);
		REGISTER_PACKET_PROC(ITEM_CS_ADDTIME);
		REGISTER_PACKET_PROC(ITEM_CS_ADDSP);
		REGISTER_PACKET_PROC(ITEM_CS_CHAT);
		REGISTER_PACKET_PROC(ITEM_CS_MIX);
		///add by chenhao 08.8.29
		REGISTER_PACKET_PROC(ITEM_CS_WHERE);
		REGISTER_PACKET_PROC(ITEM_CS_MSGBOARD);
		REGISTER_PACKET_PROC(ITEM_CS_DEL_MSGBOARD);

		///add by chenhao 08.10.10
		REGISTER_PACKET_PROC(ITEM_CS_TRACK);

		//	2008-8-18 Ê¹ÓÃµã¾íÁÄÌì ,ÎÂÊ¤Ãû
		REGISTER_PACKET_PROC(MONEY_CS_CHAT);
		//	2008-10-14 ¸øÍæ¼Ò²Ö¿âÌí¼ÓÎïÆ·£¬ÎÂÊ¤Ãû
		REGISTER_PACKET_PROC(ITEM_DS_ADD_ITEM);
		// add by zjp 2008-11-03¶ÁÈ¡³èÎïµÄÏêÏ¸ÐÅÏ¢
		REGISTER_PACKET_PROC(ITEM_DS_GET_PET_DETAIL);
		REGISTER_PACKET_PROC(ITEM_DS_PET_OPEN_SHOP);
		REGISTER_PACKET_PROC(ITEM_DS_PET_SHOP_BUY_ITEM);
		REGISTER_PACKET_PROC(ITEM_DS_CLOSE_PET_SHOP);
		REGISTER_PACKET_PROC(ITEM_DS_PET_SHOP_TO_HOUSING);
		REGISTER_PACKET_PROC(ITEM_DS_PET_SHOP_TO_HOUSING_ACT);
		REGISTER_PACKET_PROC(ITEM_DS_PET_LEARN_SKILL);
		REGISTER_PACKET_PROC(ITEM_DS_PET_DISCARD_SKILL);
		REGISTER_PACKET_PROC(ITEM_DS_PET_DEDUCT_SSP);
		REGISTER_PACKET_PROC(ITEM_DS_PET_ADD_ADDSSP);
		REGISTER_PACKET_PROC(ITEM_DS_PET_ADD_ADDSSP_TO_SSP);
	
		REGISTER_PACKET_PROC(ITEM_DS_LOOTING);
		REGISTER_PACKET_PROC(ITEM_DS_BUY_FROM_NPC);
		REGISTER_PACKET_PROC(ITEM_DS_SELL_TO_NPC);
		REGISTER_PACKET_PROC(ITEM_DS_DIVIDE);
		//REGISTER_PACKET_PROC(ITEM_DS_CHANGE_SLOT_COUNT);
		REGISTER_PACKET_PROC(ITEM_DS_SET_CONTAINER_ITEM);
		REGISTER_PACKET_PROC(ITEM_DS_MIX);
		REGISTER_PACKET_PROC(ITEM_CS_EFFECTUPGRADE);		// add by zjp 2008-09-04
		
		REGISTER_PACKET_PROC(NPC_SHOP_CS_SELL);
		REGISTER_PACKET_PROC(NPC_SHOP_CS_BUY);
		REGISTER_PACKET_PROC(NPC_CS_PORTAL);
		REGISTER_PACKET_PROC(NPC_CS_REWARD);
		REGISTER_PACKET_PROC(NPC_DS_REWARD);

		// Storage
		REGISTER_PACKET_PROC(STORAGE_CS_INMONEY);
		REGISTER_PACKET_PROC(STORAGE_CS_OUTMONEY);

		// Trade
		REGISTER_PACKET_PROC(TRADE_CS_REQUEST);
		REGISTER_PACKET_PROC(TRADE_CS_RESPONSE);
		REGISTER_PACKET_PROC(TRADE_CS_PUSHMONEY);
		REGISTER_PACKET_PROC(TRADE_CS_PUSHITEM);
		REGISTER_PACKET_PROC(TRADE_CS_POPITEM);
#ifdef __ADD_PCTRADE
		REGISTER_PACKET_PROC(TRADE_CS_WAIT);
#endif
		REGISTER_PACKET_PROC(TRADE_CS_ACCEPT);
		REGISTER_PACKET_PROC(TRADE_CS_CANCEL);

		// Quest
		REGISTER_PACKET_PROC(MISSION_CS_ACTION);
		REGISTER_PACKET_PROC(QUEST_CS_ACCEPT);
		REGISTER_PACKET_PROC(QUEST_DS_ACCEPT);
		REGISTER_PACKET_PROC(QUEST_CS_CANCEL);
		REGISTER_PACKET_PROC(QUEST_CS_FINISH);
		REGISTER_PACKET_PROC(QUEST_DS_FINISH);
		REGISTER_PACKET_PROC(QUEST_CS_SHARE);

		// Team
		REGISTER_PACKET_PROC(TEAM_CS_REQUEST);
		REGISTER_PACKET_PROC(TEAM_CS_JOIN);
		REGISTER_PACKET_PROC(TEAM_CS_SECEDE);
		REGISTER_PACKET_PROC(TEAM_CS_EXPEL);
		REGISTER_PACKET_PROC(TEAM_CS_CHANGECAPTAIN);
		REGISTER_PACKET_PROC(TEAM_CS_CHANGELOOTINGRULE);
		REGISTER_PACKET_PROC(TEAM_CS_UPDATEMEMBER);

		// Npc
		REGISTER_PACKET_PROC(CUTIN_CS_OPEN);
		REGISTER_PACKET_PROC(CUTIN_CS_CLOSE);

		REGISTER_PACKET_PROC(SKILL_CS_USING);
		REGISTER_PACKET_PROC(ITEMSKILL_CS_USING);
		REGISTER_PACKET_PROC(ITEMSKILL_CS_SELL);
		REGISTER_PACKET_PROC(SKILL_CS_LVUP);
		REGISTER_PACKET_PROC(SKILL_CS_OFFTOGGLE);
		REGISTER_PACKET_PROC(SKILL_CS_LEARN);

		REGISTER_PACKET_PROC(FRIEND_CS_GETLIST);
		REGISTER_PACKET_PROC(FRIEND_CS_ADD);
		REGISTER_PACKET_PROC(FRIEND_CS_DELETE);
		REGISTER_PACKET_PROC(FRIEND_CS_REFRESH_STATUS);
		REGISTER_PACKET_PROC(FRIEND_CS_ACCEPT);
		REGISTER_PACKET_PROC(FRIEND_DS_GETLIST);
		REGISTER_PACKET_PROC(FRIEND_DS_ADD);
		//REGISTER_PACKET_PROC(FRIEND_DS_CHECK);

		REGISTER_PACKET_PROC(BLOCK_CS_GETLIST);
		REGISTER_PACKET_PROC(BLOCK_CS_ADD);
		REGISTER_PACKET_PROC(BLOCK_CS_DELETE);
		REGISTER_PACKET_PROC(BLOCK_CS_ISBLOCKED);
		REGISTER_PACKET_PROC(BLOCK_DS_GETLIST);
		REGISTER_PACKET_PROC(BLOCK_DS_ADD);

		//Gift 
		REGISTER_PACKET_PROC(GIFT_CS_LIST);
		REGISTER_PACKET_PROC(GIFT_CS_GET);
		REGISTER_PACKET_PROC(GIFT_DS_LIST);
		REGISTER_PACKET_PROC(GIFT_DS_GET);

		REGISTER_PACKET_PROC(TOOL_MG_NOTICE);

		// Cashshop
		REGISTER_PACKET_PROC(CASHSHOP_CS_COUPON);
		REGISTER_PACKET_PROC(CASHSHOP_CS_IN);
		REGISTER_PACKET_PROC(CASHSHOP_CS_OUT);
		REGISTER_PACKET_PROC(CASHSHOP_CS_BUY);
		REGISTER_PACKET_PROC(CASHSHOP_CS_BUY_PRESENT);
		REGISTER_PACKET_PROC(CASHSHOP_CS_SELL);
		REGISTER_PACKET_PROC(CASHSHOP_CS_INFO);
		REGISTER_PACKET_PROC(CASHSHOP_CS_CASH);
		REGISTER_PACKET_PROC(CASHSHOP_CS_WISH_ADD);
		REGISTER_PACKET_PROC(CASHSHOP_CS_WISH_DEL);
		REGISTER_PACKET_PROC(CASHSHOP_CS_ASK_BUY);			// add by zjp 2008-08-28

		REGISTER_PACKET_PROC(CASHSHOP_DS_BUY); 
		REGISTER_PACKET_PROC(CASHSHOP_DS_SELL);
		REGISTER_PACKET_PROC(CASHSHOP_DS_CHECK_PRESENT); 
		REGISTER_PACKET_PROC(CASHSHOP_DS_BUY_PRESENT); 

		REGISTER_PACKET_PROC(CASHSHOP_OS_CASHINFO);
		REGISTER_PACKET_PROC(CASHSHOP_OS_SELL);
		REGISTER_PACKET_PROC(CASHSHOP_OS_BUY);
		REGISTER_PACKET_PROC(CASHSHOP_OS_COUPON);
		REGISTER_PACKET_PROC(CASHSHOP_OS_ERROR);
		REGISTER_PACKET_PROC(CASHSHOP_SS_RELOAD);
		REGISTER_PACKET_PROC(CASHSHOP_OS_TRADE);

		REGISTER_PACKET_PROC(CASHSHOP_CS_VERSION);
		REGISTER_PACKET_PROC(CASHSHOP_CS_PRICE);

		///add by chenhao 08.7.25
		REGISTER_PACKET_PROC(CASHSHOP_CS_EFFECT);

		//	ÎÂÊ¤Ãû ¿ìËÙ¹ºÂò£¬2008£­8£­26
		REGISTER_PACKET_PROC(CASHSHOP_CS_GET_QUICK_BUY_INFO);
		REGISTER_PACKET_PROC(CASHSHOP_CS_QUICK_BUY_BUY_ITEM);
		// Title
		REGISTER_PACKET_PROC(TITLE_CS_CHANGE);

		// MailBox
		REGISTER_PACKET_PROC(MAILBOX_CS_GETLIST);
		REGISTER_PACKET_PROC(MAILBOX_CS_SEND);
		REGISTER_PACKET_PROC(MAILBOX_CS_DELETE);
		REGISTER_PACKET_PROC(MAILBOX_CS_GETBODY);
		//REGISTER_PACKET_PROC(MAILBOX_CS_GETCOUNT);
		REGISTER_PACKET_PROC(MAILBOX_CS_MOVEATTACHMENT);

		REGISTER_PACKET_PROC(MAILBOX_DS_GETLIST);
		REGISTER_PACKET_PROC(MAILBOX_DS_SEND);
		REGISTER_PACKET_PROC(MAILBOX_DS_DELETE);
		REGISTER_PACKET_PROC(MAILBOX_DS_GETBODY);
		//REGISTER_PACKET_PROC(MAILBOX_DS_GETCOUNT);
		REGISTER_PACKET_PROC(MAILBOX_DS_MOVEATTACHMENT);
		REGISTER_PACKET_PROC(MAILBOX_DS_RECEIVER_CHECK);

		// FreeMarket
		REGISTER_PACKET_PROC(FREEMARKET_CS_OPEN);
		REGISTER_PACKET_PROC(FREEMARKET_CS_CLOSE);
		REGISTER_PACKET_PROC(FREEMARKET_CS_IN);
		REGISTER_PACKET_PROC(FREEMARKET_CS_OUT);
		REGISTER_PACKET_PROC(FREEMARKET_CS_BUY);

		// WayPoint
		REGISTER_PACKET_PROC(WAYPOINT_CS_FIND);
		REGISTER_PACKET_PROC(WAYPOINT_CS_MOVE);

		// Guild
		REGISTER_PACKET_PROC(GUILD_CS_GUILD_COMMON);
		REGISTER_PACKET_PROC(GUILD_CS_MEMBERLIST);
		REGISTER_PACKET_PROC(GUILD_CS_CREATE);
		REGISTER_PACKET_PROC(GUILD_DS_CREATE);
		REGISTER_PACKET_PROC(GUILD_CS_DESTROY);
		REGISTER_PACKET_PROC(GUILD_CS_UPDATE_SLOGAN);
		REGISTER_PACKET_PROC(GUILD_CS_REQUEST);
		REGISTER_PACKET_PROC(GUILD_CS_JOIN);
		REGISTER_PACKET_PROC(GUILD_CS_SECEDE);
		REGISTER_PACKET_PROC(GUILD_CS_EXPEL);
		REGISTER_PACKET_PROC(GUILD_CS_CHANGEGRADE);
		REGISTER_PACKET_PROC(GUILD_CS_CHANGEMASTER);
		REGISTER_PACKET_PROC(GUILD_CS_PLANT);
		REGISTER_PACKET_PROC(GUILD_CS_GRUB);
		REGISTER_PACKET_PROC(GUILD_CS_NOURISH);
		REGISTER_PACKET_PROC(GUILD_CS_RANKUP);
		REGISTER_PACKET_PROC(GUILD_CS_CHANGEMARK);

		// Indun
		REGISTER_PACKET_PROC(INDUN_CS_IN);
		REGISTER_PACKET_PROC(INDUN_CS_INIT);

		// Lottery
		REGISTER_PACKET_PROC(LOTTERY_CS_UPDATE);
		REGISTER_PACKET_PROC(LOTTERY_CS_CHOICE);
		REGISTER_PACKET_PROC(LOTTERY_DS_CHOICE);
		REGISTER_PACKET_PROC(LOTTERY_SS_MAKING);

		// Event mission
		REGISTER_PACKET_PROC(EVENTMISSION_CS_RAISE);
		REGISTER_PACKET_PROC(EVENTMISSION_DS_RAISE);

		// Gamble
		REGISTER_PACKET_PROC(GAMBLE_CS_REQ);
		REGISTER_PACKET_PROC(GAMBLE_DS_REQ);


		REGISTER_PACKET_PROC(FDS_CS_QUERYSTATE);

		// PVP
		REGISTER_PACKET_PROC(PVP_CS_REGIST);
		REGISTER_PACKET_PROC(PVP_CS_CANCEL);
		REGISTER_PACKET_PROC(PVP_CS_OUT);

		// SERVERINFO
		REGISTER_PACKET_PROC(SERVERTIME_CS_INFO);

		// Chat Room
		REGISTER_PACKET_PROC(CHATROOM_CS_CREATE);
		REGISTER_PACKET_PROC(CHATROOM_CS_ROOMINFO_CHECK);
		REGISTER_PACKET_PROC(CHATROOM_CS_JOIN);
		REGISTER_PACKET_PROC(CHATROOM_CS_OUT);
		REGISTER_PACKET_PROC(CHATROOM_CS_FORCEOUT);
		REGISTER_PACKET_PROC(CHATROOM_CS_CHANGEMASTER);
		REGISTER_PACKET_PROC(CHATROOM_CS_ADVERT);
		REGISTER_PACKET_PROC(CHATROOM_CS_MODIFY);
		REGISTER_PACKET_PROC(CHATROOM_CS_INVITE_REQ);
		REGISTER_PACKET_PROC(CHATROOM_CS_INVITE_ANS);
		REGISTER_PACKET_PROC(CHATROOM_CS_OTHERPC_INFO);
		REGISTER_PACKET_PROC(CHATROOM_CS_SET_MYSTYLE);

		REGISTER_PACKET_PROC(CHATROOM_CS_ROOMLIST);
		REGISTER_PACKET_PROC(CHATROOM_CS_USERLIST);

		// °æ¸Å
		REGISTER_PACKET_PROC(AUCTION_CS_CREATE);
		REGISTER_PACKET_PROC(AUCTION_DS_CREATE);
		REGISTER_PACKET_PROC(AUCTION_DS_BID); // ÀÔÂû °á°ú
		REGISTER_PACKET_PROC(AUCTION_DS_BUYOUT); //Áï±¸°á°ú
		REGISTER_PACKET_PROC(AUCTION_CS_CANCEL);
		REGISTER_PACKET_PROC(AUCTION_CS_BID);
		REGISTER_PACKET_PROC(AUCTION_CS_BUYOUT);
		REGISTER_PACKET_PROC(AUCTION_CS_SEARCH);
		REGISTER_PACKET_PROC(AUCTION_CS_SORTING); 
		REGISTER_PACKET_PROC(AUCTION_CS_GETNEXT);
		REGISTER_PACKET_PROC(AUCTION_CS_INFO_4BIDDER);			
		REGISTER_PACKET_PROC(AUCTION_CS_INFO_4SELLER);
		REGISTER_PACKET_PROC(AUCTION_OS_REGISTER);			//20080318 ROWID
		REGISTER_PACKET_PROC(AUCTION_OS_CASH_BUY);			//20080318 ROWID
		REGISTER_PACKET_PROC(AUCTION_OS_ELY_BUY);			
		REGISTER_PACKET_PROC(AUCTION_OS_TENDER);			//20080318 ROWID
		REGISTER_PACKET_PROC(AUCTION_OS_CANCEL);			//20080318 ROWID

		// SECURITY
		REGISTER_PACKET_PROC(SECURITY_CS_CHECK);
	
		//	·ÖÅú·¢ËÍÈËÎïÊý¾Ý 2008-9-10 ÎÂÊ¤Ãû
		REGISTER_PACKET_PROC(NAV_CS_INSIGHT_GUID);

		REGISTER_PACKET_PROC(GREENERGUIDE_CS_FETCHAWARD);


		//	ÎÂÊ¤Ãû 2008£­9£­22 ¹ºÂò°Ù±¦Ïä
		REGISTER_PACKET_PROC(GAMBLE_CS_GET_STATUS);
		REGISTER_PACKET_PROC(GAMBLE_CS_BUY);
		REGISTER_PACKET_PROC(GAMBLE_CS_ACCEPT_ITEM);
		REGISTER_PACKET_PROC(GAMBLE_CS_ENTER_GAMBLE);
		REGISTER_PACKET_PROC(GAMBLE_CS_ACCEPT_SECOND_ITEM);
		REGISTER_PACKET_PROC(GAMBLE_CS_LEAVER_GAMBLE);
		REGISTER_PACKET_PROC(GAMBLE_CS_GET_NAME);

		//	ÎÂÊ¤Ãû 2008£­11£­5 ³èÎïÉÌµê
		REGISTER_PACKET_PROC(PET_CS_OPEN_PET_SHOP);
		REGISTER_PACKET_PROC(PET_CS_GET_PET_SHOP_INFO);
		REGISTER_PACKET_PROC(PET_CS_ENTER_PET_SHOP);
		REGISTER_PACKET_PROC(PET_CS_LEAVE_PET_SHOP);
		REGISTER_PACKET_PROC(PET_CS_BUY_ITEM);
		REGISTER_PACKET_PROC(PET_CS_CLOSE_PET_SHOP);
		REGISTER_PACKET_PROC(PET_CS_LEARN_SKILL);
		REGISTER_PACKET_PROC(PET_CS_DISCARD_SKILL);
		REGISTER_PACKET_PROC(PET_CS_ADD_SSP);
		REGISTER_PACKET_PROC(PET_CS_CHANGE_NAME);
		REGISTER_PACKET_PROC(PET_CS_SHOUT);

#ifdef __ADD_WEDDING
		REGISTER_PACKET_PROC(MARRY_CS_BEG);
		REGISTER_PACKET_PROC(MARRY_CS_ANSWER_TO_BEG);
		REGISTER_PACKET_PROC(MARRY_CS_DIVORCE);
		REGISTER_PACKET_PROC(MARRY_CS_ANSWER_TO_DIVORCE);
		REGISTER_PACKET_PROC(WEDDING_DS_COUPLE);
		REGISTER_PACKET_PROC(WEDDING_DS_DIVORCE);
		REGISTER_PACKET_PROC(WEDDING_DS_GET_DIVORCEINFO);
#endif

#ifdef _ADD_WEDDING
		//Wedding
		REGISTER_PACKET_PROC(WEDDING_CS_REQUEST);
		REGISTER_PACKET_PROC(WEDDING_CS_RESPONSE);
		REGISTER_PACKET_PROC(WEDDING_CS_CHAT);
		REGISTER_PACKET_PROC(WEDDING_CS_PARTING);
		REGISTER_PACKET_PROC(WEDDING_CS_UPDATEMEMBER);
		REGISTER_PACKET_PROC(WEDDING_CS_SUMMON_RESPONSE);

		REGISTER_PACKET_PROC(WEDDING_DS_RESPONSE);
		REGISTER_PACKET_PROC(WEDDING_DS_PARTING);

		// SUMMON
		// REGISTER_PACKET_PROC(SUMMON_CS_REQUEST);
		// REGISTER_PACKET_PROC(SUMMON_CS_REPLY);
#endif
	//}

	// MONSTER ¿ÍÀÇ ¿¬µ¿ ¼³Á¤
	//{
		Monster_LoadConfig(g_szIniFilePath);

		if(MONSTER_IS_CONNECT())
		{
			if(!MONSTER_INIT())
			{
				SC_ASSERT("!Monster_Init()");
				return false;
			}

			BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_ON,-1);		// -1 (MonsterÃø¿¡¼­ ¼­¹ö Àç½ÃÀÛÀ¸·Î ÀÎ½Ä)
		}
	//}

#ifndef __USE_JP_AUTHOSP // AUTHOSP¸¦ »ç¿ëÇÏÁö ¾ÊÀ»°æ¿ì
	if(g_Connector2MW.CheckMode())
	{
		if(g_Connector2MW.Init())
		{
			if(!g_Connector2MW.Connect((TCHAR*)g_Connector2MW.GetIP(),g_Connector2MW.GetPort()))
			{
				MessageBox(NULL,"g_Connector2MW.Connect(GS2MW) failed.","ERROR",MB_OK);
				return false;
			}

			g_Connector2MW.CheckEvent(1000);
		}
	}
#endif

	// MServer¿¡ ¼­¹ö µî·Ï
	if(g_Connector2MS.Init())
	{
		g_Connector2MS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,g_iServerType);
		g_Connector2MS.Connect((TCHAR*)g_sMS_IP.c_str(),g_usMS_Port);
	}
#ifdef _USE_BSERVER
	// BServer¿¡ ¼­¹ö µî·Ï
	if(g_Connector2BS.Init())
	{
		g_Connector2BS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,g_iServerType);
		if(!g_Connector2BS.Connect((TCHAR*)g_sBS_IP.c_str(),g_usBS_Port))
		{
			char szError[512] = {0,};
			sprintf(szError, "g_Connector2BS(%s:%d) Connection fail \n", g_sBS_IP.c_str(), g_usBS_Port );
			SC_ERROR(szError);
		}
	}
#endif 
#ifdef __ADD_CHATROOM
	// RServer¿¡ ¼­¹ö µî·Ï
	if(g_Connector2RS.Init())
	{
		g_Connector2RS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,g_iServerType);
		if(!g_Connector2RS.Connect((TCHAR*)g_sRS_IP.c_str(),g_usRS_Port))
		{
			char szError[512] = {0,};
			sprintf(szError, "g_Connector2RS(%s:%d) Connection fail \n",g_sRS_IP.c_str(), g_usRS_Port );
			SC_ERROR(szError);
		}
	}
#endif 
	return true;
}

bool CLataleGameLogicThread::OnCleanup()
{
	// MsgQ »óÀÇ ¸ðµç ÀÜ¿© ¸Þ¼¼Áö Ã³¸®
	if(GetPacketMsgQueue()->Size() > 0)
	{
		CPacketMsg* pMsg = NULL;
		while(GetPacketMsgQueue()->PopHead(&pMsg))
		{
			ProcessMsg(pMsg);
			GetPacketMsgQueue()->Free(pMsg);
		}
	}

	GetPCMgr()->SaveDBAll();

	// StartLog¿¡ (Á¾·á)·Î±× ³²±è
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleGameLogicThread::OnCleanup(%d)\n",GetThreadID());

	// Monster::MSA¿ÍÀÇ ¿¬°á Á¾·á
	if(MONSTER_IS_CONNECT())
	{
		BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_OFF,0);
		Sleep(100);

		Monster_Exit();
	}

	g_Connector2MS.Exit();

#ifdef _USE_BSERVER
	g_Connector2BS.Exit();
#endif

#ifdef __ADD_CHATROOM
	g_Connector2RS.Exit();
#endif

#ifndef __USE_JP_AUTHOSP // AUTHOSP¸¦ »ç¿ëÇÏÁö ¾ÊÀ»°æ¿ì
	if(g_Connector2MW.CheckMode())
	{
		g_Connector2MW.Exit();
	}
#endif

//#ifdef XXX_STATISTICS
	m_hmPacketStat.clear();
//#endif

	return true;
}

DWORD WINAPI GameLogicThreadProc_(LPVOID lpData)
{
	CLataleGameLogicThread* pThis = (CLataleGameLogicThread*)lpData;
	return pThis->ThreadProc(lpData);
}

__int64		g_RunCounts		= 0;		// add by zjp 2008-08-25 ±íÊ¾Ñ­»·µÄ´ÎÊý

bool g_bBusy = false;
bool CLataleGameLogicThread::Input(float fCurTime)
{
	CThread_Base::Input(fCurTime);

	g_bBusy = false;
	USHORT usMsgEntryCount = (USHORT)GetPacketMsgQueue()->Size();
	if(usMsgEntryCount > 0)
	{
#ifdef _DEBUG
		DebugPrint("MsgQueue size=[%d]\n",usMsgEntryCount);
#endif		
		int iCnt = 0;

		CPacketMsg* pMsg = NULL;
		while(GetPacketMsgQueue()->PopHead(&pMsg))
		{
			ProcessMsg(pMsg);
			GetPacketMsgQueue()->Free(pMsg);
			if(500 < iCnt++) 
			{
				g_bBusy = true;
				break;
			}
		}
		GetServerStatisticsManager()->MsgQueueInfo_SetMsgEntryCount(usMsgEntryCount);
	}

	GetSessionMgr2()->SendQueue_Process();

	//++g_RunCounts;

	return true;
}

bool CLataleGameLogicThread::Update(float fCurTime)
{
	CThread_Base::Update(fCurTime);

	g_Connector2MS.Process(0);

#ifdef _USE_BSERVER
	if(g_sBS_IP.c_str() != '\0') g_Connector2BS.Process(0);
#endif

#ifdef __ADD_CHATROOM
	if(g_sRS_IP.c_str() != '\0') g_Connector2RS.Process(0);
#endif

#ifndef __USE_JP_AUTHOSP // AUTHOSP¸¦ »ç¿ëÇÏÁö ¾ÊÀ»°æ¿ì
	if(g_Connector2MW.CheckMode())
	{
		g_Connector2MW.CheckEvent(0);
		if(!g_Connector2MW.SendFromQueue())
		{
			//static DWORD dwLastTime_MW= GetTickCount();
			//if(dwLastTime_MW + g_dwRetryPeriod < GetTickCount())
			//{
			//	if(!g_Connector2MW.Connect((TCHAR*)g_Connector2MW.GetIP(),g_Connector2MW.GetPort()))
			//	{
			//		SC_ERROR("g_Connector2MW.Connect() failed.\n");
			//	}

			//	dwLastTime_MW = GetTickCount();
			//}
		}
	}
#endif

	static DWORD s_dwOldTick = GetTickCount();
	const DWORD dwCheckZombieConnectionTime = 1000; // ÇöÀç´Â 1ÃÊ·Î ÀÓ½Ã¼³Á¤ÇÏ°í ÃßÈÄ ÀçÁ¶Á¤ÇÕ´Ï´Ù.

	float fElapsedTime = DXUtil_Timer(TIMER_GETELAPSEDTIME);

	GetPCMgr()->Process(fElapsedTime);

#ifdef _ADD_WEDDING
	//°áÈ¥½Ä ÁøÇà
	GetWeddingManager()->Process();
#endif

	// 2008.06.02 dhpark Á¾·á½ÃÄÑ¾ßÇÒ PC¸¦ KickoutÇÕ´Ï´Ù.
	GetPCMgr()->CheckWillBeDisconnect();

	if(dwCheckZombieConnectionTime < GetTickCount() - s_dwOldTick)
	{
		GetSessionMgr2()->CheckZombieConnection();
		s_dwOldTick = GetTickCount();

		// SessinManager¿¡¼­´Â »èÁ¦µÇ¾úÁö¸¸, PCManager¿¡´Â ³²¾ÆÀÖ´Â zombie »èÁ¦
		//GetPCMgr()->CheckZombie();
	}

	static float fAccumulatedTime = 0.f;
	fAccumulatedTime +=	fElapsedTime;
	if(fAccumulatedTime > 0.03f)
	{
		GetMobManager2()->Process(fAccumulatedTime);
		GetDynamicObjectManager()->Process(fAccumulatedTime);

		fAccumulatedTime = 0.f;
	}

	g_fFPS_Tm = GetFPS();

	// OnDisconnect()½Ã¿¡ ¸Þ¼¼Áö(WORLD_CS_LEAVE)¸¦ Ãß°¡ÇÏ¹Ç·Î... msgQ Ã³¸®½Ã ¼öÇàµÊ (»èÁ¦ ¿¹Á¤)
	GetPCMgr()->LogoutPCs();

	GetTimerQueue()->Process();
	GetTimerQueue64()->Process_All();

	GetLotteryManager()->Process();
	// ÀÎ´øÇÁ·Î¼¼½º
	GetIndunMgr()->Process();
	// PVPÀÎ´øÇÁ·Î¼¼½º
	GetPVPIndunMgr()->Process();


	GetMsgBoardManager()->Process();

	// ÓÃÓÚ´¦ÀíµØÍ¼³¬Ê±¼ì²é
	static float fMapAccTime = 0.f;
	fMapAccTime		+=	fElapsedTime;
	if (fMapAccTime > 0.5f)
	{
		GetMapManager()->Process();
#ifdef __ADD_WEDDING
		GetWeddingCHMgr()->Process();
#endif
		fMapAccTime	= 0.0f;
	}


	//	´¦Àí°Ù±¦Ïä£¬ÈÃÆä´Ómgmt»ñÈ¡ÐÅÏ¢
	CGambleManagerCH::Instance()->Process();

	//	ÉÌµêÏûºÄSSP
	CPetShopManager::Instance()->Process();

	// º¸¾ÈÅø °ËÁõ. °ËÁõµ¥ÀÌÅÍ ¸®·Îµå, º¸¾È¸ðµâ º¯°æ½ÃÁ¡ °Ë»ç / º¯°æ
	if(!GetSecurityMgr()->Update())
	{
		char szError[512] = {0,};
		sprintf(szError, "CLataleGameLogicThread::Update() -- if(!GetSecurityMgr()->Update()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    g_iSecurityMode = %d, g_szSecurityPath = %s \n", g_iSecurityMode, g_szSecurityPath);
		SC_ERROR(szError);
	}

	Synch();

	//#ifdef _DEBUG
	{
		static int x = 0,y = 0;
		static HANDLE g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		static DWORD dwLastTime_UpdateConsole = GetTickCount();
		if(1000 < (GetTickCount() - dwLastTime_UpdateConsole))
		{
			TCHAR szBuf[200];
			_stprintf(szBuf,"[%u] SC#=[%d] MS=[%c] OSPCash=[%c] Tm=[%.0f] LC=[%d] NC#=[%u] PQC=[%u]",
				GetTickCount(),GetSessionMgr2()->GetTotalConnection(),g_Connector2MS.IsConnected()?'O':'X',
				g_Connector2OSP.IsConnected()?'O':'X',
				g_fFPS_Tm,Cipher_GetMode(), GetSessionMgr2()->GetProfileData_NewCount(),GetPacketMsgQueue()->Size());

#ifdef _USE_BSERVER
			_stprintf(szBuf, "%s BS=[%c]", szBuf, g_Connector2BS.IsConnected()?'O':'X');
#endif
#ifdef __ADD_CHATROOM
			_stprintf(szBuf, "%s RS=[%c]", szBuf, g_Connector2RS.IsConnected()?'O':'X');
#endif
#ifdef __EVENT_LOG
			_stprintf(szBuf, "%s OSPEvent=[%c]", szBuf, GetOSPEventLogConnector()->IsConnected()?'O':'X');
#endif

			// 2007.07.23 dhpark ÀÎ´øÁ¤º¸ Ãß°¡
			// 2007.11.21 dhpark PVPÀÎ´øÁ¤º¸ Ãß°¡
			if(PEERTYPE_SERVER_IDS == g_iServerType) // ÀÎ´øÀÌ¸é
			{
				_stprintf(szBuf,"%s IND=[%d] ", szBuf, GetIndunMgr()->GetCount());
			}
			else if(PEERTYPE_SERVER_PS == g_iServerType) // PVPÀÎ´øÀÌ¸é
			{
				_stprintf(szBuf,"%s PVP=[%d] ", szBuf, GetPVPIndunMgr()->GetCount());
			}
			else
			{
				_stprintf(szBuf,"%s Tdb=[%.0f] ", szBuf, g_fFPS_Tdb);
			}

			if(x == 0 && y == 0)
			{
				Console_GetCursorPos(g_hConsole,x,y);
			}

			Console_Write(g_hConsole,x,y,szBuf);
			dwLastTime_UpdateConsole = GetTickCount();
		}

	}
	//#endif

	// ÀÜ¿© time slot¸¦ ½ÇÇàÁßÀÎ µ¿ÀÏÇÑ ¿ì¼±¼øÀ§¸¦ °¡Áø ¾²·¹µå¿¡°Ô ¾çº¸ÇÑ´Ù. ½ÇÇàÁßÀÎ µ¿ÀÏ ¿ì¼±¼øÀ§ ¾²·¹µå°¡ ¾øÀ¸¸é
	//   ¹Ù·Î ½ÇÇàµÈ´Ù.

	if (!g_bBusy)
	{
		Sleep(0);
	}

	return true;
}

void PacketFunctionCall(CLataleGameLogicThread* pThead, LPPACKET_PROC pPacketProc, CSessionContext* pSessionContext, CPacketMsg* pMsg);

bool CLataleGameLogicThread::ProcessMsg(CPacketMsg* pMsg)
{
	if(!pMsg)
		return false;
	//	±£´æÖ¸Õë
	g_pMsg = pMsg;

#ifdef _DEBUG
	static DWORD dwProcessed = 0;
	DebugPrint("CServerMainThread_MGMT::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
		pMsg->GetLength(),pMsg->GetKey(),pMsg->GetPacketID(),GetFPS());
#endif

// #define TEST_PACKET
#ifdef TEST_PACKET
	// ´ÓÎÄ¼þÖÐ¶ÁÈ¡ÏûÏ¢Êý¾Ý
	bool		bTest	= false;
	if (bTest)
	{
		pMsg		= TestReadPacket(pMsg);
		if (pMsg == NULL)
			pMsg	= g_pMsg;
	}
#endif

	CSessionContext* pSessionContext = NULL;
	g_pSessionContext = NULL;

	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(pMsg->GetPacketID());
	if(pPacketProc)
	{
////////////////////////////////////////////////////////////////////////////////////
//#ifdef XXX_STATISTICS

		DWORD dwPacketID = pMsg->GetPacketID();

		hmPacketStat::iterator pos = m_hmPacketStat.find(dwPacketID);
		if(pos == m_hmPacketStat.end())
		{
			m_hmPacketStat.insert(hmPacketStat::value_type(dwPacketID,1));
		}
		else
		{
			(*pos).second++;
		}

		static DWORD dwLastTime_PacketStat = GetTickCount();
		if(60000 < (GetTickCount() - dwLastTime_PacketStat))
		{
			hmPacketStat::iterator pos = m_hmPacketStat.begin();

			DebugPrint("------------------------------------------------\n");
			while(pos != m_hmPacketStat.end()) 
			{
				DebugPrint("[%u]=[%u] \n",(*pos).first,(*pos).second);

				++pos;
			}
			DebugPrint("------------------------------------------------\n");

			dwLastTime_PacketStat = GetTickCount();
		}

//#endif
////////////////////////////////////////////////////////////////////////////////////

		if(pMsg->GetSessionID() > 0)
		{
			pSessionContext = GetSessionMgr2()->Find(pMsg->GetSessionID());
			g_pSessionContext = pSessionContext;

			if(!pSessionContext)
			{
				if(pMsg->GetPacketID() == WORLD_SD_LEAVE)
				{
					// WORLD_SD_LEAVE½Ã¿¡´Â ÀÌ¹Ì Å¬¶óÀÌ¾ðÆ®¿ÍÀÇ ¿¬°áÀÌ Á¾·á(pSessionContext == NULL)µÇ¾úÀ» °¡´É¼ºÀÌ Å­.
					// °í·Î, º°µµÀÇ Ã³¸®ÄÉÇÔ.
				}
				else
				{
					return true;
				}
			}
		}		
		CmyAutoPtr<CSessionContext> apSessionContext(pSessionContext);

		PacketFunctionCall(this, pPacketProc, pSessionContext, pMsg);
	}
	return true;
}

void PacketFunctionCall(CLataleGameLogicThread* pThead, LPPACKET_PROC pPacketProc, CSessionContext* pSessionContext, CPacketMsg* pMsg)
{
	__try
	{
		pPacketProc(pThead,pSessionContext,pMsg);
	}
	__except(filter(GetExceptionCode(), GetExceptionInformation()))
	{	
	}
}

// ÁÖÀ§ Å¸ ¼­¹ö¿ÍÀÇ ¿¬µ¿ Ã³¸®
void CLataleGameLogicThread::Synch()
{
	// LataleGameLog 
	if(GetOSPLogConnector()->GetLoggingMode() & COSPLogConnector::LOGGING_MODE::TO_OSP)
	{
		GetOSPLogConnector()->CheckEvent(0);
	}


#ifdef _LOG_TEST
	GetOSPTestLogConnector()->Process();
#endif

#ifdef __EVENT_LOG
	if(GetOSPEventLogConnector()->GetLoggingMode() & COSPEventLogConnector::LOGGING_MODE::TO_OSP)
	{
		GetOSPEventLogConnector()->CheckEvent(0);
	}
#endif
	{
		static DWORD dwSendTimeForGameLog= GetTickCount();
		DWORD dwCurrentTime = GetTickCount();
		if(g_dwOSPLog_Period < (dwCurrentTime - dwSendTimeForGameLog))			// 10ºÐ¸¶´Ù Àü¼Û.  UINT_MAX ¾ðÀú¸®¿¡¼­ unsigned ÀÇ Æ¯¼ºÀ» »ì·Á °è»êµÊ.
		{
			// ·Î±×ÀÎ¼­¹ö¿¡¼­µµ ÀÓ½Ã·Î Ã³¸®µÇ¾îÀÖÀ½. Provider°¡ Áõ°¡ÇÏ¸é ±âÁöÆÀ°ú ´Ù½Ã È¸ÀÇÇØ¾ßÇÔ.
			if(g_iOSPMode == SITE_GAMEPOT)
			{
				// GamePotÀ¯ÀúÄ«¿îÆ®
				INT32 iProviderNo = 0; // ÀÓ½ÃÃ³¸®
				int iCurrentUsers = ::GetCurUserCount(iProviderNo);
				if(!CPCMain::Log_CurrentUsers(iProviderNo, iCurrentUsers))
				{
					// ÀçÁ¢¼Ó ½Ãµµ
					if(GetOSPLogConnector()->GetLoggingMode() & COSPLogConnector::LOGGING_MODE::TO_OSP)
						GetOSPLogConnector()->Connect((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
				}

				// @GamesÀ¯ÀúÄ«¿îÆ®
				iProviderNo = 10; // ÀÓ½ÃÃ³¸®
				iCurrentUsers = ::GetCurUserCount(iProviderNo);
				if(!CPCMain::Log_CurrentUsers(iProviderNo, iCurrentUsers))
				{
					// ÀçÁ¢¼Ó ½Ãµµ
					if(GetOSPLogConnector()->GetLoggingMode() & COSPLogConnector::LOGGING_MODE::TO_OSP)
						GetOSPLogConnector()->Connect((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
				}
			}
			else
			{
				int iCurrentUsers = ::GetCurUserCount();
				if(!CPCMain::Log_CurrentUsers(iCurrentUsers))
				{
					// ÀçÁ¢¼Ó ½Ãµµ
					if(GetOSPLogConnector()->GetLoggingMode() & COSPLogConnector::LOGGING_MODE::TO_OSP)
						GetOSPLogConnector()->Connect((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
				}
			}

			dwSendTimeForGameLog = GetTickCount();
		}
	}

	// MONSTER ¿¬µ¿ : MONSTER_G2M_STATUS Àü¼Û
	if(MONSTER_IS_CONNECT())
	{
		static DWORD dwLastTime_Monster = GetTickCount();

		if(g_dwMonsterUDP_Period < (GetTickCount() - dwLastTime_Monster))
		{
			int iCurrentUsers = ::GetCurUserCount();
			BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_ON,iCurrentUsers);

			dwLastTime_Monster = GetTickCount();
		}
	}

	static DWORD dwSendCurUsersTime = GetTickCount();

	// 5ÃÊ¸¶´Ù ÇÑ¹ø¾¿ ¼­¹ö µ¿Á¢¼ö Àü¼Û. ¶Ç´Â »õ·Î¿î Á¢¼Ó½Ã¸¶´Ù Àü¼Û
	if(5000 < (GetTickCount() - dwSendCurUsersTime))
	{
		if(g_Connector2MS.IsConnected()) 
		{
			UINT16 curUserCount = (UINT16)GetCurUserCount();
			UINT16 maxUserCount = g_dwMaxClientCounts;

			CPacketComposer packet(MGMT_GM_STATUS);
			packet << (UINT16)g_WorldID << (UINT16)g_ServerID;
			packet << curUserCount << maxUserCount;
			packet << g_fFPS_Tm << g_fFPS_Tdb;
			g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
		dwSendCurUsersTime = GetTickCount();
	}
}

int filter(unsigned int code, struct _EXCEPTION_POINTERS *ep)
{
	char szPath[255] = {0};

	char buf[255];
	GetModuleFileName(NULL, buf, sizeof(buf));
	char*		pTemp = strrchr(buf, '\\');
	if (pTemp == NULL)
	{
		memset(szPath, 0, sizeof(szPath));
		return EXCEPTION_CONTINUE_SEARCH;
	}
	*pTemp	= '\0';
	strncpy(szPath, buf, sizeof(szPath));
	szPath[sizeof(szPath)-1]	= '\0';
	
	sprintf(szPath, "%s\\Packet.txt", szPath);

	char szIp[255] = {0};
	memset(szIp, 0, sizeof(szIp));
	if (g_pSessionContext != NULL)
	{		
		sprintf(szIp, "%s : UserID:%d \n", g_pSessionContext->GetIP(), g_pSessionContext->GetUserID());
		szIp[sizeof(szIp) - 1] = '\0';
	}
	//g_pMsg->GetPacketID
	FILE *pFile = fopen(szPath, "a+");
	if (pFile != NULL)
	{	
		fwrite(szIp, 255, 1, pFile);
		
		if (g_pMsg != NULL)
		{
			DWORD dwPacketID = g_pMsg->GetPacketID();

			char szPacketID[128];
			memset(szPacketID, 0, sizeof(szPacketID));
			sprintf(szPacketID, "PacketID is:%d=\nLength:%d\n", dwPacketID, g_pMsg->GetLength());
			szPacketID[sizeof(szPacketID) - 1] = '\0';
			fwrite(szPacketID, 128, 1, pFile);

			fwrite(g_pMsg->GetPacketBuffer(), g_pMsg->GetLength(), 1, pFile);
		}		
		fclose(pFile);
	}	
	return EXCEPTION_CONTINUE_SEARCH;
}

CPacketMsg* TestReadPacket(CPacketMsg* pMsg)
{
	static CPacketMsg	msg;

	msg				= *pMsg;

	char szPath[255] = {0};

	char buf[255];
	GetModuleFileName(NULL, buf, sizeof(buf));
	char*		pTemp = strrchr(buf, '\\');
	if (pTemp == NULL)
	{
		memset(szPath, 0, sizeof(szPath));
		return EXCEPTION_CONTINUE_SEARCH;
	}
	*pTemp	= '\0';
	strncpy(szPath, buf, sizeof(szPath));
	szPath[sizeof(szPath)-1]	= '\0';
	
	sprintf(szPath, "%s\\Packet.txt", szPath);

	DWORD	dwPacketID			= 0;
	DWORD	dwLen				= 0;
	char	szIp[255]			= {0};
	char	szPacketID[128]		= {0};
	char	szMsg[MAX_PACKET_SIZE]	= {0};

	memset(szIp, 0, sizeof(szIp));
	memset(szPacketID, 0, sizeof(szPacketID));
	memset(szMsg, 0, sizeof(szMsg));

	//g_pMsg->GetPacketID
	FILE *pFile = fopen(szPath, "r");
	if (pFile == NULL)
		return NULL;

	if (0 != fseek(pFile, 0, SEEK_SET))
	{
		fclose(pFile);
		return NULL;
	}

	if (1 != fread(szIp, sizeof(szIp), 1, pFile))
	{
		fclose(pFile);
		return NULL;
	}

	if (1 != fread(szPacketID, sizeof(szPacketID), 1, pFile))
	{
		fclose(pFile);
		return NULL;
	}

	if (2 != ::sscanf(szPacketID, "PacketID is:%d=\nLength:%d\n", &dwPacketID, &dwLen))
	{
		fclose(pFile);
		return NULL;
	}
	
	if (dwLen == 0)
	{
		fclose(pFile);
		return NULL;
	}
	dwLen = min(dwLen, MAX_PACKET_SIZE);
	if (dwLen != fread(szMsg, dwLen, 1, pFile))
	{
		fclose(pFile);
		return NULL;
	}

	msg.Set(pMsg->GetSessionID(), (BYTE*)szMsg, (USHORT)dwLen, -1);
	msg.m_dwPacketID		= dwPacketID;

	fclose(pFile);
	return &msg;
}
