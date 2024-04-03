#include "stdafx.h"
#include "LataleWorkerThread4Bay.h"
#include "../LataleMGMTServer/ServerManager.h"

CLataleWorkerThread4Bay::CLataleWorkerThread4Bay()
{


}

CLataleWorkerThread4Bay::~CLataleWorkerThread4Bay()
{


}


bool CLataleWorkerThread4Bay::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread4MGMT::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);


	return true;
}

bool CLataleWorkerThread4Bay::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread4MGMT::OnCleanup(%d)\n",GetThreadID());
	return true;
}

bool CLataleWorkerThread4Bay::OnAccept(CSessionContext* pSessionContext)
{ 
	UNREFERENCED_PARAMETER(pSessionContext);

	return true;

}

bool CLataleWorkerThread4Bay::OnDisconnect(CSessionContext* pSessionContext)
{
	assert(pSessionContext->GetPeerType() >= PEERTYPE_SERVER_BASE);

	UINT16 uiServerID = (UINT16)(pSessionContext->GetInstanceID());
	GetServerManager()->Unregister(uiServerID);

	return true;
}

void CLataleWorkerThread4Bay::OnSent(CSessionContext* /*pSessionContext*/)
{

}
