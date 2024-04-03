// ConnectorCMS2MS.cpp

#include "StdAfx.h"
#include "ConnectorCMS2MS.h"

#include "packetID4GM.h"
#include "CPacketComposer.h"
#include "LT_Error.h"

#include "../Common/ServerStatisticsDefines.h"
#include "ServerMainThread.h"
#include "SessionManager2.h"

#include "PacketMsg.h"
#include "IOCPThread2.h"

extern SERVER_ID g_ServerID;
extern bool gfn_CompareForFindSession(LPVOID lpArg1,LPVOID lpArg2,int iDataType);

CConnectorCMS2MS::CConnectorCMS2MS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = SERVERTYPE_NULL;
}

CConnectorCMS2MS::~CConnectorCMS2MS(void)
{
}

bool CConnectorCMS2MS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = SERVERTYPE_NULL;

	SetDispathFunc(CConnectorCMS2MS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorCMS2MS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorCMS2MS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorCMS2MS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	_stprintf(serverInfo.name,"CMS_%02d",m_usServerID);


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

int CConnectorCMS2MS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorCMS2MS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorCMS2MS* pConnector = (CConnectorCMS2MS*) pThis;

	switch(pPacketMsg->GetPacketID())
	{
		case MG_REGISTER_SERVER:		// GM_REGISTER_SERVER의 응답 패킷
		{
			RESULTCODE resultCode = LT_NO_ERROR;
			GETVALUE(resultCode);

			if(resultCode == LT_NO_ERROR)
			{
				DebugPrint(">>> MG_CONNECT(%d) : ConnectLS2MS() success!!!\n",resultCode);
			}
			else
			{
				DebugPrint(">>> MG_CONNECT(%d) : ConnectLS2MS() failed!!!\n",resultCode);
			}
		}
		break;
		case MG_NOTICE:
		{
			UINT8 displayTime = 0;
			UINT8 optionFlags = 0;
			UINT16 uiLen = 0;
			DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

			GETVALUE(displayTime);
			GETVALUE(optionFlags);
			GETVALUE(uiLen);
			uiLen = BETWEEN(0,uiLen,MAX_CHATMSG_LEN);
			if(uiLen > 0)
			{
				GETDATA(szMsg,uiLen);
			}

			RESULTCODE		resultCode = LT_NO_ERROR;
			CPacketComposer packet(MSG_SC_NOTICE);
			if(resultCode == LT_NO_ERROR && uiLen > 0)
			{
				packet << resultCode << displayTime << optionFlags << uiLen;
				{
					packet.PushBack(szMsg,uiLen);
					GetSessionMgr2()->BroadcastPacket((TCHAR*)packet.GetBuffer(),packet.GetLength());
				}
			}
		}
		break;

		case MGMT_MG_CHANNELSTATUS:
		{
			WORLD_ID		worldID = 0;
			UINT32			uiSessionID = 0;
			UINT8			numOfChannels = 0;
			CHANNEL_INFO	channelInfos[MAX_CHANNELS];

			UINT16			curUsers[MAX_CHANNELS] = {0,};		// 동접수
			UINT16			maxUsers[MAX_CHANNELS] = {0,};		// 최대 접속 가능 인원수

			GETVALUE(worldID);
			GETVALUE(uiSessionID);
			GETVALUE(numOfChannels);
			numOfChannels = min(numOfChannels,MAX_CHANNELS);
			GETDATA(channelInfos,numOfChannels*sizeof(CHANNEL_INFO));

			//GETDATA(curUsers,MAX_CHANNELS*sizeof(UINT16));
			//GETDATA(maxUsers,MAX_CHANNELS*sizeof(UINT16));

			CSessionContext* pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(pSessionContext)
			{
				CPacketComposer packet(WORLD_SC_CHANNELSTATUS);
				packet << numOfChannels;
				if(numOfChannels > 0)
					packet.PushBack(channelInfos,sizeof(CHANNEL_INFO)*numOfChannels);
				SENDPACKET(packet);
			}
		}
		break;

		default:
			DebugPrint(">>>[%d][%d][%d] \n",pPacketMsg->GetLength(),pPacketMsg->GetKey(),pPacketMsg->GetPacketID());
			break;
	}
}
