#include "StdAfx.h"

#include <time.h>
#include <stdlib.h>

#include "LataleWorkerThread4MGMT.h"

#include "ServerManager.h"

CLataleWorkerThread4MGMT::CLataleWorkerThread4MGMT(void)
{
}

CLataleWorkerThread4MGMT::~CLataleWorkerThread4MGMT(void)
{
}

bool CLataleWorkerThread4MGMT::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread4MGMT::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);


	return true;
}

bool CLataleWorkerThread4MGMT::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread4MGMT::OnCleanup(%d)\n",GetThreadID());

	return true;
}

bool CLataleWorkerThread4MGMT::OnAccept(CSessionContext* pSessionContext)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	//DebugPrint("CLataleWorkerThread4MGMT::OnAccept()\n");

	return true;

}

bool CLataleWorkerThread4MGMT::OnDisconnect(CSessionContext* pSessionContext)
{
	assert(pSessionContext->GetPeerType() >= PEERTYPE_SERVER_BASE);

	//DebugPrint("CLataleWorkerThread4MGMT::OnDisconnect()\n");

	// pSessionContext->uiInstanceID : GM_CONNECT()에서 설정
	UINT16 uiServerID = (UINT16)(pSessionContext->GetInstanceID());
	GetServerManager()->Unregister(uiServerID);

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CLataleWorkerThread4MGMT::OnSent(CSessionContext* /*pSessionContext*/)
{
	// SendCompleted()
	//DebugPrint("CLataleWorkerThread4MGMT::OnSent()\n");
}

