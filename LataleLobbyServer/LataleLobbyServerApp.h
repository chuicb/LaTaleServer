// LataleLobbyServerApp.h

#pragma once

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "LataleLobbyWorkerThread.h"

class CLataleLobbyServerApp : public CServerTemplate2<CLataleLobbyWorkerThread>
{
public:
	CLataleLobbyServerApp(void);
	virtual ~CLataleLobbyServerApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

	bool LoadConfigure(TCHAR* pszConfigureFile);

private:

	CServerMainThread m_ServerMainThread;
};
