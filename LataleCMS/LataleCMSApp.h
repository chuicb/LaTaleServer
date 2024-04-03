#pragma once

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "LataleWorkerThread.h"

#include "CallbackTimer.h"

class CLataleCMSApp : public CServerTemplate2<CLataleWorkerThread>
{
public:
	CLataleCMSApp(void);
	virtual ~CLataleCMSApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CCallbackTimer		m_CallbackTimer;
	TIMERQUEUE_PARAM	m_TQParam;

	CServerMainThread	m_ServerMainThread;
};
