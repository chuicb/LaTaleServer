// CMSWorkerThread.h

#pragma once

#include "Thread.h"
#include "IOCPThread2.h"

#include "SessionContext.h"

#include "LataleCMServerDefines.h"
#include "FunctionDebugger.h"

#include "IPFilteringList.h"

class CCMSWorkerThread : public CIOCPThread2
{
public:
	CCMSWorkerThread(void);
	virtual ~CCMSWorkerThread(void);

	virtual void OnReceived(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwSize);	// 무언가를 수신했음을 알림
	virtual void OnSent(CSessionContext* pSessionContext);		// 전송 완료 알림

	virtual bool OnAccept(CSessionContext* pSessionContext);
	virtual bool OnDisconnect(CSessionContext* pSessionContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 

private:
	CIPFilteringList m_IPFilteringList;
};
