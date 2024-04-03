// ServerApp.h

#pragma once

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "myWorkerThread.h"

class CServerApp : public CServerTemplate2<CmyWorkerThread>
{
public:
	CServerApp(void);
	virtual ~CServerApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

private:

	CServerMainThread m_ServerMainThread;
};
