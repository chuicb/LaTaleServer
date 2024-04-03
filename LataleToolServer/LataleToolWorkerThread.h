// LataleLobbyWorkerThread.h

#pragma once

#include "Thread.h"
#include "IOCPThread2.h"

#include "SessionContext.h"

#include "LataleToolServerDefines.h"
#include "FunctionDebugger.h"

#include "IPFilteringList.h"

class CLataleToolWorkerThread : public CIOCPThread2
{
public:
	CLataleToolWorkerThread(void);
	virtual ~CLataleToolWorkerThread(void);

	virtual void OnSent(CSessionContext* pSessionContext);		// 전송 완료 알림

	virtual bool OnAccept(CSessionContext* pSessionContext);
	virtual bool OnDisconnect(CSessionContext* pSessionContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 

private:
	CIPFilteringList m_IPFilteringList;
};
