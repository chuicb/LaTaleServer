#include "StdAfx.h"
#include ".\latalecallbacktimer_login.h"

#include "CPacketComposer.h"
//#include "ServerManager.h"

CLataleCallbackTimer_Login::CLataleCallbackTimer_Login(void)
{
}

CLataleCallbackTimer_Login::~CLataleCallbackTimer_Login(void)
{
}


VOID CALLBACK LoginCallbackTimerProc(PVOID lpParam, BOOL /*TimerOrWaitFired*/)
{
	PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
	if(pTQParam && pTQParam->hDoneEvent)
	{
		SetEvent(pTQParam->hDoneEvent);
	}

	// ....
	CPacketComposer packet(ECHO_XX_PACKET);
	//GerServerManager()->BroadcastPacket(packet);

	SC_TRACE("LataleCallbackTimerProc() was called.\n");

}