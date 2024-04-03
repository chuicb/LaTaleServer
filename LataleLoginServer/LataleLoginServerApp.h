#pragma once

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "LataleLoginWorkerThreadWithMQ.h"

#include "CallbackTimer.h"

class CLataleLoginServerApp : public CServerTemplate2<CLataleLoginWorkerThreadWithMQ>
{
public:
	CLataleLoginServerApp(void);
	virtual ~CLataleLoginServerApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CCallbackTimer		m_CallbackTimer;
	TIMERQUEUE_PARAM	m_TQParam;

	CServerMainThread	m_ServerMainThread;
};
