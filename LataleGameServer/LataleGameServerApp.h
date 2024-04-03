#pragma once


#include "OSPConnectorThread.h"
#include "LataleGameLogicThread.h"

#include "LataleWorkerThreadWithMsgQ.h"

#include "ServerTemplate2.h"

class CLataleGameServerApp : public CServerTemplate2<CLataleWorkerThreadWithMsgQ>
{
public:
	CLataleGameServerApp(void);
	virtual ~CLataleGameServerApp(void);

	virtual bool OnCleanup();
	virtual bool OnStartup();

	void StopServer();

#ifdef _DEBUG
	bool OnTest();

	//void DumpPacketID();
#endif

private:

	CLataleGameLogicThread m_GameLogicThread;			// 기본 게임 로직 구현

	COSPConnectorThread m_OSPConnectorThread;

public:
	bool LoadConfigure(TCHAR* pszConfigureFile);
};
