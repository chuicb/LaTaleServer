// LataleLoginWorkerThreadWithMQ.h

#pragma once

#include "Thread.h"
#include "IOCPThread2.h"

#include "SessionContext.h"

#include "FunctionDebugger.h"

#include "ODBC4AccountDB.h"

#include "IPFilteringList.h"

class CLataleLoginWorkerThreadWithMQ : public CIOCPThread2
{
public:
	CLataleLoginWorkerThreadWithMQ(void);
	virtual ~CLataleLoginWorkerThreadWithMQ(void);

	virtual void OnSent(CSessionContext* pSessionContext);		// 전송 완료 알림

	virtual bool OnAccept(CSessionContext* pSessionContext);
	virtual bool OnDisconnect(CSessionContext* pSessionContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 

private:
	CIPFilteringList m_IPFilteringList;
};
