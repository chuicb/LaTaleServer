// ServerMainThread.h

#pragma once

#include "CPacketComposer.h"
#include "Thread_Base.h"

#include "FunctionDebugger.h"

#include "ODBC4AccountDB.h"
#include "SessionContext.h"

#include "ConnectorLS2MS.h"

class CServerMainThread : public CThread_Base
{
public:
	CServerMainThread(void);
	virtual ~CServerMainThread(void);

	bool OnStartup();
	bool OnCleanup();

	bool ProcessMsg(CPacketMsg* pMsg);
	static bool ProcessOSPPacket(CServerMainThread* pThis,TCHAR* pszBuf,int nLen);
	static RESULTCODE CheckReturnCodeForSanda(TCHAR cReturnCode);

	bool Input(float fCurTime);
	bool Update(float fCurTime);

	void CheckResourceVersion(CPacketMsg* pPacketMsg,bool& bReturn);

	// packet handler

	DECLARE_PACKET_PROC(PROTOCOL_CS_START_RES);

	DECLARE_PACKET_PROC(AUTH_CS_KEYLOGIN);							// keyID,startTime
	DECLARE_PACKET_PROC(AUTH_CS_LOGIN_EX);	
	DECLARE_PACKET_PROC(AUTH_CS_EKEY);	
	DECLARE_PACKET_PROC(AUTH_CS_EKEY_SN);	

	DECLARE_PACKET_PROC(USER_CS_IN);
	DECLARE_PACKET_PROC(USER_CS_MOVE);

	DECLARE_PACKET_PROC(WORLD_CS_GETLIST);
	DECLARE_PACKET_PROC(WORLD_CS_CHANNELSTATUS);
	DECLARE_PACKET_PROC(CHANNEL_CS_SELECT);
	DECLARE_PACKET_PROC(WORLD_CS_ENTER);
	DECLARE_PACKET_PROC(WORLD_CS_LEAVE);
	DECLARE_PACKET_PROC(WORLD_SS_LEAVE);

	DECLARE_PACKET_PROC(O2G_OSP_PACKET);

	DECLARE_PACKET_PROC(MG_REGISTER_SERVER_REQ);


	DECLARE_PACKET_PROC(AUTH_MWS_LOGIN2);
	DECLARE_PACKET_PROC(AUTH_MWS_EKEY);

private:

	CODBC4AccountDB	m_AccountDB;
};

extern DWORD WINAPI ServerMainThreadProc_(LPVOID lpData);
