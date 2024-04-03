// ServerInfo.cpp

#include "StdAfx.h"
#include "Connector4Server.h"
#include "Serverinfo.h"

#include "CPacketComposer.h"
#include "PacketID.h"

#ifdef _LATALE_MS
#include "GuildManager.h"
#include "IndunInManager.h"
#endif

#ifdef _LATALE_AS
extern int AS_FDS(COnlineUserInfo* pUserInfo,LPVOID pData);
#endif

#ifdef _LATALE_ROOM
#include "../LataleRoomServer/UserListManager.h"
#include "../LataleRoomServer/ChatRoomListManager.h"
#endif


CServerInfo::CServerInfo(void) : 
	m_pSessionContext(NULL)
	,m_dwCheckPeriod(3000L)
	,m_pConnector(NULL)
	,m_bDisconnected(false)
	,m_iCurUsers(0)
	,m_iMaxUsers(0)
{
}

CServerInfo::~CServerInfo(void)
{
	if(!m_hmConcurrentInfo.empty())
		m_hmConcurrentInfo.clear();

	SAFE_DELETE(m_pConnector);
}

UINT32 CServerInfo::PosID(UINT8 stageID, UINT8 mapGroupID, UINT8 mapID)
{
	MAP_POSITION_ID posID;
	posID.posID8s.dummy = 0;
	posID.posID8s.stageID = stageID;
	posID.posID8s.mapGroupID = mapGroupID;
	posID.posID8s.mapID = mapID;
	return posID.posID32;
}

// posID=<dummy><stage:8><mapGroup:8><map:8>
// return : 1(Updated), 0(inserted)
int CServerInfo::UpdateCurUsers(UINT32 posID,int curUsers)
{
	m_ServerInfo.lastTime =  GetTickCount();	// 가장 최근 패킷 수신 시각
	hmConcurrentInfo::iterator pos = m_hmConcurrentInfo.find(posID);
	if(pos != m_hmConcurrentInfo.end())
	{
		(*pos).second = curUsers;
		m_ServerInfo.missCount = 0;
		return 1;								// Updated
	}
	else
	{
		m_hmConcurrentInfo.insert(hmConcurrentInfo::value_type(posID,curUsers));
		m_ServerInfo.missCount = 0;
		return 0;								// Inserted
	}
}

int CServerInfo::GetCurUsers(UINT32 posID)
{
	hmConcurrentInfo::iterator pos = m_hmConcurrentInfo.find(posID);
	if(pos != m_hmConcurrentInfo.end())
	{
		return (*pos).second;
	}
	return -1;	
}

bool CServerInfo::Init()
{
	memset(&m_ServerInfo,0,sizeof(SERVER_INFO));

	m_dwLastTime = GetTickCount();

	m_bDisconnected = false;

	m_iCurUsers = 0;
	m_iMaxUsers = 0;

	return true;
}

#ifdef _DEBUG
void CServerInfo::Dump()
{
	DebugPrint("[W%02dS%03d] type=[%d] name=[%s] ip=[%s(%s):%d] maxUsers=[%d]\n",
		m_ServerInfo.worldID,m_ServerInfo.serverID,m_ServerInfo.serverType,
		m_ServerInfo.name,m_ServerInfo.localIP,m_ServerInfo.publicIP,m_ServerInfo.port,m_ServerInfo.maxUsers);
}
#endif

void CServerInfo::Process(const float& /*fCurTime*/)
{
	//DWORD dwCurTime = GetTickCount();

	//if(m_ServerInfo.optionFlags != 0)
	//{
	//	if(m_ServerInfo.lastTime + m_dwCheckPeriod < dwCurTime)
	//	{
	//		m_ServerInfo.missCount++;
	//	}

	//	if(m_dwLastTime + m_dwCheckPeriod < dwCurTime)
	//	{
	//		RequestServerStatus();

	//		m_dwLastTime = dwCurTime;
	//	}
	//}

	if(m_pConnector)
		m_pConnector->CheckEvent(0);
}

bool CServerInfo::Connect()
{
	if(!m_pConnector)
	{
		m_pConnector = new CConnector4Server;
		if(!m_pConnector)
		{
			assert(false && "m_pConnector == NULL");
			return false;
		}
	}

	if(m_pConnector)
	{
		m_pConnector->SetServerInfo(m_ServerInfo.serverID);
		return m_pConnector->Connect(m_ServerInfo.localIP,m_ServerInfo.port);
	}
	return false;
}

void CServerInfo::Disconnect()
{
	if(m_pConnector)
	{
		m_pConnector->Close();
		SAFE_DELETE(m_pConnector);
	}

	UINT16 uiServerID = GetServerID();
#ifdef _LATALE_AS
	GetOnlineUserListManager()->foreach(uiServerID,AS_FDS,0);		// offline
#endif

#ifndef _LATALE_BAY
	GetOnlineUserListManager()->DeleteAllUsers(uiServerID);
#endif

#ifdef _LATALE_ROOM
	if(m_ServerInfo.serverType == PEERTYPE_SERVER_IDS)	// 인던 서버가 내려간 경우 대화방 파괴됐으므로 리스트 및 오브젝트 파괴
		GetChatRoomListMgr()->DestroyAllRoomInServer(uiServerID);
	GetUserListMgr()->DeleteUserListInServer(uiServerID);
#endif

#ifdef _LATALE_MS
#ifdef __ADD_GUILD
	GetGuildMgr()->DisconnectServer(uiServerID);
#endif
	// 인던인정보 관리자에서 해당 인던서버의 인던인정보를 제거합니다.
	GetIndunInMgr()->DisconnectServer(uiServerID);
#endif
}

void CServerInfo::RequestServerStatus()
{
	if(!m_pConnector)
		return;
	if(!m_pConnector->IsConnected())
	{
		Connect();
		return;
	}

	CPacketComposer packet(MGMT_MG_STATUS);

	bool bOK = m_pConnector->SendBuffer(packet.GetBuffer(),packet.GetLength());
	if(!bOK)
	{
		SC_WSAERROR(CServerInfo::RequestServerStatus);
		m_pConnector->Close();
	}

	//SC_TRACE("RequestServerStatus()\n");
}

bool CServerInfo::SendBuffer(TCHAR* pBuffer,int nLen)
{
	if(m_pConnector && m_pConnector->IsConnected())
		return m_pConnector->SendBuffer(pBuffer,nLen);
	return false;
}

bool CServerInfo::IsGameServer()
{
	if(GetServerType() == PEERTYPE_SERVER_GS || GetServerType() == PEERTYPE_SERVER_IDS || GetServerType() == PEERTYPE_SERVER_PS)
		return true;
	return false;

}
