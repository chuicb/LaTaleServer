// LataleASWorkerThread.cpp

#include "StdAfx.h"
#include "LataleASWorkerThread.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern TCHAR g_szRootPath[MAX_PATH];

#include "CPacketComposer.h"
#include "packetID4GM.h"

#include "../Common/ServerLog.h"

#include "Util.h"

#include "CListenSocket.h"

CLataleASWorkerThread::CLataleASWorkerThread(void) 
{
}

CLataleASWorkerThread::~CLataleASWorkerThread(void)
{
}

bool CLataleASWorkerThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleASWorkerThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	return true;
}

bool CLataleASWorkerThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleASWorkerThread::OnCleanup(%d)\n",GetThreadID());

	return true;
}

bool CLataleASWorkerThread::OnAccept(CSessionContext* pSessionContext)
{
	if(!pSessionContext)
	{
		return false;
	}

	if(!CListenSocket::IsConnectable())
	{
		DebugPrint("Server(AcceptSocket) is not ready\n");
		return false;
	}

	// peer information
	//{
		SOCKET socket = 0;
		socket = pSessionContext->GetSocketHandle();

		TCHAR szIP[LEN_IP] = {0,};
		USHORT usPort = 0;

		GetPeerInfo(socket,szIP,usPort);

		time_t tms;
		time(&tms);
		pSessionContext->SetConnectTime(tms);
		pSessionContext->SetIP(szIP);
		pSessionContext->SetCafeID(0);
	//}

	return true;
}

bool CLataleASWorkerThread::OnDisconnect(CSessionContext* pSessionContext)
{
	assert(pSessionContext->GetPeerType() >= PEERTYPE_SERVER_BASE);

	UINT16 uiServerID = (UINT16)(pSessionContext->GetInstanceID());
	GetServerManager()->Unregister(uiServerID);		

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CLataleASWorkerThread::OnSent(CSessionContext* /*pSessionContext*/)
{
	// SendCompleted()
}

