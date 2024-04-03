// LataleASServerApp.h

#pragma once

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "LataleASWorkerThread.h"

class CLataleASServerApp : public CServerTemplate2<CLataleASWorkerThread>
{
public:
	CLataleASServerApp(void);
	virtual ~CLataleASServerApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CServerMainThread	m_ServerMainThread;
};
