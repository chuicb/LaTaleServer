// ServerMainThread.h

#pragma once

#include "CPacketComposer.h"
#include "Thread_Base.h"

#include "FunctionDebugger.h"

#include "SessionContext.h"
#include "IOCPThread2.h"

#include "Connector_Test.h"

class CServerMainThread : public CThread_Base
{
public:
	CServerMainThread(void);
	virtual ~CServerMainThread(void);

	bool OnStartup();
	bool OnCleanup();

	bool ProcessMsg(CPacketMsg* pMsg);

	bool Input(float fCurTime);
	bool Update(float fCurTime);


	// packet handler
	DECLARE_PACKET_PROC(WORLD_SS_LEAVE);

private:

	CConnector_Test	m_vConnectorList[5000];
	int m_nConnectorCount;
};

extern DWORD WINAPI ServerMainThreadProc_(LPVOID lpData);
