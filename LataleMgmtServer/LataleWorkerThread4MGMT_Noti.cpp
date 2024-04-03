// // LataleWorkerThread4MGMT_Noti.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"

#include "OnlineFriendManager.h"
#include "GuildManager.h"

#include "ConnectorMS2AS.h"	
extern CConnectorMS2AS g_ConnectorMS2AS;

DEFINE_PACKET_PROC(CHANNEL_GM_IN)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32	uiUserID = 0;
	UINT32	uiCharID = 0;
	UINT16	uiServerID = 0;
#ifdef __ADD_GUILD
	INT32	iGNum = 0;
#endif

	GETVALUE(uiUserID);
	GETVALUE(uiCharID);
	GETVALUE(uiServerID);
#ifdef __ADD_GUILD
	GETVALUE(iGNum);
#endif
 
	UINT8		uiNotiType = 1;					// 1(NotiType_Friend_OnlineStatus)
	UINT8		uiStatus = 1;					// 1(CH_IN),2(CH_OUT) [,3(CH_MOVE),4(ETC)]
	// UINT32		uiCharID;					// Notification를 수신할 대상
	UINT32		uiNotiActorCharID = uiCharID;	// 해당 Notification의 대상
	UINT16		uiServerID2 = uiServerID;		// Actor가 위치한 서버
	UINT8		len = 0;
	TCHAR		szActorCharName[MAX_LEN_NAME] = {0,};

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		SC_ERROR("CHANNEL_GM_IN : pUser == NULL\n");
		return;	
	}

	_tcsncpy(szActorCharName,pUser->GetCharName(),MAX_LEN_NAME);
	len = (UINT8)_tcslen(szActorCharName)+1;

	//1. uiCharID를 친구로 등록하고 있는 캐릭터 목록를 얻음
	COnlineFriendManager::setCharIDList* pSet = GetOnlineFriendManager()->GetCharIDs(uiCharID);
	if(pSet)
	{
		// pList에 대한 보호 불필요 (why? MainLogicThread 동작 원리 때문)
	
		CPacketComposer packet(NOTI_MG_FRIEND_STATUS);
		
		UINT32 uiCharID_Target = 0;

		COnlineFriendManager::setCharIDList::const_iterator pos = pSet->begin();
		for(;pos != pSet->end();++pos)
		{
			uiCharID_Target = *pos;
			if(!GetOnlineFriendManager()->IsFriend(uiCharID_Target,uiCharID))
			{
				//단방향 친구 등록일 경우, 친구 알리미 무시됨
				continue;
			}

			//2. uiCharID를 친구로 등록하고 있는 캐릭터들 모두에게 uiCharID의 입장을 알림
			COnlineUserInfo* pUser2 = GetOnlineUserListManager()->FindByCharID(uiCharID_Target);
			if(pUser2 && pUser2->GetServerID() > 0 && pUser2->GetStatus() == USERIN_STATUS_IN)
			{
				packet.Init(NOTI_MG_FRIEND_STATUS);
				packet << uiNotiType << uiStatus << uiCharID_Target << uiNotiActorCharID << uiServerID2 ;
				packet << len;
				if(len > 0)
				{
					packet.PushBack(szActorCharName,len);
				}

				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser2->GetServerID());
				if(pServerInfo)
				{
					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
#ifdef _DEBUG
					DebugPrint("CHANNEL_GM_IN : uid=[%d] charID=[%d] serverID=[%d]\n",uiUserID,uiCharID,uiServerID);
#endif
				}
			}
		}
	}

#ifdef __ADD_GUILD
	// 길드원 로그인 메세지 보내기
	if(0 != iGNum)
	{
		CGuild* pGuild = GetGuildMgr()->Find(iGNum);
		if(pGuild)
		{
			GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find((INT32)uiCharID);
			if(pGuildMember)
			{
				pGuildMember->wServerID = uiServerID;
				// 길드원들에게 멤버정보변경메세지송신
				pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_LOGIN, pGuildMember);
			}
		}
	}
#endif

	DECLARE_TCHAR(szID,MAX_LEN_ID);
	DECLARE_TCHAR(szCharName,MAX_LEN_NAME);
	if(pUser)
	{
		_tcsncpy(szID,pUser->GetID(),MAX_LEN_ID);
		_tcsncpy(szCharName,pUser->GetCharName(),MAX_LEN_NAME);
	}

	CPacketComposer packet(CHANNEL_MA_IN);
	packet << uiUserID << uiCharID << uiServerID;
	packet.PushBack(szID,MAX_LEN_ID);
	packet.PushBack(szCharName,MAX_LEN_NAME);
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

#ifdef _DEBUG
	GetOnlineFriendManager()->Dump();
#endif

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(CHANNEL_GM_OUT)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32	uiUserID = 0;
	UINT32	uiCharID = 0;
	UINT16	uiServerID = 0;
#ifdef __ADD_GUILD
	INT32	iGNum = 0;
#endif

	GETVALUE(uiUserID);
	GETVALUE(uiCharID);
	GETVALUE(uiServerID);
#ifdef __ADD_GUILD
	GETVALUE(iGNum);
#endif


	UINT8		uiNotiType = 1;					// 1(NotiType_Friend_OnlineStatus)
	UINT8		uiStatus = 2;					// 1(CH_IN),2(CH_OUT) [,3(CH_MOVE),4(ETC)]
	// UINT32		uiCharID;					// Notification를 수신할 대상
	UINT32		uiNotiActorCharID = uiCharID;	// 해당 Notification의 대상
	UINT16		uiServerID2 = uiServerID;		// Actor가 위치한 서버
	UINT8		len = 0;
	TCHAR		szActorCharName[MAX_LEN_NAME] = {0,};

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		SC_ERROR("CHANNEL_GM_OUT : pUser == NULL\n");
		return;	
	}

	_tcsncpy(szActorCharName,pUser->GetCharName(),MAX_LEN_NAME);
	len = (UINT8)_tcslen(szActorCharName)+1;

	//1. uiCharID를 친구로 등록하고 있는 캐릭터 목록를 얻음
	COnlineFriendManager::setCharIDList* pSet = GetOnlineFriendManager()->GetCharIDs(uiCharID);
	if(pSet)
	{
		// pList에 대한 보호 불필요 (why? MainLogicThread 동작 원리 때문)
	
		CPacketComposer packet(NOTI_MG_FRIEND_STATUS);

		UINT32 uiCharID_Target = 0;

		COnlineFriendManager::setCharIDList::const_iterator pos = pSet->begin();
		for(;pos != pSet->end();++pos)
		{
			uiCharID_Target = *pos;
			if(!GetOnlineFriendManager()->IsFriend(uiCharID_Target,uiCharID))
			{
				//단방향 친구 등록일 경우, 친구 알리미 무시됨
				continue;
			}

			//2. uiCharID를 친구로 등록하고 있는 캐릭터들 모두에게 uiCharID의 퇴장을 알림
			COnlineUserInfo* pUser2 = GetOnlineUserListManager()->FindByCharID(uiCharID_Target);
			if(pUser2 && pUser2->GetServerID() > 0 && pUser2->GetStatus() == USERIN_STATUS_IN)
			{
				packet.Init(NOTI_MG_FRIEND_STATUS);
				packet << uiNotiType << uiStatus << uiCharID_Target << uiNotiActorCharID << uiServerID2 ;
				packet << len;
				if(len > 0)
				{
					packet.PushBack(szActorCharName,len);
				}

				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser2->GetServerID());
				if(pServerInfo)
				{
					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
#ifdef _DEBUG
					DebugPrint("CHANNEL_GM_OUT : uid=[%d] charID=[%d] serverID=[%d]\n",uiUserID,uiCharID,uiServerID);
#endif
				}
			}
		}
	}

#ifdef __ADD_GUILD
	// 길드원 로그아웃 메세지 보내기
	if(0 != iGNum)
	{
		CGuild* pGuild = GetGuildMgr()->Find(iGNum);
		if(pGuild)
		{
			GUILD_MEMBER* pGuildMember = pGuild->GetGuildMemberMgr()->Find((INT32)uiCharID);
			if(pGuildMember)
			{
				pGuildMember->wServerID = 0;
				// 길드원들에게 멤버정보변경메세지송신
				pThis->BroadCast4MemberMsg(pGuild, (UINT8)GUILD_MSG_MEMBER_LOGOUT, pGuildMember);
			}
		}
	}
#endif

	CPacketComposer packet(CHANNEL_MA_OUT);
	packet << uiUserID << uiCharID << uiServerID;
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

#ifdef _DEBUG
	GetOnlineFriendManager()->Dump();
#endif

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(NOTI_GM_FRIEND_REGISTER_LIST)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32		uiCharID = 0;
	UINT8		nCount = 0;
	UINT32		uiFriendCharIDs[MAX_FRIEND_LIST];
	
	GETVALUE(uiCharID);
	GETVALUE(nCount);

	nCount = min(MAX_FRIEND_LIST,nCount);

	GETDATA(&uiFriendCharIDs,sizeof(UINT32)*nCount);

	if(0 != GetOnlineFriendManager()->Register(uiCharID,uiFriendCharIDs,nCount))
	{
		// error;
	}

#ifdef _DEBUG
	GetOnlineFriendManager()->Dump();
#endif

}
DEFINE_PACKET_END()



DEFINE_PACKET_PROC(NOTI_GM_FRIEND_UNREGISTER_LIST)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32	uiCharID = 0;

	GETVALUE(uiCharID);

	if(0 != GetOnlineFriendManager()->Unregister(uiCharID))
	{
		// error;
	}

#ifdef _DEBUG
	GetOnlineFriendManager()->Dump();
#endif

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(NOTI_GM_FRIEND_ADD)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32		uiCharID = 0;
	UINT32		uiFriendCharID = 0;

	GETVALUE(uiCharID);
	GETVALUE(uiFriendCharID);

	if(0 != GetOnlineFriendManager()->Add(uiCharID,uiFriendCharID))
	{
		// error;
	}

#ifdef _DEBUG
	GetOnlineFriendManager()->Dump();
#endif

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(NOTI_GM_FRIEND_DELETE)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32		uiCharID = 0;
	UINT32		uiFriendCharID = 0;

	GETVALUE(uiCharID);
	GETVALUE(uiFriendCharID);

	if(0 != GetOnlineFriendManager()->Delete(uiCharID,uiFriendCharID))
	{
		// error;
	}

#ifdef _DEBUG
	GetOnlineFriendManager()->Dump();
#endif

}
DEFINE_PACKET_END()
