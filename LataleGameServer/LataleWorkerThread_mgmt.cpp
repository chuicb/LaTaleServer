// LataleWorkerThread_mgmt.cpp

#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "WaitingListManager.h"		// 수정 필요

#include "PC.h"
#include "PCManager.h"
#include "CIOCP.h"

#include "../LataleMGMTServer/ServerInfo.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;
extern float g_fFPS_Tm;
extern float g_fFPS_Tdb;

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern string g_sServerLocalIP;
extern string g_sServerPublicIP;
extern SERVER_PORT g_ServerPort;

extern string g_sServerName;
extern int g_iServerType;


// MS 로부터 등록할 것을 요청 받음
DEFINE_PACKET_PROC(MG_REGISTER_SERVER_REQ)
{
	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = g_WorldID;
	serverInfo.serverID = g_ServerID;
	_tcsncpy(serverInfo.localIP,g_sServerLocalIP.c_str(),LEN_IP);
	_tcsncpy(serverInfo.publicIP,g_sServerPublicIP.c_str(),LEN_IP);
	serverInfo.port = g_ServerPort;

	_tcsncpy(serverInfo.name,g_sServerName.c_str(),LEN_SERVERNAME-1);

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = g_iServerType;
	serverInfo.optionFlags = 0;


	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()


/*
 *	

	1. ServerTimerQueue 또는 ServerTimerThread 구현 필요
		- 주기적으로 게임 서버의 상태를 관리서버로 전송 (MGMT_GM_STATUS)
 */


 DEFINE_PACKET_PROC(MGMT_MG_STATUS)
{
	// SetServerInfo(channelID);
	// SetServerStatus(SERVERSTATUS_STARTING)

	UINT16 curUserCount = (UINT16)GetSessionMgr2()->GetTotalConnection();
	UINT16 maxUserCount = MAX_CLIENT_SESSION;

	CPacketComposer packet(MGMT_GM_STATUS);
	packet << (UINT16)g_WorldID << (UINT16)g_ServerID;
	packet << curUserCount << maxUserCount;
	packet << g_fFPS_Tm << g_fFPS_Tdb;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(TOOL_MG_NOTICE)
{
	UINT8 displayTime = 0;
	UINT8 optionFlags = 0;
	UINT16 uiLen = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);


	GETVALUE(displayTime);
	GETVALUE(optionFlags);
	GETVALUE(uiLen);
	uiLen = BETWEEN(0,uiLen,MAX_CHATMSG_LEN);
	if(uiLen > 0)
	{
		GETDATA(szMsg,uiLen);
	}

	RESULTCODE		resultCode = LT_NO_ERROR;
	CPacketComposer packet(MSG_SC_NOTICE);
	if(resultCode == LT_NO_ERROR && uiLen > 0)
	{
		packet << resultCode << displayTime << optionFlags << uiLen;
		if(uiLen > 0)
			packet.PushBack(szMsg,uiLen);
		GetPCMgr()->BroadcastPacket(packet);
	}
}
DEFINE_PACKET_END()



