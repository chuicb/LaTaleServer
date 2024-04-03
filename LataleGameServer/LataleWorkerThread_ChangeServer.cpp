// LataleWorkerThread_ChangeServer.cpp

// 채널 이동

#include "stdafx.h"
#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2MS g_Connector2MS;

extern WORLD_ID		g_WorldID;
extern int			g_iServerType;

// 채널 이동할 서버 목록 요청
DEFINE_PACKET_PROC2(WORLD_CS_CHANNELSTATUS,pPC)
{
	WORLD_ID	worldID = 0;
	UINT32		uiSessionID = 0;
	GETVALUE(worldID);
	
	if(pSessionContext)
		uiSessionID = pSessionContext->GetSessionID();

	if(worldID != g_WorldID)
		worldID = g_WorldID;

	// SendPacket to MGMT
	CPacketComposer packet(MGMT_GM_CHANNELSTATUS);
	packet << worldID;
	packet << uiSessionID;
	packet << g_ServerID;		// MGMT_MG_CHANNELSTATUS 를 리턴 받기 위함

	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

#ifdef _DEBUG
	DebugPrint("WORLD_CS_CHANNELSTATUS : sessionID=[%d] \n",uiSessionID);
#endif
}
DEFINE_PACKET_END()


// 채널 이동시 현 시점에서 booking 요청
DEFINE_PACKET_PROC2(GAME_CS_CHANGE_CHANNEL,pPC)
{
	WORLD_ID	worldID = 0;
	SERVER_ID	destChannelID = 0;

	GETVALUE(worldID);
	GETVALUE(destChannelID);

	// 캐릭터가 배틀 상태가 아닌경우만 이동가능함.
	// 인던서버에서는 전투중채널이동을 허용합니다.(마을귀환아이템, 이리스석탑아이템등을 사용할수 있게함)
	// 2007.11.21 dhpark PVP서버 추가
	if(!pPC->IsSetCounter(MASK(BATTLE)) || PEERTYPE_SERVER_IDS == g_iServerType || PEERTYPE_SERVER_PS == g_iServerType) 
	{
#ifdef __ADD_CHATROOM			// 채팅방에서 채널변경 막기... 불가능?? 
		//CIndun* pIndun = GetIndunMgr()->Find(pPC->GetIndunID());
		//if(pIndun)
		//{
		//	INDUNIN *pIndunIn = pIndun->GetIndunIn();
		//	if(pIndunIn)
		//	{
		//		if(pIndunIn->byType == INDUN_TYPE_CHATROOM)	// 대화방에서 채널 변경은 불가.
		//		{
		//			if(PEERTYPE_SERVER_IDS == g_iServerType)
		//			CPacketComposer packet(GAME_SC_CHANGE_CHANNEL);
		//			packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_ID;
		//			SENDPACKET2(pPC, packet);
		//			return;
		//		}
		//	}
		//}
		CPCMain::SendPacket_MGMT_GM_BOOKING(pPC, destChannelID);
#else
		CPacketComposer packet(MGMT_GM_BOOKING);
		packet << pPC->GetUserID() << pPC->GetPassport() << g_ServerID << destChannelID;

		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
#endif

#ifdef _DEBUG
		DebugPrint("GAME_CS_CHANGE_CHANNEL : [%d] [%d ==> %d]\n",pPC->GetUserID(),g_ServerID,destChannelID);
#endif

	}
	else // 이동 불가인 경우
	{
		CPacketComposer packet(GAME_SC_CHANGE_CHANNEL);
		packet << (GLOBAL_STRING_ID)DEFAULT_ERROR_FAIL_BY_BATTLE;
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()