//ServerMaInThread.cpp

#include "StdAfx.h"
#include "ServerMainThread.h"

#include "Timer.h"
#include "ServerInfo.h"
#include "ServerManager.h"

#include "ServerStatisticsManager.h"
#include "../Common/MakeDSNString.h"

#include "myAutoPtr.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#include "Util_Console.h"

#include "CPacketProcManager.h"
CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

#include "GuildManager.h"
#include "GuildNameManager.h"
#include "IndunInManager.h"
#include "PVPInManager.h"
#include "PVPWaitManager.h"

#include "OnlineFriendManager.h"
#include "GambleManager.h"
#include "WeddingManager.h"

#ifdef _AS_SUPPORTED

	#include "ConnectorMS2AS.h"

	CConnectorMS2AS	g_ConnectorMS2AS;

	// AS 서버에 재접속를 시도하는 주기
	DWORD g_dwRetryPeriod = 3000L;

	extern SERVER_PORT g_ServerPort;
	extern SERVER_ID g_ServerID;
	extern WORLD_ID	g_WorldID;

	extern string g_sServerLocalIP;
	extern string g_sServerPublicIP;

	extern string g_sAS_IP;
	extern SERVER_PORT g_usAS_Port;

#endif

extern WORLD_ID g_WorldID;

// MONSTER 연동
#include "../MonsterAPI/MonsterAPI.h"

extern SERVER_PORT g_ServerPort;
extern TCHAR g_szRootPath[MAX_PATH];
extern TCHAR g_szIniFilePath[MAX_PATH];

int g_iConnectOption = 1;

float g_fFPS = 0.f;


// for MonsterAPI
int GetCurUserCount()
{
	return 0;
}

// iOption	== 0 : NO Connect
//			== 1 : Connect
int ConnectToGameServers(int iOption)
{
	// MServer가 가장 먼저 실행되는 경우에 적당.
	if(iOption == 0) return 0;

	// 기존 GameServer들이 정상 실행되고 있는데, 나중에 MServer가 실행되는 경우, 각 서버에 연결

	TCHAR szServerListFile[MAX_PATH];
	_tcscpy(szServerListFile,g_szRootPath);
	_tcscat(szServerListFile,"ServerList2.ini");

	FILE* pStream = _tfopen(szServerListFile,"r+");
	if(pStream == NULL) 
		return -1;

	TCHAR szLine[512] = {0,};

	DECLARE_VAR(TCHAR,szTemp,100);
	TCHAR* pstr = NULL;

	while(NULL != _fgetts(szLine,512,pStream))
	{
		if(szLine[0] == ';' || szLine[0] == '#' || szLine[0] == '\n')
			continue;

		SERVER_INFO serverInfo = {0,};

		// WID,SID,IP,PORT
		pstr = strtok(szLine,",\n");		// wid
		if(!pstr) continue;
		serverInfo.worldID = (UINT16)_ttoi(pstr);

		pstr = strtok(NULL,",\n");			// sid
		if(!pstr) continue;
		serverInfo.serverID = (UINT16)_ttoi(pstr);

		pstr = strtok(NULL,",\n");			// localIP
		if(!pstr) continue;
		_tcscpy(serverInfo.localIP,pstr);

		pstr = strtok(NULL,",\n");			// publicIP
		if(!pstr) continue;
		_tcscpy(serverInfo.publicIP,pstr);

		pstr = strtok(NULL,",\n");			// port
		if(!pstr) continue;
		serverInfo.port = (UINT16)_ttoi(pstr);

		pstr = strtok(NULL,",\n");			// ServerType : LS,LBS,GS
		if(!pstr) continue;
		if(_tcscmp(pstr,"LS") == 0)
		{
			serverInfo.serverType = PEERTYPE_SERVER_LS;
			_stprintf(serverInfo.name,"LS_%02d",serverInfo.serverID);
		}
		else if(_tcscmp(pstr,"LBS") == 0)
		{
			serverInfo.serverType = PEERTYPE_SERVER_LBS;
			_stprintf(serverInfo.name,"LBS_%02d",serverInfo.serverID);
		}
		else
		{
			serverInfo.serverType = PEERTYPE_SERVER_GS;
			_stprintf(serverInfo.name,"CH_%02d",serverInfo.serverID % 100);			// CH_109 ==> CH_09
		}

		serverInfo.maxUsers = 0;
		serverInfo.curUsers = 0;

		serverInfo.optionFlags = 0;


		//MServer --> LS/LBS/GS
		//{
			GetServerManager()->Register(serverInfo.serverID,serverInfo,NULL);
		//}

		DebugPrint(">>> ConnectToGameServers() : [W%03dS%03d] IP=[%s(%s):%d] Name=[%s]\n",
			serverInfo.worldID,serverInfo.serverID,serverInfo.localIP,serverInfo.publicIP,serverInfo.port,serverInfo.name);

	}

	fclose(pStream);

	GetServerManager()->DumpServerInfo();
	GetServerManager()->ConnectToServers();

	return 0;
}

CServerMainThread::CServerMainThread(void)
{
}

CServerMainThread::~CServerMainThread(void)
{
}

bool CServerMainThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnStartup(%d)\n",GetThreadID());
//	GetStartLogFile().WriteString("CServerMainThread::OnStartup()\n",true);

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	// register packetProcs
	//REGISTER_PACKET_PROC(MGMT_XX_ROUTE_MSG);
	REGISTER_PACKET_PROC(MGMT_XX_REFRESH_SERVERINFO);

	REGISTER_PACKET_PROC(GM_REGISTER_SERVER);
	//REGISTER_PACKET_PROC(GM_ONLINE_USER_INFO);

	REGISTER_PACKET_PROC(USER_GM_IN);
	REGISTER_PACKET_PROC(USER_GM_MOVE);
	REGISTER_PACKET_PROC(USER_GM_OUT);
	//REGISTER_PACKET_PROC(USER_GM_UPDATE);
	REGISTER_PACKET_PROC(USER_GM_REGISTER);
	REGISTER_PACKET_PROC(USER_GM_FIND);

	REGISTER_PACKET_PROC(USER_GM_UPDATE_LEVELUP);
	REGISTER_PACKET_PROC(USER_GM_UPDATE_PORTAL);
	REGISTER_PACKET_PROC(USER_GM_UPDATE_WORLDENTER);

	REGISTER_PACKET_PROC(MGMT_GM_GETSERVERINFOS);
	REGISTER_PACKET_PROC(MGMT_GM_CHANNELSTATUS);
	REGISTER_PACKET_PROC(GM_WORLDSTATUS);

	REGISTER_PACKET_PROC(MGMT_GM_BOOKING);
	REGISTER_PACKET_PROC(MGMT_GM_BOOKING_RES);

	REGISTER_PACKET_PROC(MGMT_GM_STATUS);

	REGISTER_PACKET_PROC(FRIEND_GM_REFRESH_STATUS_REQ);
	REGISTER_PACKET_PROC(GM_CHAT_MSG_ROUTE);
	//	좔莖，2008－8－18 侊價츰 
	REGISTER_PACKET_PROC(GM_CHAT_MSG_ROUTE_MONEY);
	REGISTER_PACKET_PROC(GM_CHAT_MSG_PCINFO);
	REGISTER_PACKET_PROC(GM_CHAT_MSG_ROUTE_REPLY_TO_SENDER);

	// {{{ add by zjp 2008-08-28
	REGISTER_PACKET_PROC(GM_CASHSHOP_ASK_BUY);
	REGISTER_PACKET_PROC(GM_CASHSHOP_ASK_BUY_RECV);
	// }}} add by zjp 2008-08-28
	// {{{ add by zjp 2008-10-23
	REGISTER_PACKET_PROC(GM_NOTICE);
	// }}} end by zjp 2008-10-23


	REGISTER_PACKET_PROC(GM_FORCE_OFFLINE);
	REGISTER_PACKET_PROC(GM_SERVER_STATISTICS_INFO);

//	REGISTER_PACKET_PROC(TOOL_TM_NOTICE);
	//REGISTER_PACKET_PROC(TOOL_TM_OFFLINE);
//	REGISTER_PACKET_PROC(TOOL_TM_KICKOUT);
	REGISTER_PACKET_PROC(TOOL_GM_KICKOUT);
//	REGISTER_PACKET_PROC(TOOL_TM_FINDUSER);
	REGISTER_PACKET_PROC(TOOL_GM_FINDUSER);
	REGISTER_PACKET_PROC(TOOL_GM_CASHSHOP);
	// MailBox
	REGISTER_PACKET_PROC(GM_MAILBOX_NEWMAIL);

	// Command
	REGISTER_PACKET_PROC(GM_COMMAND_CHEAT_WHERE);
	REGISTER_PACKET_PROC(GM_COMMAND_CHEAT_WHERE_REQ);

	// Guild
	REGISTER_PACKET_PROC(GUILD_GM_GUILD_COMMON);
	REGISTER_PACKET_PROC(GUILD_GM_MEMBERLIST);
	REGISTER_PACKET_PROC(GUILD_GM_RESERVENAME);
	REGISTER_PACKET_PROC(GUILD_GM_CREATE);
	REGISTER_PACKET_PROC(GUILD_GM_DESTROY);
	REGISTER_PACKET_PROC(GUILD_GM_UPDATE_SLOGAN);
	REGISTER_PACKET_PROC(GUILD_GM_REQUEST);
	REGISTER_PACKET_PROC(GUILD_GM_JOIN);
	REGISTER_PACKET_PROC(GUILD_GM_SECEDE);
	REGISTER_PACKET_PROC(GUILD_GM_EXPEL);
	REGISTER_PACKET_PROC(GUILD_GM_CHANGEGRADE);
	REGISTER_PACKET_PROC(GUILD_GM_CHANGEMASTER);
	REGISTER_PACKET_PROC(GUILD_GM_CHECKPLANT);
	REGISTER_PACKET_PROC(GUILD_GM_PLANT);
	REGISTER_PACKET_PROC(GUILD_GM_GRUB);
	REGISTER_PACKET_PROC(GUILD_GM_CHECKNOURISH);
	REGISTER_PACKET_PROC(GUILD_GM_NOURISH);
	REGISTER_PACKET_PROC(GUILD_GM_CHECKRANKUP);
	REGISTER_PACKET_PROC(GUILD_GM_RANKUP);
	REGISTER_PACKET_PROC(GUILD_GM_GPOINT);
	REGISTER_PACKET_PROC(GUILD_GM_CHANGEMARK);

	REGISTER_PACKET_PROC(CHANNEL_GM_IN);
	REGISTER_PACKET_PROC(CHANNEL_GM_OUT);

	REGISTER_PACKET_PROC(NOTI_GM_FRIEND_REGISTER_LIST);
	REGISTER_PACKET_PROC(NOTI_GM_FRIEND_UNREGISTER_LIST);
	REGISTER_PACKET_PROC(NOTI_GM_FRIEND_ADD);
	REGISTER_PACKET_PROC(NOTI_GM_FRIEND_DELETE);

	// friend
	REGISTER_PACKET_PROC(FRIEND_GM_ADD);
	REGISTER_PACKET_PROC(FRIEND_GM_ADD_RECV);
	REGISTER_PACKET_PROC(FRIEND_GM_ACCEPT);
	//REGISTER_PACKET_PROC(FRIEND_GM_ACCEPT_RECV);

	// Indun
	REGISTER_PACKET_PROC(INDUN_GM_IN);
	REGISTER_PACKET_PROC(INDUN_GM_RESERVE);
	REGISTER_PACKET_PROC(INDUN_GM_DESTROY);
	REGISTER_PACKET_PROC(INDUN_GM_INIT);
	REGISTER_PACKET_PROC(INDUN_GM_INIT_RECV);

	REGISTER_PACKET_PROC(FDS_GM_QUERYSTATE);

	// Team
	REGISTER_PACKET_PROC(TEAM_GM_REQUEST);
	REGISTER_PACKET_PROC(TEAM_GM_REQUEST_RECV);
	REGISTER_PACKET_PROC(TEAM_GM_JOIN);
	REGISTER_PACKET_PROC(TEAM_GM_SECEDE);
	REGISTER_PACKET_PROC(TEAM_GM_EXPEL);
	REGISTER_PACKET_PROC(TEAM_GM_CHANGECAPTAIN);
	REGISTER_PACKET_PROC(TEAM_GM_CHANGELOOTINGRULE);
	REGISTER_PACKET_PROC(TEAM_GM_REGISTER);
	REGISTER_PACKET_PROC(INDUNIN_GM_REGISTER);
	REGISTER_PACKET_PROC(PVPIN_GM_REGISTER);

	// 월드진입시 정보전달
	REGISTER_PACKET_PROC(WORLD_GM_ENTER);

	// PVP
	REGISTER_PACKET_PROC(PVP_GM_REGIST);
	REGISTER_PACKET_PROC(PVP_GM_CANCEL);
	REGISTER_PACKET_PROC(PVP_GM_RESERVE);
	REGISTER_PACKET_PROC(PVP_GM_DESTROY);

	// Chat Room
	REGISTER_PACKET_PROC(CHATROOM_GM_CREATE);
	REGISTER_PACKET_PROC(CHATROOM_GM_RESERVE);
	REGISTER_PACKET_PROC(CHATROOM_GM_JOIN);
	REGISTER_PACKET_PROC(CHATROOM_GM_OTHERPC_INFO_REQ);
	REGISTER_PACKET_PROC(CHATROOM_GM_OTHERPC_INFO_ANS);
	REGISTER_PACKET_PROC(CHATROOM_GM_INVITE_REQ);
	REGISTER_PACKET_PROC(CHATROOM_GM_INVITE_CHECK);
	REGISTER_PACKET_PROC(CHATROOM_GM_INVITE_ANS);

	REGISTER_PACKET_PROC(TOOL_GM_GLOBALEVENT_REALLIST);
	REGISTER_PACKET_PROC(TOOL_GM_GLOBALEVENT_DELETE_REAL);

	//Auction
	REGISTER_PACKET_PROC(AUCTION_GM_BIDDEL);
	REGISTER_PACKET_PROC(AUCTION_GM_BID);
	REGISTER_PACKET_PROC(AUCTION_GM_FINISH);
	REGISTER_PACKET_PROC(AUCTION_GM_FINISH_SELL);

	//	2008－9－3 겟괜芎溝固，侊價츰
	REGISTER_PACKET_PROC(GM_GAMBLE_STATUS);
	REGISTER_PACKET_PROC(GM_GAMBLE_BUY);
	REGISTER_PACKET_PROC(GM_GAMBLE_STATUS_UPDATE);
	REGISTER_PACKET_PROC(GM_GAMBLE_UN_BUY);
	REGISTER_PACKET_PROC(GM_GAMBLE_BROADCAST_GETTED_ITEM);
	REGISTER_PACKET_PROC(GM_CLOSE_PET_SHOP);
	REGISTER_PACKET_PROC(GM_PET_USE_SSP);
	REGISTER_PACKET_PROC(GM_PET_ADD_SSP);
	REGISTER_PACKET_PROC(GM_PET_SHOUT);
	REGISTER_PACKET_PROC(GM_PET_SHOP_CLOSED);
#ifdef __ADD_WEDDING
	REGISTER_PACKET_PROC(GM_MARRIAGE_BROADCAST);
	REGISTER_PACKET_PROC(GM_DIVORCE_BROADCAST);

	//	2008-12-15 Wedding，聾쉭틱
	REGISTER_PACKET_PROC(WEDDING_GM_INITIAL);
#endif

	//Wedding
	REGISTER_PACKET_PROC(WEDDING_GM_REQUEST);
	REGISTER_PACKET_PROC(WEDDING_GM_REQUEST_RECV);
	REGISTER_PACKET_PROC(WEDDING_GM_RESPONSE);
	REGISTER_PACKET_PROC(WEDDING_GM_RESPONSE_RECV);
	REGISTER_PACKET_PROC(WEDDING_GM_UPDATEMEMBER);
	REGISTER_PACKET_PROC(WEDDING_GM_PARTING);
	REGISTER_PACKET_PROC(WEDDING_GM_PARTLOGIN);
	REGISTER_PACKET_PROC(WEDDING_GM_UPDATE_LPM);

#ifdef _AS_SUPPORTED
	if(g_ConnectorMS2AS.Init())
	{
		g_ConnectorMS2AS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,PEERTYPE_SERVER_MS);
		if(!g_ConnectorMS2AS.Connect((TCHAR*)g_sAS_IP.c_str(),g_usAS_Port))
		{
			MessageBox(NULL,"g_ConnectorMS2AS.Connect() failed.","ERROR",MB_OK);
			return false;
		}
	}
#endif

#ifdef __ADD_GUILD
	// 2007.04.13 dhpark MS에 DB모듈추가
	CMakeDSNString sDSN;
	sDSN.LoadConfigure(g_szRootPath);
	bool bOK = m_AccountDB.DriverConnect(sDSN.GetAccountDSN());
	if(!bOK) 
	{
		assert(false && "m_AccountDB.Connect() was failed.\n");
		return false;
	}

	bOK = m_GameDB.DriverConnect(sDSN.GetGameDSN());
	if(!bOK) 
	{
		assert(false && "m_GameDB.Connect() was failed.\n");
		return false;
	}

	// 2007.04.13 dhpark 길드정보로딩
	printf("\t GUILD DBData loading...");
	DBGUILD stDBGuild;
	memset(&stDBGuild, 0, sizeof(DBGUILD));
	if(!m_GameDB.GetGuildList(&stDBGuild))
	{
		printf(" GetGuildList() Failed!!! \n");
		assert(false && "m_GameDB.GetGuildList() was failed.\n");
		return false;
	}

	CGuild* pGuild = NULL;
	while(m_GameDB.GetData())
	{
		pGuild = new CGuild;
		pGuild->SetDBGuild(&stDBGuild);
		GetGuildMgr()->Add(pGuild->GetGNum(), pGuild);
	}

	// 길드멤버정보 로딩
	for(STL_GuildList_i it = GetGuildMgr()->GetGuildList()->begin(); it != GetGuildMgr()->GetGuildList()->end(); ++it)
	{
		pGuild = (*it).second;
		if(pGuild)
		{
			GUILD_MEMBER stGuildMember;
			memset(&stGuildMember, 0, sizeof(GUILD_MEMBER));
			if(!m_GameDB.GetGuildMemberList(pGuild->GetGNum(), &stGuildMember))
			{
				printf(" GetGuildMemberList() Failed!!! \n");
				assert(false && "m_GameDB.GetGuildMemberList() was failed.\n");
				return false;
			}

			GUILD_MEMBER* pGuildMember = NULL;
			while(m_GameDB.GetData())
			{
				pGuildMember = new GUILD_MEMBER;
				memcpy(pGuildMember, &stGuildMember, sizeof(GUILD_MEMBER));
				pGuild->GetGuildMemberMgr()->Add(pGuildMember->iCharID, pGuildMember);
			}
		}
	}

	printf(" OK!!! \n");

	//	륩蛟포폘땡，놓迦뺏겟괜芎
	CGambleManager::Instance()->InitialGamble();

#ifdef __ADD_WEDDING
	// {{{ add by zjp 2008-12-09
	printf("\t WEDDING DBData loading...");
	DBWEDDING stDBWedding;
	memset(&stDBWedding, 0, sizeof(DBWEDDING));
	if(!m_GameDB.GetWeddingList(&stDBWedding))
	{
		printf(" GetWeddingList() Failed!!! \n");
		assert(false && "m_GameDB.GetWeddingList() was failed.\n");
		return false;
	}

	CWedding* pWedding = NULL;
	while(m_GameDB.GetData())
	{
		pWedding = new CWedding;
		pWedding->SetWedding(&stDBWedding);
		GetWeddingMgr()->Add(pWedding->GetWeddingID(), pWedding);
	}

	printf(" OK!!! \n");
	// }}} add by zjp 2008-12-09
#endif // __ADD_WEDDING

#endif

	// MONSTER 와의 연동 설정
	//{
		Monster_LoadConfig(g_szIniFilePath);

		if(MONSTER_IS_CONNECT())
		{
			if(!MONSTER_INIT())
			{
				SC_ASSERT("!Monster_Init()");
				return false;
			}

			BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_ON,0);
		}

		// 각 서버에 register 요청 패킷 전송
		//{
			::ConnectToGameServers(g_iConnectOption);
		//}

	//}

	return true;
}

bool CServerMainThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnCleanup(%d)\n",GetThreadID());
//	GetStartLogFile().WriteString("CServerMainThread::OnCleanup()\n",true);

#ifdef _AS_SUPPORTED
	g_ConnectorMS2AS.Exit();
#endif

	if(MONSTER_IS_CONNECT())
	{
		BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_OFF,0);
		Sleep(100);

		Monster_Exit();
	}

//#ifdef XXX_STATISTICS
	m_hmPacketStat.clear();
//#endif


	return true;
}

bool CServerMainThread::Input(float fCurTime)
{
	CThread_Base::Input(fCurTime);

	USHORT usMsgEntryCount = (USHORT)GetPacketMsgQueue()->Size();
	if(usMsgEntryCount > 0)
	{
//#ifdef _DEBUG
//		DebugPrint("MsgQueue size=[%d]\n",usMsgEntryCount);
//#endif		
		CPacketMsg* pMsg = NULL;
		if(GetPacketMsgQueue()->PopHead(&pMsg))
		{
			ProcessMsg(pMsg);

			GetPacketMsgQueue()->Free(pMsg);
		}

		GetServerStatisticsManager()->MsgQueueInfo_SetMsgEntryCount(usMsgEntryCount);
	}

	return true;
}

bool CServerMainThread::Update(float fCurTime)
{
	CThread_Base::Update(fCurTime);

	//GetSessionMgr2()->CheckZombieConnection();

	// Why? LS/LBS/GS::Connector --> MS::IOCP
	//GetServerManager()->Process(fCurTime);

	int iServerID = GetServerManager()->CheckDisconnectedServer();
	if(iServerID > 0)
	{
		CPacketComposer packet(USER_MA_DEADSERVER);
		packet << (UINT16) iServerID;
		g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}

	//GetOnlineUserLIstManager()->Process();
	GetOnlineUserListManager()->CheckTimeoutConnection();

	// 2007.04.17 dhpark 길드명예약후 시간초과하면 삭제함. 대략 1분으로 설정. 컨피그에 추가 귀찮음.
	GetGuildNameMgr()->CheckTimeout();

	// 2007.05.22 dhpark 인던입장예약후 시간초과하면 삭제함.
	GetIndunInMgr()->CheckTimeout();

	// 2007.06.05 dhpark 길드 프로세스(묘목성장기능)
	GetGuildMgr()->Process(this);

	// 2007.11.22 dhpark 인던입장예약후 시간초과하면 삭제함.
	GetPVPInMgr()->CheckTimeout();

	// 2007.11.22 dhpark PVP대기자관리자 프로세스(매칭)
	GetPVPWaitMgr()->Process();

	//	2008－9－3쇱꿴角뤠矜狼岬劤겟괜芎,侊價츰
	CGambleManager::Instance()->Process();
#ifdef _AS_SUPPORTED
	g_ConnectorMS2AS.CheckEvent(0);
	if(!g_ConnectorMS2AS.SendFromQueue())
	{
		static DWORD dwLastTime_MS= GetTickCount();

		if(dwLastTime_MS + g_dwRetryPeriod < GetTickCount())
		{
			if(!g_ConnectorMS2AS.Connect((TCHAR*)g_sAS_IP.c_str(),g_usAS_Port))
			{
				SC_ERROR("g_ConnectorMS2AS.Connect() failed.\n");
			}

			dwLastTime_MS = GetTickCount();
		}
	}

#endif

	// MONSTER 연동 : MONSTER_G2M_STATUS 전송
	if(MONSTER_IS_CONNECT())
	{
		static DWORD dwLastTime_Monster = GetTickCount();

		if(dwLastTime_Monster + g_dwMonsterUDP_Period < GetTickCount())
		{
			int iCurrentUsers = GetCurUserCount();
			BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_ON,iCurrentUsers);

			dwLastTime_Monster = GetTickCount();
		}
	}


	//#ifdef _DEBUG

	// console 화면에 서버들의 접속 정보를 출력함
	{
		static int x = 0,y = 0;
		static HANDLE g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		static DWORD dwLastTime_UpdateConsole = GetTickCount();
		if(1000 < (GetTickCount() - dwLastTime_UpdateConsole))
		{
			TCHAR szBuf[100];
			_stprintf(szBuf,"[%u] SessionCount=[%d]",GetTickCount(),GetSessionMgr2()->GetTotalConnection());

			if(x == 0 && y == 0)
			{
				Console_GetCursorPos(g_hConsole,x,y);
			}
			
			Console_Write(g_hConsole,x,y,szBuf);

			Console_Clear(g_hConsole,x,y+1);
			GetServerManager()->PrintServerInformation(g_hConsole,0,y+1);

			dwLastTime_UpdateConsole = GetTickCount();
		}

	}
	//#endif

//#ifdef _DEBUG
////////////////////////////////////////////////////////////////////////
//// for testing
//
//	static DWORD dwTest2 = GetTickCount();
//	if(10000 < (GetTickCount() - dwTest2))
//	{
//		GetOnlineFriendManager()->Dump();
//
//		dwTest2 = GetTickCount();
//	}
////////////////////////////////////////////////////////////////////////
//#endif

	return true;
}

bool CServerMainThread::ProcessMsg(CPacketMsg* pMsg)
{
	if(!pMsg)
		return false;
//
//#ifdef _DEBUG
//	static DWORD dwProcessed = 0;
//	DebugPrint("CServerMainThread_MGMT::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
//		pMsg->GetLength(),pMsg->GetKey(),pMsg->GetPacketID(),GetFPS());
//#endif	

	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(pMsg->GetPacketID());
	if(pPacketProc)
	{
		CSessionContext* pSessionContext = GetSessionMgr2()->Find(pMsg->GetSessionID());
		if(!pSessionContext)
		{
			if(pMsg->GetPacketID() != O2G_OSP_PACKET && pMsg->GetPacketID() != WORLD_SS_LEAVE)
				return false;
		}

		CmyAutoPtr<CSessionContext> apSessionContext(pSessionContext);
		pPacketProc(this,pSessionContext,pMsg);
	}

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

	return true;
}

void CServerMainThread::BroadCast4GuildMsg(CGuild* pGuild, UINT8 byGuildMsgType, GUILD_COMMON* pGuildCommon)
{
	GUILD_MEMBER* pGuildMember4Send = NULL;
	for(STL_GuildMemberList_i it = pGuild->GetGuildMemberList()->begin(); it != pGuild->GetGuildMemberList()->end(); ++it)
	{
		pGuildMember4Send = (*it).second;
		if(pGuildMember4Send)
		{
			// 오프라인인 멤버검사
			if(0 >= pGuildMember4Send->wServerID) continue;

			CPacketComposer packet(GUILD_MG_MSG_GUILD);
			packet << pGuildMember4Send->iCharID;
			packet << byGuildMsgType;
			packet.PushBack(pGuildCommon, sizeof(GUILD_COMMON));
			
			// *** 미결 : 성능을 위해서 개선필요함. 지금은 시간없음. ㅠㅠ
			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pGuildMember4Send->wServerID);
			if(pServerInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
	}
}

void CServerMainThread::BroadCast4MemberMsg(CGuild* pGuild, UINT8 byMemberMsgType, GUILD_MEMBER* pGuildMember)
{
	GUILD_MEMBER* pGuildMember4Send = NULL;
	for(STL_GuildMemberList_i it = pGuild->GetGuildMemberList()->begin(); it != pGuild->GetGuildMemberList()->end(); ++it)
	{
		pGuildMember4Send = (*it).second;
		if(pGuildMember4Send)
		{
			// 오프라인인 멤버검사
			if(0 >= pGuildMember4Send->wServerID) continue;

			CPacketComposer packet(GUILD_MG_MSG_MEMBER);
			packet << pGuildMember4Send->iCharID;
			packet << byMemberMsgType;
			packet.PushBack(pGuildMember, sizeof(GUILD_MEMBER));
			
			// *** 미결 : 성능을 위해서 개선필요함. 지금은 시간없음. ㅠㅠ
			CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pGuildMember4Send->wServerID);
			if(pServerInfo)
			{
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
	}
}

void CServerMainThread::SendPacket2Server(UINT16 wServerID, CPacketComposer& packet)
{
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wServerID);
	if(pServerInfo)
	{
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
