// ServerMainThread.h

#pragma once

#include "CPacketComposer.h"
#include "Thread_Base.h"

#include "FunctionDebugger.h"
#include "SessionContext.h"

class CServerMainThread : public CThread_Base
{
public:
	CServerMainThread(void);
	virtual ~CServerMainThread(void);

	bool OnStartup();
	bool OnCleanup();

	bool ProcessMsg(CPacketMsg* pMsg);
	static bool ProcessOSPPacket(CServerMainThread* pThis,TCHAR* pszBuf,int nLen);

	bool Input(float fCurTime);
	bool Update(float fCurTime);

	// packet handler
	DECLARE_PACKET_PROC(AUTH_SMW_LOGIN2);
	DECLARE_PACKET_PROC(AUTH_DS_LOGIN2);
	DECLARE_PACKET_PROC(AUTH_SMW_LOGOUT);

};

extern DWORD WINAPI ServerMainThreadProc_(LPVOID lpData);
