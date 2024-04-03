// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"

#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif


// GS ==MGMT_GM_BOOKING==> MServer ==MGMT_GM_BOOKING_REQ==>GS2
// Booking 요청(중계 요청)
DEFINE_PACKET_PROC(MGMT_GM_BOOKING)
{
	// Client ==> CHANNEL_CS_SELECT ==> GameServer ==> MGMT_GM_BOOKING ==> MServer
	USERID		uid = 0;
	PASSPORT	passport = 0;
	SERVER_ID	srcServerID = 0;
	SERVER_ID	destServerID = 0;

	GETVALUE(uid);
	GETVALUE(passport);
	GETVALUE(srcServerID);
	GETVALUE(destServerID);

#if 1
	// GS(src) ==> MS ==> GS(Dest)
	CPacketComposer packet(MGMT_MG_BOOKING_REQ);
	packet << uid << passport << srcServerID << destServerID;

	CServerInfo* pInfo = GetServerManager()->GetServerInfo(destServerID);
	if(pInfo)
	{
		CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
#ifdef _DEBUG
		// 채널 이동 요청
		DebugPrint("MGMT_MG_BOOKING_REQ : uid=[%d] : [%d]==>[%d]\n",uid,srcServerID,destServerID);
#endif
	}
#ifdef __ADD_CHATROOM
	else
	{
		RESULTCODE	resultCode = LT_ERROR_SYSTEMERROR;
		CPacketComposer packet(MGMT_MG_BOOKING);
		packet << resultCode << uid << passport;
		SENDPACKET_PLAINTEXT(packet);
	}
#endif
#else
//
//	// GS(SRC) --> MS
//	RESULTCODE	resultCode = LT_ERROR_FAILED;
//
//	// for testing
//	CPacketComposer packet(MGMT_MG_BOOKING);
//
//	CServerInfo* pDestInfo = GetServerManager()->GetServerInfo(destServerID);
//	if(pDestInfo)
//	{
//		// CheckVacancy();
//
//		//if(pDestInfo->GetCurUsers() >= MAX_CLIENT_SESSION)
//		//	resultCode = LT_ERROR_USERFULL;
//		//else
//			resultCode = LT_NO_ERROR;
//
//		TCHAR szIP[LEN_IP] = {0,};
//		_tcsncpy(szIP,pDestInfo->GetPublicIP(),LEN_IP-1);
//		packet << resultCode << uid << passport;
//		packet.PushBack(szIP,LEN_IP);
//		packet << pDestInfo->GetPort();
//	}
//	else
//	{
//		resultCode = LT_ERROR_FAILED;
//		packet << resultCode;
//	}
//
//	CIOCPThread2::SendPacket2(lpSocketContext->socket,packet.GetBuffer(),packet.GetLength(),lpSocketContext->uiSessionID);
#endif
}
DEFINE_PACKET_END()

// booking 처리 결과
DEFINE_PACKET_PROC(MGMT_GM_BOOKING_RES)
{
	RESULTCODE	resultCode = 0;
	USERID		uid = 0;
	PASSPORT	passport2 = 0;
	SERVER_ID	srcServerID = 0;
	SERVER_ID	destServerID = 0;

	GETVALUE(resultCode);
	GETVALUE(uid);
	GETVALUE(passport2);
	GETVALUE(srcServerID);
	GETVALUE(destServerID);


	CPacketComposer packet(MGMT_MG_BOOKING);

	CServerInfo* pDestInfo = GetServerManager()->GetServerInfo(destServerID);
	if(pDestInfo && resultCode == LT_NO_ERROR)
	{
		TCHAR szIP[LEN_IP] = {0,};
		_tcsncpy(szIP,pDestInfo->GetPublicIP(),LEN_IP-1);
		packet << resultCode << uid << passport2;
		packet.PushBack(szIP,LEN_IP);
		packet << pDestInfo->GetPort();
	}
	else
	{
		packet << resultCode << uid << passport2;
	}

	CServerInfo* pSrcInfo = GetServerManager()->GetServerInfo(srcServerID);
	if(pSrcInfo)
	{
		CIOCPThread2::SendPacket_PlainText(pSrcInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

#ifdef _DEBUG
		// 채널 이동 요청 결과 
		DebugPrint("MGMT_GM_BOOKING_RES : uid=[%d] : [%d]<==[%d] : resultCode=[%d]\n",uid,srcServerID,destServerID,resultCode);
#endif
	}
#ifdef _AS_SUPPORTED
	else
	{
		CPacketComposer packet(MGMT_GM_BOOKING_RES);
		packet << resultCode << uid << passport2 << srcServerID << destServerID;
		g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
#endif

}
DEFINE_PACKET_END()
