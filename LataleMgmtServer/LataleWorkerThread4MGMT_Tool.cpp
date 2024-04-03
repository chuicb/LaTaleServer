// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

extern WORLD_ID	g_WorldID;

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

DEFINE_PACKET_PROC(TOOL_GM_KICKOUT)
{
	UINT32 uiSessionIDForTS;
	UINT32 uiSessionID;
	GLOBAL_STRING_ID uiErrorID = 0;

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiErrorID);

	// AS서버에 송신
	CPacketComposer packet(TOOL_MA_KICKOUT);
	packet << uiSessionIDForTS;
	packet << uiSessionID;
	packet << uiErrorID;
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_GM_FINDUSER)
{
	UINT32 uiSessionIDForTS;
	UINT32 uiSessionID;
	UINT32 uiUserID;
	UINT8 byValid;
	UINT32 uiPCSessionID;

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiUserID);
	GETVALUE(byValid);
	GETVALUE(uiPCSessionID);

	// 툴서버에 캐릭명을 송신하기 위해서 유저정보를 다시 검색
	char szCharName[LEN_NAME+1] = {0,};
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "** DEFINE_PACKET_PROC(TOOL_GM_FINDUSER) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);
	}
	else
	{
		memcpy(szCharName, pUser->GetCharName(), LEN_NAME);
	}
	
	GLOBAL_STRING_ID	uiErrorID = 0;

	// 송신
	CPacketComposer packet(TOOL_MA_FINDUSER);
	packet << uiSessionIDForTS;
	packet << uiSessionID;
	packet << uiUserID;
	packet << uiErrorID;
	packet << byValid;									// 게임서버에 실제로 존재여부(0:X, 1:존재)
	packet << uiPCSessionID;
	packet.PushBack(szCharName, LEN_NAME+1);			// 채널서버에서 플레이중일때 선택된 캐릭터명
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(TOOL_GM_CASHSHOP)
{
	UINT32				uiSessionIDForTS;
	UINT32				uiSessionID;	// 세션아이디(툴클라이언트의 세션아이디)
	UINT16				worldID = g_WorldID;				// 0(all)
	UINT16				serverID = 0;			// 0(all)
	UINT8				optionFlags = 0;			// 0: 캐쉬샵닫기 1: 캐쉬샵 버전 업데이트 2: 캐쉬샵열기 3:추천상품닫기 4:추천상품 버전업데이트 5:추천상품열기
	GLOBAL_STRING_ID	uiErrorID = 0;		// 에러코드

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(optionFlags);
	GETVALUE(uiErrorID);

	char szError[512] = {0,};
	sprintf(szError, "DEFINE_PACKET_PROC(TOOL_GM_CASHSHOP) %d %d %d %d %d %d\n", uiSessionIDForTS, uiSessionID, worldID, serverID, optionFlags, uiErrorID);
	SC_ERROR(szError);

	CPacketComposer packet(TOOL_MA_CASHSHOP);
	packet << uiSessionIDForTS;
	packet << uiSessionID;
	packet << worldID;
	packet << serverID;
	packet << optionFlags;
	packet << uiErrorID;
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_GM_GLOBALEVENT_REALLIST)
{
	UINT32 uiSessionIDForTS = 0;			// MS에서 TS의 SessionID
	UINT32 uiSessionID = 0;					// TS에서 Client의 SessionID
	UINT16 wWorldID = 0;
	UINT16 wServerID = 0;
	INT32 iCnt = 0;
	GLOBALEVENT arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,};

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(wWorldID);
	GETVALUE(wServerID);
	GETVALUE(iCnt);
	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
	}

	CPacketComposer objPacket(TOOL_MA_GLOBALEVENT_REALLIST);
	objPacket << uiSessionIDForTS;
	objPacket << uiSessionID;
	objPacket << wWorldID;
	objPacket << wServerID;
	objPacket << iCnt;
	for(int i=0; i<iCnt; i++)
	{
		objPacket.PushBack(&arrGlobalEvent[i], sizeof(GLOBALEVENT));
	}
	
	g_ConnectorMS2AS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(TOOL_GM_GLOBALEVENT_DELETE_REAL)
{
	UINT32 uiSessionIDForTS = 0;			// MS에서 TS의 SessionID
	UINT32 uiSessionID = 0;					// TS에서 Client의 SessionID
	GLOBAL_STRING_ID uiErrorID = 0;			// 에러코드
	GLOBALEVENT stGlobalEvent = {0,};

	GETVALUE(uiSessionIDForTS);
	GETVALUE(uiSessionID);
	GETVALUE(uiErrorID);
	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	CPacketComposer objPacket(TOOL_MA_GLOBALEVENT_DELETE_REAL);
	objPacket << uiSessionIDForTS;
	objPacket << uiSessionID;
	objPacket << uiErrorID;
	objPacket.PushBack(&stGlobalEvent, sizeof(GLOBALEVENT));
	
	g_ConnectorMS2AS.SendBufferEx(objPacket.GetBuffer(),objPacket.GetLength());

}
DEFINE_PACKET_END()

