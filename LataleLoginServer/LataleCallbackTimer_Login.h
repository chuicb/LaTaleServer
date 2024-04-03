#pragma once

#include "CallbackTimer.h"

class CLataleCallbackTimer_Login : public CCallbackTimer
{
public:
	CLataleCallbackTimer_Login(void);
	virtual ~CLataleCallbackTimer_Login(void);
};

extern void CALLBACK LoginCallbackTimerProc(PVOID lpParam, BOOL TimerOrWaitFired);
