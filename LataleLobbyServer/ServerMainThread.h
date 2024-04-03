// ServerMainThread.h

#pragma once

#include "CPacketComposer.h"
#include "Thread_Base.h"

#include "FunctionDebugger.h"

#include "ODBC4GameDB.h"
#include "ODBC4AccountDB.h"

#include "SessionContext.h"
#include "IOCPThread2.h"

#include "ConnectorLBS2MS.h"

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

	//-------------------------------------------------------------------------
	// ÇÔ¼öµé...
	static bool CheckHaveCashItem(CServerMainThread* pThis,CHARID uiCharID);
	//-------------------------------------------------------------------------

	// packet handler

	DECLARE_PACKET_PROC(PROTOCOL_CS_START_RES);

	DECLARE_PACKET_PROC(USER_CS_IN);
	DECLARE_PACKET_PROC(USER_CS_MOVE);

	DECLARE_PACKET_PROC(CHAR_CS_GETLIST);
	DECLARE_PACKET_PROC(CHAR_CS_CREATE);
	DECLARE_PACKET_PROC(CHAR_CS_CHECK_CHARNAME);
	DECLARE_PACKET_PROC(CHAR_CS_DELETE);
	DECLARE_PACKET_PROC(CHAR_CS_SELECT);

	DECLARE_PACKET_PROC(WORLD_SS_LEAVE);

	//DECLARE_PACKET_PROC(MG_NOTICE);
	DECLARE_PACKET_PROC(MG_REGISTER_SERVER_REQ);

private:
	CODBC4GameDB m_GameDB;
	CODBC4AccountDB m_AccountDB;

};

extern DWORD WINAPI ServerMainThreadProc_(LPVOID lpData);
