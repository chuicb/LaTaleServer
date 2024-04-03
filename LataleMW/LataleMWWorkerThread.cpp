// LataleMWWorkerThread.cpp

#include "StdAfx.h"
#include "LataleMWWorkerThread.h"
//#include "ConnectorLBS2MS.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern TCHAR g_szRootPath[MAX_PATH];
//extern CConnectorLBS2MS g_Connector2MS;

#include "CPacketComposer.h"
#include "packetID4GM.h"

#include "../Common/ServerLog.h"

#include "Util.h"

#include "CListenSocket.h"

CLataleMWWorkerThread::CLataleMWWorkerThread(void) 
{
}

CLataleMWWorkerThread::~CLataleMWWorkerThread(void)
{
}

bool CLataleMWWorkerThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleMWWorkerThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	return true;
}

bool CLataleMWWorkerThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleMWWorkerThread::OnCleanup(%d)\n",GetThreadID());

	return true;
}

bool CLataleMWWorkerThread::OnAccept(CSessionContext* pSessionContext)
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

bool CLataleMWWorkerThread::OnDisconnect(CSessionContext* /*pSessionContext*/)
{
	//DebugPrint("CLataleMWWorkerThread::OnDisconnect()\n");

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CLataleMWWorkerThread::OnSent(CSessionContext* /*pSessionContext*/)
{
	// SendCompleted()
	//DebugPrint("CLataleMWWorkerThread::OnSent()\n");
}

