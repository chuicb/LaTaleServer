// Connector2MS.cpp

#include "StdAfx.h"
#include "Connector2MS.h"

#include "packetID4GM.h"
#include "CPacketComposer.h"
#include "LT_Error.h"

#include "../Common/ServerStatisticsDefines.h"

extern SERVER_ID g_ServerID;

CConnector2MS::CConnector2MS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnector2MS::~CConnector2MS(void)
{
}

bool CConnector2MS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;

	SetCallbackFunc(OnReceivedPacketEx);
	return CmyAsynchSocket4Client::Init();
}

bool CConnector2MS::Exit()
{
	CmyAsynchSocket4Client::Exit();
	return true;
}

void CConnector2MS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnector2MS::OnConnect(DWORD Event)
{
	if(CmyAsynchSocket4Client::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	switch(m_iServerType) 
	{
	case PEERTYPE_SERVER_LS:
		_stprintf(serverInfo.name,"LS_%02d",m_usServerID);
		break;
	case PEERTYPE_SERVER_LBS:
		_stprintf(serverInfo.name,"LBS_%02d",m_usServerID);
		break;
	case PEERTYPE_SERVER_GS:
		_stprintf(serverInfo.name,"CH_%02d",m_usServerID % 100);
		break;
	default:
		_stprintf(serverInfo.name,"XX_%02d",m_usServerID % 100);
		break;
	}

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = m_iServerType;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	if(!SendBuffer(packet.GetBuffer(),packet.GetLength(),true))
	{
		return -1;
	}

	return 0;
}

int CConnector2MS::OnClose(DWORD /*Event*/)
{
	return 0;
}

// return : 처리된 총 bytes 수
int CConnector2MS::OnReceivedPacketEx(TCHAR* pszBuf,int nReceived)
{
	//DebugPrint("CConnector2MS::OnReceivedPacketEx() = [%s]\n",pszBuf);

	if(nReceived < 8)
	{
		return 0;
	}

	TCHAR* pBuffer = pszBuf;

	unsigned short len = 0,key = 0;
	int packetID = 0;

	GETVALUE(len);

	int nRemainedLen = nReceived;
	len = min(len,(UINT16)nRemainedLen);

	int nProcessed = 0;
	while(len >= 8 && nRemainedLen >= len)
	{
		nProcessed = DispatchPacketChunk(pBuffer,len);

		pBuffer += nProcessed-sizeof(len);
		nRemainedLen -= nProcessed;
		if(nRemainedLen <= 0) 
			break;

		// for the next PacketChunk
		GETVALUE(len);
		len = min(len,(UINT16)nRemainedLen);
	}

	return nReceived - nRemainedLen;
}

int CConnector2MS::DispatchPacketChunk(TCHAR* pszBuf,int nReceived)
{
	//DebugPrint("CConnector2MS::DispatchPacketChunk() = [%s]\n",pszBuf);

	TCHAR* pBuffer = pszBuf;

	short len = 0,key = 0;
	int packetID = 0;

	len = nReceived;
	GETVALUE(key);

	GETVALUE(packetID);

	//DebugPrint("OnReceivedPacket[%d] = len=[%d],key=[%d],packetID=[%d],pstr=[%02X %02X %02X %02X  ...]\n",nReceived,
	//	len,key,packetID,*pstr,*(pstr+1),*(pstr+2),*(pstr+3));

	switch(packetID)
	{
		case MG_REGISTER_SERVER:		// GM_REGISTER_SERVER의 응답 패킷
		{
			RESULTCODE resultCode = LT_NO_ERROR;
			GETVALUE(resultCode);

			if(resultCode == LT_NO_ERROR)
			{
				DebugPrint(">>> MG_CONNECT(%d) : Connect2MS() success!!!\n",resultCode);
			}
			else
			{
				DebugPrint(">>> MG_CONNECT(%d) : Connect2MS() failed!!!\n",resultCode);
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
				if(uiLen > 0)
					packet.PushBack(szMsg,uiLen);
				//GetPCMgr()->BroadcastPacket(packet);
			}
		}
		break;
		case MG_ONLINE_USER_INFO:
		// 해당 유저의 중복 로긴 상태에 대한 확인 요청 결과 수신 처리
		{
			RESULTCODE resultCode	= LT_ERROR_FAILED;
			DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
			UINT32 uiSessionID = 0;

			GETVALUE(resultCode);
			GETDATA(szID,MAX_LEN_ID);
			GETVALUE(uiSessionID);

			//RequestAuthizingToOSP(uiSessionID,szID,resultCode);
		}
		break;
	default:
		DebugPrint(">>>[%d][%d][%d] \n",len,key,packetID);
		break;
	}

	//g_Connector.ResetBufferLength();


	return nReceived;
}
