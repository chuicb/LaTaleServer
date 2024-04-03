//ServerMaInThread.cpp

#include "StdAfx.h"
#include "ServerMainThread.h"

#include "Timer.h"
#include "../LataleMGMTServer/ServerInfo.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "ConnectorBS2MS.h"
#include "ServerStatisticsManager.h"
#include "../Common/MakeDSNString.h"

#include "myAutoPtr.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#include "Util_Console.h"
#include "AuctionMain.h"
#include "../LataleGameServer/Connector2OSP.h"
// MONSTER 연동
#include "../MonsterAPI/MonsterAPI.h"
#include "CPacketProcManager.h"
#include "GlobalAuctionManager.h"
#include "DBJobQueueEx.h"
#include "DBJobQueueThread.h"
#include "DBJobMsg.h"

CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

extern WORLD_ID		g_WorldID;
extern SERVER_ID	g_ServerID;
extern SERVER_PORT	g_ServerPort;
extern TCHAR		g_szRootPath[MAX_PATH];
extern TCHAR		g_szIniFilePath[MAX_PATH];
extern string		g_sMS_IP;
extern SERVER_PORT	g_usMS_Port;
extern string		g_sServerLocalIP;
extern string		g_sServerPublicIP;

CConnectorBS2MS	g_Connector2MS;
CConnector2OSP g_Connector2OSP;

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
	// MServer에 서버 등록
	if(g_Connector2MS.Init())
	{
		g_Connector2MS.SetServerInfo(g_WorldID,g_ServerID,(TCHAR*)g_sServerLocalIP.c_str(),(TCHAR*)g_sServerPublicIP.c_str(),g_ServerPort,PEERTYPE_SERVER_BS);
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
	g_Connector2MS.Exit();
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

	// LataleGameLog 
	if(GetOSPLogConnector()->GetLoggingMode() & COSPLogConnector::LOGGING_MODE::TO_OSP)
	{
		//GetOSPLogConnector()->Process(0);
		GetOSPLogConnector()->CheckEvent(0);
	}

	g_Connector2MS.Process(0);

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
			_stprintf(szBuf,"[%u] SC#=[%d] MS=[%c] OSPCash=[%c] DB=[%c] NC#=[%u] PQC=[%u]  ",
				GetTickCount(),GetSessionMgr2()->GetTotalConnection(), g_Connector2MS.IsConnected()?'O':'X',
				g_Connector2OSP.IsConnected()?'O':'X', GetDBJobQueueThread()->GetGameDB()->IsConnected()?'O':'X', GetSessionMgr2()->GetProfileData_NewCount(),GetPacketMsgQueue()->Size());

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

	GetAuctionManager()->ProcessFinish();
	//CAuctionMain::ProcessFinish();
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
//			if(pMsg->GetPacketID() != O2G_OSP_PACKET && pMsg->GetPacketID() != WORLD_SS_LEAVE)
//				return false;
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

void CServerMainThread::RegistFunction()
{
	REGISTER_PACKET_PROC(GB_REGISTER_SERVER);
	REGISTER_PACKET_PROC(AUCTION_DS_START);
	REGISTER_PACKET_PROC(AUCTION_DS_GET);
	REGISTER_PACKET_PROC(AUCTION_GB_CREATE);
	REGISTER_PACKET_PROC(AUCTION_GB_SEARCH);
	REGISTER_PACKET_PROC(AUCTION_GB_BID_REQ);
	REGISTER_PACKET_PROC(AUCTION_GB_BID);
	REGISTER_PACKET_PROC(AUCTION_GB_BLOCK_RELEASE);
	REGISTER_PACKET_PROC(AUCTION_GB_BUYOUT_REQ);
	REGISTER_PACKET_PROC(AUCTION_GB_BUYOUT);
	REGISTER_PACKET_PROC(AUCTION_GB_CANCEL);
	REGISTER_PACKET_PROC(AUCTION_GB_INFO_4BIDDER);
	REGISTER_PACKET_PROC(AUCTION_GB_INFO_4SELLER);
	REGISTER_PACKET_PROC(AUCTION_DS_CANCEL);
	REGISTER_PACKET_PROC(AUCTION_DS_FINISH_SELL);
	REGISTER_PACKET_PROC(AUCTION_DS_FINISH_CANCEL);
	REGISTER_PACKET_PROC(AUCTION_GB_SORTING);
	REGISTER_PACKET_PROC(AUCTION_GB_GETNEXT);
	REGISTER_PACKET_PROC(AUCTION_OS_ACCEPT);			//20080318 ROWID
	REGISTER_PACKET_PROC(AUCTION_OS_CANCEL);
	REGISTER_PACKET_PROC(AUCTION_GB_CACHE_CLEAR);

}
