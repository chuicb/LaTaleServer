// LataleMgmtServerApp.h

#pragma once

class CLataleWorkerThread4MGMT;

#include "ServerTemplate2.h"
#include "ServerMainThread.h"

class CLataleMgmtServerApp : public CServerTemplate2<CLataleWorkerThread4MGMT>
{
public:
	CLataleMgmtServerApp(void);
	virtual ~CLataleMgmtServerApp(void);

	virtual bool OnStartup();
	virtual bool OnCleanup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

#ifdef _DEBUG
	bool OnTest();
#endif

private:

	CServerMainThread		m_ServerMainThread;
};
