// ConnectorGS2MS.cpp

#include "StdAfx.h"
#include "ConnectorBS2MS.h"
#include "CPacketProcManager.h"
#include "../Common/ServerStatisticsDefines.h"


#include "CPacketComposer.h"
#include "SessionManager2.h"




#include "PacketMsg.h"


extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;

extern string g_sServerName;

extern CPacketProcManager<LPPACKET_PROC> g_ProcMgr;


////////////////////////////////////////////////////////////////////////////////
// CALLBACK


////////////////////////////////////////////////////////////////////////////////
// members

CConnectorBS2MS::CConnectorBS2MS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnectorBS2MS::~CConnectorBS2MS(void)
{
}

bool CConnectorBS2MS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;

	m_iServerType = PEERTYPE_SERVER_BS;

	RegisterFunction();

	SetDispathFunc(CConnectorBS2MS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorBS2MS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorBS2MS::RegisterFunction()
{
	REGISTER_RSPACKET_PROC(MG_REGISTER_SERVER);
}
void CConnectorBS2MS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorBS2MS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	_tcsncpy(serverInfo.name,g_sServerName.c_str(),LEN_SERVERNAME-1);

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = m_iServerType;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	if(!SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		return -1;
	}

	return 0;
}

int CConnectorBS2MS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorBS2MS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{

	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorBS2MS* pConnector = (CConnectorBS2MS*) pThis;

	CPacketMsg msg = *pPacketMsg;
	//TCHAR* pBuffer = (TCHAR*)msg.GetReadPoint();
	TCHAR* pBuffer = (TCHAR*)pPacketMsg->GetReadPoint();
	CSessionContext* pSessionContext = NULL;
	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(pPacketMsg->GetPacketID());
	if(pPacketProc)
	{
		pPacketProc(pThis,pSessionContext,pPacketMsg);
	}
	else
	{
		DebugPrint(">>>[%d][%d][%d] \n",msg.GetLength(),msg.GetKey(),msg.GetPacketID());
	}

	return;

}



///////////////////////////////////////////////////////////////////////////////
// User Defined function
///////////////////////////////////////////////////////////////////////////////
//
DEFINE_PACKET_PROC3(MG_REGISTER_SERVER)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	GETVALUE(resultCode);

	if(resultCode == LT_NO_ERROR)
	{
		DebugPrint(">>> BG_CONNECT(%d) : ConnectGS2BS() success!!!\n",resultCode);
	}
	else
	{
		DebugPrint(">>> MG_CONNECT(%d) : ConnectGS2MS() failed!!!\n",resultCode);
	}

}
DEFINE_PACKET_END()

