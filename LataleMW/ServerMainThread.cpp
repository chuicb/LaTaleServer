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
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	// register packetProcs
	//{
		REGISTER_PACKET_PROC(AUTH_SMW_LOGIN2);
		REGISTER_PACKET_PROC(AUTH_DS_LOGIN2);
		REGISTER_PACKET_PROC(AUTH_SMW_LOGOUT);

	//}
//
//#ifdef XXX_JP
//
//		assert(g_iOSPMode == 2);
//
//		if(g_iOSPMode == 2)
//		{
//			if(!mwa_Init(g_szRootPath))
//			{
//				assert(false && "mwa_Init() was failed.\n");
//				return false;
//			}
//
//			//TCHAR* pszIP = "abiotest";
//			//TCHAR* pszID = "userLatale_JP";
//			//TCHAR* pszPW = "abio";
//			//int	iDBResultCode = 0;
//
//			//bOK = mwa_LoginAuth_Game(pszID,pszPW,pszIP,iDBResultCode);
//
//			//int iCafeID = -1;
//			//int iPlayTime = 10;
//			//TIMESTAMP_STRUCT tmLogin = {2006,8,24,1,2,3,0};
//
//			//bOK = mwa_LoginAuth_GameCafe(pszIP,iCafeID);
//
//			//int g_ServerID = 100;
//			//bOK = mwa_LoginAuth_GameOut(pszID,pszIP,iCafeID,g_ServerID,tmLogin,iPlayTime);
//		}
//#endif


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

	if(MONSTER_IS_CONNECT())
	{
		BigMonster_SendServerStatus(MONSTER_SERVERSTATUS_OFF,0);
		Sleep(100);

		Monster_Exit();
	}

	//#ifdef XXX_JP
	//	mwa_Exit();
	//#endif

	return true;
}

bool CServerMainThread::ProcessMsg(CPacketMsg* pMsg)
{
	if(!pMsg)
		return false;

#ifdef _DEBUG
	static DWORD dwProcessed = 0;
	DebugPrint("CServerMainThread_MW::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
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

	g_fFPS_Tm = GetFPS();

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