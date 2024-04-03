// LataleMWWorkerThread.h

#pragma once

#include "Thread.h"
#include "IOCPThread2.h"

#include "SessionContext.h"

#include "FunctionDebugger.h"

class CLataleMWWorkerThread : public CIOCPThread2
{
public:
	CLataleMWWorkerThread(void);
	virtual ~CLataleMWWorkerThread(void);

	virtual void OnSent(CSessionContext* pSessionContext);		// 전송 완료 알림

	virtual bool OnAccept(CSessionContext* pSessionContext);
	virtual bool OnDisconnect(CSessionContext* pSessionContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 

};
