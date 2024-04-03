// LataleWorkerThread_world.cpp

#include "stdafx.h"

#include "ServerMainThread.h"
#include "LataleLoginServerDefines.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern CConnectorLS2MS	g_Connector2AS;

// World 혼잡도 체크 용도
extern UINT16 g_usCurUsers_Total[MAX_WORLDS];
extern UINT16 g_usMaxUsers_Total[MAX_WORLDS];

// 0 (normal), 1(TestServer), ...
int g_iServerOption = SERVEROPTION_DEFAULT;	//SERVEROPTION_TESTSVR;

// 월드 혼잡도 팩터
float g_fLoadStep1 = 0.1f;		// 쾌적	less 10%
float g_fLoadStep2 = 0.75f;		// 보통	10 ~ 75%
float g_fLoadStep3 = 0.95f;		// 혼잡	75 ~ 95%
float g_fLoadStep4 = 1.0f;		// 초과



DEFINE_PACKET_PROC(WORLD_CS_GETLIST)
{
	UINT8 numOfWorlds = 0;
	WORLD_INFO worldInfo[100];
	USERID userID;

	GETVALUE(userID);

	memset(&worldInfo,0,sizeof(worldInfo));

	// Load world list from DB
	pThis->m_AccountDB.GetWorldList(userID,numOfWorlds,worldInfo,100);

	int iWorldID = 0;

	if(g_iServerOption & SERVEROPTION_TESTSVR)
	{
		UINT8 nWorldCount = 0;
		WORLD_INFO testWorldInfo[MAX_WORLDS] = {0,};

		for(int i=0;i<numOfWorlds;++i)
		{
			if(IS_TESTWORLD(worldInfo[i].wid))
			{
				memcpy(&testWorldInfo[nWorldCount],&worldInfo[i],sizeof(WORLD_INFO));

				++nWorldCount;
			}
		}

		SENDPACKET_WITH_SENDQUEUE_BEGIN(WORLD_SC_GETLIST)
			packet << nWorldCount;
			if(nWorldCount > 0)
				packet.PushBack((BYTE*)testWorldInfo,sizeof(WORLD_INFO)*nWorldCount);
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);

		return;
	}
	else
	{
		numOfWorlds = min(numOfWorlds,100);

		// World 혼잡도 계산
		for(int i=0;i<numOfWorlds;++i)
		{
			iWorldID = worldInfo[i].wid -1;
			iWorldID = BETWEEN(0,iWorldID,MAX_WORLDS-1);

			// 0 나누기 방지
			int maxUsers = max(1,g_usMaxUsers_Total[iWorldID]);
			float fStatus = (float)g_usCurUsers_Total[iWorldID] / maxUsers;
			if(fStatus < g_fLoadStep1)			// less 10%
				worldInfo[i].status = 0;		// 쾌적
			else if(fStatus < g_fLoadStep2)		// 10 ~ 75%
				worldInfo[i].status = 1;		// 보통
			else if(fStatus < g_fLoadStep3)		// 75 ~ 95%
				worldInfo[i].status = 2;		// 혼잡
			else 
				worldInfo[i].status = 3;		// 초과
		}
	}


	SENDPACKET_WITH_SENDQUEUE_BEGIN(WORLD_SC_GETLIST)
		packet << numOfWorlds;
		if(numOfWorlds > 0)
			packet.PushBack((BYTE*)worldInfo,sizeof(WORLD_INFO)*numOfWorlds);
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_CS_CHANNELSTATUS)
{
	UINT8 numOfChannels = 0;

	WORLD_ID worldID = 0;
	GETVALUE(worldID);

	if(worldID < 1)
		return;

	CPacketComposer packet(MGMT_GM_CHANNELSTATUS);
	packet << worldID;
	packet << pSessionContext->GetSessionID();
	packet << 0;
	g_Connector2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHANNEL_CS_SELECT)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;
	WORLD_ID	worldID = 0;
	SERVER_ID	channelID = 0;
	USERID		uid = 0;
	PASSPORT	passport = 0;

	GETVALUE(worldID);
	GETVALUE(channelID);
	GETVALUE(uid);
	GETVALUE(passport);

	// LoginServer ==> MServer ==> GameServer (BOOKING)

	CPacketComposer packet(MGMT_GM_BOOKING);
	packet << uid << passport;
	packet << g_ServerID << channelID;

	if(!g_Connector2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		resultCode = LT_ERROR_FAILED;

		SENDPACKET_WITH_SENDQUEUE_BEGIN(CHANNEL_SC_SELECT)
			packet << resultCode;
		SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_CS_ENTER)
{
	RESULTCODE	resultCode		= LT_ERROR_FAILED;
	USERID		userID;
	PASSPORT	passport;

	GETVALUE(userID);
	GETVALUE(passport);

	resultCode		= LT_NO_ERROR;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(WORLD_SC_ENTER)
		packet << resultCode;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_CS_LEAVE)
{
	RESULTCODE	resultCode		= LT_ERROR_FAILED;
	USERID		userID;
	PASSPORT	passport;

	GETVALUE(userID);
	GETVALUE(passport);

	// delete

	resultCode = LT_NO_ERROR;

	SENDPACKET_WITH_SENDQUEUE_BEGIN(WORLD_SC_LEAVE)
		packet << resultCode;
	SENDPACKET_WITH_SENDQUEUE_END(pSessionContext);
}
DEFINE_PACKET_END()


// OnDisconnect --> MsgQ --> MainLogicThread
DEFINE_PACKET_PROC(WORLD_SS_LEAVE)
{
	// 주의 : 이미 pSessionContext가 삭제되었으므로 절대 사용 금지
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32 uiInstanceID;
	UINT32 uiSessionID;

	GETVALUE(uiInstanceID);	
	GETVALUE(uiSessionID);

	ONLINE_USER_INFO* pUser = GetUserManager()->Find(uiSessionID);
	if(pUser)
	{
		GetUserManager()->Unregister(uiSessionID);

		CPacketComposer packet(USER_GA_OUT);
		packet << pUser->uiUserID;
		packet << pUser->uiServerID;
		packet << pUser->uiSessionID;
		g_Connector2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
	else
	{
		DebugPrint("GetUserManager()->Find() == NULL\n");
	}
}
DEFINE_PACKET_END()

