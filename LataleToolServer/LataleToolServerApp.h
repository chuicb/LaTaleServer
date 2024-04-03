// LataleToolServerApp.h

#pragma once

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "LataleToolWorkerThread.h"

class CLataleToolServerApp : public CServerTemplate2<CLataleToolWorkerThread>
{
public:
	CLataleToolServerApp(void);
	virtual ~CLataleToolServerApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CServerMainThread m_ServerMainThread;
};
