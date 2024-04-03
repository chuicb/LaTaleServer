// ServerMainThread.h

#include "StdAfx.h"
#include <time.h>
#include <stdlib.h>

#include "ServerMainThread.h"

#include "Util.h"
#include "LockObject.h"
#include "GuardLock.h"

#include "CPacketProcManager.h"
#include "SessionManager2.h"

#include "myAutoPtr.h"

#include "PacketHeader.h"

#include "packetID4GM.h"

#include "CMSODBCConfig.h"

#include "CListenSocket.h"
#include "../Common/ServerStatisticsDefines.h"

//CConnectorTS2MS	g_Connector2MS;
CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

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

// MONSTER 연동
#include "../MonsterAPI/MonsterAPI.h"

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


/////////////////////////////////////////////////////////////////////////////
// Packet Handler
EXTERN_PACKET_PROC(MAILBOX_CS_GETLIST);

bool CServerMainThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	// register packetProcs
	REGISTER_PACKET_PROC(MAILBOX_CS_GETLIST);



	//CCMSODBCConfig objODBCConfig;
	//objODBCConfig.Init(g_szRootPath);

	//bool bOK = m_AccountDB.DriverConnect(objODBCConfig.GetAccountDSN());
	//if(!bOK) 
	//{
	//	assert(false && "m_AccountDB.Connect() was failed.\n");
	//	return false;
	//}

	//for(int i=1; i<MAX_WORLDS+1; i++)
	//{
	//	if(1 > objODBCConfig.GetLength_GameDSN(i)) continue;

	//	bOK = m_GameDB[i-1].DriverConnect(objODBCConfig.GetGameDSN(i));
	//	if(!bOK) 
	//	{
	//		assert(false && "m_GameDB.Connect() was failed.\n");
	//		return false;
	//	}
	//}

	//// MONSTER 와의 연동 설정
	////{
	//	Monster_LoadConfig(g_szIniFilePath);

	//	if(MONSTER_IS_CONNECT())
	//	{
	//		if(!MONSTER_INIT())
	//		{
	//			SC_ASSERT("!Monster_Init()");
	//			return false;
	//		}

	//		Monster_SendServerStatus(g_ServerPort,MONSTER_SERVERSTATUS_ON,0);
	//	}
	////}

	//if(g_Connector2MS.Init())
	//{
	//	g_Connector2MS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,SERVERTYPE_TOOL);
	//	g_Connector2MS.Connect((TCHAR*)g_sMS_IP.c_str(),g_usMS_Port);
	//}

	return true;
}

bool CServerMainThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerMainThread::OnCleanup(%d)\n",GetThreadID());

	//if(MONSTER_IS_CONNECT())
	//{
	//	Monster_SendServerStatus(g_ServerPort,MONSTER_SERVERSTATUS_OFF,0);
	//	Sleep(100);

	//	Monster_Exit();
	//}

	return true;
}


DWORD WINAPI ServerMainThreadProc_(LPVOID lpData)
{
	CServerMainThread* pThis = (CServerMainThread*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CServerMainThread::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		//DWORD dwLastTime = GetTickCount();

		while(true)
		{
			if(WAIT_OBJECT_0 == WaitForSingleObject(m_hStopEvent,1)) break;

			//g_Connector2MS.CheckEventEx(0);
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


			USHORT usMsgEntryCount = GetMsgQueue()->Size();
			if(usMsgEntryCount > 0)
			{
//#ifdef _DEBUG
				DebugPrint("MsgQueue size=[%d]\n",usMsgEntryCount);
//#endif		

				int nSize = 0;
				BYTE data[MAX_PACKET_SIZE];
				UINT uiSessionID = 0;

				if(GetMsgQueue()->PopHead(uiSessionID,(BYTE*)&data,nSize,MAX_PACKET_SIZE))
				{
					if(nSize>0)
						ProcessMsg(uiSessionID,(BYTE*)&data,nSize);
				}
			}
			//GetSessionMgr2()->CheckZombieConnection();

			//// MONSTER 연동 : MONSTER_G2M_STATUS 전송
			//if(MONSTER_IS_CONNECT())
			//{
			//	static DWORD dwLastTime_Monster = GetTickCount();

			//	if(dwLastTime_Monster + g_dwMonsterUDP_Period < GetTickCount())
			//	{
			//		int iCurrentUsers = ::GetCurUserCount();
			//		Monster_SendServerStatus(g_ServerPort,MONSTER_SERVERSTATUS_ON,iCurrentUsers);

			//		dwLastTime_Monster = GetTickCount();
			//	}
			//}
		}
	}
	OnCleanup();

	return 0L;
}

#pragma warning (default : 4127)

bool CServerMainThread::ProcessMsg(UINT uiSessionID,BYTE* pBuffer,int nSize)
{
	CPacketHeader packetHeader;
	if(!packetHeader.ParsePacketHeader(pBuffer,nSize))
		return false;

	TCHAR* pDataBody = (TCHAR*)(pBuffer + packetHeader.GetHeaderSize());
	DWORD dwBodyLen = packetHeader.GetBodyLen();

	DebugPrint("CServerMainThread_CMS::OnReceived=[%d][%d][%d]\n",
		packetHeader.GetLen(),packetHeader.GetKey(),packetHeader.GetPacketID());

	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(packetHeader.GetPacketID());
	if(pPacketProc)
	{
		CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
		if(!pSessionContext)
			return false;

		CmyAutoPtr<CSessionContext> apSessionContext(pSessionContext);
		pPacketProc(this,pSessionContext,(TCHAR*)pDataBody,dwBodyLen);
	}

	return true;
}
