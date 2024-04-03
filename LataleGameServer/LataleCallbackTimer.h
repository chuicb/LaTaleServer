#pragma once

#include "CallbackTimer.h"

class CLataleCallbackTimer : public CCallbackTimer
{
public:
	CLataleCallbackTimer(void);
	virtual ~CLataleCallbackTimer(void);
};

extern void CALLBACK LataleCallbackTimerProc(PVOID lpParam, BOOL TimerOrWaitFired);
