// ServerMainThread_MGMT.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "LT_Error.h"

#include "PacketID4GM.h"

#include "../Common/ServerStatisticsDefines.h"

//SOCKET g_sMGMTServer = INVALID_SOCKET;

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern string g_sServerLocalIP;
extern string g_sServerPublicIP;
extern SERVER_PORT g_ServerPort;


// MS 로부터 등록할 것을 요청 받음
DEFINE_PACKET_PROC(MG_REGISTER_SERVER_REQ)
{
	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = g_WorldID;
	serverInfo.serverID = g_ServerID;
	_tcsncpy(serverInfo.localIP,g_sServerLocalIP.c_str(),LEN_IP);
	_tcsncpy(serverInfo.publicIP,g_sServerPublicIP.c_str(),LEN_IP);
	serverInfo.port = g_ServerPort;

	_stprintf(serverInfo.name,"LBS_%02d",g_ServerID);

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = PEERTYPE_SERVER_LBS;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GM_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()