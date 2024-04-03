// ServerMainThread.h

#include "StdAfx.h"
#include <time.h>
#include <stdlib.h>

#include "ServerMainThread.h"

#include "Timer.h"
#include "CPacketProcManager.h"
#include "SessionManager2.h"

#include "myAutoPtr.h"
#include "TimerQueue.h"

#include "CListenSocket.h"

CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

#include "Util_Console.h"


extern int g_nSessionCount;
extern string g_sServerIP;
extern SERVER_PORT g_ServerPort;

extern DWORD g_dwConnectGap;
extern DWORD g_dwReConnectDelay;

/////////////////////////////////////////////////////////////////////////////
// Constructor / Destructor


CServerMainThread::CServerMainThread(void) : m_nConnectorCount(0)
{
}

CServerMainThread::~CServerMainThread(void)
{
}

bool CServerMainThread::OnStartup()
{
	////Set PriorityClass & ThreadPriority
	//SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	// register packetProcs
	//{
		REGISTER_PACKET_PROC(WORLD_SS_LEAVE);
	//}

	bool bOK;
	for(int i=0;i < g_nSessionCount;++i)
	{
		bOK = m_vConnectorList[i].Init();
	}

	return true;
}

bool CServerMainThread::OnCleanup()
{
	for(int i=0;i < g_nSessionCount;++i)
	{
		m_vConnectorList[i].Exit();
	}

	return true;
}

bool CServerMainThread::ProcessMsg(CPacketMsg* pMsg)
{
	if(!pMsg)
		return false;

#ifdef _DEBUG
	static DWORD dwProcessed = 0;
	DebugPrint("CServerMainThread_Lobby::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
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

//#if 0
//		// 처리할 패킷수가 일정량이상이면 신규 접속 불허
//		if(usMsgEntryCount > 100)
//		{
//			if(CListenSocket::IsConnectable())
//				CListenSocket::SetConnectable(false);
//		}
//		else
//		{
//			if(!CListenSocket::IsConnectable() && usMsgEntryCount < 50)			// 50 이하로 떨어지면 신규 접속 허용
//				CListenSocket::SetConnectable(true);
//		}
//#endif
		//GetServerStatisticsManager()->MsgQueueInfo_SetMsgEntryCount(usMsgEntryCount);
	}

#ifdef _USING_SENDQUEUE_2 
	GetSessionMgr2()->SendQueue_Process();
#endif

	return true;
}

bool CServerMainThread::Update(float fCurTime)
{
	if(!CThread_Base::Update(fCurTime))
		return false;

	bool bOK;
	static int s_i = 0;

	while (s_i< g_nSessionCount) 
	{
		m_vConnectorList[s_i].SetSessionID(s_i);

		if(!m_vConnectorList[s_i].Connect((char*)g_sServerIP.c_str(),g_ServerPort))
		{
			DebugPrint("Connect(%d) : Svr=[%s:%d] \n",s_i,g_sServerIP.c_str(),g_ServerPort);
		}

		Sleep(g_dwConnectGap);

		++s_i;

		break;
	}

	for(int i=0;i < s_i;++i)
	{
		m_vConnectorList[i].SendFromQueue();
		m_vConnectorList[i].CheckEvent(0);
	}

	GetSessionMgr2()->CheckZombieConnection();

	//#ifdef _DEBUG
	{
		static int x = 0,y = 0;
		static HANDLE g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		static DWORD dwLastTime_UpdateConsole = GetTickCount();
		if(1000 < (GetTickCount() - dwLastTime_UpdateConsole))
		{
			TCHAR szBuf[100];
			_stprintf(szBuf,"[%u] ConnectorCount=[%d] FPS=[%.0f]    ",GetTickCount(),s_i,GetFPS());

			if(x == 0 && y == 0)
			{
				Console_GetCursorPos(g_hConsole,x,y);
			}

			Console_Write(g_hConsole,x,y,szBuf);
			dwLastTime_UpdateConsole = GetTickCount();
		}

	}
	//#endif
	return true;
}
