#include "stdafx.h"
#include "LataleWorkerThread4Room.h"
#include "../LataleMGMTServer/ServerManager.h"

CLataleWorkerThread4Room::CLataleWorkerThread4Room()
{


}

CLataleWorkerThread4Room::~CLataleWorkerThread4Room()
{


}


bool CLataleWorkerThread4Room::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread4MGMT::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);


	return true;
}

bool CLataleWorkerThread4Room::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread4MGMT::OnCleanup(%d)\n",GetThreadID());
	return true;
}

bool CLataleWorkerThread4Room::OnAccept(CSessionContext* pSessionContext)
{ 
	UNREFERENCED_PARAMETER(pSessionContext);

	return true;

}

bool CLataleWorkerThread4Room::OnDisconnect(CSessionContext* pSessionContext)
{
	assert(pSessionContext->GetPeerType() >= PEERTYPE_SERVER_BASE);

	UINT16 uiServerID = (UINT16)(pSessionContext->GetInstanceID());
	GetServerManager()->Unregister(uiServerID);

	return true;
}

void CLataleWorkerThread4Room::OnSent(CSessionContext* /*pSessionContext*/)
{

}
