// Connector4Server.cpp

#include "StdAfx.h"
#include "Connector4Server.h"

#include "packetID4GM.h"

#include "CPacketComposer.h"
#include "../LataleMgmtServer/ServerManager.h"
#include "LT_Error.h"

#include "PacketMsg.h"

extern SERVER_ID g_ServerID;

CConnector4Server::CConnector4Server(void) : m_usServerID(0)
{
}

CConnector4Server::~CConnector4Server(void)
{
}

bool CConnector4Server::Init()
{
	SetDispathFunc(CConnector4Server::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnector4Server::Exit()
{
	CConnector::Exit();
	return true;
}

int CConnector4Server::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;

	// 해당 서버에게 등록할 것을 요청
	CPacketComposer packet(RG_REGISTER_SERVER_REQ);
	if(!SendBuffer(packet.GetBuffer(),packet.GetLength()))
	{
		return -1;
	}

	return 0;
}

int CConnector4Server::OnClose(DWORD dwEvent)
{
	GetServerManager()->Unregister(m_usServerID);

	return CmyAsynchSocket4Client::OnClose(dwEvent);
}

void CConnector4Server::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID /*pThis*/)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	//CConnector4Server* pConnector = (CConnector4Server*) pThis;

	CPacketMsg msg = *pPacketMsg;
//	TCHAR* pBuffer = (TCHAR*)msg.GetReadPoint();

//	switch(msg.GetPacketID())
	{
//		default:
			DebugPrint(">>>[%d][%d][%d] \n",msg.GetLength(),msg.GetKey(),msg.GetPacketID());
//			break;
	}
}
