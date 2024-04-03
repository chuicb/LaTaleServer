#include "StdAfx.h"
#include ".\latalecallbacktimer.h"

#include "CPacketComposer.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CLataleCallbackTimer::CLataleCallbackTimer(void)
{
}

CLataleCallbackTimer::~CLataleCallbackTimer(void)
{
}

VOID CALLBACK LataleCallbackTimerProc(PVOID lpParam, BOOL /*TimerOrWaitFired*/)
{
	PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
	if(pTQParam && pTQParam->hDoneEvent)
	{
		SetEvent(pTQParam->hDoneEvent);
	}

	// ....
	//CPacketComposer packet(ECHO_XX_PACKET);
	//GetPCMgr()->BroadcastPacket(packet);

	SC_TRACE("LataleCallbackTimerProc() was called.\n");

}