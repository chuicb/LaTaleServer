// myWorkerThread.cpp

#include "StdAfx.h"
#include "myWorkerThread.h"

#include "CListenSocket.h"

CmyWorkerThread::CmyWorkerThread(void) 
{
}

CmyWorkerThread::~CmyWorkerThread(void)
{
}

bool CmyWorkerThread::OnStartup()
{
	return true;
}

bool CmyWorkerThread::OnCleanup()
{
	return true;
}

bool CmyWorkerThread::OnAccept(CSessionContext* pSessionContext)
{
	//if(!CListenSocket::IsConnectable())
	//{
	//	DebugPrint("Server(AcceptSocket) is not ready\n");
	//	return false;
	//}

	////{
	//	SOCKET socket = 0;
	//	socket = pSessionContext->GetSocketHandle();

	//	TCHAR szIP[LEN_IP] = {0,};
	//	USHORT usPort = 0;

	//	GetPeerInfo(socket,szIP,usPort);

	////}

	//DebugPrint("OnAccept() : [%d] socket=[%d] IP=[%s] Port=[%d] \n", GetTickCount(),socket,szIP,usPort);


	//// peer information
	//time_t tms;
	//time(&tms);
	//pSessionContext->SetConnectTime(tms);
	//pSessionContext->SetIP(szIP);
	//pSessionContext->SetCafeID(0);

	return true;
}

bool CmyWorkerThread::OnDisconnect(CSessionContext* pSessionContext)
{
	//DebugPrint("CmyWorkerThread::OnDisconnect()\n");

	if(pSessionContext)
	{
		CPacketComposer packet(WORLD_SS_LEAVE);
		packet << pSessionContext->GetInstanceID();
		packet << pSessionContext->GetSessionID();

		if(!GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength()))
		{
			// error 
		}
	}
	else
	{
		DebugPrint("OnDisconnect() :  pSessionContext == NULL \n");
	}

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CmyWorkerThread::OnSent(CSessionContext* pSessionContext)
{
	if(pSessionContext->GetPeerType() > PEERTYPE_SERVER_BASE)
	{
		//g_Connector2MW.SetWriableFlag(TRUE);
	}
}

