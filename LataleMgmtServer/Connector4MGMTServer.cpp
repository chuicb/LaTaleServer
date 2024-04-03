// Connector4MGMTServer.cpp

#include "StdAfx.h"
#include "Connector4MGMTServer.h"

CConnector4MGMTServer* CConnector4MGMTServer::m_pInstance = NULL;

CConnector4MGMTServer::CConnector4MGMTServer(void) 
{
}

CConnector4MGMTServer::~CConnector4MGMTServer(void)
{
	Exit();
}

bool CConnector4MGMTServer::Init(TCHAR* pszIPAddress,u_short usPort)
{
	if(pszIPAddress[0] == '\0' || usPort == 0)
	{
#ifdef _DEBUG
		_ASSERTE(pszIPAddress[0] != '\0' || usPort != 0);
#endif
		return false;
	}

	if(IsConnected())
	{
		Exit();
	}

	SetCallbackFunc(CConnector4MGMTServer::OnReceivedPacket);

	if(!CmyAsynchSocket4Client::Init()) return false;

	return Connect(pszIPAddress,usPort);
}

bool CConnector4MGMTServer::Exit()
{
	Close();
	CmyAsynchSocket4Client::Exit();

	return true;
}

#include "CPacketComposer.h"
#include "PacketID.h"
#include <stdio.h>

// MGMT 서버로 연결
bool CConnector4MGMTServer::Connect2MGMTServer(TCHAR* pszServerName,TCHAR* pszLocalIP,SERVER_PORT serverPort)
{
	CPacketComposer packet(ECHO_XX_PACKET);

	bool bOK = GetConnector4MGMTServer()->SendBuffer(packet.GetBuffer(),packet.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
	}

	return true;
}

int CConnector4MGMTServer::OnReceivedPacket(TCHAR* pszBuf,int nReceived)
{
	DebugPrint("CConnector4MGMTServer::OnReceivedPacket() = [%s]\n",pszBuf);

	return nReceived;
}
