#pragma once

#include "CPacketComposer.h"
#include "Thread.h"
#include "CIOCPThread.h"

class CLataleWorkerThread_Login;

#include "LataleLoginServerDefines.h"
#include "FunctionDebugger.h"

#include "ODBC4AccountDB.h"

class CLataleWorkerThread_Login : public CIOCPThread
{
public:
	CLataleWorkerThread_Login(void);
	virtual ~CLataleWorkerThread_Login(void);

	virtual void OnReceived(const LPSOCKET_CONTEXT lpSocketContext,const TCHAR* pBuffer,const DWORD& dwSize);	// 무언가를 수신했음을 알림
	virtual void OnSent(const LPSOCKET_CONTEXT lpSocketContext);		// 전송 완료 알림

	virtual bool OnAccept(const LPSOCKET_CONTEXT lpSocketContext);
	virtual bool OnDisconnect(const LPSOCKET_CONTEXT lpSocketContext);

	virtual bool OnStartup();
	virtual bool OnCleanup(); 

	// packet handler

	DECLARE_PACKET_PROC(AUTH_CS_LOGIN);				// id,pw 
	DECLARE_PACKET_PROC(AUTH_CS_LOGOUT);			// uid,passport

	DECLARE_PACKET_PROC(WORLD_CS_GETLIST);
	DECLARE_PACKET_PROC(WORLD_CS_SELECT);
	DECLARE_PACKET_PROC(WORLD_CS_CHANNELSTATUS);
	DECLARE_PACKET_PROC(CHANNEL_CS_SELECT);
	DECLARE_PACKET_PROC(WORLD_CS_ENTER);
	DECLARE_PACKET_PROC(WORLD_CS_LEAVE);

	//DECLARE_PACKET_PROC(CHAR_CS_GETLIST);
	//DECLARE_PACKET_PROC(CHAR_CS_CREATE);
	//DECLARE_PACKET_PROC(CHAR_CS_CHECK_CHARNAME);
	//DECLARE_PACKET_PROC(CHAR_CS_DELETE);
	//DECLARE_PACKET_PROC(CHAR_CS_SELECT);

private:
	CODBC4AccountDB m_AccountDB;
};

extern TCHAR* g_szUserDBDSN;
extern TCHAR* g_szUserDBID;
extern TCHAR* g_szUserDBPW;