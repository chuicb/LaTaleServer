// // LataleWorkerThread4MGMT_proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"

#include "GlobalDefines_Share.h"
#include "GuildManager.h"

#ifdef _AS_SUPPORTED
	#include "ConnectorMS2AS.h"	
	extern CConnectorMS2AS g_ConnectorMS2AS;
#endif

#include "PCMain.h"
#include "../LataleGameLogic/TeamManager.h"

extern int g_iCheckDuplicationMode;

DEFINE_PACKET_PROC(GM_REGISTER_SERVER)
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

#ifdef _AS_SUPPORTED
			CPacketComposer packet(GM_REGISTER_SERVER);
			packet.PushBack(&serverInfo,sizeof(SERVER_INFO));
			g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
#endif
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}

		// response
		CPacketComposer packet(MG_REGISTER_SERVER);
		packet << resultCode;
		SENDPACKET_PLAINTEXT(packet);

	}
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

#ifdef _AS_SUPPORTED
	CPacketComposer packet(MGMT_GM_STATUS);
	packet << worldID << serverID << curUsers << maxUsers << fFPS_Tm << fFPS_Tdb;
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
#endif
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC( MGMT_XX_REFRESH_SERVERINFO )
{
	UINT16 worldID = 0;
	UINT16 channelID = 0;

	GETVALUE(worldID);
	GETVALUE(channelID);

	if(worldID == 0)	// all world
	{
	}
	else if(channelID == 0)	// all channel
	{
	}

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC( MGMT_GM_GETSERVERINFOS )
{
	UINT16 worldID = 0;
	//UINT16 channelID = 0;

	GETVALUE(worldID);
	//GETVALUE(channelID);

	worldID = BETWEEN(1,worldID,MAX_WORLDS);
	
	//channelID = BETWEEN(1,channelID,MAX_CHANNELS);
	//if(channelID == 0)	// all channel
	//{
	//}

	// 2008.01.25 dhpark ÀÎ´ø°ú PVP¼­¹öÀÇ Ãß°¡·Î ¼­¹ö¼ö¿¡ ´ëÇÑ °è»êÀ» MAX_CHANNELS¿¡¼­ MAX_WORLDSERVERS·Î º¯°æÇÕ´Ï´Ù.
	int nServers = 0;
	SERVER_INFO serverInfos[MAX_WORLDSERVERS];
	GetServerManager()->GetServerInfos(worldID,serverInfos,nServers);

	CPacketComposer packet(MGMT_MG_GETSERVERINFOS);
	packet << (UINT16)worldID << (UINT16)nServers;
	if(nServers > 0)
		packet.PushBack(&serverInfos,sizeof(SERVER_INFO)*nServers);

	SENDPACKET_PLAINTEXT(packet);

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

// ¿ùµå È¥Àâµµ ¿äÃ»
DEFINE_PACKET_PROC(GM_WORLDSTATUS)
{
	UINT16 curUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// µ¿Á¢¼ö
	UINT16 maxUsers[MAX_WORLDS][MAX_CHANNELS] = {0,};		// ÃÖ´ë Á¢¼Ó °¡´É ÀÎ¿ø¼ö

	GetServerManager()->GetUserInfo_For_World(curUsers,maxUsers);

	CPacketComposer packet(MG_WORLDSTATUS);
	packet.PushBack(&curUsers,sizeof(curUsers));
	packet.PushBack(&maxUsers,sizeof(maxUsers));

	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

// (´Ù¸¥ Ã¤³Î»óÀÇ) Ä£±¸/±Ó¼Ó¸» º¸³»±â
DEFINE_PACKET_PROC(GM_CHAT_MSG_ROUTE)
{
	BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	UINT8			lenSender = 0;
	DECLARE_VAR(TCHAR,szSenderName,MAX_LEN_NAME);

	// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
	UINT8			uiFontColor = 0;						// CHAT_COLOR.LDT::ItemID
	UINT8			uiOptions = 0;							// reserved for FontSize,FontType

	GETVALUE(scope);

	GETVALUE(uiFontColor);
	GETVALUE(uiOptions);

	GETVALUE(len);
	len = min(len,MAX_CHATMSG_LEN);
	GETDATA(szMsg,len);

	if(len < 1)
		 return;

	GETVALUE(lenSender);
	lenSender = min(lenSender,LEN_NAME);
	GETDATA(szSenderName,lenSender);

	UINT8 flagDoReplyToSender = 0;	
	GETVALUE(flagDoReplyToSender);

	WORLD_ID uiWorldID = 0;
	SERVER_ID uiServerID = 0;
	UINT8 uReceiverCount = 0;							// ¼ö½ÅÀÚ ¼ö

	GLOBAL_STRING_ID itemID = 0;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
	CServerInfo* pServerInfo = NULL;
	COnlineUserInfo* pUserInfo = NULL;

	COnlineUserInfo* pSenderInfo = GetOnlineUserListManager()->FindByCharName(szSenderName);
	if(!pSenderInfo)
	{
		// rowid Ãß°¡
		char szError[512] = {0,};
		sprintf(szError, "** DEFINE_PACKET_PROC(GM_CHAT_MSG_ROUTE) -- if(!pSenderInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    Sender = %s, Scope = %d, Msg %s \n", szSenderName, scope, szMsg);
		SC_ERROR(szError);
		return;
	}
	uiWorldID = pSenderInfo->GetWorldID();

	if(scope == SCOPE_WHISPER)
	{
		UINT8			lenReceiver = 0;
		DECLARE_VAR(TCHAR,szReceiverName,MAX_LEN_NAME);

		GETVALUE(lenReceiver);
		lenReceiver = min(lenReceiver,LEN_NAME);
		GETDATA(szReceiverName,lenReceiver);

		pUserInfo = GetOnlineUserListManager()->FindByCharName(szReceiverName);
		if(pUserInfo && uiWorldID == pUserInfo->GetWorldID())
		{
			uiServerID = pUserInfo->GetServerID();

			pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
			if(pServerInfo)
			{
				CPacketComposer packet(MG_CHAT_MSG_ROUTE);
				packet << (GLOBAL_STRING_ID)itemID;
				packet << scope;
				packet << uiFontColor << uiOptions;
				packet << len;
				packet.PushBack(szMsg,len);
				packet << lenSender;
				packet.PushBack(szSenderName,lenSender);
				packet << lenReceiver;
				packet.PushBack(szReceiverName,lenReceiver);

				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

				itemID = 0;
			}
			else
			{
				itemID = 5013000;
			}
		}
		else
		{
			// ±Ó¼Ó¸» ´ë»óÀÌ ¾øÀ» °æ¿ì ¿À·ù ¸Þ¼¼Áö(5013000)¸¦ replyÇÔ
			itemID = 5013000;
		}

		// ¼Û½ÅÀÚ¿¡°Ô Reply
		if(flagDoReplyToSender > 0)
		{
			pUserInfo = GetOnlineUserListManager()->FindByCharName(szSenderName);
			if(pUserInfo)
			{
				uiServerID = pUserInfo->GetServerID();

				pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
				if(pServerInfo)
				{
					CPacketComposer packet(MG_CHAT_MSG_ROUTE_REPLY_TO_SENDER);
					packet << (GLOBAL_STRING_ID)itemID;
					packet << scope;
					packet << uiFontColor << uiOptions;
					packet << len;
					packet.PushBack(szMsg,len);
					packet << lenSender;
					packet.PushBack(szSenderName,lenSender);
					packet << lenReceiver;
					packet.PushBack(szReceiverName,lenReceiver);

					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
				}
			}
		}
	}
	else if(scope == SCOPE_FRIENDLIST)
	{
		CHARID		uiCharIDs[MAX_FRIEND_LIST] = {0,};			// ¼ö½ÅÀÚ charID

		GETVALUE(uReceiverCount);
		uReceiverCount = min(uReceiverCount,MAX_FRIEND_LIST);
		GETDATA(uiCharIDs,uReceiverCount*sizeof(CHARID));

		int nRouteCount = 0;		// Å¸ Ã¤³Î·Î Áß°è ¿äÃ»ÇÑ È½¼ö
		itemID = 0;

		for(int i=0;i<(int)uReceiverCount;++i)
		{
			pUserInfo = GetOnlineUserListManager()->FindByCharID(uiCharIDs[i]);
			if(pUserInfo && uiWorldID == pUserInfo->GetWorldID())
			{
				uiWorldID = pUserInfo->GetWorldID();
				uiServerID = pUserInfo->GetServerID();

				pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
				if(pServerInfo)
				{
					CPacketComposer packet(MG_CHAT_MSG_ROUTE);
					packet << (GLOBAL_STRING_ID)itemID;
					packet << scope;
					packet << uiFontColor << uiOptions;
					packet << len;
					packet.PushBack(szMsg,len);
					packet << lenSender;
					packet.PushBack(szSenderName,lenSender);
					packet << (UINT8) 1;
					packet << (CHARID) uiCharIDs[i];

					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

					++nRouteCount;
				}
			}
		}

		if(nRouteCount > 0)
		{
			itemID = 0;
		}
		else
		{
			// ´ë»óÀÌ ¾øÀ» °æ¿ì ¿À·ù ¸Þ¼¼Áö(5001000)¸¦ replyÇÔ
			itemID = 5001000;
		}

		// ¼Û½ÅÀÚ¿¡°Ô Reply
		if(flagDoReplyToSender > 0)
		{
			pUserInfo = GetOnlineUserListManager()->FindByCharName(szSenderName);
			if(pUserInfo)
			{
				uiServerID = pUserInfo->GetServerID();

				pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
				if(pServerInfo)
				{
					CPacketComposer packet(MG_CHAT_MSG_ROUTE_REPLY_TO_SENDER);
					packet << (GLOBAL_STRING_ID)itemID;
					packet << scope;
					packet << uiFontColor << uiOptions;
					packet << len;
					packet.PushBack(szMsg,len);
					packet << lenSender;
					packet.PushBack(szSenderName,lenSender);

					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
				}
			}
		}

	}
	else if(scope == SCOPE_WORLD)
	{
		
		GETVALUE(uiWorldID);
		GETVALUE(uiServerID);

		// 2008.01.25 dhpark ÀÎ´ø°ú PVP¼­¹öÀÇ Ãß°¡·Î ¼­¹ö¼ö¿¡ ´ëÇÑ °è»êÀ» MAX_CHANNELS¿¡¼­ MAX_GAMESERVERS·Î º¯°æÇÕ´Ï´Ù.
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_GAMESERVERS];
		GetServerManager()->GetGameServerInfos(uiWorldID,serverInfos,nServers);

		for(int i = 0; i < nServers; ++i)
		{
			pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
			if(pServerInfo)
			{
				CPacketComposer packet(MG_CHAT_MSG_ROUTE_CHANNEL);
				packet << (GLOBAL_STRING_ID)itemID;
				packet << scope;
				packet << uiFontColor << uiOptions;
				packet << len;
				packet.PushBack(szMsg,len);
				packet << lenSender;
				packet.PushBack(szSenderName,lenSender);
				packet << (UINT16)(uiServerID % 100);

				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}

		//pUserInfo = GetOnlineUserListManager()->FindByCharID(uiCharIDs[i]);
		//	if(pUserInfo && uiWorldID == pUserInfo->GetWorldID())
		//	{
		//		uiWorldID = pUserInfo->GetWorldID();
		//		uiServerID = pUserInfo->GetServerID();

		//		pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
		//		if(pServerInfo)
		//		{
		//			CPacketComposer packet(MG_CHAT_MSG_ROUTE);
		//			packet << (GLOBAL_STRING_ID)itemID;
		//			packet << scope;
		//			packet << uiFontColor << uiOptions;
		//			packet << len;
		//			packet.PushBack(szMsg,len);
		//			packet << lenSender;
		//			packet.PushBack(szSenderName,lenSender);
		//			packet << (UINT8) 1;
		//			packet << (CHARID) uiCharIDs[i];

		//			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

		//			++nRouteCount;
		//		}
		//	}
		//}

		//if(nRouteCount > 0)
		//{
		//	itemID = 0;
		//}
		//else
		//{
		//	// ´ë»óÀÌ ¾øÀ» °æ¿ì ¿À·ù ¸Þ¼¼Áö(5001000)¸¦ replyÇÔ
		//	itemID = 5001000;
		//}

		//// ¼Û½ÅÀÚ¿¡°Ô Reply
		//if(flagDoReplyToSender > 0)
		//{
		//	pUserInfo = GetOnlineUserListManager()->FindByCharName(szSenderName);
		//	if(pUserInfo)
		//	{
		//		uiServerID = pUserInfo->GetServerID();

		//		pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
		//		if(pServerInfo)
		//		{
		//			CPacketComposer packet(MG_CHAT_MSG_ROUTE_REPLY_TO_SENDER);
		//			packet << (GLOBAL_STRING_ID)itemID;
		//			packet << scope;
		//			packet << uiFontColor << uiOptions;
		//			packet << len;
		//			packet.PushBack(szMsg,len);
		//			packet << lenSender;
		//			packet.PushBack(szSenderName,lenSender);

		//			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		//		}
		//	}
		//}

	}
	else if(scope == SCOPE_WEDDING)
	{
		
		GETVALUE(uiWorldID);
		GETVALUE(uiServerID);

		// 2008.01.25 dhpark ÀÎ´ø°ú PVP¼­¹öÀÇ Ãß°¡·Î ¼­¹ö¼ö¿¡ ´ëÇÑ °è»êÀ» MAX_CHANNELS¿¡¼­ MAX_GAMESERVERS·Î º¯°æÇÕ´Ï´Ù.
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_GAMESERVERS];
		GetServerManager()->GetGameServerInfos(uiWorldID,serverInfos,nServers);

		for(int i = 0; i < nServers; ++i)
		{
			pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
			/*if(pServerInfo && pServerInfo->GetServerType() != PEERTYPE_SERVER_PS)*/
			if(pServerInfo)
			{
				CPacketComposer packet(MG_CHAT_MSG_ROUTE_CHANNEL);
				packet << (GLOBAL_STRING_ID)itemID;
				packet << scope;
				packet << uiFontColor << uiOptions;
				packet << len;
				packet.PushBack(szMsg,len);
				packet << lenSender;
				packet.PushBack(szSenderName,lenSender);
				packet << (UINT16)(uiServerID % 100);

				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
	}
#ifdef __ADD_CHATROOM
	else if(scope == SCOPE_CHATROOM_ADVERT)
	{

		GETVALUE(uiWorldID);
		GETVALUE(uiServerID);

		/*UINT32 uiRoomID, uiRoomNo;
		UINT8 iPassword;
		GETVALUE(uiRoomID);
		GETVALUE(uiRoomNo);
		GETVALUE(iPassword);*/
		CHATROOM_INFO stChatRoomInfo = {0, };
		GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

		// 2008.01.25 dhpark ÀÎ´ø°ú PVP¼­¹öÀÇ Ãß°¡·Î ¼­¹ö¼ö¿¡ ´ëÇÑ °è»êÀ» MAX_CHANNELS¿¡¼­ MAX_GAMESERVERS·Î º¯°æÇÕ´Ï´Ù.
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_GAMESERVERS];
		GetServerManager()->GetGameServerInfos(uiWorldID,serverInfos,nServers);

		for(int i = 0; i < nServers; ++i)
		{
			pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
			if(pServerInfo)
			{
				CPacketComposer packet(MG_CHAT_MSG_ROUTE_CHANNEL);
				packet << (GLOBAL_STRING_ID)itemID;
				packet << scope;
				packet << uiFontColor << uiOptions;
				packet << len;
				packet.PushBack(szMsg,len);
				packet << lenSender;
				packet.PushBack(szSenderName,lenSender);
				packet << (UINT16)(uiServerID % 100);
				packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
				/*packet << uiRoomID;
				packet << uiRoomNo;
				packet << iPassword;*/

				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}
	}
#endif
	else if(scope == SCOPE_GUILD)
	{
		INT32 iGNum = 0;
		GU_ID guidSender = 0;
		GU_ID guidZero = 0;
		SERVER_ID wServerID = 0;

		GETVALUE(iGNum);
		GETVALUE(guidSender);
		GETVALUE(wServerID);

		// ±æµå °Ë»ç
		CGuild* pGuild = GetGuildMgr()->Find(iGNum);
		if(!pGuild) return;

		GUILD_MEMBER* pGuildMember4Send = NULL;
		for(STL_GuildMemberList_i it = pGuild->GetGuildMemberList()->begin(); it != pGuild->GetGuildMemberList()->end(); ++it)
		{
			pGuildMember4Send = (*it).second;
			if(pGuildMember4Send)
			{
				// ¿ÀÇÁ¶óÀÎÀÎ ¸â¹ö°Ë»ç
				if(0 >= pGuildMember4Send->wServerID) continue;

				// *** ¹Ì°á : ¼º´ÉÀ» À§ÇØ¼­ °³¼±ÇÊ¿äÇÔ. Áö±ÝÀº ½Ã°£¾øÀ½. ¤Ð¤Ð
				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pGuildMember4Send->wServerID);
				if(pServerInfo)
				{
					CPacketComposer packet(MG_CHAT_MSG_ROUTE);
					packet << (GLOBAL_STRING_ID)itemID;
					packet << scope;
					packet << uiFontColor << uiOptions;
					packet << len;
					packet.PushBack(szMsg,len);
					packet << lenSender;
					packet.PushBack(szSenderName,lenSender);
					packet << pGuildMember4Send->iCharID; // ±æµåÃ¤ÆÃÀ» ¹ÞÀ» Ä³¸¯ÅÍ DBÅ°
					// 2007.08.10 dhpark È­ÀÚ¿Í °°Àº Ã¤³Î¸¸ GUID¸¦ º¸³»¾ßÇÕ´Ï´Ù.
					if(wServerID == pGuildMember4Send->wServerID)
					{
						packet << guidSender;
					}
					else
					{
						packet << guidZero;
					}
					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
				}
			}
		}
	}
	else if(scope == SCOPE_TEAM)
	{
		UINT32 uiActTeamID = 0;
		INT32 iSenderCharID = 0;

		GETVALUE(uiActTeamID);
		GETVALUE(iSenderCharID);

		CTeam* pActTeam = GetTeamMgr()->Find(uiActTeamID);
		if(pActTeam)
		{
			// ¼Û½ÅÀÚÁ¤º¸¸¦ °Ë»öÇÏ¿© ÆÀ¿øÀÌ ¾Æ´Ï¸é ÆÐ½º
			if(NULL == pActTeam->FindMember(iSenderCharID)) return;

			for(int i=0; i<pActTeam->GetMemberCnt(); i++)
			{
				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pActTeam->GetMember(i)->wServerID);
				if(pServerInfo)
				{
					CPacketComposer packet(MG_CHAT_MSG_ROUTE);
					packet << (GLOBAL_STRING_ID)itemID;
					packet << scope;
					packet << uiFontColor << uiOptions;
					packet << len;
					packet.PushBack(szMsg,len);
					packet << lenSender;
					packet.PushBack(szSenderName,lenSender);
					packet << pActTeam->GetMember(i)->iCharID; // ÆÀÃ¤ÆÃÀ» ¹ÞÀ» Ä³¸¯ÅÍ DBÅ°
					packet << iSenderCharID; // ÆÀÃ¤ÆÃÀ» º¸³½ Ä³¸¯ÅÍ DBÅ°(Å¬¶óÀÌ¾ðÆ®¿¡¼­ Ã£¾Æ¼­ ¸»Ç³¼±À» Ç¥½ÃÇÏ±â À§ÇØ¼­ Ãß°¡ÇÔ)
					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
				}
			}
		}
	}
}
DEFINE_PACKET_END()


//	ÁÄÌì£¬2008£­8£­18 ÎÂÊ¤Ãû 
DEFINE_PACKET_PROC(GM_CHAT_MSG_ROUTE_MONEY)
	BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	UINT8			lenSender = 0;
	DECLARE_VAR(TCHAR,szSenderName,MAX_LEN_NAME);

	// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
	UINT8			uiFontColor = 0;						// CHAT_COLOR.LDT::ItemID
	UINT8			uiOptions = 0;							// reserved for FontSize,FontType
	ITEMID			useitemID = 0;

	GETVALUE(scope);

	GETVALUE(uiFontColor);
	GETVALUE(uiOptions);
	GETVALUE(useitemID);

	GETVALUE(len);
	len = min(len,MAX_CHATMSG_LEN);
	GETDATA(szMsg,len);

	if(len < 1)
		 return;

	GETVALUE(lenSender);
	lenSender = min(lenSender,LEN_NAME);
	GETDATA(szSenderName,lenSender);

	WORLD_ID uiWorldID = 0;
	SERVER_ID uiServerID = 0;

	GLOBAL_STRING_ID itemID = 0;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
	CServerInfo* pServerInfo = NULL;

	COnlineUserInfo* pSenderInfo = GetOnlineUserListManager()->FindByCharName(szSenderName);
	if(!pSenderInfo)
	{
		// rowid Ãß°¡
		char szError[512] = {0,};
		sprintf(szError, "** DEFINE_PACKET_PROC(GM_CHAT_MSG_ROUTE) -- if(!pSenderInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    Sender = %s, Scope = %d, Msg %s \n", szSenderName, scope, szMsg);
		SC_ERROR(szError);
		return;
	}
	uiWorldID = pSenderInfo->GetWorldID();

	GETVALUE(uiWorldID);
	GETVALUE(uiServerID);

	// 2008.01.25 dhpark ÀÎ´ø°ú PVP¼­¹öÀÇ Ãß°¡·Î ¼­¹ö¼ö¿¡ ´ëÇÑ °è»êÀ» MAX_CHANNELS¿¡¼­ MAX_GAMESERVERS·Î º¯°æÇÕ´Ï´Ù.
	int nServers = 0;
	SERVER_INFO serverInfos[MAX_GAMESERVERS];
	GetServerManager()->GetGameServerInfos(uiWorldID,serverInfos,nServers);

	for(int i = 0; i < nServers; ++i)
	{
		pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
		if(pServerInfo)
		{
			CPacketComposer packet(MG_CHAT_MSG_ROUTE_CHANNEL_MONEY);
			packet << (GLOBAL_STRING_ID)itemID;
			packet << scope;
			packet << uiFontColor << uiOptions;
			packet << useitemID;
			packet << len;
			packet.PushBack(szMsg,len);
			packet << lenSender;
			packet.PushBack(szSenderName,lenSender);
			packet << (UINT16)(uiServerID % 100);
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		}
	}
DEFINE_PACKET_END()

//	ÁÄÌì£¬2008£­8£­18 ÎÂÊ¤Ãû 
DEFINE_PACKET_PROC(GM_CHAT_MSG_PCINFO)

	BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	CHARACTER_INFO2 pcinfo;
	memset(&pcinfo, 0, sizeof(pcinfo));

	// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
	UINT8			uiFontColor = 0;						// CHAT_COLOR.LDT::ItemID
	UINT8			uiOptions = 0;							// reserved for FontSize,FontType
	ITEMID			useitemID = 0;
	UINT16			uItemCount	= 0;
	UINT16			uChannelID = 0;

	GETVALUE(scope);

	GETVALUE(uiFontColor);
	GETVALUE(uiOptions);
	GETVALUE(useitemID);
	GETDATA(&pcinfo, sizeof(pcinfo));

	GETVALUE(uItemCount);
	if (uItemCount > FIGURE_BASIC_MAX + EQUIP_SLOT_MAX + FASHION_SLOT_MAX)
	{
		return ;
	}
	FIGURE_ITEM tFigureItemList[FIGURE_BASIC_MAX + EQUIP_SLOT_MAX + FASHION_SLOT_MAX] ;
	GETDATA(tFigureItemList, uItemCount * sizeof(FIGURE_ITEM));

	GETVALUE(len);
	len = min(len,MAX_CHATMSG_LEN);
	GETDATA(szMsg,len);
	
	if(len < 1)
	{
		 return;
	}
	GETVALUE(uChannelID);

	WORLD_ID uiWorldID = 0;

	GLOBAL_STRING_ID itemID = 0;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
	CServerInfo* pServerInfo = NULL;

	TCHAR szName[16 + 1];
	memset(szName, 0, sizeof(szName));
	memcpy(szName, pcinfo.BaseInfo.szName, sizeof(pcinfo.BaseInfo.szName));
	COnlineUserInfo* pSenderInfo = GetOnlineUserListManager()->FindByCharName(szName);

	if(!pSenderInfo)
	{
		// rowid Ãß°¡
		char szError[512] = {0,};
		sprintf(szError, "** DEFINE_PACKET_PROC(GM_CHAT_MSG_PCINFO) -- if(!pSenderInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    Sender = %s, Scope = %d, Msg %s \n", szName, scope, szMsg);

		SC_ERROR(szError);
		return;
	}
	uiWorldID = pSenderInfo->GetWorldID();
	// 2008.01.25 dhpark ÀÎ´ø°ú PVP¼­¹öÀÇ Ãß°¡·Î ¼­¹ö¼ö¿¡ ´ëÇÑ °è»êÀ» MAX_CHANNELS¿¡¼­ MAX_GAMESERVERS·Î º¯°æÇÕ´Ï´Ù.
	int nServers = 0;
	SERVER_INFO serverInfos[MAX_GAMESERVERS];
	GetServerManager()->GetGameServerInfos(uiWorldID,serverInfos,nServers);

	for(int i = 0; i < nServers; ++i)
	{
		pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
		if(pServerInfo)
		{
			CPacketComposer packet(MG_CHAT_MSG_PCINFO);
			packet << (GLOBAL_STRING_ID)itemID;
			packet << scope;
			packet << uiFontColor << uiOptions;
			packet << useitemID;
			packet.PushBack(&pcinfo, sizeof(pcinfo));
			packet << uItemCount;
			packet.PushBack(tFigureItemList, uItemCount * sizeof(FIGURE_ITEM));

			packet << len;
			packet.PushBack(szMsg,len);
			packet << uChannelID;
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		}
	}
DEFINE_PACKET_END()

// GM --> MS : ±Ó¼Ó¸»ÀÇ Â÷´Ü °á°ú¸¦ ¼Û½ÅÀÚ¿¡°Ô reply ¿ëµµ·Î »ç¿ë
DEFINE_PACKET_PROC(GM_CHAT_MSG_ROUTE_REPLY_TO_SENDER)
{
	BROADCAST_SCOPE	scope = (BROADCAST_SCOPE)0;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	UINT8			lenSender = 0;
	DECLARE_VAR(TCHAR,szSenderName,MAX_LEN_NAME);

	// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
	UINT8			uiFontColor = 0;						// CHAT_COLOR.LDT::ItemID
	UINT8			uiOptions = 0;							// reserved for FontSize,FontType

	GLOBAL_STRING_ID	itemID = 0;							// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª

	GETVALUE(itemID);
	GETVALUE(scope);

	GETVALUE(uiFontColor);
	GETVALUE(uiOptions);

	GETVALUE(len);
	len = min(len,MAX_CHATMSG_LEN);
	GETDATA(szMsg,len);

	if(len < 1)
		return;

	GETVALUE(lenSender);
	lenSender = min(lenSender,LEN_NAME);
	GETDATA(szSenderName,lenSender);

	WORLD_ID uiWorldID = 0;
	SERVER_ID uiServerID = 0;

	CServerInfo* pServerInfo = NULL;

	COnlineUserInfo* pSenderInfo = GetOnlineUserListManager()->FindByCharName(szSenderName);
	if(!pSenderInfo)
	{
		SC_ERROR("pSenderInfo == NULL \n");
		return;
	}
	uiWorldID = pSenderInfo->GetWorldID();
	uiServerID = pSenderInfo->GetServerID();

	if(scope == SCOPE_WHISPER)
	{
		UINT8			lenReceiver = 0;
		DECLARE_VAR(TCHAR,szReceiverName,MAX_LEN_NAME);

		GETVALUE(lenReceiver);
		lenReceiver = min(lenReceiver,LEN_NAME);
		GETDATA(szReceiverName,lenReceiver);

		pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
		if(pServerInfo)
		{
			CPacketComposer packet(MG_CHAT_MSG_ROUTE_REPLY_TO_SENDER);
			packet << (GLOBAL_STRING_ID)itemID;
			packet << scope;
			packet << uiFontColor << uiOptions;
			packet << len;
			packet.PushBack(szMsg,len);
			packet << lenSender;
			packet.PushBack(szSenderName,lenSender);
			packet << lenReceiver;
			packet.PushBack(szReceiverName,lenReceiver);

			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		}
	}
	else if(scope == SCOPE_FRIENDLIST)
	{
	}
}
DEFINE_PACKET_END()

// {{{ add by zjp 2008-08-28
// int					iPackageID;					//CASH_SHOP.LDT::ItemID
// UINT8				len;						// szMsg³¤¶È
// TCHAR				szMsg[];					// ÏûÏ¢
// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö
DEFINE_PACKET_PROC(GM_CASHSHOP_ASK_BUY)
{
	// int				iPackageID		= 0;	//CASH_SHOP.LDT::ItemID
	UINT8			nPackageID		= 0;
	DECLARE_VAR(int, iPackageID, 20);
	char			szActCharName[LEN_NAME+1];
	char			szRcvCharName[LEN_NAME+1];
	UINT8			len;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

	// GETVALUE(iPackageID		);
	GETVALUE(nPackageID);
	BETWEEN(0, nPackageID, 20);
	if (nPackageID <= 0)
		return;
	GETDATA(iPackageID, sizeof(iPackageID[0]) * nPackageID);
	GETVALUE(len);

	BETWEEN(0,len,MAX_CHATMSG_LEN);
	if(len <= 0) 
		return;

	GETDATA(&szMsg,len);

	Trim(szMsg);

	if(_tcslen(szMsg) < 1) 
		return;

	GETDATA(szActCharName, LEN_NAME+1);
	GETDATA(szRcvCharName, LEN_NAME+1);

	COnlineUserInfo*	pSenderInfo	= GetOnlineUserListManager()->FindByCharName(szActCharName);
	if (!pSenderInfo)
	{
		SC_ERROR("pSenderInfo == NULL \n");
		return ;
	}

	COnlineUserInfo*	pRcvUser	= GetOnlineUserListManager()->FindByCharName(szRcvCharName);
	if (!pRcvUser)
	{
		// ½ÓÊÕÍæ¼Ò²»ÔÚÏß
		SC_ERROR("pRcvUser == NULL \n");
		// ¿ÉÒÔ»Ø¸´Ò»Ð©·µ»ØÐÅÏ¢
		CPacketComposer packet(MG_CASHSHOP_ASK_BUY);
		GLOBAL_STRING_ID		iErrorMsg		= 4000001;
		packet			<< iErrorMsg;
		// packet			<< iPackageID;
		packet			<< nPackageID;
		packet.PushBack(iPackageID, sizeof(iPackageID[0])*nPackageID);
		packet.PushBack(szActCharName, LEN_NAME+1);
		packet.PushBack(szRcvCharName, LEN_NAME+1);

		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	CPacketComposer packet(MG_CASHSHOP_ASK_BUY_RECV);
	UINT8		nMsg = (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));
	// packet		<< iPackageID;
	packet			<< nPackageID;
	packet.PushBack(iPackageID, sizeof(iPackageID[0])*nPackageID);
	packet		<< nMsg;
	packet.PushBack(szMsg,(USHORT)nMsg);
	packet.PushBack(szActCharName, LEN_NAME+1);
	packet.PushBack(szRcvCharName, LEN_NAME+1);

	WORLD_ID		uiWorldID	= 0;
	SERVER_ID		uiServerID	= 0;
	CServerInfo*	pServerInfo = NULL;

	uiServerID = pRcvUser->GetServerID();

	pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
	if(pServerInfo)
	{
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()
// }}} add by zjp 2008-08-28

// {{{ add by zjp 2008-08-28
// GLOBAL_STRING_ID		iErrorMsg;
// int					iPackageID;					//CASH_SHOP.LDT::ItemID
// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö
DEFINE_PACKET_PROC(GM_CASHSHOP_ASK_BUY_RECV)
{
	GLOBAL_STRING_ID	iErrorMsg;
	// int					iPackageID;	
	UINT8				nPackageID		= 0;
	DECLARE_VAR(int, iPackageID, 20);
	char				szActCharName[LEN_NAME+1];
	char				szRcvCharName[LEN_NAME+1];

	GETVALUE(iErrorMsg);
	// GETVALUE(iPackageID);
	GETVALUE(nPackageID);
	BETWEEN(0, nPackageID, 20);
	if (nPackageID <= 0)
		return;
	GETDATA(iPackageID, sizeof(iPackageID[0]) * nPackageID);
	GETDATA(szActCharName, LEN_NAME+1);
	GETDATA(szRcvCharName, LEN_NAME+1);

	// µÃµ½Íæ¼Ò
	COnlineUserInfo*	pSender		= GetOnlineUserListManager()->FindByCharName(szActCharName);
	if (!pSender)
	{
		// ½ÓÊÕÍæ¼Ò²»ÔÚÏß
		SC_ERROR("pRcvUser == NULL \n");
		// ¿ÉÒÔ»Ø¸´Ò»Ð©·µ»ØÐÅÏ¢
		return;
	}

	CPacketComposer packet(MG_CASHSHOP_ASK_BUY);
	packet		<< iErrorMsg;
	// packet		<< iPackageID;
	packet		<< nPackageID;
	packet.PushBack(iPackageID, sizeof(iPackageID[0])*nPackageID);
	packet.PushBack(szActCharName, LEN_NAME+1);
	packet.PushBack(szRcvCharName, LEN_NAME+1);

	WORLD_ID		uiWorldID	= 0;
	SERVER_ID		uiServerID	= 0;
	CServerInfo*	pServerInfo = NULL;

	uiServerID = pSender->GetServerID();

	pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
	if(pServerInfo)
	{
		CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()
// }}} add by zjp 2008-08-28

// MailBox : New Mail Notification
DEFINE_PACKET_PROC(GM_MAILBOX_NEWMAIL)
{
	USERID	uiUserID= 0;
	CHARID	uiCharID = 0;
	MAIL_HEADER_ATTACHMENT_SS	mailHeaderInfo;		// ¸ÞÀÏÇì´õ Á¤º¸
	memset(&mailHeaderInfo,0,sizeof(MAIL_HEADER_ATTACHMENT_SS));

	GETVALUE(uiUserID);
	GETVALUE(uiCharID);
	GETDATA(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS));

	CONTAINER_ITEM	containerItem;
	memset(&containerItem,0,sizeof(containerItem));

	GETDATA(&containerItem,sizeof(CONTAINER_ITEM));

	UINT16 uiWorldID = 0;
	GETVALUE(uiWorldID);

	COnlineUserInfo* pUserInfo = GetOnlineUserListManager()->FindByCharID(uiCharID);
	if(pUserInfo && pUserInfo->GetWorldID() == uiWorldID)
	{
		SERVER_ID uiServerID = pUserInfo->GetServerID();
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
		if(pServerInfo)
		{
			CPacketComposer packet(MG_MAILBOX_NEWMAIL);
			packet << uiUserID<< uiCharID;
			packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS));
			packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM));

			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		}
	}
}
DEFINE_PACKET_END()


// where 
DEFINE_PACKET_PROC(GM_COMMAND_CHEAT_WHERE)
{
	//UINT32	uiActorCharID = 0;
	DECLARE_VAR(TCHAR,szActorCharName,MAX_LEN_NAME);
	DECLARE_VAR(TCHAR,szTargetCharName,MAX_LEN_NAME);
	bool bResp = false;
	int iWhereID = 0;
	UINT32 uiSeq = 0;

	GETDATA(szActorCharName,LEN_NAME+1);
	GETDATA(szTargetCharName,LEN_NAME+1);
	GETVALUE(bResp);
	GETVALUE(iWhereID);
	GETVALUE(uiSeq);

	RESULTCODE resultCode = LT_ERROR_NOT_FOUND; 

	COnlineUserInfo* pUserInfo = GetOnlineUserListManager()->FindByCharName(szTargetCharName);
	if(pUserInfo)
	{
		CPacketComposer packet(MG_COMMAND_CHEAT_WHERE_REQ);
		packet.PushBack(szActorCharName,LEN_NAME+1);
		packet.PushBack(szTargetCharName,LEN_NAME+1);
		packet.PushBack(&bResp, sizeof(bool));
		packet << iWhereID;
		packet << uiSeq;

		SERVER_ID uiServerID = pUserInfo->GetServerID();
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
		if(pServerInfo)
		{
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			return;
		}
	}

	CPacketComposer packet(MG_COMMAND_CHEAT_WHERE);
	packet << resultCode;
	packet.PushBack(szActorCharName,LEN_NAME+1);
	packet.PushBack(szTargetCharName,LEN_NAME+1);
	packet.PushBack(&bResp, sizeof(bool));
	packet << iWhereID;
	packet << uiSeq;

	// MG --> GM
	COnlineUserInfo* pActor= GetOnlineUserListManager()->FindByCharName(szActorCharName);
	if(pActor)
	{
		SERVER_ID uiServerID = pActor->GetServerID();
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
		if(pServerInfo)
		{
			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		}
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(GM_COMMAND_CHEAT_WHERE_REQ)
{
	RESULTCODE resultCode = LT_ERROR_NOT_FOUND;
	DECLARE_VAR(TCHAR,szActorCharName,MAX_LEN_NAME);
	DECLARE_VAR(TCHAR,szTargetCharName,MAX_LEN_NAME);
	bool bResp = false;
	int iWhereID = 0;
	UINT32 uiSeq = 0;

	GETVALUE(resultCode);
	GETDATA(szActorCharName,LEN_NAME+1);
	GETDATA(szTargetCharName,LEN_NAME+1);
	GETVALUE(bResp);
	GETVALUE(iWhereID);
	GETVALUE(uiSeq);

	CPacketComposer packet(MG_COMMAND_CHEAT_WHERE);
	packet << resultCode;
	packet.PushBack(szActorCharName,LEN_NAME+1);
	packet.PushBack(szTargetCharName,LEN_NAME+1);
	packet.PushBack(&bResp,sizeof(bool));
	packet << iWhereID;
	packet << uiSeq;
	
	COnlineUserInfo* pActor= GetOnlineUserListManager()->FindByCharName(szActorCharName);
	COnlineUserInfo* pTarget = GetOnlineUserListManager()->FindByCharName(szTargetCharName);
	if(pActor && pTarget)
	{
		SERVER_ID uiServerID = pActor->GetServerID();
		CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
		
		if(pServerInfo)
		{
			if (resultCode == LT_NO_ERROR)
			{
				UINT	uiStageID = 0;
				UINT	uiMapGroupID = 0;
				UINT	uiPosX = 0;
				UINT	uiPosY = 0;

				GETVALUE(uiStageID);
				GETVALUE(uiMapGroupID);
				GETVALUE(uiPosX);
				GETVALUE(uiPosY);

				packet << pTarget->GetServerID();
				packet << uiStageID << uiMapGroupID << uiPosX << uiPosY;
			}

			CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
		}
	}
}
DEFINE_PACKET_END()

// {{{ add by zjp 2008-10-23
// UINT16 worldID;			// 0(all)
// UINT16 serverID;			// 0(all)
// UINT8 displayTime;		// 0(forever), sec
// UINT8 optionFlags;		// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
// UINT8 uiLen;
// TCHAR szMsg[];
DEFINE_PACKET_PROC(GM_NOTICE)
{

	UINT16 worldID = 0;				// 0(all)
	UINT16 serverID = 0;			// 0(all)
	UINT8 displayTime = 0;
	UINT8 optionFlags = 0;
	UINT16 uiLen = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

	GETVALUE(worldID);
	GETVALUE(serverID);
	GETVALUE(displayTime);
	GETVALUE(optionFlags);
	GETVALUE(uiLen);
	uiLen = BETWEEN(0,uiLen,MAX_CHATMSG_LEN);
	if(uiLen > 0)
	{
		GETDATA(szMsg,uiLen);
	}

	CPacketComposer packet(MG_NOTICE);
	packet << displayTime << optionFlags;
	packet << uiLen;
	if(uiLen > 0)
	{
		packet.PushBack(szMsg,uiLen);
	}
	GetServerManager()->SendBufferToServers((TCHAR*)packet.GetBuffer(),packet.GetLength(),worldID,serverID);
}
DEFINE_PACKET_END()
// }}} end by zjp 2008-10-23

DEFINE_PACKET_PROC(GM_FORCE_OFFLINE)
{
	DECLARE_VAR(TCHAR,szLoginID,MAX_LEN_ID);
	GETDATA(szLoginID,MAX_LEN_ID);
	if(szLoginID[0] == NULL) return;

#ifdef __ADD_WORLDTEAM
	COnlineUserInfo* pUser = GetOnlineUserListManager()->FindByID(szLoginID);
	if(pUser)
	{
		if(0 != pUser->GetTeamID())
		{
			CPCMain::Proc_TEAM_GM_SECEDE(pSessionContext, pUser->GetTeamID(), pUser->GetCharID());
		}
	}	
#endif

	GetOnlineUserListManager()->UnregisterByID(szLoginID);

#if 0
	_tprintf("FORCE_OFFLINE : szLoginID=[%s]\n",szLoginID);
	_flushall();
#else
	DebugPrint("FORCE_OFFLINE : szLoginID=[%s]\n",szLoginID);
#endif

	//GetOnlineUserListManager()->Dump();
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_GM_ENTER)
{
	INSTANCE_ID			ActPCIID;
	UINT32				uiUserID;
	ONLINE_USER_INFO	stUser = {0,};

	GETVALUE(ActPCIID);
	GETVALUE(uiUserID);
	GETDATA(&stUser, sizeof(ONLINE_USER_INFO));

	// Å×½ºÆ®ÀÇ ÆíÀÇ¼ºÀ» À§ÇØ¼­ g_iDupCheck¸¦ »ç¿ëÇÏ¿© Áßº¹°Ë»ç¸¦ ÇÇÇÏ´Â ¹æ¹ýÃß°¡
	if(!g_iCheckDuplicationMode)
	{
		CPacketComposer packet(WORLD_MG_ENTER);
		packet << ActPCIID << 0;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(WORLD_GM_ENTER) -- if(!pUser)\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u\n", uiUserID);
		SC_ERROR(szError);

		// ½ÇÆÐ
		CPacketComposer packet(WORLD_MG_ENTER);
		packet << ActPCIID << -1;
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	// °íÁ¤Á¤º¸ ¼³Á¤
	pUser->SetCharID(stUser.uiCharID);
	pUser->SetID(stUser.szID);
	pUser->SetCharName(stUser.szCharName);
	pUser->SetClassType(stUser.byPCClass);
	pUser->SetPCInstanceID(stUser.uiPCInstanceID);
	
	// º¯°æÁ¤º¸ ¼³Á¤
	pUser->SetLevel(stUser.wPCLv);
	pUser->SetStageID(stUser.uiStageID);
	pUser->SetMapGroupID(stUser.uiMapGroupID);
	pUser->SetGNum(stUser.iGNum); // Ã¤³ÎÀÔÀå½Ã¿¡¸¸ ¼³Á¤

#ifdef __ADD_WORLDTEAM
	// Ã¤³ÎÀÌµ¿À» ÇÑ ÆÀ¿ø¿¡°Ô ÆÀÁ¤º¸¼Û½Å
	if(0 != pUser->GetTeamID())
	{
		CTeam* pTeam = GetTeamMgr()->Find(pUser->GetTeamID());
		if(pTeam)
		{
			// ÆÀ¿øµéÀÇ Á¤º¸ °»½Å
			CPCMain::RefreshTeamMembers(pTeam);

			TEAM_MEMBER_FORSERVER* pMember = pTeam->FindMember(pUser->GetCharID());
			if(pMember)
			{
				// Ã¤³ÎÀÌµ¿À» ÇÑ ÆÀ¿ø¿¡°Ô ÆÀÁ¤º¸¼Û½Å
				CPCMain::SendPacket_WORLD_MG_ENTER_TEAM(pSessionContext, pUser->GetPCInstanceID(), pTeam);
			}
		}
	}
#endif

	// ´Ù º¸³Â´Ù´Â ÆÐÅ¶ ¼Û½Å
	CPacketComposer packet(WORLD_MG_ENTER);
	packet << ActPCIID << 0;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(GM_CLOSE_PET_SHOP)
{
	ITEMNO itemNo = 0;	//	¿ªÉÌµêµÄ³èÎïµÄID
	USERID userID = 0;
	CHARID charID = 0;	// Íæ¼ÒµÄID

	GETVALUE(itemNo);
	GETVALUE(userID);
	GETVALUE(charID);

	CPacketComposer packet(MG_CLOSE_PET_SHOP);
	packet << itemNo;
	packet << userID;
	packet << charID;

	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GM_PET_USE_SSP)
{
	CHARID charID;
	ITEMNO itemNo;
	int    nNowSsp;		//	µ±Ç°µÄSSPÖµ

	GETVALUE(charID);
	GETVALUE(itemNo);
	GETVALUE(nNowSsp);

	CPacketComposer packet(MG_PET_USE_SSP);
	packet << charID;
	packet << itemNo;
	packet << nNowSsp;
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GM_PET_ADD_SSP)
{
	CHARID charID;
	ITEMNO itemNo;
	int    nAddedSsp;

	GETVALUE(charID);
	GETVALUE(itemNo);
	GETVALUE(nAddedSsp);

	CPacketComposer packet(MG_PET_ADD_SSP);
	packet << charID;
	packet << itemNo;
	packet << nAddedSsp;

	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GM_PET_SHOUT)
{
	ITEMNO  itemNo;
	char    szContent[50];

	GETVALUE(itemNo);
	GETDATA(szContent, sizeof(szContent));

	CPacketComposer packet(MG_PET_SHOUT);
	packet << itemNo;
	packet.PushBack(szContent, sizeof(szContent));

	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GM_PET_SHOP_CLOSED)
{
	ITEMNO itemNo = 0;
	CHARID charID = 0;

	GETVALUE(itemNo);
	GETVALUE(charID);

	CPacketComposer packet(MG_PET_SHOP_CLOSED);
	packet << itemNo;
	packet << charID;

	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);
}
DEFINE_PACKET_END()

#ifdef __ADD_WEDDING
DEFINE_PACKET_PROC(GM_MARRIAGE_BROADCAST)
{
	DBMARRIAGE		stDBMarriage;
	memset(&stDBMarriage, 0, sizeof(stDBMarriage));

	GETDATA(&stDBMarriage, sizeof(stDBMarriage));

	CPacketComposer packet(MG_MARRIAGE_BROADCAST);
	packet.PushBack(&stDBMarriage, sizeof(stDBMarriage));

	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GM_DIVORCE_BROADCAST)
{
	DBDIVORCE		stDBDivorce;
	memset(&stDBDivorce, 0, sizeof(stDBDivorce));

	GETDATA(&stDBDivorce, sizeof(stDBDivorce));

	CPacketComposer packet(MG_DIVORCE_BROADCASE);
	packet.PushBack(&stDBDivorce, sizeof(stDBDivorce));

	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_GS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_IDS);
	GetServerManager()->SendBufferToServerType((TCHAR*)packet.GetBuffer(),packet.GetLength(), PEERTYPE_SERVER_PS);
}
DEFINE_PACKET_END()
#endif