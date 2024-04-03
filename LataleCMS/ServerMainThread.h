// ServerMainThread.h

#pragma once

#include "CPacketComposer.h"
#include "Thread_Base.h"

#include "FunctionDebugger.h"

#include "ODBC4AccountDB.h"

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
	//DECLARE_PACKET_PROC(WORLD_CS_ENTER);
	//DECLARE_PACKET_PROC(WORLD_CS_LEAVE);

	DECLARE_PACKET_PROC(MG_REGISTER_SERVER_REQ);

	DECLARE_PACKET_PROC(CHAT_CS_MSG);
	DECLARE_PACKET_PROC(MSG_CS_NOTICE);


private:

	CODBC4AccountDB	m_AccountDB;
};

extern DWORD WINAPI ServerMainThreadProc_(LPVOID lpData);
