// ServerMainThread.h

#include "StdAfx.h"

#include "ServerMainThread.h"

#include "CPacketProcManager.h"
#include "SessionManager2.h"

#include "myAutoPtr.h"

#include "Timer.h"
#include "TimerQueue.h"

#include "CListenSocket.h"
#include "../Common/ServerStatisticsDefines.h"

CConnectorTS2MS	g_Connector2MS;
CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

#include "Util_Console.h"

extern TCHAR g_szIniFilePath[MAX_PATH];
extern TCHAR g_szRootPath[MAX_PATH];

extern SERVER_PORT g_ServerPort;
extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;

extern string g_sServerLocalIP;
extern string g_sServerPublicIP;

extern string g_sMS_IP;
extern SERVER_PORT g_usMS_Port;

//	MS 서버에 재접속를 시도하는 주기
DWORD g_dwRetryPeriod = 3000L;

float g_fFPS_Tm = 0.f;

// MONSTER 연동
#include "../MonsterAPI/MonsterAPI.h"

// 전역이벤트관리자
#include "GlobalEventManager.h"

/////////////////////////////////////////////////////////////////////////////
// Global Function

// for MonsterAPI
int GetCurUserCount()
{
	return GetSessionMgr2()->GetTotalConnection();
}

/////////////////////////////////////////////////////////////////////////////
// Constructor / Destructor


CServerMainThread::CServerMainThread(void)
{
}

CServerMainThread::~CServerMainThread(void)
{
}

bool CServerMainThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	// register packetProcs
	REGISTER_PACKET_PROC(TOOL_CS_LOGIN);
	REGISTER_PACKET_PROC(TOOL_CS_LOGIN2);
	REGISTER_PACKET_PROC(TOOL_CS_NOTICE);
	REGISTER_PACKET_PROC(TOOL_CS_KICKOUT);
	REGISTER_PACKET_PROC(TOOL_CS_WORLDLIST);
	REGISTER_PACKET_PROC(TOOL_CS_PCLISTBYACCOUNT);
	REGISTER_PACKET_PROC(TOOL_CS_PCLISTBYCHAR);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_PC_PERMISSION);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_PC_CHARNAME);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_USER_BLOCK);
	REGISTER_PACKET_PROC(TOOL_CS_ITEMLIST);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_PC);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_STORAGE_MONEY);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_CHARDELCOUNT);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_EXPANDSLOT);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_ITEM);
	REGISTER_PACKET_PROC(TOOL_CS_CREATE_ITEM);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_ITEM);
	REGISTER_PACKET_PROC(TOOL_CS_FINDUSER);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_PC_DEL);
	REGISTER_PACKET_PROC(TOOL_CS_SKILLLIST);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_SKILL);
	REGISTER_PACKET_PROC(TOOL_CS_CREATE_SKILL);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_SKILL);
	REGISTER_PACKET_PROC(TOOL_CS_QUESTLIST);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_QUEST);
	REGISTER_PACKET_PROC(TOOL_CS_CREATE_QUEST);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_QUEST);
	REGISTER_PACKET_PROC(TOOL_CS_MISSIONLIST);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_MISSION);
	REGISTER_PACKET_PROC(TOOL_CS_CREATE_MISSION);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_MISSION);
	REGISTER_PACKET_PROC(TOOL_CS_MAILLIST);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_MAIL);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_MAIL); //20071210 mijin

	REGISTER_PACKET_PROC(TOOL_CS_GIFTLIST);
	REGISTER_PACKET_PROC(TOOL_CS_EFFECTLIST);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_EFFECT);
	REGISTER_PACKET_PROC(TOOL_CS_TITLELIST);
	REGISTER_PACKET_PROC(TOOL_CS_CREATE_TITLE);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_TITLE);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_PC_TITLEID);
	REGISTER_PACKET_PROC(TOOL_CS_WAYPOINTLIST);	
	REGISTER_PACKET_PROC(TOOL_CS_WAYPOINTSAVE);
	REGISTER_PACKET_PROC(TOOL_CS_ACCOUNTLIST);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_ACCOUNT);
	REGISTER_PACKET_PROC(TOOL_CS_CREATE_ACCOUNT);
	REGISTER_PACKET_PROC(TOOL_CS_CASHSHOP);
	REGISTER_PACKET_PROC(TOOL_CS_GUILD);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_GUILD);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_GNAME);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_GSLOGAN);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_CROPID);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_REMAINTIME);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_NOURISHTIME);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_NOURISHSTARTTIME);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_HASTENSUMTIME);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_INDUNEVENTID);
	REGISTER_PACKET_PROC(TOOL_CS_GUILDMEMBERLIST);
	REGISTER_PACKET_PROC(TOOL_CS_DELETE_GUILDMEMBER);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILDMEMBER_GRADE);
	REGISTER_PACKET_PROC(TOOL_CS_UPDATE_GUILD_GTYPE);

	REGISTER_PACKET_PROC(TOOL_CS_LDT2DB_SELECT);
	REGISTER_PACKET_PROC(TOOL_CS_LDT2DB_DELETE);
	REGISTER_PACKET_PROC(TOOL_CS_LDT2DB_UPDATE);


	//20071113 mijin ability 추가
	REGISTER_PACKET_PROC(TOOL_CS_MIXINFO);
	REGISTER_PACKET_PROC(TOOL_CS_MIXINFO_UPDATE);

	REGISTER_PACKET_PROC(TOOL_CS_PVPINFO);
	REGISTER_PACKET_PROC(TOOL_CS_PVPINFO_UPDATE);

	//20071116 mijin event 추가
	REGISTER_PACKET_PROC(TOOL_CS_EVENTLIST);
	REGISTER_PACKET_PROC(TOOL_CS_EVENTCHECK);

	// 2008.03.24 dhpark GlobalEvent 추가
	REGISTER_PACKET_PROC(TOOL_CS_GLOBALEVENT_RESERVELIST);
	REGISTER_PACKET_PROC(TOOL_CS_GLOBALEVENT_APPLYLIST);
	REGISTER_PACKET_PROC(TOOL_CS_GLOBALEVENT_REALLIST);
	REGISTER_PACKET_PROC(TOOL_CS_GLOBALEVENT_RESERVE);
	REGISTER_PACKET_PROC(TOOL_CS_GLOBALEVENT_DELETE_RESERVE);
	REGISTER_PACKET_PROC(TOOL_CS_GLOBALEVENT_DELETE_APPLY);
	REGISTER_PACKET_PROC(TOOL_CS_GLOBALEVENT_DELETE_REAL);


	m_DBConfig.Init(g_szRootPath);

	bool bOK = m_AccountDB.DriverConnect(m_DBConfig.GetAccountDSN());
	if(!bOK) 
	{
		assert(false && "m_AccountDB.Connect() was failed.\n");
		return false;
	}
	printf("%s\n",m_DBConfig.GetConnectedDBInfo(0));

	for(int i=1; i<MAX_WORLDS+1; i++)
	{
		if(1 > m_DBConfig.GetLength_GameDSN(i)) continue;

		bOK = m_GameDB[i-1].DriverConnect(m_DBConfig.GetGameDSN(i));
		if(!bOK) 
		{
			assert(false && "m_GameDB.Connect() was failed.\n");
			return false;
		}
		printf("%s\n",m_DBConfig.GetConnectedDBInfo(i));
	}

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
	//}

	if(g_Connector2MS.Init())
	{
		g_Connector2MS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,PEERTYPE_SERVER_TS);
		g_Connector2MS.Connect((TCHAR*)g_sMS_IP.c_str(),g_usMS_Port);
	}

	return true;
}

bool CServerMainThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnCleanup(%d)\n",GetThreadID());

	if(MONSTER_IS_CONNECT())
	{
		BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_OFF,0);
		Sleep(100);

		Monster_Exit();
	}

	return true;
}

bool CServerMainThread::ProcessMsg(CPacketMsg* pMsg)
{
	if(!pMsg)
		return false;

#ifdef _DEBUG
	static DWORD dwProcessed = 0;
	DebugPrint("CServerMainThread_Tool::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
		pMsg->GetLength(),pMsg->GetKey(),pMsg->GetPacketID(),GetFPS());
#endif	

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

	return true;
}

bool CServerMainThread::Input(float fCurTime)
{
	if(!CThread_Base::Input(fCurTime))
		return false;

	USHORT usMsgEntryCount = (USHORT)GetPacketMsgQueue()->Size();
	if(usMsgEntryCount > 0)
	{
#ifdef _DEBUG
		DebugPrint("MsgQueue size=[%d]\n",usMsgEntryCount);
#endif		
		CPacketMsg* pMsg = NULL;
		if(GetPacketMsgQueue()->PopHead(&pMsg))
		{
			ProcessMsg(pMsg);
			GetPacketMsgQueue()->Free(pMsg);
		}
	}
	return true;
}

bool CServerMainThread::Update(float fCurTime)
{
	if(!CThread_Base::Update(fCurTime))
		return false;

	g_Connector2MS.CheckEvent(0);
	if(!g_Connector2MS.SendFromQueue())
	{
		static DWORD dwLastTime_MS= GetTickCount();

		if(dwLastTime_MS + g_dwRetryPeriod < GetTickCount())
		{
			if(!g_Connector2MS.Connect((TCHAR*)g_sMS_IP.c_str(),g_usMS_Port))
			{
				SC_ERROR("g_Connector2MS.Connect() failed.\n");
			}

			dwLastTime_MS = GetTickCount();
		}
	}

	g_fFPS_Tm = GetFPS();

	{
		static int x = 0,y = 0;
		static HANDLE g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		static DWORD dwLastTime_UpdateConsole = GetTickCount();
		if(1000 < (GetTickCount() - dwLastTime_UpdateConsole))
		{
			TCHAR szBuf[100];
			_stprintf(szBuf,"[%u] SessionCount=[%d] Tm=[%.0f] MQC=[%d]   ",
				GetTickCount(),GetSessionMgr2()->GetTotalConnection(),g_fFPS_Tm,GetPacketMsgQueue()->Size());

			if(x == 0 && y == 0)
			{
				Console_GetCursorPos(g_hConsole,x,y);
			}

			Console_Write(g_hConsole,x,y,szBuf);
			dwLastTime_UpdateConsole = GetTickCount();
		}

	}

	// MONSTER 연동 : MONSTER_G2M_STATUS 전송
	if(MONSTER_IS_CONNECT())
	{
		static DWORD dwLastTime_Monster = GetTickCount();

		if(dwLastTime_Monster + g_dwMonsterUDP_Period < GetTickCount())
		{
			int iCurrentUsers = ::GetCurUserCount();
			BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_ON,iCurrentUsers);

			dwLastTime_Monster = GetTickCount();
		}
	}

	//GetTimerQueue()->Process();

#ifdef __ADD_GLOBALEVENT
	// 2008.03.21 dhpark 전역이벤트관리
	if(g_Connector2MS.IsConnected()) // AS 서버가 살아있는지 체크
	{
		GetGlobalEventMgr()->Process();
	}
#endif

	return true;
}

