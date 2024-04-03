//ServerMaInThread.cpp

#include "StdAfx.h"
#include "ServerMainThread.h"

#include "Timer.h"
#include "../LataleMGMTServer/ServerInfo.h"
#include "../LataleMGMTServer/ServerManager.h"

#include "ServerStatisticsManager.h"
#include "../Common/MakeDSNString.h"

#include "myAutoPtr.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"
#include "../LataleRoomServer/ChatRoomListManager.h"
#include "../LataleRoomServer/UserListManager.h"

#include "Util_Console.h"

// MONSTER 연동
#include "../MonsterAPI/MonsterAPI.h"
#include "CPacketProcManager.h"
CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

extern WORLD_ID		g_WorldID;
extern SERVER_PORT	g_ServerPort;
extern TCHAR		g_szRootPath[MAX_PATH];
extern TCHAR		g_szIniFilePath[MAX_PATH];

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
		if(_tcscmp(pstr,"GS") == 0)
		{
			serverInfo.serverType = PEERTYPE_SERVER_GS;
			_stprintf(serverInfo.name,"CH_%02d",serverInfo.serverID % 100);			// CH_109 ==> CH_09
		}

		serverInfo.maxUsers = 0;
		serverInfo.curUsers = 0;
		serverInfo.optionFlags = 0;


		//MServer --> GS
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

//-----------------------------------------------------------------------------
// ServerMainThread
//-----------------------------------------------------------------------------

CServerMainThread::CServerMainThread(void)
{
	SetGameDB(NULL);
	SetUserDB(NULL);
}

CServerMainThread::~CServerMainThread(void)
{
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
	RegistFunction();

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

	// 임시.. Test...
	//GetUserListMgr()->Test_MakeBot(100);
	//GetChatRoomListMgr()->Test_MakeBot();

	return true;
}

void CServerMainThread::RegistFunction()
{
	REGISTER_PACKET_PROC(GR_REGISTER_SERVER);
	REGISTER_PACKET_PROC(CHATROOM_GR_DEFINE);
//	REGISTER_PACKET_PROC(CHATROOM_GR_CREATE);
	REGISTER_PACKET_PROC(CHATROOM_GR_ROOMINFO_CHECK);
	REGISTER_PACKET_PROC(CHATROOM_GR_MODIFY);
//	REGISTER_PACKET_PROC(CHATROOM_GR_OUT);
	REGISTER_PACKET_PROC(CHATROOM_GR_RESULT);
//	REGISTER_PACKET_PROC(CHATROOM_GR_FORCEOUT);
//	REGISTER_PACKET_PROC(CHATROOM_GR_CHANGEMASTER);
//	REGISTER_PACKET_PROC(CHATROOM_GR_RESERVE);
	REGISTER_PACKET_PROC(CHATROOM_GR_ROOMINFO_UPDATE);

	REGISTER_PACKET_PROC(CHATROOM_GR_PCINOUT);
	REGISTER_PACKET_PROC(CHATROOM_GR_PCINFO_MODIFY);
//	REGISTER_PACKET_PROC(CHATROOM_GR_INVITE);
//	REGISTER_PACKET_PROC(CHATROOM_GR_OTHERPC_INFO);
	REGISTER_PACKET_PROC(CHATROOM_GR_USER_REGISTER);
	REGISTER_PACKET_PROC(CHATROOM_GR_ROOM_REGISTER);

	REGISTER_PACKET_PROC(CHATROOM_GR_ROOMLIST);
	REGISTER_PACKET_PROC(CHATROOM_GR_USERLIST);

	REGISTER_PACKET_PROC(CHATROOM_GR_OBJECT);
	REGISTER_PACKET_PROC(CHATROOM_GR_DESTROY);
	//REGISTER_PACKET_PROC(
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

	m_hmPacketStat.clear();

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

		//GetServerStatisticsManager()->MsgQueueInfo_SetMsgEntryCount(usMsgEntryCount);
	}

	return true;
}

bool CServerMainThread::Update(float fCurTime)
{
	CThread_Base::Update(fCurTime);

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

	GetServerManager()->CheckDisconnectedServer();

	//#ifdef _DEBUG

	// console 화면에 서버들의 접속 정보를 출력함
	{
		static int x = 0,y = 0;
		static HANDLE g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		static DWORD dwLastTime_UpdateConsole = GetTickCount();
		if(1000 < (GetTickCount() - dwLastTime_UpdateConsole))
		{
			TCHAR szBuf[100];
			_stprintf(szBuf,"[%u] SessionCount=[%d], RoomCount=[%d], CurrentUserCount=[%d]        ",GetTickCount(),GetSessionMgr2()->GetTotalConnection(), GetChatRoomListMgr()->GetRoomCountAll(), GetUserListMgr()->GetMemberList()->size());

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

void CServerMainThread::SendPacket2Server(UINT16 wServerID, CPacketComposer& packet)
{
	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(wServerID);
	if(pServerInfo)
	{
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
