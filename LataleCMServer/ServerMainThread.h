// ServerMainThread.h

#pragma once

#include "CPacketComposer.h"
#include "thread.h"

#include "LataleCMServerDefines.h"
#include "FunctionDebugger.h"

#include "ODBC4GameDB.h"
#include "ODBC4AccountDB.h"

#include "SessionContext.h"
#include "IOCPThread2.h"


class CServerMainThread : public CThread
{
public:
	CServerMainThread(void);
	virtual ~CServerMainThread(void);

	bool OnStartup();
	bool OnCleanup();

	DWORD WINAPI ThreadProc(LPVOID lpData);

	bool ProcessMsg(UINT uiSessionID,BYTE* pData,int nSize);

	// packet handler
	DECLARE_PACKET_PROC(MAILBOX_CS_GETLIST);


private:
	//CODBC4GameDB m_GameDB[MAX_WORLDS];
	//CODBC4AccountDB m_AccountDB;

};

extern DWORD WINAPI ServerMainThreadProc_(LPVOID lpData);
