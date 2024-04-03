// ServerMainThread.h

#include "StdAfx.h"
#include <time.h>
#include <stdlib.h>

#include "ServerMainThread.h"

#include "Util.h"
#include "Timer.h"

#include "CPacketProcManager.h"
#include "SessionContext.h"
#include "SessionManager2.h"
#include "myAutoPtr.h"

#include "TimerQueue.h"

#include "CListenSocket.h"

CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

extern TCHAR g_szIniFilePath[MAX_PATH];
extern TCHAR g_szRootPath[MAX_PATH];

extern SERVER_PORT g_ServerPort;
extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;

extern string g_sServerLocalIP;
extern string g_sServerPublicIP;

#include "packetID4GM.h"

#include "Util_Console.h"

// MONSTER 연동
#include "../MonsterAPI/MonsterAPI.h"


float g_fFPS_Tm = 0.f;
float g_fFPS_Tdb = 0.f;

/////////////////////////////////////////////////////////////////////////////
// Global Function


// AS 재시작후 60초 동안 LS부터의 유저 인증(로긴) 불허함
//{

	VOID CALLBACK TimerRoutine_RecvWorldStatus(PVOID lpParam, BOOL /*TimerOrWaitFired*/);

#ifdef _DEBUG
	DWORD g_dwSytemStartCounter = 6000;			// 6초
#else
	DWORD g_dwSytemStartCounter = 60000;		// 1분
#endif

	bool g_bSystemReady = false;

//}


// test 

//#define  _TEST_ON

#ifdef _TEST_ON

	extern int FCM_Callback(const char* pszUserID, const char* pszRoleID,int iMinutes);


	CCallbackTimer		g_CallbackTimer;
	TIMERQUEUE_PARAM	g_TQParam;

	VOID CALLBACK TimerRoutine_OnTest(PVOID lpParam, BOOL /*TimerOrWaitFired*/)
	{
		PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
		if(!pTQParam )
		{
			SC_ERROR("TimerRoutine_OnTest() was called.\n");
			assert(false && "pTQParam == NULL");
			return;
		}

		static int s_iMinutes = 0;
		static bool s_bDo = false;
		if(s_bDo)
		{
			s_iMinutes += 10;

			int iReturn = FCM_Callback("hoshim","2",s_iMinutes);

			DebugPrint("TimerRoutine_OnTest() : data=[%d] iReturn=[%d]\n",pTQParam->pData,iReturn);
		}
	}

	bool OnTest_Init()
	{
		if(!g_CallbackTimer.Create()) 
		{
			return false;
		}

		if(!g_CallbackTimer.Start((WAITORTIMERCALLBACK)TimerRoutine_OnTest,&g_TQParam,10000,10000))			// 10초마다 call
		{
			return false;
		}

		return true;
	}

	void OnTest_Exit()
	{
		g_CallbackTimer.Cancel();
		CloseHandle(g_TQParam.hDoneEvent);
	}
#endif


/////////////////////////////////////////////////////////////////////////////
// Constructor / Destructor

CServerMainThread::CServerMainThread(void)
{
}

CServerMainThread::~CServerMainThread(void)
{
}

/////////////////////////////////////////////////////////////////////////////
// Packet Handler

// for MonsterAPI
int GetCurUserCount()
{
	return 0;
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
	//{
		REGISTER_PACKET_PROC(GM_REGISTER_SERVER);
		REGISTER_PACKET_PROC(GM_WORLDSTATUS);
		REGISTER_PACKET_PROC(MGMT_GM_CHANNELSTATUS);
		REGISTER_PACKET_PROC(MGMT_GM_STATUS);

		REGISTER_PACKET_PROC(MGMT_GM_BOOKING);
		REGISTER_PACKET_PROC(MGMT_GM_BOOKING_RES);

		// 2007.03.13 dhpark 유저인증 시작
		REGISTER_PACKET_PROC(USER_GA_IN);
		REGISTER_PACKET_PROC(USER_GA_MOVE);
		REGISTER_PACKET_PROC(USER_GA_OUT);
		REGISTER_PACKET_PROC(USER_GA_FIND);
		REGISTER_PACKET_PROC(USER_GA_REGISTER);

		REGISTER_PACKET_PROC(USER_MA_IN);
		REGISTER_PACKET_PROC(USER_MA_MOVE);
		REGISTER_PACKET_PROC(USER_MA_OUT);
		REGISTER_PACKET_PROC(USER_MA_FIND);
		REGISTER_PACKET_PROC(USER_MA_DEADSERVER);

		// ToolServer
		REGISTER_PACKET_PROC(TOOL_TA_NOTICE);
		REGISTER_PACKET_PROC(TOOL_TA_KICKOUT);
		REGISTER_PACKET_PROC(TOOL_GA_KICKOUT);
		REGISTER_PACKET_PROC(TOOL_MA_KICKOUT);
		REGISTER_PACKET_PROC(TOOL_TA_FINDUSER);
		REGISTER_PACKET_PROC(TOOL_GA_FINDUSER);
		REGISTER_PACKET_PROC(TOOL_MA_FINDUSER);
		REGISTER_PACKET_PROC(TOOL_TA_CASHSHOP); // TOOL -> AS
		REGISTER_PACKET_PROC(TOOL_MA_CASHSHOP); // MS -> AS
		REGISTER_PACKET_PROC(TOOL_TA_GLOBALEVENT_START);
		REGISTER_PACKET_PROC(TOOL_TA_GLOBALEVENT_END);
		REGISTER_PACKET_PROC(TOOL_TA_GLOBALEVENT_RESETAPPLYEVENT);
		REGISTER_PACKET_PROC(TOOL_TA_GLOBALEVENT_REALLIST);
		REGISTER_PACKET_PROC(TOOL_MA_GLOBALEVENT_REALLIST);
		REGISTER_PACKET_PROC(TOOL_TA_GLOBALEVENT_DELETE_APPLY);
		REGISTER_PACKET_PROC(TOOL_TA_GLOBALEVENT_DELETE_REAL);
		REGISTER_PACKET_PROC(TOOL_MA_GLOBALEVENT_DELETE_REAL);

		REGISTER_PACKET_PROC(FDS_MA_QUERYSTATE);

		REGISTER_PACKET_PROC(CHANNEL_MA_IN);
		REGISTER_PACKET_PROC(CHANNEL_MA_OUT);

	//}


	if(!m_CallbackTimer.Create()) 
	{
		return false;
	}

	if(!m_CallbackTimer.Start((WAITORTIMERCALLBACK)TimerRoutine_RecvWorldStatus,&m_TQParam,g_dwSytemStartCounter,0))			// 60초 대기후 LS의 유저 인증 수용
	{
		return false;
	}

#ifdef _TEST_ON

	if(!OnTest_Init())
		return false;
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
	//}

	return true;
}

bool CServerMainThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnCleanup(%d)\n",GetThreadID());

	m_CallbackTimer.Cancel();
	CloseHandle(m_TQParam.hDoneEvent);

#ifdef _TEST_ON
	OnTest_Exit();
#endif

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

//#ifdef _DEBUG
//	static DWORD dwProcessed = 0;
//	DebugPrint("CServerMainThread_MW::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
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

	return true;
}

bool CServerMainThread::Input(float fCurTime)
{
	if(!CThread_Base::Input(fCurTime))
		return false;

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
	}

	return true;
}

bool CServerMainThread::Update(float fCurTime)
{
	if(!CThread_Base::Update(fCurTime))
		return false;

	g_fFPS_Tm = GetFPS();


	GetServerManager()->CheckDisconnectedServer();


	GetOnlineUserListManager()->CheckTimeoutConnection();

	// console 화면에 서버들의 접속 정보를 출력함
	{
		static int x = 0,y = 0;
		static HANDLE g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		static DWORD dwLastTime_UpdateConsole = GetTickCount();
		if(1000 < (GetTickCount() - dwLastTime_UpdateConsole))
		{
			TCHAR szBuf[100];
			_stprintf(szBuf,"[%u] SessionCount=[%d] Tm=[%.0f] Tdb=[%.0f]   ",
				GetTickCount(),GetSessionMgr2()->GetTotalConnection(),g_fFPS_Tm,g_fFPS_Tdb);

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

	g_bSystemReady = true;

	DebugPrint("AS : System Ready!!!\n");
}
