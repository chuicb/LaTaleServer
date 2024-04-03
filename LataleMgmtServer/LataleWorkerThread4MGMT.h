// LataleWorkerThread4MGMT.h

#pragma once

#include "Thread.h"
#include "IOCPThread2.h"

#include "SessionContext.h"

#include "LataleMGMTServerDefines.h"

class CLataleWorkerThread4MGMT : public CIOCPThread2
{
public:
	CLataleWorkerThread4MGMT(void);
	virtual ~CLataleWorkerThread4MGMT(void);

	virtual void OnSent(CSessionContext* pSessionContext);		// 전송 완료 알림

	virtual bool OnAccept(CSessionContext* pSessionContext);
	virtual bool OnDisconnect(CSessionContext* pSessionContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 
};
