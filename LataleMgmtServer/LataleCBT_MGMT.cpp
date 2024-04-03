#include "StdAfx.h"
#include ".\latalecbt_mgmt.h"

#include "CPacketComposer.h"
#include "ServerManager.h"

CLataleCBT_MGMT::CLataleCBT_MGMT(void)
{
}

CLataleCBT_MGMT::~CLataleCBT_MGMT(void)
{
}

VOID CALLBACK CallbackTimerProc(PVOID lpParam, BOOL /*TimerOrWaitFired*/)
{
	PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
	if(pTQParam && pTQParam->hDoneEvent)
	{
		SetEvent(pTQParam->hDoneEvent);
	}

	// ....
	CPacketComposer packet(MGMT_MG_STATUS);
	
	//GetServerManager()->BroadcastPacket(packet);

	SC_TRACE("LataleCallbackTimerProc(MGMT) was called.\n");

}