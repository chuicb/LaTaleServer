// CMServerApp.h

#pragma once

#include "SimpleServerTemplate.h"
#include "ServerMainThread.h"
#include "CMSWorkerThread.h"

class CCMServerApp : public CSimpleServerTemplate<CCMSWorkerThread>
{
public:
	CCMServerApp(void);
	virtual ~CCMServerApp(void);

	virtual bool OnStartup();
	virtual void OnCleanup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CServerMainThread m_ServerMainThread;
};
