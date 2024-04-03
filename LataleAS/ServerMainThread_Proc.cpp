#include "stdafx.h"
#include "ServerMainThread.h"

DEFINE_PACKET_PROC(GM_REGISTER_SERVER)
{
	SERVER_INFO serverInfo = {0,};

	GETDATA(&serverInfo,sizeof(SERVER_INFO));

	RESULTCODE resultCode = LT_ERROR_FAILED;

	if(pSessionContext)
	{
		if(serverInfo.serverType == PEERTYPE_SERVER_MS 
			|| serverInfo.serverType == PEERTYPE_SERVER_LS
			|| serverInfo.serverType == PEERTYPE_SERVER_TS)
		{
			pSessionContext->SetInstanceID(serverInfo.serverID);
			pSessionContext->SetPeerType(serverInfo.serverType);
		}

		if(GetServerManager()->Register(serverInfo.serverID,serverInfo,pSessionContext))
		{
			resultCode = LT_NO_ERROR;
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}

		// response
		CPacketComposer packet(MG_REGISTER_SERVER);
		packet << resultCode;
		SENDPACKET_PLAINTEXT(packet);

#ifdef __ADD_GLOBALEVENT
		// 2008.03.24 dhpark 게임서버 재시작시 툴서버에 적용된 전역이벤트 요청
		if(LT_NO_ERROR == resultCode)
		{
			if(PEERTYPE_SERVER_GS == serverInfo.serverType
				|| PEERTYPE_SERVER_IDS == serverInfo.serverType
				|| PEERTYPE_SERVER_PS == serverInfo.serverType)
			{
				CPacketComposer objPacket(TOOL_AT_GLOBALEVENT_RESETAPPLYEVENT);
				objPacket.PushBack(serverInfo.worldID);
				objPacket.PushBack(serverInfo.serverID);

				GetServerManager()->SendBufferToServerType((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), PEERTYPE_SERVER_TS);
			}
		}
#endif
	}
}
DEFINE_PACKET_END()


// 월드 혼잡도 요청
DEFINE_PACKET_PROC_NO_DEBUGPRINT(GM_WORLDSTATUS)
{
	UINT16 curUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// 동접수
	UINT16 maxUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// 최대 접속 가능 인원수

	GetServerManager()->GetUserInfo_For_World(curUsers,maxUsers);

	CPacketComposer packet(MG_WORLDSTATUS);
	packet.PushBack(&curUsers,sizeof(curUsers));
	packet.PushBack(&maxUsers,sizeof(maxUsers));

	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC_NO_DEBUGPRINT(MGMT_GM_STATUS)
{
	UINT16 worldID = 0;
	UINT16 serverID = 0;
	UINT16 curUsers = 0;
	UINT16 maxUsers = 0;
	float	fFPS_Tm = 0.f;
	float	fFPS_Tdb = 0.f;

	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(curUsers);
	GETVALUE(maxUsers);
	GETVALUE(fFPS_Tm);
	GETVALUE(fFPS_Tdb);

	//DebugPrint("MGMT_GM_STATUS : [W%dS%d] curUsers=[%d] maxUsers=[%d] fFPS=[%f]\n",worldID,serverID,curUsers,maxUsers,fFPS);

	GetServerManager()->UpdateCurUsers(serverID,curUsers,maxUsers);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(MGMT_GM_CHANNELSTATUS)
{
	UINT16	worldID;
	UINT32	uiSessionID;
	SERVER_ID serverID;
	GETVALUE(worldID);
	GETVALUE(uiSessionID);
	GETVALUE(serverID);

	//DebugPrint("MGMT_GM_CHANNELSTATUS : wid=[%d] uiSessionID=[%d]\n",worldID,uiSessionID);

	UINT8			numOfChannels = 0;
	CHANNEL_INFO	chInfo[MAX_CHANNELS] = {0,};

	GetServerManager()->GetServerStatus(worldID,chInfo,numOfChannels);

	CPacketComposer packet(MGMT_MG_CHANNELSTATUS);
	packet << worldID << uiSessionID;
	packet << (UINT8) numOfChannels;
	packet.PushBack(&chInfo,sizeof(CHANNEL_INFO)*numOfChannels);

	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()



// LS == MGMT_GM_BOOKING==> AS == MGMT_GM_BOOKING ==>MS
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

	CPacketComposer packet(MGMT_GM_BOOKING);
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
}
DEFINE_PACKET_END()
