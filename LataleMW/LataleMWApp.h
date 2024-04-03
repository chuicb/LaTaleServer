
#pragma once

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "LataleMWWorkerThread.h"

class CLataleMWApp : public CServerTemplate2<CLataleMWWorkerThread>
{
public:
	CLataleMWApp(void);
	virtual ~CLataleMWApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CServerMainThread	m_ServerMainThread;
};
