// CMSServerApp.h

#pragma once

#include "SimpleServerTemplate.h"
#include "ServerMainThread.h"
#include "CMSWorkerThread.h"

class CCMSServerApp : public CSimpleServerTemplate<CCMSWorkerThread>
{
public:
	CCMSServerApp(void);
	virtual ~CCMSServerApp(void);

	virtual bool OnStartup();
	virtual void OnCleanup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CServerMainThread m_ServerMainThread;
};
