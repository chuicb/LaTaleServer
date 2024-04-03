#pragma once

#include "IOCPThread2.h"

// 옥션의 I/O 관련 입출력을 담당
class CLataleWorkerThread4Room : public CIOCPThread2
{
public:
	CLataleWorkerThread4Room(void);
	virtual ~CLataleWorkerThread4Room(void);

	virtual void OnSent(CSessionContext* pSessionContext);		// 전송 완료 알림

	virtual bool OnAccept(CSessionContext* pSessionContext);
	virtual bool OnDisconnect(CSessionContext* pSessionContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 
};
