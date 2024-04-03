// LataleASWorkerThread.h

#pragma once

#include "Thread.h"
#include "IOCPThread2.h"

#include "SessionContext.h"

#include "FunctionDebugger.h"

class CLataleASWorkerThread : public CIOCPThread2
{
public:
	CLataleASWorkerThread(void);
	virtual ~CLataleASWorkerThread(void);

	virtual void OnSent(CSessionContext* pSessionContext);		// 전송 완료 알림

	virtual bool OnAccept(CSessionContext* pSessionContext);
	virtual bool OnDisconnect(CSessionContext* pSessionContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 

};
