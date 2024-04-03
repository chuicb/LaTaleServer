#pragma once

#include "CallbackTimer.h"

class CLataleCBT_MGMT : public CCallbackTimer
{
public:
	CLataleCBT_MGMT(void);
	virtual ~CLataleCBT_MGMT(void);
};

extern void CALLBACK CallbackTimerProc(PVOID lpParam, BOOL TimerOrWaitFired);
