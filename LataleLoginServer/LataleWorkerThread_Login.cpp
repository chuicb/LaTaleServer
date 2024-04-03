#include "StdAfx.h"
#include <time.h>
#include <stdlib.h>

#include "Util.h"
#include "LockObject.h"
#include "GuardLock.h"

#include "CPacketProcManager.h"

#include ".\lataleworkerthread_login.h"

#include "LataleLoginServerDefines.h"

#include "CSessionManager.h"

CPacketProcManager<LPPACKET_PROC> g_ProcMgr;

extern string g_sAccountDBDSN;
extern string g_sAccountDBID;
extern string g_sAccountDBPW;


CLataleWorkerThread_Login::CLataleWorkerThread_Login(void)
{
}

CLataleWorkerThread_Login::~CLataleWorkerThread_Login(void)
{
}


/////////////////////////////////////////////////////////////////////////////
// Packet Handler

EXTERN_PACKET_PROC(AUTH_CS_LOGIN);
EXTERN_PACKET_PROC(AUTH_CS_LOGOUT);

EXTERN_PACKET_PROC(WORLD_CS_GETLIST);
EXTERN_PACKET_PROC(WORLD_CS_SELECT);
EXTERN_PACKET_PROC(WORLD_CS_CHANNELSTATUS);
EXTERN_PACKET_PROC(CHANNEL_CS_SELECT);
EXTERN_PACKET_PROC(WORLD_CS_ENTER);
EXTERN_PACKET_PROC(WORLD_CS_LEAVE);

//EXTERN_PACKET_PROC(CHAR_CS_GETLIST);
//EXTERN_PACKET_PROC(CHAR_CS_CREATE);
//EXTERN_PACKET_PROC(CHAR_CS_CHECK_CHARNAME);
//EXTERN_PACKET_PROC(CHAR_CS_DELETE);
//EXTERN_PACKET_PROC(CHAR_CS_SELECT);

bool CLataleWorkerThread_Login::OnStartup()
{
	CLogFile& log = GetStartLogFile();
	log.WriteString("CLataleWorkerThread_Login::OnStartup()\n",true);
	log.Flush();

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	// register packetProcs

	REGISTER_PACKET_PROC(AUTH_CS_LOGIN);
	REGISTER_PACKET_PROC(AUTH_CS_LOGOUT);

	REGISTER_PACKET_PROC(WORLD_CS_GETLIST);
	REGISTER_PACKET_PROC(WORLD_CS_SELECT);
	REGISTER_PACKET_PROC(WORLD_CS_CHANNELSTATUS);
	REGISTER_PACKET_PROC(CHANNEL_CS_SELECT);
	REGISTER_PACKET_PROC(WORLD_CS_ENTER);
	REGISTER_PACKET_PROC(WORLD_CS_LEAVE);

	//REGISTER_PACKET_PROC(CHAR_CS_GETLIST);
	//REGISTER_PACKET_PROC(CHAR_CS_CREATE);
	//REGISTER_PACKET_PROC(CHAR_CS_CHECK_CHARNAME);
	//REGISTER_PACKET_PROC(CHAR_CS_DELETE);
	//REGISTER_PACKET_PROC(CHAR_CS_SELECT);

	bool bOK = m_AccountDB.Connect((LPSTR)g_sAccountDBDSN.c_str(),(LPSTR)g_sAccountDBID.c_str(),(LPSTR)g_sAccountDBPW.c_str());
	if(!bOK) 
	{
		assert(false && "m_AccountDB.Connect() was failed.\n");
		return false;
	}

	return true;
}

bool CLataleWorkerThread_Login::OnCleanup()
{
	m_AccountDB.Disconnect();

	CLogFile& log = GetStartLogFile();
	log.WriteString("CLataleWorkerThread_Login::OnCleanup()\n",true);
	log.Flush();

	return true;
}

bool CLataleWorkerThread_Login::OnAccept(const LPSOCKET_CONTEXT /*lpSocketContext*/)
{
	DebugPrint("CLataleWorkerThread_Login::OnAccept()\n");
//
//#if 1
//		TCHAR szDateTime[40];
//	TCHAR* pszFormat = "%04d/%02d/%02d %02d:%02d:%02d";
//	GetCurDateTimeStr((char*)szDateTime,(char*)pszFormat);
//
//	_tprintf(TEXT("Tick=[%s] TotalSessionCount=[%d]\n"),szDateTime,GetSessionMgr()->GetTotalConnection());
//#else
//	_tprintf(TEXT("Tick=[%ld] TotalSessionCount=[%d]\n"),GetTickCount(),GetSessionMgr()->GetTotalConnection());
//#endif


	return true;

}

bool CLataleWorkerThread_Login::OnDisconnect(const LPSOCKET_CONTEXT /*lpSocketContext*/)
{
	DebugPrint("CLataleWorkerThread_Login::OnDisconnect()\n");

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CLataleWorkerThread_Login::OnReceived(const LPSOCKET_CONTEXT lpSocketContext,const TCHAR* pBuffer,const DWORD& dwSize)
{
	assert(lpSocketContext != NULL);

#if 1
	// pBuffer = <len:2><key:2><PacketID:4><PacketData>

	unsigned short len,key;
	unsigned int packetID;
	int offset = 0;

	memcpy(&len,pBuffer,sizeof(len));					offset = sizeof(len);
	memcpy(&key,pBuffer+offset,sizeof(key));			offset += sizeof(key);
	memcpy(&packetID,pBuffer+offset,sizeof(packetID));	offset += sizeof(packetID);

	DebugPrint("CLataleWorkerThread_Login::OnReceived=[%d][%d][%d]\n",len,key,packetID);
#endif

	// Echo the received packet
	if(ECHO_XX_PACKET == packetID)
		SendPacket(lpSocketContext,pBuffer,dwSize);
	else
	{	
		// call handler
		LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(packetID);
		if(pPacketProc)
			pPacketProc(this,lpSocketContext,pBuffer+offset,len-offset);
	}
}

void CLataleWorkerThread_Login::OnSent(const LPSOCKET_CONTEXT /*lpSocketContext*/)
{
	// SendCompleted()
	DebugPrint("CLataleWorkerThread_Login::OnSent()\n");
}

