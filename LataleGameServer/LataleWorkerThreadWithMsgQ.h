// LataleWorkerThreadWithMsgQ.h
#pragma once

class CIOCPThread2;
class CSessionContext;

class CLataleWorkerThreadWithMsgQ :	public CIOCPThread2
{
public:
	CLataleWorkerThreadWithMsgQ(void);
	virtual ~CLataleWorkerThreadWithMsgQ(void);

	void OnSent(CSessionContext* /*pSessionContext*/);		// 전송 완료 알림

	bool OnAccept(CSessionContext* pSessionContext);
	bool OnDisconnect(CSessionContext* pSessionContext);

	bool OnStartup();
	bool OnCleanup(); 
};

