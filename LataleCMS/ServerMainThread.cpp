// ServerMainThread.h

#include "StdAfx.h"
#include <time.h>
#include <stdlib.h>

#include "ServerMainThread.h"

#include "Util.h"
#include "Timer.h"

#include "LockObject.h"
#include "GuardLock.h"

#include "CPacketProcManager.h"
#include "SessionContext.h"
#include "SessionManager2.h"
#include "myAutoPtr.h"

#include "TimerQueue.h"

#include "CListenSocket.h"

#include "../Common/MakeDSNString.h"

#include "ConnectorCMS2MS.h"

CConnectorCMS2MS	g_Connector2MS;
CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

extern string g_sOSPServerIP;
extern SERVER_PORT g_OSPServerPort;

extern TCHAR g_szIniFilePath[MAX_PATH];
extern TCHAR g_szRootPath[MAX_PATH];

extern int g_iOSPMode;
extern SERVER_PORT g_ServerPort;
extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;

extern string g_sServerLocalIP;
extern string g_sServerPublicIP;

extern string g_sMS_IP;
extern SERVER_PORT g_usMS_Port;

// OSP/MGMT 서버에 재접속를 시도하는 주기
DWORD g_dwRetryPeriod = 3000L;

// MONSTER 연동
#include "../MonsterAPI/MonsterAPI.h"

#include "packetID4GM.h"
#include "../Common/OnlineUserInfo.h"
#include "../common/ServerStatistics.h"

#include "Util_Console.h"

//extern bool gfn_CompareForFindSession(LPVOID lpArg1,LPVOID lpArg2,int iDataType);

extern string g_sOSPLogServerIP;
extern SERVER_PORT g_OSPLogServerPort;
extern DWORD g_dwOSPLog_Period;

/////////////////////////////////////////////////////////////////////////////
// Global Function

// for MonsterAPI
int GetCurUserCount()
{
	return GetSessionMgr2()->GetTotalConnection();
}

// 10분마다 전송
bool Log_CurrentUsers(int iCurUsers)
{
	COSPPacket4Log log;
	log.SetCommand(LOG_CURRRENT_USERS);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);
	TCHAR szBuf[30];
	_stprintf(szBuf,"%02d-%02d-%03d",0,0,0);				// "99-99-999" (StageID-MapGroupID-MapID)
	log.PushBack(szBuf);	
	log.PushBack((UINT)iCurUsers);

	TCHAR szDate[20]={0,};
	TCHAR szTime[20]={0,};
	time_t tms;

	time(&tms);
	{
		struct tm * ptm;

		ptm = ::localtime(&tms);
		if(!ptm) return false;

		_stprintf(szDate,"%04d-%02d-%02d",ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday);
		_stprintf(szTime,"%02d:%02d:00",ptm->tm_hour,ptm->tm_min);
	}
	log.PushBack(szDate);		
	log.PushBack(szTime);		
	log.Finalize();

	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return false;
	}
	return true;
}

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
		//REGISTER_PACKET_PROC(WORLD_CS_ENTER);
		//REGISTER_PACKET_PROC(WORLD_CS_LEAVE);
		REGISTER_PACKET_PROC(MG_REGISTER_SERVER_REQ);

		REGISTER_PACKET_PROC(CHAT_CS_MSG);
		REGISTER_PACKET_PROC(MSG_CS_NOTICE);

	//}

	CMakeDSNString sDSN;
	sDSN.LoadConfigure(g_szRootPath);
	bool bOK = m_AccountDB.DriverConnect(sDSN.GetAccountDSN());
	if(!bOK) 
	{
		assert(false && "m_AccountDB.Connect() was failed.\n");
		return false;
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

			Monster_SendServerStatus(g_ServerPort,MONSTER_SERVERSTATUS_ON,-1);		// -1 (Monster측에서 서버 재시작으로 인식)
		}
	//}

	//if(g_Connector2MS.Init())
	//{
	//	g_Connector2MS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,SERVERTYPE_LOGIN);
	//	if(!g_Connector2MS.Connect((TCHAR*)g_sMS_IP.c_str(),g_usMS_Port))
	//	{
	//		MessageBox(NULL,"g_Connector2MS.Connect() failed.","ERROR",MB_OK);
	//		return false;
	//	}
	//	GetServerStatistics()->SetConnector2MS(&g_Connector2MS);
	//}


	return true;
}

bool CServerMainThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnCleanup(%d)\n",GetThreadID());

	if(MONSTER_IS_CONNECT())
	{
		Monster_SendServerStatus(g_ServerPort,MONSTER_SERVERSTATUS_OFF,0);
		Sleep(100);

		Monster_Exit();
	}

	//g_Connector2MS.Exit();

	return true;
}

bool CServerMainThread::ProcessMsg(CPacketMsg* pMsg)
{
	if(!pMsg)
		return false;

#ifdef _DEBUG
	static DWORD dwProcessed = 0;
	DebugPrint("CServerMainThread::OnReceived(%d)=[%d][%d][%d] FPS=[%f]\n",++dwProcessed,
		pMsg->GetLength(),pMsg->GetKey(),pMsg->GetPacketID(),GetFPS());
#endif	

	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(pMsg->GetPacketID());
	if(pPacketProc)
	{
		CSessionContext* pSessionContext = GetSessionMgr2()->Find(pMsg->GetSessionID());
		if(!pSessionContext)
		{
			if(pMsg->GetPacketID() != WORLD_SS_LEAVE)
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

		GetServerStatisticsManager()->MsgQueueInfo_SetMsgEntryCount(usMsgEntryCount);
	}

	return true;
}

bool CServerMainThread::Update(float fCurTime)
{
	if(!CThread_Base::Update(fCurTime))
		return false;

	//g_Connector2MS.CheckEvent(0);
	//if(!g_Connector2MS.SendFromQueue())
	//{
	//	static DWORD dwLastTime_MS= GetTickCount();

	//	if(dwLastTime_MS + g_dwRetryPeriod < GetTickCount())
	//	{
	//		if(!g_Connector2MS.Connect((TCHAR*)g_sMS_IP.c_str(),g_usMS_Port))
	//		{
	//			SC_ERROR("g_Connector2MS.Connect() failed.\n");
	//		}

	//		dwLastTime_MS = GetTickCount();
	//	}
	//}

	GetSessionMgr2()->CheckZombieConnection();

	// Server ==> 로그 서버 : 동접수 전송(10분마다) 
	if(GetOSPLogConnector()->GetLoggingMode() & COSPLogConnector::LOGGING_MODE::TO_OSP)
	{
		GetOSPLogConnector()->CheckEvent(0);

		static DWORD dwSendTimeForGameLog= GetTickCount();
		if(g_dwOSPLog_Period < (GetTickCount() - dwSendTimeForGameLog))			// 10분마다 전송
		{
			int iCurrentUsers = ::GetCurUserCount();
			if(!Log_CurrentUsers(iCurrentUsers))
			{
				// 재접속 시도
				GetOSPLogConnector()->Connect((TCHAR*)g_sOSPLogServerIP.c_str(),g_OSPLogServerPort);
			}
			dwSendTimeForGameLog = GetTickCount();
		}
	}

	// MONSTER 연동 : MONSTER_G2M_STATUS 전송
	if(MONSTER_IS_CONNECT())
	{
		static DWORD dwLastTime_Monster = GetTickCount();

		if(g_dwMonsterUDP_Period < (GetTickCount() - dwLastTime_Monster))
		{
			int iCurrentUsers = GetSessionMgr2()->GetTotalConnection();
			Monster_SendServerStatus(g_ServerPort,MONSTER_SERVERSTATUS_ON,iCurrentUsers);

			dwLastTime_Monster = GetTickCount();
		}
	}

//#ifdef _DEBUG
	{
		static int x = 0,y = 0;
		static HANDLE g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		static DWORD dwLastTime_UpdateConsole = GetTickCount();
		if(1000 < (GetTickCount() - dwLastTime_UpdateConsole))
		{
			TCHAR szBuf[100];
			_stprintf(szBuf,"[%d] SessionCount=[%d] MS=[%c]      ",
				GetTickCount(),GetSessionMgr2()->GetTotalConnection(),/*g_Connector2MS.IsConnected()?'O':*/'X');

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