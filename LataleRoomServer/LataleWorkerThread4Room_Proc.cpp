// // LataleWorkerThread4MGMT_proc.cpp
#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "../LataleMGMTServer/ServerInfo.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "CPacketComposer.h"
#include "SessionManager2.h"

#include "GlobalDefines_Share.h"

#include "ChatRoomListManager.h"
#include "UserListManager.h"

DEFINE_PACKET_PROC(GR_REGISTER_SERVER)
{
	SERVER_INFO serverInfo = {0,};

	GETDATA(&serverInfo,sizeof(SERVER_INFO));

	RESULTCODE resultCode = LT_ERROR_FAILED;

	if(pSessionContext)
	{
		pSessionContext->SetInstanceID(serverInfo.serverID);
		pSessionContext->SetPeerType(serverInfo.serverType);

		if(GetServerManager()->Register(serverInfo.serverID,serverInfo,pSessionContext))
		{
			resultCode = LT_NO_ERROR;
			// 해당 서버 내의 룸, 유저 초기화...(이전 연결 시 추가된 정보들 삭제)
			if(serverInfo.serverType == PEERTYPE_SERVER_IDS)	// 인던 서버가 내려간 경우 대화방 파괴됐으므로 리스트 및 오브젝트 파괴
				GetChatRoomListMgr()->DestroyAllRoomInServer(serverInfo.serverID);
			GetUserListMgr()->DeleteUserListInServer(serverInfo.serverID);
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}

		// response
		CPacketComposer packet(RG_REGISTER_SERVER);
		packet << resultCode;
		SENDPACKET_PLAINTEXT(packet);

	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_DEFINE)
{
	int nMAXMemberinRoom, nMAXUser_Search;

	GETVALUE(nMAXMemberinRoom);
	GETVALUE(nMAXUser_Search);

	GetUserListMgr()->SetDefinedMaxMemberCount(min(nMAXMemberinRoom, CHATROOM_MAX_MEMBER_IN_ROOM));
	GetUserListMgr()->SetDefinedMaxUserCount(min(nMAXUser_Search, CHATROOM_MAX_USER_TYPESEARCH));
}
DEFINE_PACKET_END()