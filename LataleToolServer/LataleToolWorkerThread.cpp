// LataleToolWorkerThread.cpp

#include "StdAfx.h"
#include "LataleToolWorkerThread.h"
#include "ConnectorTS2MS.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern TCHAR g_szRootPath[MAX_PATH];
extern CConnectorTS2MS g_Connector2MS;

#include "CPacketComposer.h"
#include "packetID4GM.h"

#include "../Common/ServerLog.h"

#include "Util.h"

#include "CListenSocket.h"

CLataleToolWorkerThread::CLataleToolWorkerThread(void) 
{
}

CLataleToolWorkerThread::~CLataleToolWorkerThread(void)
{
}

bool CLataleToolWorkerThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleToolWorkerThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	return true;
}

bool CLataleToolWorkerThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleToolWorkerThread::OnCleanup(%d)\n",GetThreadID());

	return true;
}

bool CLataleToolWorkerThread::OnAccept(CSessionContext* /*pSessionContext*/)
{
	DebugPrint("CLataleToolWorkerThread::OnAccept()\n");

	if(!CListenSocket::IsConnectable())
	{
		DebugPrint("Server(AcceptSocket) is not ready\n");
		return false;
	}

	return true;
}

bool CLataleToolWorkerThread::OnDisconnect(CSessionContext* /*pSessionContext*/)
{
	DebugPrint("CLataleToolWorkerThread::OnDisconnect()\n");

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CLataleToolWorkerThread::OnSent(CSessionContext* /*pSessionContext*/)
{
	//DebugPrint("CLataleToolWorkerThread::OnSent()\n");
}

