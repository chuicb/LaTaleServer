// packetID4GM.h

#pragma once

#include "packetID.h"

#define OSP_ITEMID_ELY  0
#define OSP_ITEMID_MILE 1
#define OSP_ITEMID_CASH 2


//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// Packet ID (UINT32)
//////////////////////////////////////////////////////////////////////////////

enum PACKETID_SS_SYSTEM
{
	//////////////////////////////////////////////////////////////////////////////
	//
	// Management (MGMTServer(LoginServer) <--> Channel(GameServer) 
	//
		PI_SS_MGMT = PI_SS_SYSTEM + 0,

		// BOOKING : Client --> GS1 --> MServer --> GS2

		// WaitingList¿¡ ÇØ´ç À¯Àú µî·Ï
		MGMT_GM_BOOKING = PI_SS_MGMT,
		// USERID			uid;
		// PASSPORT			passport;
		// SERVER_ID		srcServerID;
		// SERVER_ID		destServerID;	

		// booking °á°ú
		MGMT_MG_BOOKING,
		// RESULTCODE		resultCode;
		// USERID			uid;
		// PASSPORT			passport;
		// TCHAR			ip[LEN_IP];
		// SERVER_PORT		port;

		// Mserver(Áß°è)--> GameServer : booking ¿äÃ»
		MGMT_MG_BOOKING_REQ,
		// USERID			uid;
		// PASSPORT			passport;
		// SERVER_ID		srcServerID;
		// SERVER_ID		destServerID;	

		MGMT_GM_BOOKING_RES,
		// RESULTCODE		resultCode;
		// USERID			uid;
		// PASSPORT			passport;
		// SERVER_ID		srcServerID;
		// SERVER_ID		destServerID;	

		// Ã¤³ÎÀÌ °ü¸® ¼­¹ö¿¡ ¿¬°áÀ» ¼³Á¤ÇÔ
		MGMT_GM_CONNECT,
		// SERVER_ID		channelID;
		// TCHAR			ip[LEN_IP];
		// UINT16			port;

		MGMT_MG_CONNECT,
		// RESULTCODE		resultCode;
		// SERVER_ID		channelID;
		// UINT8			serverType;		// PEERTYPE_SERVER_*
		// Ã¤³Î¿¡°Ô Àç·Î±ä ¿äÃ»
		MGMT_MG_CONNECT_REQ,

		// ÇØ´ç Ã¤³ÎÀÇ ÇöÀç ºÎÇÏ »óÅÂ Àü¼Û ¿äÃ»
		MGMT_MG_STATUS,

		MGMT_GM_STATUS,
		// UINT16			worldID;
		// SERVER_ID		channelID;
		// UINT16			curUserCount;
		// UINT16			maxUserCount;
		// float			fCurFPS_Tm;
		// float			fCurFPS_Tdb;

		MGMT_GM_STATUS2,
		// UINT16			worldID;
		// UINT16			serverID;
		// UINT8			stageID;
		// UINT8			mapGroupID;
		// UINT8			mapID;
		// UINT32			curUsers;

		//MGMT_XX_ROUTE_MSG,
		//// BROADCAST_SCOPE	scope;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
		//// UINT8			uiFontColor;		// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		//// UINT8			uiOptions;			// reserved for FontSize,FontType
		//// UINT8			len;
		//// TCHAR			szMsg[];			// ¸Þ¼¼Áö
		//// UINT8			nSender;
		//// TCHAR			szSender[];			// ¼Û½ÅÀÚ
		//// UINT8			nReceiver;
		//// TCHAR			szReceiver[];		// ¼ö½ÅÀÚ
		//// UINT16			ReceiverWorldID;	// 
		//// UINT16			ReceiverServerID;	// 

		// DB·ÎºÎÅÍ ÇØ´ç ¼­¹ö Á¤º¸¸¦ Àç·ÎµùÇÏ°í, ÇØ´ç ¼­¹ö·Î Á¢¼Ó Àç¼³Á¤
		MGMT_XX_REFRESH_SERVERINFO,
		// UINT16			worldID				// RefreshÇÒ ¿ùµå ID (if 0, ¸ðµç ¿ùµå ´ë»ó)
		// UINT16			serverID			// refreshÇÒ ¼­¹ö ID (if 0, ÇØ´ç ¿ùµå³»ÀÇ ¸ðµç ¼­¹ö ´ë»ó)

		// ¼±ÅÃµÈ ¿ùµåÀÇ Ã¤³Î »óÅÂ Á¤º¸ ¿äÃ». (Client --> GameServer--> MServer)
		MGMT_GM_CHANNELSTATUS,
		// WORLD_ID			worldID;
		// UINT32			uiSessionID;
		// SERVER_ID		serverID:		// worldIDÀÇ Ã¤³Î »óÅÂ¸¦ ¼ö½ÅÇÒ ¼­¹öID

		MGMT_MG_CHANNELSTATUS,
		// WORLD_ID			worldID;
		// UINT32			uiSessionID;
		// UINT8			numOfChannels;
		// CHANNEL_INFO		chInfo[];
		// UINT16			curUsers[MAX_CHANNELS];		// µ¿Á¢¼ö
		// UINT16			maxUsers[MAX_CHANNELS];		// ÃÖ´ë Á¢¼Ó °¡´É ÀÎ¿ø¼ö

		MGMT_GM_GETSERVERINFOS,
		// UINT16			uiWorldID;					
		// UINT16			uiServerID;					
		MGMT_MG_GETSERVERINFOS,
		// UINT16			uiWorldID;					
		// UINT16			uiServers;
		// SERVER_INFO		serverInfos[];

		// Ã¤³Î³»ÀÇ ¸ðµç ¼¼¼Ç Á¤º¸ ¿äÃ»
		GM_CS_GETSESSIONLIST,
		GM_SC_GETSESSIONLIST,
		// RESULTCODE resultCode;
		// int nSocketcontext;			// real connection
		// int nSessions;				// pc's session
		// SESSIONL_INFO sessionInfos[];

		// Æ¯Á¤ Ä³¸¯ÅÍ ¼¼¼Ç Á¾·á
		GM_CS_DISCONNECT_BY_CHARID,
		// CHARID	charID;
		GM_CS_DISCONNECT_BY_NAME,
		// TCHAR	name[LEN_NAME];
		GM_CS_DISCONNECT_BY_SOCK,
		// SOCKET sock;
		GM_SC_DISCONNECT,
		// RESULTCODE resultCode;


		/*
			Case 1:
				1. LS/LBS/GS ½ÇÇà --(connect)--> MS
				2. LS/LBS/GS::OnConnect() --GM_REGISTER_SERVER--> MS
			Case 2:
				1. MS ¼­¹ö Àç½ÇÇà --CConnector4Server--> LS/LBS/GS
				2. CConnector4Server::OnConnect() -- MG_REGISTER_SERVER_REQ--> LS/LBS/GS
				3. LS/LBS/GS::Proc_MG_REGISTER_SERVER_REQ --GM_REGISTER_SERVER--> MS
				4. MS::Proc_GM_REGISTER_SERVER ¿¡¼­ CConnector4Server::Close() 
		*/

		// MS --> LS/LBS/GS ¼­¹ö¿¡°Ô ÇØ´ç ¼­¹ö µî·Ï ¿äÃ» (MG Àç½ÇÇà½Ã µî¿¡)
		MG_REGISTER_SERVER_REQ,

		// LS/LBS/GS --> MS ¼­¹ö¿¡ µî·Ï : MG_REGISTER_SERVER_REQ¼ö½ÅÀÇ ÀÀ´äÀ¸·Î ¶Ç´Â °¢ ¼­¹ö°¡ ½ÇÇàµÉ¶§
		GM_REGISTER_SERVER,
		// SERVER_INFO		serverInfo;
		MG_REGISTER_SERVER,			// GM_REGISTER_SERVERÀÇ ÀÀ´ä ÆÐÅ¶
		// RESULTCODE resultCode;

		// °¢ ¼­¹öÀÇ Åë°è Á¤º¸
		GM_SERVER_STATISTICS_INFO,
		// SERVER_STATISTICS_INFO serverStatInfo;

		// Áßº¹ Á¢¼Ó Ã¼Å©¸¦ À§ÇØ MServer·Î À¯Àú Á¤º¸ ¸ðÀ½ : Login,Logout,DuplicatingCheck
		GM_ONLINE_USER_INFO,
		// ONLINE_USER_INFO userInfo;
		MG_ONLINE_USER_INFO,
		// RESULTCODE resultCode;
		// TCHAR szID[MAX_LEN_ID];
		// UINT32 uiSessionID;

		// MGMT»ó¿¡¼­ OnlineÀ¸·Î ¼³Á¤µÈ À¯Àú¸¦ »èÁ¦ÇÏ¿© Àç·Î±ä °¡´ÉÇÏ°Ô ÇÔ
		GM_FORCE_OFFLINE,
		// TCHAR szLoginID[MAX_LEN_ID];

		// MServer¸¦ ÅëÇÑ °øÁö ¸Þ¼¼Áö Àü¼Û : tool_SendNotice ==> MServer ==> GameServers
		GM_NOTICE,	// °øÁö ¸Þ¼¼Áö Broadcast ¿äÃ»
		// UINT16 worldID;			// 0(all)
		// UINT16 serverID;			// 0(all)
		// UINT8 displayTime;		// 0(forever), sec
		// UINT8 optionFlags;		// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
		// UINT16 uiLen;
		// TCHAR szMsg[];
		MG_NOTICE,	// °øÁö ¸Þ¼¼Áö Àü¼Û ¿äÃ»
		// UINT8 displayTime;		// 0(forever), sec
		// UINT8 optionFlags;		// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
		// UINT16 uiLen;
		// TCHAR szMsg[];

		// Ã¤³ÎÀÌ °ü¸® ¼­¹ö¿¡ ¿¬°áÀ» ¼³Á¤ÇÔ
		GM_CONNECT,
		// SERVER_INFO serverInfo;

		MG_CONNECT,
		// RESULTCODE resultCode;


		// ¿ùµå È¥Àâµµ ¿äÃ»
		GM_WORLDSTATUS,

		MG_WORLDSTATUS,
		// UINT16		curUsers[MAX_WORLDS][MAX_CHANNELS];		// µ¿Á¢¼ö
		// UINT16		maxUsers[MAX_WORLDS][MAX_CHANNELS];		// ÃÖ´ë Á¢¼Ó °¡´É ÀÎ¿ø¼ö

	//////////////////////////////////////////////////////////////////////////////
	//
	// OSP ¿¬µ¿
	//
		PI_SS_OSP = PI_SS_SYSTEM + 200,

		// OSP ==> Login/Game/Lobby Server·Î ¼ö½ÅµÈ ÆÐÅ¶ Ã³¸®
		O2G_OSP_PACKET = PI_SS_OSP,
		// UINT8			len;
		// TCHAR			msg[];

	//////////////////////////////////////////////////////////////////////////////
	//
	// Áßº¹·Î±×ÀÎ°Ë»ç
	// 2007.03.12 dhpark AS¿¡¼­ Áßº¹·Î±×ÀÎ°Ë»ç¸¦ ¼öÇàÇÏ°Ô ÇÏ±âÀ§ÇØ¼­ ¼öÁ¤ÇÕ´Ï´Ù.
	//
		PI_SS_USER = PI_SS_SYSTEM + 300,

		// LS¿¡¼­ AS¿¡ À¯Àú°¡ ·Î±×ÀÎÇÑ´Ù°í ¾Ë¸³´Ï´Ù. ·Î±×ÀÎ, ¼­¹öº¯°æ, µÚ·Î°¡±â
		USER_GA_IN = PI_SS_USER,
		// UINT8			byType; // 0:»ý¼º(·Î±×ÀÎ), 1:¼öÁ¤(¼­¹öº¯°æ, µÚ·Î°¡±â)
		// ONLINE_USER_INFO	stUser;

		// AS¼­¹ö°¡ LS¼­¹ö¿¡°Ô Áßº¹°Ë»ç °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù.
		USER_AG_IN,
		// UINT32			uiSessionID;
		// GLOBAL_STRING_ID	uiErrorID;
		// ONLINE_USER_INFO	stUser;

		// AS¼­¹ö¿¡ À¯Àú°¡ ÀÌµ¿ÇÑ´Ù°í ¾Ë¸³´Ï´Ù.
		USER_GA_MOVE,
		// UINT32			uiUserID;
		// UINT16			wServerID;
		// UINT32			uiSessionID;
		// UINT16			wDstServerID;

		// LS¼­¹ö¿¡ ÀÌµ¿ °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù. uiErrorID = 30003
		USER_AG_MOVE,
		// UINT32			uiSessionID;
		// GLOBAL_STRING_ID	uiErrorID;

		// AS¼­¹ö¿¡ À¯Àú°¡ ·Î±×¾Æ¿ôÇÑ´Ù°í ¾Ë¸³´Ï´Ù.
		USER_GA_OUT,
		// UINT32			uiUserID;
		// UINT16			wServerID;
		// UINT32			uiSessionID;

		// AS¼­¹ö°¡ LS¼­¹ö¿¡°Ô Game³»¿¡ À¯Àú°¡ ½ÇÁ¦ Á¸ÀçÇÏ´ÂÁö ¹®ÀÇÇÕ´Ï´Ù.
		USER_AG_FIND,
		// UINT32			uiSessionIDForLS;			// ·Î±×ÀÎ¼­¹öÀÇ ¼¼¼Ç¾ÆÀÌµð
		// ONLINE_USER_INFO	stUser;
		// ONLINE_USER_INFO	stOldUser;					// Á»ºñ·Î ÃßÁ¤µÇ´Â À¯ÀúÁ¤º¸(º¯°æ¿©ºÎ¸¦ ºñ±³ÇÏ±â À§ÇÑ°ª. MOVEÁßÀÌ¾úÀ»¶§¸¦ °í·ÁÇÔ.)

		// LS¼­¹ö°¡ AS¼­¹ö¿¡°Ô Game³»¿¡ À¯Àú°¡ ½ÇÁ¦ Á¸Àç°Ë»ç °á°ú¸¦ º¸³À´Ï´Ù.
		USER_GA_FIND,
		// UINT32			uiSessionIDForLS;			// ·Î±×ÀÎ¼­¹öÀÇ ¼¼¼Ç¾ÆÀÌµð
		// ONLINE_USER_INFO	stUser;
		// UINT8			byValid;					// °ÔÀÓ¼­¹ö¿¡ Á¸Àç¿©ºÎ(0:X, 1:PCÁ¸Àç, 2:¼¼¼ÇµµÁ¸Àç)
		// ONLINE_USER_INFO	stOldUser;					// Á»ºñ·Î ÃßÁ¤µÇ´Â À¯ÀúÁ¤º¸(º¯°æ¿©ºÎ¸¦ ºñ±³ÇÏ±â À§ÇÑ°ª. MOVEÁßÀÌ¾úÀ»¶§¸¦ °í·ÁÇÔ.)

		// LBS, GS¿¡¼­ MS¿¡ À¯Àú°¡ ·Î±×ÀÎÇÑ´Ù°í ¾Ë¸³´Ï´Ù. ·Îºñ·Î±×ÀÎ, Ä³¸¯¼±ÅÃÀ¸·Î °ÔÀÓ¼­¹ö·Î±×ÀÎ, Ã¤³Îº¯°æ
		USER_GM_IN,
		// ONLINE_USER_INFO	stUser;

		// MS¿¡¼­ AS¿¡ À¯Àú°¡ ·Î±×ÀÎÇÑ´Ù°í ¾Ë¸³´Ï´Ù. ·Îºñ·Î±×ÀÎ, Ä³¸¯¼±ÅÃÀ¸·Î °ÔÀÓ¼­¹ö·Î±×ÀÎ, Ã¤³Îº¯°æ
		USER_MA_IN,
		// UINT32			uiSessionIDForGS;
		// ONLINE_USER_INFO	stUser;

		// AS¼­¹ö¿¡¼­ MS¼­¹ö¿¡ Áßº¹°Ë»ç °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù.
		USER_AM_IN,
		// UINT32			uiSessionIDForGS;
		// UINT32			uiSessionID;
		// GLOBAL_STRING_ID	uiErrorID;
		// ONLINE_USER_INFO	stUser;

		// °ÔÀÓ¼­¹ö(·Îºñ,°ÔÀÓ)¿¡ Áßº¹°Ë»ç °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù.
		USER_MG_IN,
		// UINT32			uiSessionID;
		// GLOBAL_STRING_ID	uiErrorID;
		// ONLINE_USER_INFO	stUser;

		// Mgmt¼­¹ö¿¡ À¯Àú°¡ ÀÌµ¿ÇÑ´Ù°í ¾Ë¸³´Ï´Ù.
		USER_GM_MOVE,
		// UINT32			uiUserID;
		// UINT16			wServerID;
		// UINT32			uiSessionID;
		// UINT16			wDstServerID;

		// Mgmt¼­¹ö°¡ AS¼­¹ö¿¡ À¯Àú°¡ ÀÌµ¿ÇÑ´Ù°í ¾Ë¸³´Ï´Ù.
		USER_MA_MOVE,
		// UINT32			uiSessionIDForGS;
		// UINT32			uiUserID;
		// UINT16			wServerID;
		// UINT32			uiSessionID;
		// UINT16			wDstServerID;

		// AS¼­¹ö°¡ Mgmt¼­¹ö¿¡ ÀÌµ¿ °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù. uiErrorID = 30003
		USER_AM_MOVE,
		// UINT32			uiSessionIDForGS;
		// UINT32			uiSessionID;
		// GLOBAL_STRING_ID	uiErrorID;

		// °ÔÀÓ¼­¹ö¿¡ ÀÌµ¿ °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù. uiErrorID = 30003
		USER_MG_MOVE,
		// UINT32			uiSessionID;
		// GLOBAL_STRING_ID	uiErrorID;

		// Mgmt¼­¹ö¿¡ À¯Àú°¡ ·Î±×¾Æ¿ôÇÑ´Ù°í ¾Ë¸³´Ï´Ù.
		USER_GM_OUT,
		// UINT32			uiUserID;
		// UINT16			wServerID;
		// UINT32			uiSessionID;

		// Mgmt¼­¹ö°¡ AS¼­¹ö¿¡ À¯Àú°¡ ·Î±×¾Æ¿ôÇÑ´Ù°í ¾Ë¸³´Ï´Ù.
		USER_MA_OUT,
		// UINT32			uiUserID;
		// UINT16			wServerID;
		// UINT32			uiSessionID;

		// AS¼­¹ö°¡ Mgmt¼­¹ö¿¡°Ô Game³»¿¡ À¯Àú°¡ ½ÇÁ¦ Á¸ÀçÇÏ´ÂÁö ¹®ÀÇÇÕ´Ï´Ù.
		USER_AM_FIND,
		// UINT32			uiSessionIDForLS;			// ·Î±×ÀÎ¼­¹öÀÇ ¼¼¼Ç¾ÆÀÌµð
		// UINT16			wFindServerID;				// °Ë»ö´ë»ó ¼­¹ö¾ÆÀÌµð.
		// ONLINE_USER_INFO	stUser;						// ·Î±×ÀÎ½Ã °¡Áö°í ¿Â Á¤º¸
		// ONLINE_USER_INFO	stOldUser;					// Á»ºñ·Î ÃßÁ¤µÇ´Â À¯ÀúÁ¤º¸(º¯°æ¿©ºÎ¸¦ ºñ±³ÇÏ±â À§ÇÑ°ª. MOVEÁßÀÌ¾úÀ»¶§¸¦ °í·ÁÇÔ.)

		// Game³»¿¡ À¯Àú°¡ ½ÇÁ¦ Á¸ÀçÇÏ´ÂÁö °Ë»çÇÕ´Ï´Ù.
		USER_MG_FIND,
		// UINT32			uiSessionIDForLS;			// ·Î±×ÀÎ¼­¹öÀÇ ¼¼¼Ç¾ÆÀÌµð
		// ONLINE_USER_INFO	stUser;
		// ONLINE_USER_INFO	stOldUser;					// Á»ºñ·Î ÃßÁ¤µÇ´Â À¯ÀúÁ¤º¸(º¯°æ¿©ºÎ¸¦ ºñ±³ÇÏ±â À§ÇÑ°ª. MOVEÁßÀÌ¾úÀ»¶§¸¦ °í·ÁÇÔ.)

		// Game³»¿¡ À¯Àú°¡ ½ÇÁ¦ Á¸ÀçÇÏ´ÂÁö °Ë»çÇÕ´Ï´Ù.
		USER_GM_FIND,
		// UINT32			uiSessionIDForLS;			// ·Î±×ÀÎ¼­¹öÀÇ ¼¼¼Ç¾ÆÀÌµð
		// ONLINE_USER_INFO	stUser;
		// UINT8			byValid;					// °ÔÀÓ¼­¹ö¿¡ Á¸Àç¿©ºÎ(0:X, 1:PCÁ¸Àç, 2:¼¼¼ÇµµÁ¸Àç)
		// ONLINE_USER_INFO	stOldUser;					// Á»ºñ·Î ÃßÁ¤µÇ´Â À¯ÀúÁ¤º¸(º¯°æ¿©ºÎ¸¦ ºñ±³ÇÏ±â À§ÇÑ°ª. MOVEÁßÀÌ¾úÀ»¶§¸¦ °í·ÁÇÔ.)

		// Mgmt¼­¹ö°¡ AS¼­¹ö¿¡°Ô Game³»¿¡ À¯Àú°¡ ½ÇÁ¦ Á¸Àç°Ë»ç °á°ú¸¦ º¸³À´Ï´Ù.
		USER_MA_FIND,
		// UINT32			uiSessionIDForLS;			// ·Î±×ÀÎ¼­¹öÀÇ ¼¼¼Ç¾ÆÀÌµð
		// ONLINE_USER_INFO	stUser;
		// UINT8			byValid;					// °ÔÀÓ¼­¹ö¿¡ Á¸Àç¿©ºÎ(0:X, 1:PCÁ¸Àç, 2:¼¼¼ÇµµÁ¸Àç)
		// ONLINE_USER_INFO	stOldUser;					// Á»ºñ·Î ÃßÁ¤µÇ´Â À¯ÀúÁ¤º¸(º¯°æ¿©ºÎ¸¦ ºñ±³ÇÏ±â À§ÇÑ°ª. MOVEÁßÀÌ¾úÀ»¶§¸¦ °í·ÁÇÔ.)

		// LS°¡ AS¼­¹ö¿¡ Á¢¼ÓÇÏ°í ¹Ù·Î À¯ÀúÁ¤º¸¸®½ºÆ®¸¦ µî·ÏÇÕ´Ï´Ù.(AS°¡ Àç½ÃÀÛÇßÀ»¶§ ÇöÀç À¯Àú¸¦ ´Ù½Ã µî·ÏÇÏ±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.)
		USER_GA_REGISTER,
		// int				iCnt;
		// ONLINE_USER_INFO	stUser;
		// ...

		// Mgmt¼­¹ö¿¡ Á¢¼ÓÇÏ°í ¹Ù·Î À¯ÀúÁ¤º¸¸®½ºÆ®¸¦ µî·ÏÇÕ´Ï´Ù.(MgmtServer°¡ Àç½ÃÀÛÇßÀ»¶§ ÇöÀç À¯Àú¸¦ ´Ù½Ã µî·ÏÇÏ±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.)
		USER_GM_REGISTER,
		// int				iCnt;
		// ONLINE_USER_INFO	stUser;
		// ...

		// LSÀÎ °æ¿ì´Â AS¿¡ Á÷Á¢ ¿¬°áµÇ¾îÀÖÀ¸¹Ç·Î Á¾·á½Ã À¯ÀúÁ¤º¸¸®½ºÆ®¿¡¼­ »èÁ¦ÇÏµµ·Ï ÇÕ´Ï´Ù.
		// ÇÏÁö¸¸ ·Îºñ³ª Ã¤³ÎÀº Mgmt¼­¹ö¸¦ ÅëÇØ¼­ ¿¬°áµÇ¾î ÀÖÀ¸¹Ç·Î Á¾·á½Ã Mgmt¼­¹ö¿¡¼­ ¸®½ºÆ®¸¦ »èÁ¦ÇÏ°í AS¼­¹ö¿¡ ¾Ë·Á¾ßÇÕ´Ï´Ù.
		// *** Mgmt¼­¹ö°¡ Á¾·áµÇ¾úÀ»¶§´Â AS¼­¹öÀÇ À¯Àú¸®½ºÆ®¿¡¼­ »èÁ¦ÇÏÁö ¾Ê½À´Ï´Ù. Mgmt¼­¹ö Á¾·á½Ã ÇØ´ç ¿ùµå¿¡¼­ ÇÃ·¹ÀÌÁßÀÌ´ø À¯ÀúµéÀº ·Î±×ÀÎºÒ°¡
		// Mgmt¼­¹ö¿¡¼­ AS¼­¹ö¿¡ ·Îºñ³ª Ã¤³ÎÀÌ Á¾·áµÇ¾ú´Ù´Â°ÍÀ» ¾Ë¸®´Â ÆÐÅ¶
		USER_MA_DEADSERVER,
		// UINT16			wServerID;

		// Mgmt¼­¹ö¿¡ À¯ÀúÁ¤º¸¸¦ ¾÷µ¥ÀÌÆ®ÇÕ´Ï´Ù.
		USER_GM_UPDATE,
		// UINT32			uiUserID;
		// ONLINE_USER_INFO	stUser;
		USER_GM_UPDATE_LEVELUP,
		// UINT32			uiUserID;
		// ONLINE_USER_INFO	stUser;
		USER_GM_UPDATE_PORTAL,
		// UINT32			uiUserID;
		// ONLINE_USER_INFO	stUser;
		USER_GM_UPDATE_WORLDENTER,
		// UINT32			uiUserID;
		// ONLINE_USER_INFO	stUser;

		// Mgmt¼­¹ö¿¡ Á¢¼ÓÇÏ°í ¹Ù·Î ÆÀÁ¤º¸¸®½ºÆ®¸¦ µî·ÏÇÕ´Ï´Ù.(MgmtServer°¡ Àç½ÃÀÛÇßÀ»¶§ Ã¤³ÎÀÇ ÆÀÀ» ´Ù½Ã µî·ÏÇÏ±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.)
		TEAM_GM_REGISTER,
		// int				iCnt;
		// TEAM_REGISTER	stTeamRegister;
		// ...

		// Mgmt¼­¹ö¿¡ Á¢¼ÓÇÏ°í ¹Ù·Î ÀÎ´øÀÔÀåÁ¤º¸¸®½ºÆ®¸¦ µî·ÏÇÕ´Ï´Ù.(MgmtServer°¡ Àç½ÃÀÛÇßÀ»¶§ Ã¤³ÎÀÇ ÀÎ´øÀÔÀåÁ¤º¸¸¦ ´Ù½Ã µî·ÏÇÏ±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.)
		INDUNIN_GM_REGISTER,
		// int				iCnt;
		// INDUNIN			stIndunIn;
		// ...

		// Mgmt¼­¹ö¿¡ Á¢¼ÓÇÏ°í ¹Ù·Î PVPÀÎ´øÀÔÀåÁ¤º¸¸®½ºÆ®¸¦ µî·ÏÇÕ´Ï´Ù.(MgmtServer°¡ Àç½ÃÀÛÇßÀ»¶§ Ã¤³ÎÀÇ PVPÀÎ´øÀÔÀåÁ¤º¸¸¦ ´Ù½Ã µî·ÏÇÏ±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.)
		PVPIN_GM_REGISTER,
		// int				iCnt;
		// PVPIN			stPVPIn;
		// ...


	//////////////////////////////////////////////////////////////////////////////
	//
	// COMMAND
	//
		PI_SS_COMMAND = PI_SS_SYSTEM + 400,

		// Å¸ Ã¤³Î»óÀÇ Ä³¸¯ÅÍ À§Ä¡ Á¤º¸ ¿äÃ»
		GM_COMMAND_CHEAT_WHERE = PI_SS_COMMAND,
		// TCHAR	szActorCharName[LEN_NAME+1];
		// TCHAR	szTargetCharName[LEN_NAME+1];
		// bool		bResp;
		// UINT32	uiSeq;
		MG_COMMAND_CHEAT_WHERE,
		// RESULTCODE resultCode;
		// TCHAR	szActorCharName[LEN_NAME+1];
		// TCHAR	szTargetCharName[LEN_NAME+1];
		// bool		bResp;
		// UINT32	uiSeq;
		// if resultCode == LT_NO_ERROR
			// SERVER_ID	uiServerID;
			// UINT16		uiStageID;
			// UINT16		uiMapGroupID;
			// UINT32		uiPosX;
			// UINT32		uiPosY;
		MG_COMMAND_CHEAT_WHERE_REQ,

		GM_COMMAND_CHEAT_WHERE_REQ,
	//}

	//////////////////////////////////////////////////////////////////////////////
	//
	// Fatigue Degree System
	//
		PI_SS_FDS_BASE = PI_SS_SYSTEM + 500,

		FDS_AM_NOTICE = PI_SS_FDS_BASE,
		// SERVER_ID	uiServerIDForGS;
		// UINT32		uiOnlineMinute;		
		// UINT32		uiOfflineMinute;		
		// UINT32		uiUserID;
		// UINT32		uiOption;				// 0 (ÇÇ·Îµµ ¹ÌÀû¿ë), 1(ÇÇ·Îµµ Àû¿ë)

		FDS_MG_NOTICE,
		// SERVER_ID	uiServerIDForGS;
		// UINT32		uiOnlineMinutes;		
		// UINT32		uiOfflineMinutes;		
		// UINT32		uiUserID;
		// UINT32		uiOption;

		FDS_GM_QUERYSTATE,
		// UINT32		uiUserID;
		// UINT32		uiCharID;
		// SERVER_ID	usServerID;
		// TCHAR		szID[MAX_LEN_ID];
		// TCHAR		szCharName[MAX_LEN_NAME];

		FDS_MA_QUERYSTATE,
		// UINT32		uiUserID;
		// UINT32		uiCharID;
		// SERVER_ID	usServerID;
		// TCHAR		szID[MAX_LEN_ID];
		// TCHAR		szCharName[MAX_LEN_NAME];

		FDS_AM_QUERYSTATE,
		// SERVER_ID	uiServerIDForGS;
		// UINT32		uiOnlineMinutes;		
		// UINT32		uiOfflineMinutes;		
		// UINT32		uiUserID;
		// UINT32		uiOption;

		FDS_MG_QUERYSTATE,
		// SERVER_ID	uiServerIDForGS;
		// UINT32		uiOnlineMinutes;		
		// UINT32		uiOfflineMinutes;		
		// UINT32		uiUserID;
		// UINT32		uiOption;

	//}


	//////////////////////////////////////////////////////////////////////////////
	//
	// Channel in and out
	//
		PI_SS_CHANNEL_IN_BASE = PI_SS_SYSTEM + 600,

		CHANNEL_GM_IN = PI_SS_CHANNEL_IN_BASE,
		// UINT32	uiUserID;
		// UINT32	uiCharID;
		// UINT16	uiServerID;
		CHANNEL_MG_IN,

		CHANNEL_GM_OUT,
		// UINT32	uiUserID;
		// UINT32	uiCharID;
		// UINT16	uiServerID;
		CHANNEL_MG_OUT,

		CHANNEL_MA_IN,			// GS --> MS --> AS
		// UINT32	uiUserID;
		// UINT32	uiCharID;
		// UINT16	uiServerID;
		// TCHAR	szID[MAX_LEN_ID];
		// TCHAR	szCharName[MAX_LEN_NAME];

		CHANNEL_MA_OUT,			// GS --> MS --> AS
		// UINT32	uiUserID;
		// UINT32	uiCharID;
		// UINT16	uiServerID;

	//////////////////////////////////////////////////////////////////////////////
	//
	// Bay ¼­¹ö 
	//
		PI_SS_AUCTION_BASE = PI_SS_SYSTEM + 700,

		// LS/LBS/GS --> MS ¼­¹ö¿¡ µî·Ï : MG_REGISTER_SERVER_REQ¼ö½ÅÀÇ ÀÀ´äÀ¸·Î ¶Ç´Â °¢ ¼­¹ö°¡ ½ÇÇàµÉ¶§
		GB_REGISTER_SERVER = PI_SS_AUCTION_BASE,
		// SERVER_INFO		serverInfo;
		BG_REGISTER_SERVER,			// GM_REGISTER_SERVERÀÇ ÀÀ´ä ÆÐÅ¶
		// RESULTCODE resultCode;

		//// LS/LBS/GS --> MS ¼­¹ö¿¡ µî·Ï : MG_REGISTER_SERVER_REQ¼ö½ÅÀÇ ÀÀ´äÀ¸·Î ¶Ç´Â °¢ ¼­¹ö°¡ ½ÇÇàµÉ¶§
		//BM_REGISTER_SERVER,
		//// SERVER_INFO		serverInfo;
		//MB_REGISTER_SERVER,			// GM_REGISTER_SERVERÀÇ ÀÀ´ä ÆÐÅ¶
		//// RESULTCODE resultCode;

};

enum PACKETID_SS_TOOL
{
	//////////////////////////////////////////////////////////////////////////
	//
	//	GMNOTICE
	//
		PI_SS_GMNOTICE = PI_SS_TOOL + 100,

		// Åø¼­¹ö¿¡¼­ °øÁö»çÇ×À» ASServer¿¡ ¼Û½Å
		TOOL_TA_NOTICE	= PI_SS_GMNOTICE,
		// UINT16 worldID;					// 0(all)
		// UINT16 serverID;					// 0(all)
		// UINT8 displayTime;				// 0(forever), sec
		// UINT8 optionFlags;				// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
		// UINT16 uiLen;
		// TCHAR szMsg[];

		// LS¼­¹ö¿¡ °øÁö ¸Þ¼¼Áö Àü¼Û ¿äÃ»
		TOOL_AG_NOTICE,
		// UINT8 displayTime;				// 0(forever), sec
		// UINT8 optionFlags;				// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
		// UINT16 uiLen;
		// TCHAR szMsg[];

		// AS¼­¹ö¿¡¼­ °øÁö»çÇ×À» MServer¿¡ ¼Û½Å
		TOOL_AM_NOTICE,
		// UINT16 worldID;					// 0(all)
		// UINT16 serverID;					// 0(all)
		// UINT8 displayTime;				// 0(forever), sec
		// UINT8 optionFlags;				// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
		// UINT16 uiLen;
		// TCHAR szMsg[];

		// °øÁö ¸Þ¼¼Áö Àü¼Û ¿äÃ»
		TOOL_MG_NOTICE,
		// UINT8 displayTime;				// 0(forever), sec
		// UINT8 optionFlags;				// reserved. display È¿°ú ¿ëµµ(Ä¯¹ÚÀÓ,Ä®¶ó,...)
		// UINT16 uiLen;
		// TCHAR szMsg[];

	//////////////////////////////////////////////////////////////////////////
	//
	//	CASHSHOP 
	//
		PI_SS_GMCASHSHOP = PI_SS_TOOL + 200,

		// Åø¼­¹ö¿¡¼­ °øÁö»çÇ×À» ASServer¿¡ ¼Û½Å
		TOOL_TA_CASHSHOP	= PI_SS_GMCASHSHOP,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 worldID;					// 0(all)
		// UINT16 serverID;					// 0(all)
		// UINT8 optionFlags;				// 0: Ä³½¬¼¥ ´Ý±â 1: Ä³½¬¼¥ ¿­±â 3: ¹öÀü °»½Å

		TOOL_AT_CASHSHOP	,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 worldID;					// 0(all)
		// UINT16 serverID;					// 0(all)
		// UINT8 optionFlags;				// 0: Ä³½¬¼¥ ´Ý±â 1: Ä³½¬¼¥ ¿­±â 3: ¹öÀü °»½Å
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå

		// AS¼­¹ö¿¡¼­ °øÁö»çÇ×À» MServer¿¡ ¼Û½Å
		TOOL_AM_CASHSHOP,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 worldID;					// 0(all)
		// UINT16 serverID;					// 0(all)
		// UINT8 optionFlags;				// 0: Ä³½¬¼¥ ´Ý±â 1: Ä³½¬¼¥ ¿­±â 3: ¹öÀü °»½Å

		TOOL_MA_CASHSHOP,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 worldID;					// 0
		// UINT16 serverID;					// 0(all)
		// UINT8 optionFlags;				// 0: Ä³½¬¼¥ ´Ý±â 1: Ä³½¬¼¥ ¿­±â 3: ¹öÀü °»½Å
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå

		// °øÁö ¸Þ¼¼Áö Àü¼Û ¿äÃ»
		TOOL_MG_CASHSHOP,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 worldID;					// 0(all)
		// UINT16 serverID;					// 0(all)
		// UINT8 optionFlags;				// 0: Ä³½¬¼¥ ´Ý±â 1: Ä³½¬¼¥ ¿­±â 3: ¹öÀü °»½Å

		TOOL_GM_CASHSHOP,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 worldID;					// 
		// UINT16 serverID;					// 
		// UINT8 optionFlags;				// 0: Ä³½¬¼¥ ´Ý±â 1: Ä³½¬¼¥ ¿­±â 3: ¹öÀü °»½Å
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå


	//////////////////////////////////////////////////////////////////////////
	//
	//	USERTAB
	//
		PI_SS_USERTAB = PI_SS_TOOL + 300,

		// -- »ç¶óÁú ÆÐÅ¶
		// MServerÀÇ ¿Â¶óÀÎÀ¯Àú¸¦ »èÁ¦ÇÕ´Ï´Ù.(À¯Àú°ü¸®°¡ Á¦´ë·Î ¾ÈµÇ¾î ³²¾ÆÀÖ´Â °æ¿ì¿¡ ´ëÇÑ Ã³¸®)
		TOOL_TM_OFFLINE = PI_SS_USERTAB,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;

		// -- »ç¶óÁú ÆÐÅ¶
		// ¿Â¶óÀÎÀ¯Àú »èÁ¦ °á°ú
		TOOL_MT_OFFLINE,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
	
		// Åø¼­¹ö¿¡¼­ AS¼­¹ö¿¡°Ô °ÔÀÓ¼­¹ö³»ÀÇ À¯Àú¸¦ Ãß¹æÇÕ´Ï´Ù.
		TOOL_TA_KICKOUT,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;
	
		// LS¼­¹ö³»ÀÇ À¯Àú¸¦ Ãß¹æÇÕ´Ï´Ù.
		TOOL_AG_KICKOUT,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;

		// LS¼­¹ö³»ÀÇ À¯ÀúÃß¹æ °á°ú
		TOOL_GA_KICKOUT,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå

		// À¯ÀúÃß¹æ °á°ú
		TOOL_AT_KICKOUT,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
	
		// AS¼­¹ö¿¡¼­ Mgmt¼­¹ö¿¡°Ô °ÔÀÓ¼­¹ö³»ÀÇ À¯Àú¸¦ Ãß¹æÇÕ´Ï´Ù.
		TOOL_AM_KICKOUT,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT16 wFindServerID;			// °Ë»ö´ë»ó ¼­¹ö¾ÆÀÌµð
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;
	
		// °ÔÀÓ¼­¹ö³»ÀÇ À¯Àú¸¦ Ãß¹æÇÕ´Ï´Ù.
		TOOL_MG_KICKOUT,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;

		// À¯ÀúÃß¹æ °á°ú
		TOOL_GM_KICKOUT,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå

		// Mgmt¼­¹ö¿¡¼­ AS¼­¹ö¿¡°Ô À¯ÀúÃß¹æ °á°ú¸¦ ¼Û½ÅÇÕ´Ï´Ù.
		TOOL_MA_KICKOUT,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
	
		// À¯Àú¸¦ °Ë»öÇÕ´Ï´Ù.
		TOOL_TA_FINDUSER,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;
	
		// À¯Àú¸¦ °Ë»öÇÕ´Ï´Ù.
		TOOL_AG_FINDUSER,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;

		// À¯Àú°Ë»ö °á°ú
		TOOL_GA_FINDUSER,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;
		// UINT8 byValid;					// °ÔÀÓ¼­¹ö¿¡ Á¸Àç¿©ºÎ(0:X, 1:Á¸Àç)
		// UINT32 uiPCSessionID;			// GS¿¡¼­ PCÀÇ SessionID(°ËÁõ¿ë)

		// À¯Àú°Ë»ö °á°ú
		TOOL_AT_FINDUSER,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
		// UINT16 usServerID;				// ¼­¹ö¾ÆÀÌµð(ÇÃ·¹ÀÌÁßÀÎ ¼­¹öÀ§Ä¡)
		// UINT8 byStatus;					// À¯Àú»óÅÂ(IN, MOVE(ÀÌµ¿½ÃÀÛ), OUT(ÀÌµ¿À»À§ÇØ¼­Á¾·á))
		// UINT8 byValid;					// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦·Î Á¸Àç¿©ºÎ(0:X, 1:Á¸Àç)
		// char szCharName[LEN_NAME+1];		// Ã¤³Î¼­¹ö¿¡¼­ ÇÃ·¹ÀÌÁßÀÏ¶§ ¼±ÅÃµÈ Ä³¸¯ÅÍ¸í
	
		// À¯Àú¸¦ °Ë»öÇÕ´Ï´Ù.
		TOOL_AM_FINDUSER,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT16 wFindServerID;			// °Ë»ö´ë»ó ¼­¹ö¾ÆÀÌµð
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;
	
		// À¯Àú¸¦ °Ë»öÇÕ´Ï´Ù.
		TOOL_MG_FINDUSER,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;

		// À¯Àú°Ë»ö °á°ú
		TOOL_GM_FINDUSER,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;
		// UINT8 byValid;					// °ÔÀÓ¼­¹ö¿¡ Á¸Àç¿©ºÎ(0:X, 1:Á¸Àç)
		// UINT32 uiPCSessionID;			// GS¿¡¼­ PCÀÇ SessionID(°ËÁõ¿ë)

		// À¯Àú°Ë»ö °á°ú
		TOOL_MA_FINDUSER,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT32 uiUserID;
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
		// UINT8 byValid;					// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦·Î Á¸Àç¿©ºÎ(0:X, 1:Á¸Àç)
		// UINT32 uiPCSessionID;			// GS¿¡¼­ PCÀÇ SessionID(°ËÁõ¿ë)
		// char szCharName[LEN_NAME+1];		// Ã¤³Î¼­¹ö¿¡¼­ ÇÃ·¹ÀÌÁßÀÏ¶§ ¼±ÅÃµÈ Ä³¸¯ÅÍ¸í


	//////////////////////////////////////////////////////////////////////////
	//
	//	GLOBALEVENT
	//
		PI_SS_GLOBALEVENT = PI_SS_TOOL + 400,

		// ÀÌº¥Æ® Àû¿ë¸í·É
		TOOL_TA_GLOBALEVENT_START	= PI_SS_GLOBALEVENT,
		// GLOBALEVENT stGlobalEvent;		// Àû¿ëÇÒ ÀÌº¥Æ®Á¤º¸

		// ÀÌº¥Æ® Àû¿ë¸í·É
		TOOL_AM_GLOBALEVENT_START,
		// GLOBALEVENT stGlobalEvent;		// Àû¿ëÇÒ ÀÌº¥Æ®Á¤º¸

		// ÀÌº¥Æ® Àû¿ë¸í·É
		TOOL_MG_GLOBALEVENT_START,
		// GLOBALEVENT stGlobalEvent;		// Àû¿ëÇÒ ÀÌº¥Æ®Á¤º¸

		// ÀÌº¥Æ® Á¾·á¸í·É
		TOOL_TA_GLOBALEVENT_END,
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// ÀÌº¥Æ® Á¾·á¸í·É
		TOOL_AM_GLOBALEVENT_END,
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// ÀÌº¥Æ® Á¾·á¸í·É
		TOOL_MG_GLOBALEVENT_END,
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// ÀÌº¥Æ® ÃÊ±âÈ­(Åø¼­¹öÁ¾·á½Ã »ç¿ë. Åø¼­¹ö½ÃÀÛ½Ã ÀÌº¥Æ®Àû¿ë¸í·ÉÀ» ÇÔ)
		TOOL_AM_GLOBALEVENT_CLEAR,

		// ÀÌº¥Æ® ÃÊ±âÈ­(Åø¼­¹öÁ¾·á½Ã »ç¿ë. Åø¼­¹ö½ÃÀÛ½Ã ÀÌº¥Æ®Àû¿ë¸í·ÉÀ» ÇÔ)
		TOOL_MG_GLOBALEVENT_CLEAR,

		// °ÔÀÓ¼­¹ö Àç½ÃÀÛ½Ã Àû¿ëµÈ ÀÌº¥Æ®¸®½ºÆ® ¿äÃ»
		TOOL_AT_GLOBALEVENT_RESETAPPLYEVENT,
		// UINT16 wWorldID;
		// UINT16 wServerID;

		// °ÔÀÓ¼­¹ö Àç½ÃÀÛ½Ã Àû¿ëµÈ ÀÌº¥Æ®¸®½ºÆ® ÀÀ´ä
		TOOL_TA_GLOBALEVENT_RESETAPPLYEVENT,
		// UINT16 wWorldID;
		// UINT16 wServerID;
		// INT32 iCnt;
		// GLOBALEVENT stGlobalEvent;
		// ...

		// °ÔÀÓ¼­¹ö Àç½ÃÀÛ½Ã Àû¿ëµÈ ÀÌº¥Æ®¸®½ºÆ® ÀÀ´ä
		TOOL_AM_GLOBALEVENT_RESETAPPLYEVENT,
		// UINT16 wWorldID;
		// UINT16 wServerID;
		// INT32 iCnt;
		// GLOBALEVENT stGlobalEvent;
		// ...

		// °ÔÀÓ¼­¹ö Àç½ÃÀÛ½Ã Àû¿ëµÈ ÀÌº¥Æ®¸®½ºÆ® ÀÀ´ä
		TOOL_MG_GLOBALEVENT_RESETAPPLYEVENT,
		// UINT16 wWorldID;
		// UINT16 wServerID;
		// INT32 iCnt;
		// GLOBALEVENT stGlobalEvent;
		// ...

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ Àü¿ªÀÌº¥Æ®¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		TOOL_TA_GLOBALEVENT_REALLIST,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ Àü¿ªÀÌº¥Æ®¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		TOOL_AM_GLOBALEVENT_REALLIST,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ Àü¿ªÀÌº¥Æ®¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		TOOL_MG_GLOBALEVENT_REALLIST,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ Àü¿ªÀÌº¥Æ®¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		TOOL_GM_GLOBALEVENT_REALLIST,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 wWorldID;
		// UINT16 wServerID;
		// INT32 iCnt;
		// GLOBALEVENT stGlobalEvent;
		// ...

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ Àü¿ªÀÌº¥Æ®¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		TOOL_MA_GLOBALEVENT_REALLIST,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 wWorldID;
		// UINT16 wServerID;
		// INT32 iCnt;
		// GLOBALEVENT stGlobalEvent;
		// ...

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ Àü¿ªÀÌº¥Æ®¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		TOOL_AT_GLOBALEVENT_REALLIST,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// UINT16 wWorldID;
		// UINT16 wServerID;
		// INT32 iCnt;
		// GLOBALEVENT stGlobalEvent;
		// ...

		// Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É
		TOOL_TA_GLOBALEVENT_DELETE_APPLY,
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É
		TOOL_AM_GLOBALEVENT_DELETE_APPLY,
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É
		TOOL_MG_GLOBALEVENT_DELETE_APPLY,
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É. Æ¯Á¤¼­¹öÀÇ Æ¯Á¤ÀÌº¥Æ®¸¦ »èÁ¦ÇÏ´Â °Å¿©¼­ °á°ú¸¦ ¸®ÅÏÇÏ°Ô ÇÕ´Ï´Ù.
		TOOL_TA_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É. Æ¯Á¤¼­¹öÀÇ Æ¯Á¤ÀÌº¥Æ®¸¦ »èÁ¦ÇÏ´Â °Å¿©¼­ °á°ú¸¦ ¸®ÅÏÇÏ°Ô ÇÕ´Ï´Ù.
		TOOL_AM_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É. Æ¯Á¤¼­¹öÀÇ Æ¯Á¤ÀÌº¥Æ®¸¦ »èÁ¦ÇÏ´Â °Å¿©¼­ °á°ú¸¦ ¸®ÅÏÇÏ°Ô ÇÕ´Ï´Ù.
		TOOL_MG_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBALEVENT stGlobalEvent;		// Á¾·áÇÒ ÀÌº¥Æ®Á¤º¸

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É. Æ¯Á¤¼­¹öÀÇ Æ¯Á¤ÀÌº¥Æ®¸¦ »èÁ¦ÇÏ´Â °Å¿©¼­ °á°ú¸¦ ¸®ÅÏÇÏ°Ô ÇÕ´Ï´Ù.
		TOOL_GM_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
		// GLOBALEVENT stGlobalEvent;

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É. Æ¯Á¤¼­¹öÀÇ Æ¯Á¤ÀÌº¥Æ®¸¦ »èÁ¦ÇÏ´Â °Å¿©¼­ °á°ú¸¦ ¸®ÅÏÇÏ°Ô ÇÕ´Ï´Ù.
		TOOL_MA_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionIDForTS;			// MS¿¡¼­ TSÀÇ SessionID
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
		// GLOBALEVENT stGlobalEvent;

		// °ÔÀÓ¼­¹ö¿¡ ½ÇÁ¦ Àû¿ëµÈ ÀÌº¥Æ® °­Á¦Á¾·á¸í·É. Æ¯Á¤¼­¹öÀÇ Æ¯Á¤ÀÌº¥Æ®¸¦ »èÁ¦ÇÏ´Â °Å¿©¼­ °á°ú¸¦ ¸®ÅÏÇÏ°Ô ÇÕ´Ï´Ù.
		TOOL_AT_GLOBALEVENT_DELETE_REAL,
		// UINT32 uiSessionID;				// TS¿¡¼­ ClientÀÇ SessionID
		// GLOBAL_STRING_ID	uiErrorID;		// ¿¡·¯ÄÚµå
		// GLOBALEVENT stGlobalEvent;

};

enum PACKETID_SS_LOGIC
{
	//////////////////////////////////////////////////////////////////////////////
	//
	// World/Channel Selection (WorldServer)
	//
		PI_SS_WORLD = PI_SS_LOGIC + 100,

		// °ÔÀÓ¿¡¼­ ³ª°¡±â : OnDisconnect()¿¡¼­ ¸Þ¼¼ÁöÅ¥¿¡ »ðÀÔÇÏ¿©, MainLogicThread::input()¿¡¼­ Ã³¸®ÇÏµµ·Ï À¯µµ.
		WORLD_SS_LEAVE = PI_SS_WORLD,
		// UINT32			uiInstanceID;
		// UINT32			uiSessionID;	// MServer¿¡ USER_GM_OUTÀ» º¸³»±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.

		WORLD_SD_ENTER,						// DB ¿¡¼­ Ä³¸¯ÅÍ Á¤º¸ ¿äÃ».
		// UINT32			uiInstanceID;
		// UINT32			iUserID;				// °èÁ¤¾ÆÀÌµð.
		// TCHAR			CharName[LEN_NAME];		// Ä³¸¯¸í
		// TCHAR			szID[MAX_LEN_ID];		// °èÁ¤¸í

		// Ä³¸¯ÅÍ Á¤º¸ ·Îµù ¿Ï·á ÆÐÅ¶.
		WORLD_DS_ENTER,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//int				iResult;		// 0:¼º°ø, -1:½ÇÆÐ

		WORLD_DS_ENTER_BASIC,				// DB¿¡¼­ Ä³¸¯ÅÍ ±âº» Á¤º¸,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//DBDataPC			tPCData			// pc µ¥ÀÌÅ¸ ±¸Á¶Ã¼.

		WORLD_DS_ENTER_SLOT,				// DB¿¡¼­ Ä³¸¯ÅÍ È®Àå ½½·Ô Á¤º¸.

		WORLD_DS_ENTER_ITEM,				// DB¿¡¼­ Ä³¸¯ÅÍ ¾ÆÀÌÅÛ Á¤º¸
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//UINT8				iNumOfDBPCItem	// ¹ÞÀ» ¾ÆÀÌÅÛ Á¤º¸ÀÇ °¹¼ö.
		//DBPCItem			tPCItem*iNumOfDBPCItem 			// ¾ÆÀÌÅÛ Á¤º¸

		WORLD_DS_ENTER_CASH_ITEM,				// DB¿¡¼­ Ä³¸¯ÅÍ ¾ÆÀÌÅÛ Á¤º¸
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//UINT8				iNumOfDBPCItem	// ¹ÞÀ» ¾ÆÀÌÅÛ Á¤º¸ÀÇ °¹¼ö.
		//DBPCItem			tPCItem*iNumOfDBPCItem 			// ¾ÆÀÌÅÛ Á¤º¸

		WORLD_DS_ENTER_SKILL,				// DB¿¡¼­ Ä³¸¯ÅÍ ½ºÅ³ Á¤º¸.
		WORLD_DS_ENTER_QUICKSLOT,			// DB¿¡¼­ Ä³¸¯ÅÍ Äü½½·Ô Á¤º¸.

		// ¹Ì¼ÇÁ¤º¸ ·Îµå
		WORLD_DS_ENTER_MISSION,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// int				iCnt;			// ¹Ì¼Ç °³¼ö
		// MISSION			stMission;		// ¹Ì¼Ç ³»¿ë
		// MISSION			stMission;		// ¹Ì¼Ç ³»¿ë
		// MISSION			stMission;		// ¹Ì¼Ç ³»¿ë
		// ...								// ¹Ì¼Ç °³¼ö¸¸Å­

		// Äù½ºÆ®Á¤º¸ ·Îµå
		WORLD_DS_ENTER_QUEST,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// int				iCnt;			// Äù½ºÆ® °³¼ö
		// QUEST			stQuest;		// Äù½ºÆ® ³»¿ë
		// QUEST			stQuest;		// Äù½ºÆ® ³»¿ë
		// QUEST			stQuest;		// Äù½ºÆ® ³»¿ë
		// ...								// Äù½ºÆ® °³¼ö¸¸Å­

		// °øÀ¯Á¤º¸ ·Îµå
		WORLD_DS_ENTER_WORLDSHARED,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//UINT64			uiStorageMoney	// Ã¢°í¸Ó´Ï

		WORLD_DS_ENTER_EFFECT,				// Ä³¸¯ÅÍÀÇ ÀÌÆÑÆ® Á¤º¸
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º ¾ÆÀÌµð
		//int				iNumOfEffect;	// ÀÌÆÑÆ® °¹¼ö
		//EFFECT_DATA		EffectData[]	// ÀÌÆÑÆ® µ¥ÀÌÅ¸

		WORLD_DS_ENTER_FESTIVAL,
		//INSTANCE_ID		iInstanceID		// Ä³¸¯ÅÍ ÀÎ½ºÅÏ½º Á¤º¸
		//FESTIVAL			tfestival		 // Ä³¸¯ÅÍ°¡ °¡Áø °ÔÀÓ ÀÌº¥Æ®¿Í °ü·ÃµÈ µ¥ÀÌÅ¸.

		// Ä³¸¯ÅÍ ·Î±× ¾Æ¿ô½Ã
		WORLD_SD_LEAVE,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// USERID			uid;
		// PASSPORT			passport;

		// Å¸ÀÌÆ²¸®½ºÆ® ·Îµå
		WORLD_DS_ENTER_TITLE,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// int				iCnt;			// Å¸ÀÌÆ² °³¼ö
		// UINT32			uiTitleID;		// Å¸ÀÌÆ² ¾ÆÀÌµð
		// ...								// Å¸ÀÌÆ² °³¼ö¸¸Å­

		// DB¿¡¼­ Ä³¸¯ÅÍ Ä³½¬¼¥ Âò¸®½ºÆ®¸¦ °¡Á®¿É´Ï´Ù.
		WORLD_DS_ENTER_WISH,
		//INSTANCE_ID			iIntanceID;		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// int					iCnt;			// Âò°³¼ö
		// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð
		// ...									// Âò°³¼ö¸¸Å­

		// DB¿¡¼­ Ä³¸¯ÅÍ ¿þÀÌÆ÷ÀÎÆ®Á¤º¸¸¦ °¡Á®¿É´Ï´Ù.
		WORLD_DS_ENTER_WAYPOINT,
		//INSTANCE_ID			iIntanceID;		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// int					arrWayPoint[];	// ¿þÀÌÆ÷ÀÎÆ®Á¤º¸

		// À¯·áÈ­ °ü·Ã Ãß°¡ÀûÀÎ Á¤º¸ ·Îµù : for SANDA & BUDDYBUDDY
		WORLD_DS_ENTER_ADDITIONAL_INFO,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// int				iEnableCashshopFlag;
		// __int64			iDID;
		// int				iGender;
		// TCHAR			szSSN[MAX_LEN_NAME];
		// TCHAR			szRealName[MAX_LEN_NAME];
		// TCHAR			szDBID[MAX_LEN_ID];

		// DB¿¡¼­ Ä³¸¯ÅÍ ±æµåÁ¤º¸¸¦ °¡Á®¿É´Ï´Ù.
		WORLD_DS_ENTER_GUILD,
		//INSTANCE_ID			iIntanceID;		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// DBPCGUILD			stDBPCGuild;	// ±æµåÁ¤º¸
		// DB¿¡¼­ Ä³¸¯ÅÍ ±æµåÁ¤º¸¸¦ °¡Á®¿É´Ï´Ù.

		WORLD_DS_ENTER_PROFESSION, // ÀÓ½Ã
		//INSTANCE_ID			iIntanceID;		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//ITEMMIX_INFO			stMixInfo;	// Á¶ÇÕÁ¤º¸

		// MS¿¡°Ô Ä³¸¯ÅÍ°ü·ÃÁ¤º¸¸¦ ¿äÃ»ÇÕ´Ï´Ù.
		WORLD_GM_ENTER,
		//INSTANCE_ID			ActPCIID;		// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// UINT32				uiUserID;
		// ONLINE_USER_INFO		stUser;

		// MS¿¡¼­ Ä³¸¯ÅÍ°ü·ÃÁ¤º¸µéÀÇ ³¡À» ¾Ë¸³´Ï´Ù.
		WORLD_MG_ENTER,
		//INSTANCE_ID			ActPCIID;		// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		//int					iResult;		// 0:¼º°ø, -1:½ÇÆÐ

		// MS¿¡¼­ ÆÀÁ¤º¸¸¦ °¡Á®¿É´Ï´Ù.
		WORLD_MG_ENTER_TEAM,
		// INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// UINT8					byLootingRule;					// ·çÆÃ·ê(0:Â÷·Ê´ë·Î,1:·£´ý,2:ÀÚÀ¯)
		// int						iCnt;							// ÆÀ¿ø¼ö
		// TEAM_MEMBER_FORSERVER	stMember;						// ¼­¹ö¿ëÆÀ¿øÁ¤º¸
		// ...														// ÆÀ¿ø¼ö¸¸Å­

		// DB¿¡¼­ Ä³¸¯ÅÍ ÀÌº¥Æ®¹Ì¼ÇÁ¤º¸¸¦ °¡Á®¿É´Ï´Ù.
		WORLD_DS_ENTER_EVENTMISSION,
		//INSTANCE_ID			iIntanceID;			// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		// int					arrMissionFlag[];	// ÀÌº¥Æ®¹Ì¼ÇÁ¤º¸

		// DB¿¡¼­ Ä³¸¯ÅÍ PVP Á¤º¸ °¡Á®¿È
		WORLD_DS_ENTER_PCPVP,
		//INSTANCE_ID			iIntanceID;			// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//PVP_STATUS			stInfo;	//PVP Á¤º¸

		// AccountDB¿¡¼­ AccountÀÇ ProviderNo¸¦ °¡Á®¿É´Ï´Ù. AccountÃ¤³Î¸µ
		// 2007.12.14 ÇöÀç´Â ÀÏº»¿¡ @Games¸¸ Ãß°¡µÇ¾ú½À´Ï´Ù.
		WORLD_DS_ENTER_PROVIDERNO,
		//INSTANCE_ID			iIntanceID;			// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//INT32					iProviderNo;		// ProviderNo


		// DB¿¡¼­ Ä³¸¯ÅÍ ÄðÅ¸ÀÓ Á¤º¸ °¡Á®¿È
		WORLD_DS_ENTER_COOLTIME,
		//INSTANCE_ID		iIntanceID		// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//int				iNumOfDBPCCoolTime;	// ÄðÅ¸ÀÓ °¹¼ö
		//COOLTIME_DATA		CoolTimeData[]	// ÄðÅ¸ÀÓ µ¥ÀÌÅ¸

#ifdef _ADD_WEDDING
		// DB¿¡¼­ Ä³¸¯ÅÍ WEDDING Á¤º¸ °¡Á®¿È
		WORLD_DS_ENTER_PCWEDDING,
		//INSTANCE_ID			iIntanceID;			// Ä³¸¯ÀÇ ÀÎ½ºÅÏ½º Á¤º¸
		//WEDDING_STATUS			stInfo;	//WEDDING PVP Á¤º¸
#endif

#ifdef __ADD_WEDDING
		// DB wedding ½á»éÐÅÏ¢·µ»Ø
		WORLD_DS_ENTER_MARRIAGE,
		//INSTANCE_ID			iIntanceID;	
		// DBMARRIAGE			stDBMarriage;		// ½á»éÐÅÏ¢

		// Àë»éÐÅÏ¢
		WORLD_DS_ENTER_DIVORCE,
		//INSTANCE_ID			iIntanceID;	
		//int					iNumOfDBDivorce;	// ÊýÁ¿
		//DBDIVORCEINFO			stDBDivorceData;	// ½á»éÐÅÏ¢
#endif

	//////////////////////////////////////////////////////////////////////////////
	//
	// Status (LevelUp,Exp,hp,sp,...) 
	//
		PI_SS_STAT = PI_SS_LOGIC + 300,

		// Ã¢°í È®Àå
		PCSTATUS_SD_STORAGE_EXTEND = PI_SS_STAT,

		// ÀÎº¥ È®Àå
		PCSTATUS_SD_CONTAINER_EXTEND,

		// QUICK SLOT
		PCSTATUS_SD_QUICKSLOT,

		// PCÀÇ »óÅÂÁß µ· ÀúÀå(DB)
		PCSTATUS_SD_MONEY,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// UINT64			uiMoney;		// PCÀÇ µ·

		// PCÀÇ »óÅÂÁß °æÇèÄ¡ ÀúÀå(DB)
		PCSTATUS_SD_EXP,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// EXP				Exp;			// PCÀÇ °æÇèÄ¡

		// PCÀÇ »óÅÂÁß À§Ä¡ ÀúÀå(DB)
		PCSTATUS_SD_POS,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// PCSTATUS_POS		stPos;			// PCÀ§Ä¡

		// PCÀÇ »óÅÂÁß °æÇèÄ¡, ·¹º§, ½ºÅ³Æ÷ÀÎÆ® ÀúÀå(DB) -- ·¹º§¾÷/´Ù¿î½Ã »ç¿ëµÊ
		PCSTATUS_SD_LEVELUPDOWN,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// EXP				Exp;			// PCÀÇ °æÇèÄ¡
		// UINT16			uiLV;			// PCÀÇ ·¹º§
		// short			sSkillPoint;	// PCÀÇ ½ºÅ³Æ÷ÀÎÆ®
		// short			Stat[STAT_TOTAL];

		// PCÀÇ »óÅÂÁß ¸í¼ºÄ¡ ÀúÀå(DB)
		PCSTATUS_SD_FAME,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// short			sFame;			// PCÀÇ ¸í¼ºÄ¡

		// PCÀÇ »óÅÂ¸¦ ¸ðµÎ ÀúÀåÇÕ´Ï´Ù. ·Î±×¾Æ¿ô½Ã »ç¿ëÇÕ´Ï´Ù.
		PCSTATUS_SD_LOGOUT,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// DBDataPC			stDBDataPC;		// PCÀÇ ¸ðµç »óÅÂ°ªµé(tbluPC)
		// UINT32			uiSessionID;	// MServer¿¡ USER_GM_OUTÀ» º¸³»±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.
		// __int64			iStorageMoney;	// storage ely (CharInfo °»½Å¿ëµµ) 

		// Logout½Ã DB ÀúÀå ³¡À» ¾Ë¸².
		PCSTATUS_DS_LOGOUT,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// UINT32			uiSessionID;	// MServer¿¡ USER_GM_OUTÀ» º¸³»±â À§ÇØ¼­ Ãß°¡ÇÕ´Ï´Ù.

		// PCÀÇ »óÅÂÁß TitleID ÀúÀå(DB)
		PCSTATUS_SD_TITLEID,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// UINT32			uiTitleID;		// ÀåÂøÇÒ Å¸ÀÌÆ²¾ÆÀÌµð

		// CharInfo °»½Å : LevelUp½Ã¸¶´Ù
		PCSTATUS_SD_CHARINFO_LEVELUP,
		// WORLD_ID			worldID;
		// TCHAR			charName[LEN_NAME+1];
		// UINT16			uiLevel;
		// UINT64			uiMoeny;
		// UINT64			uiStorageMoney;
		// UINT64			uiExp;

		// PCÀÇ »óÅÂÁß ´ëÈ­¹æ Âü¿© ÀÌÀü À§Ä¡ ÀúÀå(DB)
		PCSTATUS_SD_PREVIOUS_POS,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// PCSTATUS_POS		stPos;			// PCÀ§Ä¡

	//////////////////////////////////////////////////////////////////////////
	//
	// Char 
	//
		PI_SS_CHAR = PI_SS_LOGIC + 500,

		CHAR_SD_CHANGE_CLASS = PI_SS_CHAR ,
		CHAR_DS_CHANGE_CLASS,
	//////////////////////////////////////////////////////////////////////////
	//
	// Item 
	//
		PI_SS_ITEM = PI_SS_LOGIC + 900,

		// Ä¡Æ®¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼º µðºñµ¿±âÈ­ ¿äÃ».
		ITEM_SD_SET_CONTAINER_ITEM = PI_SS_ITEM,

		// Ä¡Æ®¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼º µðºñµ¿±âÈ­ °á°ú.
		ITEM_DS_SET_CONTAINER_ITEM, 

		// ·çÆÃ¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼ºµðºñµ¿±âÈ­ ¿äÃ»
		ITEM_SD_LOOTING,		

		// ·çÆÃ¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼º µðºñµ¿±âÈ­ °á°ú
		ITEM_DS_LOOTING,		

		// ¾ÆÀÌÅÛ ³ª´©±â¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼º µðºñµ¿±âÈ­ ¿äÃ».
		ITEM_SD_DIVIDE,			

		// ¾ÆÀÌÅÛ ³ª´©±â¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼º µðºñµ¿±âÈ­ °á°ú.
		ITEM_DS_DIVIDE,			

		// ¾ÆÀÌÅÛ ¹ö¸®±â È¤Àº ¼Ò¸ð¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »èÁ¦ µðºñ µ¿±âÈ­ ¿äÃ».
		ITEM_SD_TRASH,			

		// ¾ÆÀÌÅÛ ¹ö¸®±â È¤Àº ¼Ò¸ð¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »èÁ¦ µðºñ µ¿±âÈ­ °á°ú.
		// ITEM_DS_TRASH, // ¹Ì»ç¿ë 2006.2.25

		// ¾ÆÀÌÅÛÆÈ±â¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »èÁ¦ µðºñ µ¿±âÈ­ ¿äÃ».
		ITEM_SD_SELL_TO_NPC, 

		// ¾ÆÀÌÅÛÆÈ±â¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »èÁ¦ µðºñ µ¿±âÈ­ °á°ú.
		ITEM_DS_SELL_TO_NPC,  // »ç¿ëÇÏ¸é ¾ÈµÇ´Â ·êÀÓ 2006.2.25

		// ¾ÆÀÌÅÛ »óÁ¡¿¡¼­»ç±â¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼º µðºñµ¿±âÈ­ ¿äÃ».
		ITEM_SD_BUY_FROM_NPC, 

		// ¾ÆÀÌÅÛ »óÁ¡¿¡¼­»ç±â¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ »ý¼º µðºñµ¿±âÈ­ °á°ú.
		ITEM_DS_BUY_FROM_NPC, 

		// ÀåÂø ¹× ´Ü¼øÀÌµ¿µî¿¡ ÀÇÇØ ¼ö·® º¯È­ ¾ø´Â À§Ä¡º¯°æ½Ã µðºñµ¿±âÈ­.
		ITEM_SD_POSITION_CHANGE,

		// ¾ÆÀÌÅÛÀÌ º¯ÇÕµÇ¾î ¼ö·®ÀÌ º¯ÇÏ°Å³ª ¼Ò½ºÀ§Ä¡ÀÇ ¾ÆÀÌÅÛÀÌ »èÁ¦µÇ¾î¾ß ÇÏ´Â °æ¿ì µðºñ µ¿±âÈ­ ¿äÃ»
		ITEM_SD_CHANGE_SLOT_COUNT, 

		// ¾ÆÀÌÅÛÀÌ º¯ÇÕµÇ¾î ¼ö·®ÀÌ º¯ÇÏ°Å³ª ¼Ò½ºÀ§Ä¡ÀÇ ¾ÆÀÌÅÛÀÌ »èÁ¦µÇ¾î¾ß ÇÏ´Â °æ¿ì µðºñ µ¿±âÈ­ °á°ú
		//ITEM_DS_CHANGE_SLOT_COUNT, // »ç¿ëÇÏ¸é ¾ÈµÇ´Â ·êÀÓ 2006.2.25

		// ¾ÆÀÌÅÛ ÀÎÃ¾Æ®¿¡ ÀÇÇÑ ¿É¼Ç º¯°æ.
		ITEM_SD_ENCHANT,	

		// ¾ÆÀÌÅÛ ¾÷±×·¹ÀÌµå
		ITEM_SD_UPGRADE,

		// ¾ÆÀÌÅÛ ½Ã°£¿¬Àå
		ITEM_SD_UPDATE_LIFETIME,

		// ±âº»¿ÜÇü
		ITEM_SD_BASIC_FIGURE_CHANGE,

		// ½Ã°£¿¬Àå
		ITEM_SD_ADDTIME,

		// ¾ÆÀÌÅÛ°æÇèÄ¡ º¯°æ
		ITEM_SD_ITEMEXP,
		// INT64			iItemNo;		// ¾ÆÀÌÅÛDBÅ°
		// INT64			iItemExp;		// ¾ÆÀÌÅÛ°æÇèÄ¡

		// ¾ÆÀÌÅÛSP º¯°æ
		ITEM_SD_ITEMSP,
		// INT64			iItemNo;		// ¾ÆÀÌÅÛDBÅ°
		// INT16			sItemSP;		// ¾ÆÀÌÅÛSP

		// ¾ÆÀÌÅÛ ¸ÔÀÌÁÖ±â¸¦ ÅëÇÑ SP º¯°æ / ¸ÔÀÌ¾ÆÀÌÅÛ »èÁ¦
		ITEM_SD_ADDSP,
		// INT64			iMainItemNo;			// Main¾ÆÀÌÅÛDBÅ°
		// INT16			sMainItemSP;			// Main¾ÆÀÌÅÛSP
		// INT64			iMaterialItemNo;		// Material¾ÆÀÌÅÛDBÅ°
		// UINT8			byMaterialItemCount;	// Material¾ÆÀÌÅÛCount

		// ¾ÆÀÌÅÛ°ú µ·¸¸ »ç¿ëÇÏ´Â ·ÎÁ÷ÀÏ¶§
		ITEM_SD_USE,
		//	int CharID
		//	DBPCItem stDBPCItem
		//	__int64 pPC->GetMoney();

		// Á¶ÇÕ
		ITEM_SD_MIX,
		ITEM_DS_MIX,

		//	¸øÍæ¼Ò²Ö¿âÌí¼ÓÎïÆ·,2008-10-14 ÎÂÊ¤Ãû
		ITEM_SD_ADD_ITEM,
		//	UINT32 UID;
		//	UINT32 CharID;
		//	DBPCItem stDBPCItem;
		ITEM_DS_ADD_ITEM,
		//	UINT8 uiResult;
		//	UINT32 UID;
		//	UINT32 CHARID;
		//  DBPCITEM STDBPCITEM;

		// {{{ add by zjp 2008-11-03ÔØÈëÍæ¼Ò³èÎïµÄÏêÏ¸ÐÅÏ¢
		ITEM_SD_GET_PET_DETAIL,
		//	INT64	iItemNo;
		//	UINT32	UID;
		//	UINT32	CHARID;
		//	UINT8   uSlotIndex;
		//	ITEMID  itemID;

		ITEM_DS_GET_PET_DETAIL,
		//	UINT8	uiResult;
		//	INT64	iItemNo;
		//	UINT32	UID;
		//	UINT32	CHARID;
		//	UINT8   uSlotIndex;
		//	ITEMID  itemID;
		//	t_PetAttr_Info	info
		//	int		nSkillCount;
		//	t_Pet_Skill petSkill[];

		ITEM_SD_REMOVE_PET_DETAIL,
		//	INT64	iItemNo;
		
		ITEM_SD_SET_PET_DETAIL,
		//	INT64	iItemNo;
		//	t_PetAttr_Info	info

		ITEM_SD_PET_OPEN_SHOP,
		//	USERID userID;
		//	CHARID charID;
		//	ITEMNO itemNo;
		//	SERVERID serverID;			//	ÔÚÄÄ¸ö·þÎñÆ÷ÉÏ°ÚÌ¯
		//	UINT8 uShopStyle;
		//	char szShopName[LEN_NAME];
		//	UINT8 uItemCount;
		//	FM_VIEWITEM items[];		//	ÐèÒª½«ÕâÀïÖ¸¶¨µÄÎïÆ·Ìí¼Óµ½³èÎïÉÌµêµÄitem±íÖÐ
		//	TRASH_ITEM  trashItem[MAX_SLOT];	//	ÐèÒªÏú»ÙµÄÍæ¼ÒÉíÉÏµÄÎïÆ·

		ITEM_DS_PET_OPEN_SHOP,			//	Êý¾Ý¿â²Ù×÷³É¹¦Ö®ºó£¬²Å½«ÉÌµêÌí¼Óµ½³èÎïÉÌµê¹ÜÀíÆ÷ÖÐ
		//	UINT8 uSuccess; 0Îª³É¹¦£¬1ÎªÊ§°Ü
		//	USERID userID;
		//	CHARID charID;
		//	ITEMNO itemNo;
		//	SERVERID serverID;			
		//	UINT8 uShopStyle;
		//	char szShopName[LEN_NAME];
		//	UINT8 uItemCount;
		//	FM_VIEWITEM items[];
		//	TRASH_ITEM  trashItem[MAX_SLOT];	//	ÐèÒªÏú»ÙµÄÍæ¼ÒÉíÉÏµÄÎïÆ·

		ITEM_SD_PET_SHOP_BUY_ITEM,
		//	ITEMNO itemNo;			//	ÄÄ¸ö³èÎïµÄÎïÆ·
		//	UINT8  uSlotIndex;		//	³èÎïÉÌµêµÄÄÄ¸öÎ»ÖÃ
		//	USERID userID;			//	Íæ¼ÒµÄuserID
		//	CHARID charID;			//	¹ºÂòÍæ¼ÒµÄID
		//	int64  moneyForDel;		//	Íæ¼ÒÐèÒª¿Û³ýµÄ½ðÇ®
		//	int64  money;			//	Íæ¼Òµ±Ç°µÄ½ðÇ®£¬update tblupc set money = money
		//	CONTAINER_SLOT slot;	//	¹ºÂòµÄÎïÆ·Ó¦¸Ã·ÅÔÚÍæ¼ÒµÄÄÄ¸öÎ»ÖÃÉÏ

		ITEM_DS_PET_SHOP_BUY_ITEM,
		//	UINT8 uSuccess;			//	0Îª³É¹¦£¬1ÎªÊ§°Ü
		//	ITEMNO itemNo;			//	³èÎïµÄID£¬ÄÄ¸ö³èÎïÉíÉÏ·¢ÉúÁË¹ºÂòÐÐÎª
		//	UINT8  uSlotIndex;		//	³èÎïÉÌµêµÄÄÄ¸öÎ»ÖÃ
		//	CHARID	charID;			//	µÃµ½ÎïÆ·µÄÍæ¼ÒµÄID
		//	int64  moneyForAdd;		//	Íæ¼ÒÓ¦¸Ã¼Ó»ØÀ´µÄ½ðÇ®
		//  DBPCITEM STDBPCITEM;	//	µÃµ½µÄÎïÆ·
		
		ITEM_SD_CLOSE_PET_SHOP,
		//	ITEMNO itemNo;			//	³èÎïµÄ±àºÅ
		//	UINT8 uPetShopStatus;	//	ÉÌµêµÄ×´Ì¬
		//	CHARID charID;			//	³èÎïµÄÖ÷ÈËµÄID

		ITEM_DS_CLOSE_PET_SHOP,		//	¹Ø±Õ³èÎïÉÌµê
		//	UINT8 uSuccess;			//	0Îª³É¹¦£¬1ÎªÊ§°Ü
		//	ITEMNO itemNo;			//	³èÎïµÄID
		//	CHARID charID;			//	Íæ¼ÒÐÅÏ¢

		ITEM_SD_PET_SHOP_TO_HOUSING,
		//	CHARID charID;
		//	ITEMNO itemNo;		
		
		ITEM_DS_PET_SHOP_TO_HOUSING,
		//	ITEMNO  itemNo;			//	³èÎïµÄÎïÆ·±àºÅ
		//	CHARID	charID;			//	µÃµ½ÎïÆ·µÄÍæ¼ÒµÄID
		//	t_Pet_Shop_Info petShopInfo[MAX_SLOT];	//	³èÎïÉÌµêµÄÐÅÏ¢

		ITEM_SD_PET_SHOP_TO_HOUSING_ACT,
		//	USERID userID;
		//	CHARID charID;
		//	ITEMNO	itemNo;
		//	__int64 money;		//	Âô³öµÄÇ®
		//	__int64 moneyNow;	//	µ±Ç°ÓÐµÄ½ðÇ®
		//	t_Pet_Shop_Info_To_House InfoToHouse[MAX_SLOT];

		ITEM_DS_PET_SHOP_TO_HOUSING_ACT,
		//	UINT8 uSuccess;
		//	CHARID charID;
		//	ITEMNO itemNo;
		//	__int64 nGettedMoney;
		//	UINT8 uItemCount;
		//	DBPCITEM dbItems[];	//	µÃµ½µÄÎïÆ·

		ITEM_SD_PET_LEARN_SKILL,
		//	CHARID charID;
		//	ITEMNO	itemNo;
		//  int		nSkillID;
		//	int		nLevel;

		ITEM_DS_PET_LEARN_SKILL,
		//	UINT8 uSuccess;
		//	CHARID charID;
		//	ITEMNO	itemNo;
		//  int		nSkillID;
		//	int		nLevel;

		ITEM_SD_PET_DISCARD_SKILL,
		//	CHARID  charID;
		//	ITEMNO	itemNo;
		//  int		nSkillID;
		//	int		nLevel;

		ITEM_DS_PET_DISCARD_SKILL,
		//	UINT8 uSuccess;
		//	CHARID	charID;
		//	ITEMNO	itemNo;
		//  int		nSkillID;
		//	int		nLevel;

		ITEM_SD_PET_DEDUCT_SSP,
		// ITEMNO	itemNo;
		// int		nPoint;
		// CHARID   charID;
		//	BYTE    byUseForType;		//	1ÎªÉÌµêµÄ¿Ûµã 2Ê¹ÓÃ¼¼ÄÜµÄ¿Ûµã£¬3Îªº°»°µÄ¿Ûµã

		ITEM_DS_PET_DEDUCT_SSP,
		//	UINT8   uSuccess;
		//	ITEMNO  itemNo;
		//	int		nPoint;			//	µ±Ç°µÄsspµãÊý
		//	CHARID  charID;			//	ÓÃÀ´¸øÍæ¼Ò·¢ËÍÊý¾Ý°ü
		//	BYTE    byUseForType;	//	1ÎªÉÌµêµÄ¿Ûµã 2Ê¹ÓÃ¼¼ÄÜµÄ¿Ûµã£¬3Îªº°»°µÄ¿Ûµã

		ITEM_SD_PET_ADD_ADDSSP,
		//	ITEMNO itemNo;
		//	int	   nPoint;
		//	CHARID charID;
		ITEM_DS_PET_ADD_ADDSSP,
		//	UINT8 uSuccess;
		//	ITEMNO itemNo;
		//	int		nPoint;	 //	Ìí¼ÓµÄµãÊý
		//	CHARID  charID;

		ITEM_SD_PET_ADD_ADDSSP_TO_SSP,
		//	ITEMNO itemNO;
		//	CHARID charID;
		ITEM_DS_PET_ADD_ADDSSP_TO_SSP,
		//	UINT8 uSuccess;
		//	ITEMNO itemNO;
		//	int    nPoint;
		//	CHARID charID;
		
		ITEM_SD_PET_CHANGE_NAME,		//	³èÎï¸ÄÃû
		//	ITEMNO itemNo;
		//	char szPetName[LEN_NAME];

		ITEM_SD_PET_SET_LEVEL_EXP,		//	³èÎï¾­ÑéµÈ¼¶¸Ä±ä
		//	ITEMNO itemNo;
		//	int nLevel;
		//	int nExp;

		ITEM_SD_PET_SET_SP,
		//	ITEMNO itemNo;
		//	int nSp;
		ITEM_SD_DEL_PET_ALL_ITEM,
		//	ITEMNO itemNo;

		// }}} add by zjp 2008-11-03

	//////////////////////////////////////////////////////////////////////////
	//
	//	STORAGE
	// 
		PI_SS_STORAGE = PI_SS_LOGIC + 1100,

		// Ã¢°íÀÇ º¯°æµÈ µ· ÀúÀå(DB)
		STORAGE_SD_MONEY	= PI_SS_STORAGE,
		// USERID			UserID;			// UserÀÇ DBÅ°
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// UINT64			uiMoney;		// º¯°æÈÄ ¾Æ¹ÙÅ¸°¡ °¡Áö°í ÀÖ´Â ±Ý¾×
		// UINT64			uiStorageMoney;	// º¯°æÈÄ Ã¢°í¿¡ ÀúÀåµÈ ±Ý¾×

	//////////////////////////////////////////////////////////////////////////
	//
	// Trade
	//
		PI_SS_TRADE = PI_SS_LOGIC + 1400,

		// °Å·¡¿Ï·á(DB)
		TRADE_SD_ACCEPT		= PI_SS_TRADE,
		// USERID			ActUserID;		// Accept¸¦ ´©¸¥ UserÀÇ DBÅ°
		// CHARID			ActCharID;		// Accept¸¦ ´©¸¥ PCÀÇ DBÅ°
		// UINT64			uiActMoney;		// Accept¸¦ ´©¸¥ PCÀÇ Money(º¯°æÈÄ)
		// int				iActItemCnt;	// Accept¸¦ ´©¸¥ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stActDBPCItem;	// Accept¸¦ ´©¸¥ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stActDBPCItem;	// Accept¸¦ ´©¸¥ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stActDBPCItem;	// Accept¸¦ ´©¸¥ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// ...								// Accept¸¦ ´©¸¥ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö¸¸Å­
		// USERID			RcvUserID;		// »ó´ë¹æ UserÀÇ DBÅ°
		// CHARID			RcvCharID;		// »ó´ë¹æ PCÀÇ DBÅ°
		// UINT64			uiRcvMoney;		// »ó´ë¹æ PCÀÇ Money(º¯°æÈÄ)
		// int				iRcvItemCnt;	// »ó´ë¹æ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stRcvDBPCItem;	// »ó´ë¹æ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stRcvDBPCItem;	// »ó´ë¹æ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stRcvDBPCItem;	// »ó´ë¹æ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// ...								// »ó´ë¹æ PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö¸¸Å­

	//////////////////////////////////////////////////////////////////////////
	//
	// Mission 
	//
		PI_SS_MISSION = PI_SS_LOGIC + 1500,

		// ¹Ì¼Ç Ãß°¡(DB)
		MISSION_SD_INSERT	= PI_SS_MISSION,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// MISSION			stMission;		// ¹Ì¼ÇÁ¤º¸

		// ¹Ì¼Ç °ªº¯°æ(DB)
		MISSION_SD_UPDATE,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// MISSION			stMission;		// ¹Ì¼ÇÁ¤º¸

		// ¹Ì¼Ç »èÁ¦(DB)
		MISSION_SD_DELETE,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// MISSION			stMission;		// ¹Ì¼ÇÁ¤º¸

	//////////////////////////////////////////////////////////////////////////
	//
	// Quest 
	//
		PI_SS_QUEST = PI_SS_LOGIC + 1600,

		// Äù½ºÆ® ¼ö¶ô(To DB)
		QUEST_SD_ACCEPT		= PI_SS_QUEST,
		// INSTANCE_ID		InstanceID;		// PCÀÇ Å°
		// USERID			UserID;			// UserÀÇ DBÅ°
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// QUEST			stQuest;		// Äù½ºÆ® Á¤º¸
		// int				iItemCnt;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// ...								// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö¸¸Å­
		// UINT8			byAcceptType;	// Äù½ºÆ® ¼ö¶ô Å¸ÀÔ(1:NPC, 2:°øÀ¯, 4:¾ÆÀÌÅÛ, 8:ÀÌº¥Æ®)

		// Äù½ºÆ® ¼ö¶ô°á°ú(From DB)
		QUEST_DS_ACCEPT,
		// INSTANCE_ID		InstanceID;		// PCÀÇ Å°
		// UINT8			uiResult;		// ¼º°ø/½ÇÆÐ
		// QUEST			stQuest;		// Äù½ºÆ® Á¤º¸
		// int				iItemCnt;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// ...								// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö¸¸Å­
		// UINT8			byAcceptType;	// Äù½ºÆ® ¼ö¶ô Å¸ÀÔ(1:NPC, 2:°øÀ¯, 4:¾ÆÀÌÅÛ, 8:ÀÌº¥Æ®)

		// Äù½ºÆ® Æ÷±â(To DB)
		QUEST_SD_CANCEL,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// QUEST			stQuest;		// Äù½ºÆ® Á¤º¸

		// Äù½ºÆ® ¿Ï·á(To DB)
		QUEST_SD_FINISH,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// USERID			UID;				// UserÀÇ DBÅ°
		// CHARID			CharID;				// PCÀÇ DBÅ°
		// QUEST			stQuest;			// Äù½ºÆ® Á¤º¸
		// int				iDBPCDelItemCnt;	// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...									// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­
		// int				iRewardID;			// º¸»ó¾ÆÀÌµð(DBÀúÀåÈÄ PC¸Þ¸ð¸®»óÀÇ º¸»óÀ» À§ÇÑ Á¤º¸)
		// INT64			iExp;				// º¸»óÀÌ Æ÷ÇÔµÈ °æÇèÄ¡
		// INT64			iEly;				// º¸»óÀÌ Æ÷ÇÔµÈ µ·
		// int				iFame;				// º¸»óÀÌ Æ÷ÇÔµÈ ¸í¼ºÄ¡
		// int				iItemCnt;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...									// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­

		// Äù½ºÆ® ¿Ï·á°á°ú(From DB)
		QUEST_DS_FINISH,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// UINT8			uiResult;			// ¼º°ø/½ÇÆÐ
		// QUEST			stQuest;			// Äù½ºÆ® Á¤º¸
		// int				iDBPCDelItemCnt;	// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...									// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­
		// int				iRewardID;			// º¸»ó¾ÆÀÌµð(DBÀúÀåÈÄ PC¸Þ¸ð¸®»óÀÇ º¸»óÀ» À§ÇÑ Á¤º¸)
		// int				iItemCnt;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...									// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­

	//////////////////////////////////////////////////////////////////////////
	//
	//	Ä¿¹Â´ÏÆ¼ : Ä£±¸ ¸ñ·Ï, Â÷´Ü ¸ñ·Ï, ...
	//
		PI_SS_COMMUNITY = PI_SS_LOGIC + 1700,

		// Ä£±¸ ¸ñ·Ï 
		FRIEND_SD_GETLIST	= PI_SS_COMMUNITY,
		// CHARID			uiCharID;
		FRIEND_DS_GETLIST,
		// CHARID			uiCharID;

		// Ä£±¸ Ãß°¡
		FRIEND_SD_ADD,
		// CHARID			uiCharID;
		// UINT8			len;
		// TCHAR			szFriendName[];

		// Ä£±¸ »èÁ¦
		FRIEND_SD_DELETE,
		// CHARID			uiCharID;
		// UINT8			len;
		// TCHAR			szFriendName[];

		// Â÷´Ü ¸ñ·Ï
		BLOCK_SD_GETLIST,
		// CHARID			uiCharID;
		BLOCK_DS_GETLIST,
		// CHARID			uiCharID;

		// Â÷´Ü ¸ñ·Ï¿¡ Ãß°¡
		BLOCK_SD_ADD,
		// CHARID			uiCharID;
		// UINT8			len;
		// TCHAR			szCharName[];

		// Â÷´Ü ¸ñ·Ï¿¡¼­ »èÁ¦
		BLOCK_SD_DELETE,
		// CHARID			uiCharID;
		// UINT8			len;
		// TCHAR			szCharName[];


		FRIEND_DS_ADD,
		// RESULTCODE		resultCode;
		// CHARID			uiCharID;
		// FRIEND_INFO		friendInfo;

		BLOCK_DS_ADD,
		// RESULTCODE		resultCode;
		// CHARID			uiCharID;
		// UINT8			len;
		// TCHAR			szCharName[];

		// GS --> MS : Ä£±¸ ¸ñ·Ï »óÅÂ(Lv,SID,...) °»½Å ¿äÃ»
		FRIEND_GM_REFRESH_STATUS_REQ,
		// USERID		uiUserID;
		// CHARID		uiCharID;
		// UINT8		nFriendChars;
		// TCHAR		szFriendNames[][MAX_NAME];

		// GS <-- MS : Ä£±¸ ¸ñ·Ï »óÅÂ(Lv,SID,...) °»½Å ¿äÃ»¿¡ ´ëÇÑ ÀÀ´ä
		FRIEND_MG_REFRESH_STATUS_RES,
		// USERID		uiUserID;
		// CHARID		uiCharID;
		// UINT8		nFriendChars;
		// FRIEND_INFO	friendInfo[];

		// (´Ù¸¥ Ã¤³Î»óÀÇ) Ä£±¸/±Ó¼Ó¸» º¸³»±â
		GM_CHAT_MSG_ROUTE,
		// BROADCAST_SCOPE	scope;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT8		lenSender;
		// TCHAR		szSenderName[];			// ¼Û½ÅÀÚ
		// UINT8		flagDoReplyToSender;	// MS¿¡°Ô ¼Û½ÅÀÚ¿¡°Ô Reply°¡ ÇÊ¿äÇÔÀ» ¾Ë¸². 0(¹«½Ã), >0(reply to Sender)

		// if (SCOPE_WHISPER)
			// UINT8		lenReceiver;
			// TCHAR		szReceiverName[];	// ¼ö½ÅÀÚ
		// else // Ä£±¸
        	// UINT8		uReceiverCount;		// ¼ö½ÅÀÚ ¼ö
			// CHARID		uiCharIDs[];		// ¼ö½ÅÀÚ charID

		MG_CHAT_MSG_ROUTE,
		// GLOBAL_STRING_ID	itemID;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT8		lenSender;
		// TCHAR		szSenderName[];			// ¼Û½ÅÀÚ

		// if (SCOPE_WHISPER)
			// UINT8		lenReceiver;
			// TCHAR		szReceiverName[];	// ¼ö½ÅÀÚ
		// else // Ä£±¸
        	// UINT8		uReceiverCount;		// ¼ö½ÅÀÚ ¼ö
			// CHARID		uiCharIDs[];		// ¼ö½ÅÀÚ charID

		// ±Ó¼Ó¸»ÀÌ³ª Ä£±¸ Ã¤ÆÃÈÄ ÇØ´ç ¼Û½ÅÀÚ¿¡°Ô replyÇÏ±â À§ÇÑ ¿ëµµ·Î, MS --> CH --> Sender
		MG_CHAT_MSG_ROUTE_REPLY_TO_SENDER,
		// GLOBAL_STRING_ID	itemID;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT8		lenSender;
		// TCHAR		szSenderName[];			// ¼Û½ÅÀÚ

		// if (SCOPE_WHISPER)
			// UINT8		lenReceiver;
			// TCHAR		szReceiverName[];	// ¼ö½ÅÀÚ

		// GM --> MS : ±Ó¼Ó¸»ÀÇ Â÷´Ü °á°ú¸¦ ¼Û½ÅÀÚ¿¡°Ô reply ¿ëµµ·Î »ç¿ë
		GM_CHAT_MSG_ROUTE_REPLY_TO_SENDER,
		// GLOBAL_STRING_ID	itemID;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT8		lenSender;
		// TCHAR		szSenderName[];			// ¼Û½ÅÀÚ

		// if (SCOPE_WHISPER)
			// UINT8		lenReceiver;
			// TCHAR		szReceiverName[];	// ¼ö½ÅÀÚ

		MG_CHAT_MSG_ROUTE_CHANNEL,				// CashItem Chatting 
		// GLOBAL_STRING_ID	itemID;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT8		lenSender;
		// TCHAR		szSenderName[];			// ¼Û½ÅÀÚ
		// UINT16       iChannelID;,

		// Ä£±¸ ¿äÃ» (¿äÃ»ÀÚ)
		FRIEND_GM_ADD,

		// Ä£±¸ ¿äÃ» °á°ú (¿äÃ»ÀÚ)
		FRIEND_MG_ADD,

		// Ä£±¸ ¿äÃ» °á°ú (¼ö½ÅÀÚ)
		FRIEND_GM_ADD_RECV,

		// Ä£±¸ ¿äÃ» °á°ú (¼ö½ÅÀÚ)
		FRIEND_MG_ADD_RECV,

		// Ä£±¸ µ¿ÀÇ   
		FRIEND_GM_ACCEPT,

		// Ä£±¸ µ¿ÀÇ °á°ú
		FRIEND_MG_ACCEPT,

		// Ä£±¸ µ¿ÀÇ  
		//FRIEND_GM_ACCEPT_RECV,

		// Ä£±¸ µ¿ÀÇ °á°ú
		//FRIEND_MG_ACCEPT_RECV,

		GM_CHAT_MSG_ROUTE_MONEY,
		// BROADCAST_SCOPE	scope;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// ITEMID		useitemID;				//	Ê¹ÓÃµÄÎïÆ·µÄID
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT8		lenSender;
		// TCHAR		szSenderName[];			// ¼Û½ÅÀÚ

		//	if (SCOPE_WORLD)
			//   WORLDID
			//   SERVERID

		MG_CHAT_MSG_ROUTE_CHANNEL_MONEY,				// CashItem Chatting 
		// GLOBAL_STRING_ID	itemID;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// ITEMID		useitemID;				//	Ê¹ÓÃµÄÎïÆ·µÄID
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT8		lenSender;
		// TCHAR		szSenderName[];			// ¼Û½ÅÀÚ
		// UINT16       iChannelID;,

		GM_CHAT_MSG_PCINFO,
		// BROADCAST_SCOPE	scope;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// ITEMID		useitemID;				//	Ê¹ÓÃµÄÎïÆ·µÄID
		// CHARACTER_INFO2 pcinfo;				//  Íæ¼ÒÐÅÏ¢
		// UINT				uItemCount;			//	ÏÂÃæÁÐ³öµÄÎïÆ·µÄ×ÜÊý
		// FIGURE_ITEM      tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE] ; //Íæ¼ÒµÄAvatarÐÅÏ¢
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT16       ChannelID;				//	ÆµµÀID

		MG_CHAT_MSG_PCINFO,
		// GLOBAL_STRING_ID	itemID;				// GLOBAL_STRING.LDT »óÀÇ ¸Þ¼¼Áö¸¦ itemID °ª
		// BROADCAST_SCOPE	scope;				// ºê·ÎµåÄ³½ºÆÃ ¹üÀ§
		// UINT8		uiFontColor;			// ÆùÆ®»ö	: 0(default),1(Red),2(Orange),3(Yellow),4(white) : CHAT_COLOR.LDT::ItemID
		// UINT8		uiOptions;				// reserved for FontSize,FontType
		// ITEMID		useitemID;				//	Ê¹ÓÃµÄÎïÆ·µÄID
		// CHARACTER_INFO2 pcinfo;				//  Íæ¼ÒÐÅÏ¢
		// UINT				uItemCount;			//	ÏÂÃæÁÐ³öµÄÎïÆ·µÄ×ÜÊý
		// FIGURE_ITEM      tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE] ; //Íæ¼ÒµÄAvatarÐÅÏ¢
		// UINT8		len;
		// TCHAR		szMsg[];				// ¸Þ¼¼Áö
		// UINT16       ChannelID;				//	ÆµµÀID

		// {{{ add by zjp 2008-08-28
		GM_CASHSHOP_ASK_BUY,
		// UINT8				nPackageID;					// iPackageIDµÄÊýÁ¿
		// int					iPackageID[];				// CASH_SHOP.LDT::ItemID
		// UINT8				len;						// szMsg³¤¶È
		// TCHAR				szMsg[];					// ÏûÏ¢
		// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
		// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö

		MG_CASHSHOP_ASK_BUY,
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT8				nPackageID;					// iPackageIDµÄÊýÁ¿
		// int					iPackageID[];				// CASH_SHOP.LDT::ItemID
		// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
		// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö

		GM_CASHSHOP_ASK_BUY_RECV,
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT8				nPackageID;					// iPackageIDµÄÊýÁ¿
		// int					iPackageID[];				// CASH_SHOP.LDT::ItemID
		// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
		// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö

		MG_CASHSHOP_ASK_BUY_RECV,
		// UINT8				nPackageID;					// iPackageIDµÄÊýÁ¿
		// int					iPackageID;					// CASH_SHOP.LDT::ItemID
		// UINT8				len;						// szMsg³¤¶È
		// TCHAR				szMsg[];					// ÏûÏ¢
		// char					szActCharName[LEN_NAME+1];	// ÇëÇóÍæ¼ÒÃû×Ö
		// char					szRcvCharName[LEN_NAME+1];	// ½ÓÊÕÍæ¼ÒÃû×Ö
		// }}} add by zjp 2008-08-28
	//////////////////////////////////////////////////////////////////////////
	//
	//	SKILL
	//
		PI_SS_SKILL = PI_SS_LOGIC + 1800,

		// ½ºÅ³ È¹µæ °üÇÑ µðºñµ¿±âÈ­.
		SKILL_SD_ADD	= PI_SS_SKILL,

		// ½ºÅ³ ÃÊ±âÈ­ µðºñµ¿±âÈ­
		SKILL_SD_INIT,	

		// ½ºÅ³Æ÷ÀÎÆ® Ãß°¡È®ÀåÈ¹µæ
		SKILL_SD_EXTEND_POINT, 

		// ½ºÅ³¹è¿ì±â
		SKILL_SD_LEARN,

		// ¾ÆÀÌÅÛ Á¶ÇÕ ½ºÅ³ ÃÊ±âÈ­
		SKILL_SD_INIT_ITEMMIX,

		// ¼±ÅÃÀû ½ºÅ³ ÃÊ±âÈ­
		SKILL_SD_INIT_SELECTIVE,


	//////////////////////////////////////////////////////////////////////////
	//
	//	EFFECT
	//
		PI_SS_EFFECT = PI_SS_LOGIC + 1900,

		EFFECT_SD_SET		= PI_SS_EFFECT,
		EFFECT_SD_DEL,

	//////////////////////////////////////////////////////////////////////////
	//
	// Team
	//
		PI_SS_TEAM = PI_SS_LOGIC + 2000,

		// ÆÀÃÊ´ë. MS¿¡ ¼Û½Å
		TEAM_GM_REQUEST = PI_SS_TEAM,
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// UINT32			uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð(¿äÃ»ÀÚ°¡ ÆÀÀÌ ¾øÀ¸¸é 0)
		// INT32			iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð

		// ÆÀÃÊ´ë °á°ú. ¿¡·¯ÀÏ °æ¿ì¸¸ »ç¿ëµÊ.
		TEAM_MG_REQUEST,
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID	ErrorID;						// ¿¡·¯¾ÆÀÌµð

		// ÆÀÃÊ´ë. ´ë»óÀÚÀÇ Ã¤³Î¿¡ ¼Û½Å
		TEAM_MG_REQUEST_RECV,
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// INSTANCE_ID		RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í

		// ÆÀÃÊ´ë °á°ú. ¿¡·¯ÀÏ °æ¿ì¸¸ »ç¿ëµÊ.
		TEAM_GM_REQUEST_RECV,
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID	ErrorID;						// ¿¡·¯¾ÆÀÌµð

		// ÆÀÃÊ´ë ¼ö¶ô
		TEAM_GM_JOIN,
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// INT32			iRcvUserID;						// ´ë»óÀÚÀ¯ÀúDBÅ°
		// INT32			iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°
		// UINT16			wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð

		// ÆÀÃÊ´ë ¼ö¶ô °á°ú. ¿¡·¯ÀÏ °æ¿ì´Â ´ë»óÀÚ¿¡°Ô¸¸ ¼Û½Å. ¼º°øÀÌ¸é ÇØ´ç Ã¤³ÎÀÇ ¸â¹öµé¿¡°Ô ¼Û½Å(Ã¤³Î¸¶´Ù ÆÐÅ¶À» 1°³¸¸ ¹ÞÀ½)
		TEAM_MG_JOIN,
		// UINT16					wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char						szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// INSTANCE_ID				RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
		// UINT16					wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
		// char						szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID			ErrorID;						// ¿¡·¯¾ÆÀÌµð
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// UINT8					byLootingRule;					// ·çÆÃ·ê(0:Â÷·Ê´ë·Î,1:·£´ý,2:ÀÚÀ¯)
		// int						iCnt;							// ÆÀ¿ø¼ö
		// TEAM_MEMBER_FORSERVER	stMember;						// ¼­¹ö¿ëÆÀ¿øÁ¤º¸
		// ...														// ÆÀ¿ø¼ö¸¸Å­

		// ÆÀÅ»Åð
		TEAM_GM_SECEDE,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°

		// ÆÀÅ»Åð
		TEAM_MG_SECEDE,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°

		// °­Åð
		TEAM_GM_EXPEL,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°
		// INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

		// °­Åð
		TEAM_MG_EXPEL,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

		// ÆÀÀåº¯°æ
		TEAM_GM_CHANGECAPTAIN,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°
		// INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

		// ÆÀÀåº¯°æ
		TEAM_MG_CHANGECAPTAIN,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

		// ·çÆÃ·êº¯°æ
		TEAM_GM_CHANGELOOTINGRULE,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// INT32					iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°
		// UINT8					byLootingRule;					// »õ·çÆÃ·ê

		// ·çÆÃ·êº¯°æ
		TEAM_MG_CHANGELOOTINGRULE,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// UINT8					byLootingRule;					// »õ·çÆÃ·ê

		// ÆÀ¿øÁ¤º¸°»½Å(ÆÀ¿øÁ¤º¸°»½ÅÀ» MS°¡ °¨ÁöÇÏ¿© º¸³¿) Ã¤³ÎÀÌµ¿, Æ÷Å»½Ã(·¹º§¾÷,Ä³½¬¼¥ÀÎ½Ã¿¡´Â Ã¤³Î³»¿¡¸¸ ¾Ë·ÁÁÜ)
		TEAM_MG_UPDATEMEMBER,
		// UINT32					uiActTeamID;					// ¿äÃ»ÀÚÆÀ¾ÆÀÌµð
		// TEAM_MEMBER_FORSERVER	stMember;						// ¼­¹ö¿ëÆÀ¿øÁ¤º¸


	//////////////////////////////////////////////////////////////////////////
	//
	//	Event Box 
	//
		PI_SS_GIFT = PI_SS_LOGIC + 2100,

		// µðºñ¿¡¼­ gift Á¤º¸¸¦ ¾ò±â ¿äÃ».
		GIFT_SD_LIST	= PI_SS_GIFT,
		// TCHAR			szLogindID[MAX_LEN_ID];
		// UINT32			iCharID

		// µðºñ¿¡¼­ gift Á¤º¸¸¦ ¾ò±â ¿äÃ» °á°ú.
		GIFT_DS_LIST		,
		// UINT32			uiCharID;
		// RESULTCODE		iError;
		// int				iNum;
		// USER_GIFT		iGift[iNum];

		// gift ¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ ¾ò±â µðºñ ÀúÀå.
		GIFT_SD_GET,
		// INTANCE_ID		iCharID;		// CharÁ¤º¸
		// USERID			iUserID;		// UserÁ¤º¸
		// __int64			iGiftNO;
		// int				iGiftID;
		// int				iItemCount;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// __int64			iCurrMoney;		// µ·
	
		// gift ¿¡ ÀÇÇÑ ¾ÆÀÌÅÛ ¾ò±â µðºñ ÀúÀå °á°ú.
		GIFT_DS_GET,
		// INTANCE_ID		iCharID;		
		// __int64			iGiftNO;
		// int				iGiftID;
		// int				iItemCount;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// __int64			iCurrMoney;		// µ·

		// Gift Ãß°¡
		GIFT_SD_ADD,
		// INTANCE_ID		iCharID;		// Char Á¤º¸
		// TCHAR			szID[MAX_LEN_ID];
		// USER_GIFT		tUserGift;		// Gift Á¤º¸

	//////////////////////////////////////////////////////////////////////////
	//
	//	MailBox
	//
		PI_SS_MAILBOX = PI_SS_LOGIC + 2200,

		MAILBOX_SD_GETLIST	= PI_SS_MAILBOX,
		// CHARID					uiCharID;
		// TCHAR					szCharName[LEN_NAME+1];					// null included
		MAILBOX_DS_GETLIST,
		// GLOBAL_STRING_ID			iError;
		// CHARID					uiCharID;
		// UINT8					nMailCount;				// ¼ö½Å ¸ÞÀÏ °¹¼ö
		// MAIL_HEADER_ATTACHMENT_SS	mailHeaderInfo[];	// ¸ÞÀÏÇì´õ Á¤º¸
		// CONTAINER_ITEM				containerItem[];				

		MAILBOX_SD_SEND,
		// CHARID					uiCharID;
		// MAIL_INFO_SS				mailInfo;
		MAILBOX_DS_SEND,
		// GLOBAL_STRING_ID			iError;
		// CHARID					uiCharID;
		// UINT8					flagTrashItem;			// 0(NONE),1(Item¸¦ ÀÎº¥¿¡¼­ »èÁ¦ÇÒ °Í)
		// TRASH_ITEM				trashItem;
		// UINT64					uiRemainEly;			// ¸ÞÀÏ Àü¼ÛÈÄ ÀÜ¿© Ely·®
		// USERID					uiReceiverUserID;		// for NewMail_Alert
		// CHARID					uiReceiverCharID;		
		// MAIL_HEADER_ATTACHMENT_SS mailHeaderInfo;
		// DBPCItem					itemInfo;				// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// TCHAR					szReceiver[LEN_NAME+1];	

		MAILBOX_SD_DELETE,
		// CHARID					uiCharID;
		// UINT64					uiMailID;
		MAILBOX_DS_DELETE,
		// GLOBAL_STRING_ID			iError;
		// CHARID					uiCharID;
		// UINT64					uiMailID;

		MAILBOX_SD_GETBODY,
		// CHARID					uiCharID;
		// UINT64					uiMailID;
		MAILBOX_DS_GETBODY,
		// GLOBAL_STRING_ID			iError;
		// CHARID					uiCharID;
		// UINT64					uiMailID;
		// UINT8					uiMemoLen;
		// TCHAR					szMemo[];

		MAILBOX_SD_MOVEATTACHMENT,
		// CHARID					uiCharID;
		// UINT64					uiMailID;
		// DBPCItem					itemInfo;			// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸

		MAILBOX_DS_MOVEATTACHMENT,
		// GLOBAL_STRING_ID			iError;
		// CHARID					uiCharID;
		// UINT64					uiMailID;
		// UINT64					uiRemainEly;
		// DBPCItem					itemInfo;			// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// UINT8					uiMailDeleted;		// Memo ³»¿ëÀÌ ¾ø´Â °æ¿ì ÀÚµ¿ »èÁ¦µÊ

		// New Mail Notification
		GM_MAILBOX_NEWMAIL,
		// USERID						uiReceiverUserID;
		// CHARID						uiReceiverCharID;
		// MAIL_HEADER_ATTACHMENT_SS	mailHeaderInfo;		// ¸ÞÀÏÇì´õ Á¤º¸
		// CONTAINER_ITEM				containerItem;		// Ãß°¡ ¾ÆÀÌÅÛ Á¤º¸
		// UINT16						uiWorldID;
		MG_MAILBOX_NEWMAIL,
		// USERID						uiReceiverUserID;
		// CHARID						uiReceiverCharID;
		// MAIL_HEADER_ATTACHMENT_SS	mailHeaderInfo;		// ¸ÞÀÏÇì´õ Á¤º¸
		// CONTAINER_ITEM				containerItem;		// Ãß°¡ ¾ÆÀÌÅÛ Á¤º¸

		MAILBOX_SD_RECEIVER_CHECK,
		// CHARID					uiCharID;
		// MAIL_INFO_SS				mailInfo;
		// UINT8					iMaxMailList;

		MAILBOX_DS_RECEIVER_CHECK,
		// CHARID					uiCharID;
		// MAIL_INFO_SS				mailInfo;
	
	//////////////////////////////////////////////////////////////////////////
	//
	//	Cash Shop 
	//
		PI_SS_CASHSHOP = PI_SS_LOGIC + 2300,

		// CASHSHOP ±¸ÀÔ¿¡ ÀÇÇÑ µðºñ ÀúÀå.
		CASHSHOP_SD_BUY	= PI_SS_CASHSHOP,
		// INTANCE_ID		iCharID;		// CharÁ¤º¸
		// USERID			iUserID;		// UserÁ¤º¸
		// int				iItemCount;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// __int64			iCurrMoney;		// µ·

		// CASHSHOP ±¸ÀÔ¿¡ ÀÇÇÑ µðºñÀúÀå.
		CASHSHOP_DS_BUY,
		// INTANCE_ID		iCharID;		
		// __int64			iCASHSHOPNO;
		// int				iCASHSHOPID;
		// int				iItemCount;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem			stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// __int64			iCurrMoney;		// µ·

		// CASHSHOP ¿¡¼­ ¼±¹°±¸ÀÔ.
		CASHSHOP_SD_CHECK_PRESENT,
		// INTANCE_ID			iCharID;		// CharÁ¤º¸
		// USERID				iUserID;		// UserÁ¤º¸
		// TCHAR				TargetCharName[LEN_NAME];
		// int					iPackageID;				//CASH_SHOP.LDT::ItemID
		// int					iBuyOz;					// Çö±ÝÅõÀÚ°¡.
		// int					iBuyMileage;			// ¸¶ÀÏ¸®Áö ÅõÀÚ°¡.
		// int					iItemCount;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem				stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸

		// CASHSHOP ¿¡¼­ ¼±¹°±¸ÀÔ°á°ú.
		CASHSHOP_DS_CHECK_PRESENT,
		// UINT8				iResult;
		// CHARID				iCharID;						// º¸³»´Â »ç¶÷.
		// TCHAR				szTargetAccountID[MAX_LEN_ID];
		// TCHAR				TargetCharName[LEN_NAME];
		// int					iPackageID;						//CASH_SHOP.LDT::ItemID
		// int					iBuyOz;							// Çö±ÝÅõÀÚ°¡.
		// int					iBuyMileage;					// ¸¶ÀÏ¸®Áö ÅõÀÚ°¡.
		// TCHAR				szComment[MAX_MAIl_BODY_LEN];


		// CASHSHOP ¿¡¼­ ¼±¹°±¸ÀÔ.
		CASHSHOP_SD_BUY_PRESENT,
		// INTANCE_ID			iCharID;					// CharÁ¤º¸
		// USERID				iUserID;					// UserÁ¤º¸
		// TCHAR				szCharName[LEN_NAME];
		// TCHAR				TargetCharName[LEN_NAME];
		// int					iPackageID;					//CASH_SHOP.LDT::ItemID
		// int					iBuyOz;						// Çö±ÝÅõÀÚ°¡.
		// int					iBuyMileage;				// ¸¶ÀÏ¸®Áö ÅõÀÚ°¡.
		// int					iTotalItem;					// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem				stDBPCItem[iTotalItem];		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// int					iCashPrice[iTotalItem];
		// int					iMileagePrice[iTotalItem];
		// TCHAR				szSubject[iTotalItem][MAILBOX_MAX_SUBJECT_LEN];
		// TCHAR				szComment[MAX_MAIl_BODY_LEN];


		// CASHSHOP ¿¡¼­ ¼±¹°±¸ÀÔ°á°ú.
		CASHSHOP_DS_BUY_PRESENT,
		// UINT16				iResult;
		// INTANCE_ID			iCharID;		// º¸³»´Â »ç¶÷.
		// TCHAR				TargetCharName[LEN_NAME];
		// int					iPackageID;				//CASH_SHOP.LDT::ItemID
		// int					iBuyOz;					// Çö±ÝÅõÀÚ°¡.
		// int					iBuyMileage;			// ¸¶ÀÏ¸®Áö ÅõÀÚ°¡.
		// int					iItemCount;		// DBÀúÀå¿ë¾ÆÀÌÅÛ °³¼ö
		// DBPCItem				stDBPCItem;		// DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸

		// CASHSHOP ¿¡ ÆÈ±â¿¡ ÀÇÇÑ µðºñÀúÀå ¿äÃ».
		CASHSHOP_SD_SELL,
		// UINT32				uiCharID;
		// TCHAR				szAccountID[MAX_LEN_ID];
		// TCHAR				szCharName[LEN_NAME];
		// int					iRewardMileage;
		// DBPCItem				tDBPCItem;
		// TRASH_ITEM			tTrashItem;

		CASHSHOP_DS_SELL,
		// int					iResult;
		// UINT32				uiCharID;
		// TCHAR				szAccountID[MAX_LEN_ID];
		// TCHAR				szCharName[LEN_NAME];
		// int					iRewardMileage;
		// DBPCItem				tDBPCItem;
		// TRASH_ITEM			tTrashItem;


		// ÂòÃß°¡(DB)
		CASHSHOP_SD_WISH_ADD,
		// USERID				uiUserID;		// À¯Àú¾ÆÀÌµð
		// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð

		// Âò»èÁ¦(DB)
		CASHSHOP_SD_WISH_DEL,
		// USERID				uiUserID;		// À¯Àú¾ÆÀÌµð
		// int					iPackageID;		// ÆÐÅ°Áö¾ÆÀÌµð

		//---------------------------------------------------------------------------
		//	Server <- OSP
		//---------------------------------------------------------------------------

		// ÀÜ°í Á¤º¸
		CASHSHOP_OS_CASHINFO,
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iOz;
		// int					iMilage;

		// ±¸¸Å½Ã Â÷°¨ °á°ú
		CASHSHOP_OS_BUY,
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iRemainOz;				// ±¸¸ÅÈÄ, ÃÑ ÀÜ¿© ±Ý¾×
		// int					iRemainMilage;

		// È¯¸Å½Ã Áõ°¡ °á°ú
		CASHSHOP_OS_SELL,
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iRemainMilage;			// È¯¸ÅÈÄ ÃÑ ÀÜ¿© ¸¶ÀÏ¸®Áö

		// ÄíÆù »ç¿ë °á°ú
		CASHSHOP_OS_COUPON,
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// UINT8				uiType;					// 'M'ilage, 'I'tem
		// int					iRemainValue;			// ÀÜ°í
		// int					iAdditionalValue;		// Ãß°¡°ª
		// UINT32				uiGiftID;				// Gift.LDT»óÀÇ ItemID
		// int					iCount;


		// °Å·¡
		CASHSHOP_OS_TRADE,			//20080318 mijin
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iBillingType
		// int					iBillingKey
		// UINT32				uiPlayerID;
		// int					iRemainOz;
		// int					iRemainMile;
		// UINT32				uiRecvPlayerID;
		// int					iRecvRemainOz;
		// int					iRecvRemainMile;


		//°æ¸Åµî·Ï
		AUCTION_OS_REGISTER,			//20080318 mijin
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iBillingType
		// int					iBillingKey
		// UINT32				uiPlayerID;
		// int					iRemainOz;
		// int					iRemainMile;
		// UINT32				uiRecvPlayerID;
		// int					iRecvRemainOz;
		// int					iRecvRemainMile;

		//Ä³½¬(¸¶ÀÏ¸®Áö)·Î Áï½Ã±¸¸Å
		AUCTION_OS_CASH_BUY,			//20080318 mijin
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iBillingType
		// int					iBillingKey
		// UINT32				uiPlayerID;
		// int					iRemainOz;
		// int					iRemainMile;
		// UINT32				uiRecvPlayerID;
		// int					iRecvRemainOz;
		// int					iRecvRemainMile;

		//¾ÆÀÌÅÛ(°ÔÀÓ¸Ó´Ï)·Î Áï½Ã±¸¸Å
		AUCTION_OS_ELY_BUY,			
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iBillingType
		// int					iBillingKey
		// UINT32				uiPlayerID;
		// int					iRemainOz;
		// int					iRemainMile;
		// UINT32				uiRecvPlayerID;
		// int					iRecvRemainOz;
		// int					iRecvRemainMile;

		//°æ¸ÅÀÔÂû
		AUCTION_OS_TENDER,			//20080318 mijin
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iBillingType
		// int					iBillingKey
		// UINT32				uiPlayerID;
		// int					iRemainOz;
		// int					iRemainMile;
		// UINT32				uiRecvPlayerID;
		// int					iRecvRemainOz;
		// int					iRecvRemainMile;

		//°æ¸Å³«Âû
		AUCTION_OS_ACCEPT,			//20080318 mijin
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iBillingType
		// int					iBillingKey
		// UINT32				uiPlayerID;
		// int					iRemainOz;
		// int					iRemainMile;
		// UINT32				uiRecvPlayerID;
		// int					iRecvRemainOz;
		// int					iRecvRemainMile;

		//°æ¸ÅÃë¼Ò
		AUCTION_OS_CANCEL,			//20080318 mijin
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;
		// int					iBillingType
		// int					iBillingKey
		// UINT32				uiPlayerID;
		// int					iRemainOz;
		// int					iRemainMile;
		// UINT32				uiRecvPlayerID;
		// int					iRecvRemainOz;
		// int					iRecvRemainMile;



		// OSP ¿À·ù Ã³¸®
		CASHSHOP_OS_ERROR,
		// GLOBAL_STRING_ID		iErrorMsg;
		// UINT32				uiSequenceID;

		//---------------------------------------------------------------------------
		//	LOGIC <-> DYNAMIC THREAD
		//---------------------------------------------------------------------------

		// ¸®·Îµù ¼º°ø
		CASHSHOP_SS_RELOAD,
		// int					iResult ; // 0 ¼º°ø 1ÀÌ»ó ½ÇÆÐ

	//////////////////////////////////////////////////////////////////////////
	//
	//	Title
	//
		PI_SS_TITLE = PI_SS_LOGIC + 2400,

		// Å¸ÀÌÆ² Ãß°¡(DB)
		TITLE_SD_INSERT = PI_SS_TITLE,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// UINT32			uiTitleID;		// Å¸ÀÌÆ²¾ÆÀÌµð

	//////////////////////////////////////////////////////////////////////////
	//
	//	FreeMarket
	//
		PI_SS_FREEMARKET = PI_SS_LOGIC + 2500,

		// °³ÀÎ»óÁ¡¿¡¼­ ¹°°Ç »ç±â(DB)
		FREEMARKET_SD_BUY = PI_SS_FREEMARKET,
		// USERID			ActUserID;		// Buyer UserÀÇ DBÅ°
		// CHARID			ActCharID;		// Buyer PCÀÇ DBÅ°
		// UINT64			uiActMoney;		// Buyer PCÀÇ Money(º¯°æÈÄ)
		// DBPCItem			stActDBPCItem;	// Buyer PCÀÇ DBÀúÀå¿ë¾ÆÀÌÅÛ Á¤º¸
		// USERID			RcvUserID;		// Seller UserÀÇ DBÅ°
		// CHARID			RcvCharID;		// Seller PCÀÇ DBÅ°
		// UINT64			uiRcvMoney;		// Seller PCÀÇ Money(º¯°æÈÄ)

	//////////////////////////////////////////////////////////////////////////
	//
	// Festival ( °ÔÀÓ³»¿¡¼­ ÁøÇàµÇ´Â °¢Á¾ ÀÌº¥Æ®)
	//
		PI_SS_FESTIVAL = PI_SS_LOGIC + 2600,

		FESTIVAL_SD_LAST_LOGIN = PI_SS_FESTIVAL,

	//////////////////////////////////////////////////////////////////////////
	//
	//	WayPoint
	//
		PI_SS_WAYPOINT = PI_SS_LOGIC + 2700,

		// »õ ¿þÀÌÆ÷ÀÎÆ® ¹ß°ß(To DB)
		WAYPOINT_SD_FIND,
		// CHARID			CharID;			// PCÀÇ DBÅ°
		// int				arrWayPoint[];	// ¿þÀÌÆ÷ÀÎÆ®µ¥ÀÌÅÍ

		// ¼±ÅÃÇÑ ¿þÀÌÆ÷ÀÎÆ®·Î ÀÌµ¿(To DB)
		WAYPOINT_SD_MOVE,
		// USERID			UserID;				// UserÀÇ DBÅ°
		// CHARID			CharID;				// PCÀÇ DBÅ°
		// int				iDBPCDelItemCnt;	// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...									// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­

	//////////////////////////////////////////////////////////////////////////
	//
	//	Guild
	//
		PI_SS_GUILD = PI_SS_LOGIC + 2800,

		// ÀÏ¹Ý ±æµåÁ¤º¸
		GUILD_GM_GUILD_COMMON = PI_SS_GUILD,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
			
		// ÀÏ¹Ý ±æµåÁ¤º¸
		GUILD_MG_GUILD_COMMON,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// GUILD_COMMON		stGuildCommon;						// ÀÏ¹Ý ±æµåÁ¤º¸

		// ±æµå ¸â¹ö ¸®½ºÆ®
		GUILD_GM_MEMBERLIST,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
			
		// ±æµå ¸â¹ö ¸®½ºÆ®
		GUILD_MG_MEMBERLIST,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// INT32			iMemberCnt;							// ±æµå ¸â¹ö¼ö
		// GUILD_MEMBER		stGuildMember;						// ±æµå ¸â¹öÁ¤º¸
		// ...

		// ±æµå »ý¼ºÀ» À§ÇÑ ±æµå¸í ¿¹¾à(µ¿ÀÏÇÑ ±æµå¸íÀÌ ÀÖ´ÂÁö °Ë»ç)
		GUILD_GM_RESERVENAME,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GUILD			stGuild;							// Å¬¶óÀÌ¾ðÆ®°¡ º¸³½ ±æµåÁ¤º¸
			
		// ±æµå »ý¼ºÀ» À§ÇÑ ±æµå¸í ¿¹¾à(µ¿ÀÏÇÑ ±æµå¸íÀÌ ÀÖ´ÂÁö °Ë»ç)
		GUILD_MG_RESERVENAME,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// GUILD			stGuild;							// Å¬¶óÀÌ¾ðÆ®°¡ º¸³½ ±æµåÁ¤º¸

		// ±æµå »ý¼º(To DB)
		GUILD_SD_CREATE,
		// INSTANCE_ID		InstanceID;							// PCÀÇ Å°
		// CHARID			CharID;								// PCÀÇ DBÅ°
		// UINT8			byGrade;							// Á÷Ã¥
		// GUILD			stGuild;							// ±æµåÁ¤º¸
		// INT64			iRemainEly;							// ¼öÁ¤µÈ µ·
		// int				iDBPCDelItemCnt;					// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCDelItem;						// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...													// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­

		// ±æµå »ý¼º(From DB)
		GUILD_DS_CREATE,
		// INSTANCE_ID		InstanceID;							// PCÀÇ Å°
		// UINT8			byResult;							// ¼º°ø/½ÇÆÐ
		// UINT8			byGrade;							// Á÷Ã¥
		// GUILD			stGuild;							// ±æµåÁ¤º¸(iGNumÀ» Ã¤¿ö¼­ º¸³¿)
		// INT64			iRemainEly;							// ¼öÁ¤µÈ µ·
		// int				iDBPCDelItemCnt;					// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCDelItem;						// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...													// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­

		// ±æµå »ý¼º°á°ú(DB¿¡ ±æµå»ý¼ºÀÌ ¼º°ø/½ÇÆÐ ÇÏ¿´À¸¹Ç·Î ¿¹¾àÇÑ ±æµå¸í¿¡ µ¥ÀÌÅÍ¸¦ Ã¤¿ì´ø°¡ ¿¹¾àÀ» Ãë¼ÒÇÏ¶ó°í º¸³À´Ï´Ù.)
		GUILD_GM_CREATE,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GUILD			stGuild;							// ±æµåÁ¤º¸
		// UINT8			byResult;							// ¼º°ø/½ÇÆÐ
		// GUILD_MEMBER		stGuildMember;						// ±æµå¸¶½ºÅÍÀÇ ¸â¹öÁ¤º¸

		// ±æµå ÆÄ±«
		GUILD_GM_DESTROY,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
			
		// ±æµå ÆÄ±«
		GUILD_MG_DESTROY,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

		// ±æµå ½½·Î°Ç ¼öÁ¤
		GUILD_GM_UPDATE_SLOGAN,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
		// char				szGSlogan[GUILD_MAX_SLOGAN+1];		// ±æµå½½·Î°Ç
			
		// ±æµå ½½·Î°Ç ¼öÁ¤(¼º°ø½Ã ±æµå¿øµé¿¡°Ô ¼öÁ¤ÇÏ¿´´Ù°í ¾Ë·Á¾ßÇÔ)
		GUILD_MG_UPDATE_SLOGAN,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

		// ±æµåÃÊ´ë
		GUILD_GM_REQUEST,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
		// char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÀÌ¸§
			
		// ±æµåÃÊ´ë
		GUILD_MG_REQUEST,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// char				szRcvCharName[LEN_NAME+1];			// ´ë»óÀÚÀÌ¸§
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

		// ±æµåÂü¿©ÀÀ´ä
		GUILD_GM_JOIN,
		// INSTANCE_ID		RcvPCIID;							// ÀÀ´äÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
		// GUILD_MEMBER		stGuildMember;						// ÀÀ´äÀÚÀÇ ¸â¹öÁ¤º¸
			
		// ±æµåÂü¿©ÀÀ´ä
		GUILD_MG_JOIN, // ¼º°ø½Ã ¸ðµç ±æµå¿ø¿¡°Ô °¡ÀÔ¸Þ¼¼Áö¸¦ º¸³¿
		// INSTANCE_ID		RcvPCIID;							// ÀÀ´äÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// PCGUILD			stPCGuild;							// Ä³¸¯ÅÍ ±æµåÁ¤º¸

		// ±æµåÅ»Åð
		GUILD_GM_SECEDE,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
		// INT32			iActCharID;							// ¿äÃ»ÀÚÀÇ DBNum
			
		// ±æµåÅ»Åð
		GUILD_MG_SECEDE, // ±æµå¿øµé¿¡°Ô´Â MS¸¦ ÅëÇØ¼­ ¾Ë¸²
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

		// ±æµå°­Åð
		GUILD_GM_EXPEL,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
		// INT32			iActCharID;							// °­Åð¿äÃ»ÀÚÀÇ DBNum(±ÇÇÑ°Ë»çÇÊ¿äÇÔ)
		// INT32			iRcvCharID;							// °­Åð´ë»óÀÚÀÇ DBNum
			
		// ±æµå°­Åð
		GUILD_MG_EXPEL, // °­Åð¿äÃ»ÀÚ¿¡°Ô °­Åð¿äÃ»¿¡ ´ëÇÑ ÀÀ´ä
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
			
		// ±æµå°­Åð´çÇÔ
		GUILD_MG_EXPEL_ME, // °­Åð´ë»óÀÚ¿¡°Ô °­ÅðµÇ¾úÀ½À» Åëº¸
		// INT32			iRcvCharID;							// °­Åð´ë»óÀÚÀÇ DBNum. PCÀÇ ÀÎ½ºÅÏÆ®¾ÆÀÌµð¸¦ ¾ËÁö ¸øÇÏ¹Ç·Î CharID¸¦ »ç¿ëÇÔ.
	
		// Á÷Ã¥º¯°æ
		GUILD_GM_CHANGEGRADE,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
		// INT32			iActCharID;							// Á÷Ã¥º¯°æ¿äÃ»ÀÚÀÇ DBNum(±ÇÇÑ°Ë»çÇÊ¿äÇÔ)
		// INT32			iRcvCharID;							// Á÷Ã¥º¯°æ´ë»óÀÚÀÇ DBNum
		// UINT8			byGrade;							// º¯°æ Á÷Ã¥

		// Á÷Ã¥º¯°æ
		GUILD_MG_CHANGEGRADE, // Á÷Ã¥º¯°æ¿äÃ»ÀÚ¿¡°Ô Á÷Ã¥º¯°æ¿äÃ»¿¡ ´ëÇÑ ÀÀ´ä
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð(0ÀÌ¸é ¿¡·¯¾øÀ½)

		// Á÷Ã¥º¯°æ´çÇÔ
		GUILD_MG_CHANGEGRADE_ME, // Á÷Ã¥º¯°æ´ë»óÀÚ¿¡°Ô Á÷Ã¥º¯°æµÇ¾úÀ½À» Åëº¸
		// INT32			iRcvCharID;							// Á÷Ã¥º¯°æ´ë»óÀÚÀÇ DBNum. PCÀÇ ÀÎ½ºÅÏÆ®¾ÆÀÌµð¸¦ ¾ËÁö ¸øÇÏ¹Ç·Î CharID¸¦ »ç¿ëÇÔ.
		// UINT8			byGrade;							// º¯°æ Á÷Ã¥

		// ¸â¹öÁ¤º¸º¯°æ ¸Þ¼¼Áö
		GUILD_MG_MSG_MEMBER,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// UINT8			byMemberMsgType;					// ¸â¹ö¸Þ¼¼ÁöÅ¸ÀÔ(0:°¡ÀÔ, 1:Å»Åð, 2:°­Åð, 3:Á÷À§º¯µ¿, 4:·Î±×ÀÎ, 5:·Î±×¾Æ¿ô)
		// GUILD_MEMBER		stGuildMember;						// ¸â¹öÁ¤º¸
	
		// ±æµåÁ¤º¸º¯°æ ¸Þ¼¼Áö
		GUILD_MG_MSG_GUILD,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// UINT8			byGuildMsgType;						// ±æµå¸Þ¼¼ÁöÅ¸ÀÔ(0:½½·Î°Çº¯°æ, 1:·©Å©º¯°æ)
		// GUILD_COMMON		stGuildCommon;						// ÀÏ¹ÝÀûÀÎ ±æµåÁ¤º¸

		// ±æµå±ÇÇÑÀ§ÀÓ
		GUILD_GM_CHANGEMASTER,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iGNum;								// ±æµåDBNum
		// INT32			iActCharID;							// ±æµå¸¶½ºÅÍÄ³¸¯ÅÍDBÅ°
		// INT32			iRcvCharID;							// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°
			
		// ±æµå±ÇÇÑÀ§ÀÓ. ±æµå¸Þ¼¼Áö¸¦ ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.(¿¹Àü±æ¸¶ Å»ÅðMSG & »õ±æ¸¶ ±ÇÇÑÀ§ÀÓMSG)
		GUILD_MG_CHANGEMASTER,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// INT32			iRcvCharID;							// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°

		// ¹¦¸ñ½É±â. ¹¦¸ñ½É±â°¡ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù.
		GUILD_GM_CHECKPLANT,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// INT32			iGNum;								// ±æµåDBNum
		// UINT32			uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ
			
		// ¹¦¸ñ½É±â. ¹¦¸ñ½É±â°¡ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù.
		GUILD_MG_CHECKPLANT,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT32			uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ

		// ¹¦¸ñ½É±â(To DB)
		GUILD_SD_PLANT,
		// CHARID			CharID;								// PCÀÇ DBÅ°
		// INT32			iGNum;								// ±æµåDBNum
		// UINT32			uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
		// INT32			iRemainTime;						// ³²Àº½Ã°£
		// DBPCItem			stDBPCDelItem;						// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸

		// ¹¦¸ñ½É±â. °ÔÀÓ¼­¹ö¿¡¼­ µðºñÃ³¸®ÇÏ°í Åëº¸ÇÕ´Ï´Ù. ±æµå¸Þ¼¼Áö¸¦ ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.
		GUILD_GM_PLANT,
		// INT32			iGNum;								// ±æµåDBNum
		// UINT32			uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
		// INT32			iRemainTime;						// ³²Àº ½Ã°£

		// ¹¦¸ñ»Ì±â. DB¿¡¼­ ¹¦¸ñÁ¤º¸¸¦ ÃÊ±âÈ­ÇÕ´Ï´Ù. ±æµå¸Þ¼¼Áö¸¦ ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.
		GUILD_GM_GRUB,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// INT32			iGNum;								// ±æµåDBNum
			
		// ¹¦¸ñ»Ì±â. 
		GUILD_MG_GRUB,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT32			uiCropID;							// ÆÄ±«µÉ ¹¦¸ñ¾ÆÀÌµð
		// INT32			iEventID;							// ÀÎ´øÆ÷Å»ÀÌº¥Æ®¾ÆÀÌµð(¹¦¸ñÀÌ ¿ÏÀüÈ÷ ´Ù ÀÚ¶õ »óÅÂÀÏ¶§ Á¸ÀçÇÔ)
		// UINT8			byFullGrown;						// ¹¦¸ñÀÌ ´Ù ÀÚ¶ú´ÂÁö ¿©ºÎ

		// ºñ·á/ÃËÁøÁ¦ ÁÖ±â. ºñ·á/ÃËÁøÁ¦ ÁÖ±â°¡ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù.
		GUILD_GM_CHECKNOURISH,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// INT32			iGNum;								// ±æµåDBNum
		// UINT32			uiBoosterID;						// ºñ·á/ÃËÁøÁ¦¾ÆÀÌµð
		// UINT8			byBoosterType;						// ºñ·á/ÃËÁøÁ¦ Å¸ÀÔ(1:ºñ·á, 2:ÃËÁøÁ¦)
		// UINT32			uiBoosterTime;						// Àû¿ë½Ã°£
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ
			
		// ºñ·á/ÃËÁøÁ¦ ÁÖ±â. ºñ·á/ÃËÁøÁ¦ ÁÖ±â°¡ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù. MS¿¡¼­ º¸³½ ½Ã°£Á¤º¸·Î °Ë»ç¸¦ ÇÑÈÄ º¯°æµÈ Á¤º¸¸¦ Å¬¶óÀÌ¾ðÆ®¿¡ ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù..
		GUILD_MG_CHECKNOURISH,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT32			uiBoosterID;						// ºñ·á/ÃËÁøÁ¦¾ÆÀÌµð
		// UINT32			uiRemainTime;						// ÇöÀç½Ã°£°ú ºñ±³ÇÏ¿© °è»êµÈ ¼ºÀå¿Ï·á±îÁö ³²Àº½Ã°£(ÃÊ´ÜÀ§)
		// UINT32			uiNourishTime;						// ÇöÀç½Ã°£°ú ºñ±³ÇÏ¿© °è»êµÈ ºñ·á¸¦ ¸ÔÀ» ½Ã°£(ÃÊ´ÜÀ§)
		// UINT32			uiHastenSumTime;					// ÃËÁøÁ¦ ´©Àû½Ã°£
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ

		// ºñ·á/ÃËÁøÁ¦ ÁÖ±â(To DB). ÀÎ´ø¼­¹ö¿¡¼­´Â Ä³¸¯ÅÍÀÇ ¾ÆÀÌÅÛÁ¤º¸¸¸ »èÁ¦ÇÕ´Ï´Ù.
		GUILD_SD_NOURISH,
		// CHARID			CharID;								// PCÀÇ DBÅ°
		// DBPCItem			stDBPCDelItem;						// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸

		// ºñ·á/ÃËÁøÁ¦ ÁÖ±â. ¹¦¸ñÀÇ ½Ã°£Á¤º¸¸¦ DB¿¡ ÀúÀåÇÏ°í ¸Þ¸ð¸®¸¦ ¼öÁ¤ÇÕ´Ï´Ù.
		GUILD_GM_NOURISH,
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			byBoosterType;						// ºñ·á/ÃËÁøÁ¦ Å¸ÀÔ(1:ºñ·á, 2:ÃËÁøÁ¦)
		// UINT32			uiBoosterTime;						// Àû¿ë½Ã°£
			
		// ¹¦¸ñ¼ºÀå¿Ï·á. ±æµå¸Þ¼¼Áö¸¦ ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù. ÀÌº¥Æ®¸¦ »ý¼ºÇÕ´Ï´Ù.
		GUILD_MG_GROWTHCROP,
		// UINT32			uiIndunID;							// ÀÎ´ø¾ÆÀÌµð
		// INT32			iEventID;							// ¹¦¸ñ¼ºÀå¿Ï·á½Ã ÀÎ´øÆ÷Å»ÀÌº¥Æ®

		// ·©Å©¾÷. ·©Å©¾÷ÀÌ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù.
		GUILD_GM_CHECKRANKUP,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// INT32			iGNum;								// ±æµåDBNum
		// INT32			iRankUpPoint;						// ±æµå·©Å©¾÷À» À§ÇÑ ±æµåÆ÷ÀÎÆ®
		// UINT8			byNewGRank;							// New±æµå·©Å©
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ

		// ·©Å©¾÷. ·©Å©¾÷ÀÌ °¡´ÉÇÑÁö MS¿¡ ¹®ÀÇÇÕ´Ï´Ù.
		GUILD_MG_CHECKRANKUP,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiActIndunID;						// ¿äÃ»ÀÚÀÇ ÀÎ´ø¾ÆÀÌµð(ÀÎ´ø¾×¼Çºí·ÏÀ» ÇØÁ¦ÇÏ±â À§ÇØ¼­ ÇÊ¿äÇÔ)
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// UINT8			byNewGRank;							// New±æµå·©Å©
		// TRASH_ITEM		stConsumeItem;						// ¼Ò¸ðµÇ´Â¾ÆÀÌÅÛ

		// ·©Å©¾÷(To DB)
		GUILD_SD_RANKUP,
		// CHARID			CharID;								// PCÀÇ DBÅ°
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			byGRank;							// New±æµå·©Å©
		// INT64			iRemainEly;							// ¼öÁ¤µÈ µ·
		// DBPCItem			stDBPCDelItem;						// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸

		// ·©Å©¾÷. °ÔÀÓ¼­¹ö¿¡¼­ µðºñÃ³¸®ÇÏ°í Åëº¸ÇÕ´Ï´Ù.
		GUILD_GM_RANKUP,
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			byNewGRank;							// New±æµå·©Å©

		// ·©Å©¾÷. ·©Å©¾÷ ÆÐÅ¶À» ¸ðµç ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.
		GUILD_MG_RANKUP,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			byNewGRank;							// New±æµå·©Å©

		// ±æµåÆ÷ÀÎÆ® °»½Å¿äÃ»
		GUILD_GM_GPOINT,
		// INT32			iGNum;								// ±æµåDBNum
		// INT32			iCharID;							// Ä³¸¯ÅÍDBNum
		// INT32			iGPoint;							// ±æµåÆ÷ÀÎÆ®

		// ±æµåÆ÷ÀÎÆ® °»½Å(To DB)
		GUILD_SD_GPOINT,
		// CHARID			CharID;								// PCÀÇ DBÅ°
		// INT32			iGNum;								// ±æµåDBNum
		// INT32			iGPoint;							// ±æµåÆ÷ÀÎÆ®

		// ±æµå¸¶Å©º¯°æ(To DB)
		GUILD_SD_CHANGEMARK,
		// CHARID			CharID;								// PCÀÇ DBÅ°
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			arrGMark[3];						// ±æµå¸¶Å©
		// INT64			iRemainEly;							// ¼öÁ¤µÈ µ·
		// DBPCItem			stDBPCDelItem;						// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸

		// ±æµå¸¶Å©º¯°æ. °ÔÀÓ¼­¹ö¿¡¼­ µðºñÃ³¸®ÇÏ°í Åëº¸ÇÕ´Ï´Ù.
		GUILD_GM_CHANGEMARK,
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			arrGMark[3];						// ±æµå¸¶Å©

		// ±æµå¸¶Å©º¯°æ. ±æµå¸¶Å©º¯°æ ÆÐÅ¶À» ¸ðµç ±æµå¿øµé¿¡°Ô ºê·ÎµåÄ³½ºÆ®ÇÕ´Ï´Ù.
		GUILD_MG_CHANGEMARK,
		// INT32			iCharID;							// ¸Þ¼¼Áö¸¦ ¹ÞÀ» PCÀÇ DBNum
		// INT32			iGNum;								// ±æµåDBNum
		// UINT8			arrGMark[3];						// ±æµå¸¶Å©


	//////////////////////////////////////////////////////////////////////////
	//
	//	Indun
	//
		PI_SS_INDUN = PI_SS_LOGIC + 2900,

		// ÀÎ´ø ÀÔÀå ¿äÃ»
		INDUN_GM_IN = PI_SS_INDUN,
		// UINT16			wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
			
		// ÀÎ´ø¼­¹ö¿¡ ÀÎ´ø »ý¼º(ÀÔÀåÀÚ¿¹¾àÆ÷ÇÔ) ¶Ç´Â ÀÔÀåÀÚ¿¹¾à
		INDUN_MG_RESERVE,
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
		// UINT8			byIsCreate;							// ÀÎ´ø»ý¼º¿©ºÎ
		// UINT32			uiCropID;							// ¹¦¸ñ¾ÆÀÌµð
		// INT32			iEventID;							// ±æµåÀÎ´øÆ÷Å»ÀÌº¥Æ®¾ÆÀÌµð
		// UINT8			byIndunFinish;						// ±æµåÀÎ´øÁ¡·É¿©ºÎ(0:¹ÌÁ¡·É, 1:Á¡·É¿Ï·á)

		// ÀÎ´øÀÔÀåÀÚ ¿¹¾à °á°ú
		INDUN_GM_RESERVE,
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
			
		// ÀÎ´ø ÀÔÀå ¿äÃ» °á°ú
		INDUN_MG_IN,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// INDUNIN			stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸

		// ÀÎ´øÆÄ±«Åëº¸
		INDUN_GM_DESTROY,
		// UINT32			uiIndunID;							// ÀÎ´ø¾ÆÀÌµð

		// ÀÎ´ø ÃÊ±âÈ­ ¿äÃ»
		INDUN_GM_INIT,
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INT32			iActCharID;							// ¿äÃ»ÀÚÀÇ Ä³¸¯ÅÍ DBÅ°
		// UINT32			uiActTeamID;						// ¿äÃ»ÀÚÀÇ ÆÀ¾ÆÀÌµð
			
		// ÀÎ´ø ÃÊ±âÈ­ ¿äÃ». À¯Àú°¡ ¼ÒÀ¯ÇÏ°í ÀÖ´Â ¸ðµç ÀÎ´ø¿¡ ¿äÃ»ÇÕ´Ï´Ù.
		INDUN_MG_INIT_RECV,
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiIndunID;							// ÀÎ´ø¾ÆÀÌµð

		// ÀÎ´ø ÃÊ±âÈ­ ¿äÃ» °á°ú
		INDUN_GM_INIT_RECV,
		// UINT16			wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiIndunID;							// ÀÎ´ø¾ÆÀÌµð
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
			
		// ÀÎ´ø ÃÊ±âÈ­ ¿äÃ» °á°ú. ¼ÒÀ¯ÇÏ°í ÀÖ´Â ÀÎ´øÀÌ ¾øÀ¸¸é uiIndunLDTIDÀÌ 0ÀÔ´Ï´Ù.
		INDUN_MG_INIT,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32			uiIndunLDTID;						// ÀÎ´ø LDT ¾ÆÀÌµð
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð


	//////////////////////////////////////////////////////////////////////////
	//
	//	Lottery
	//
		PI_SS_LOTTERY = PI_SS_LOGIC + 3000,

		// »Ì±â
		LOTTERY_SD_CHOICE = PI_SS_LOTTERY,

		LOTTERY_DS_CHOICE ,

		//---------------------------------------------------------------------------
		//	LOGIC <-> DYNAMIC THREAD
		//---------------------------------------------------------------------------

		// ¸®·Îµù ¼º°ø
		LOTTERY_SS_MAKING,
		// int					iResult ; // 0 ¼º°ø 1ÀÌ»ó ½ÇÆÐ

	//////////////////////////////////////////////////////////////////////////
	//
	//	NPC
	//
		PI_SS_NPC = PI_SS_LOGIC + 3100,

		// »Ì±â
		NPC_SD_REWARD = PI_SS_NPC,

		NPC_DS_REWARD ,

	//////////////////////////////////////////////////////////////////////////
	//
	//	EVENTMISSION 
	//
		PI_SS_EVENTMISSION = PI_SS_LOGIC + 3200,

		// ÀÌº¥Æ®¹Ì¼Ç ¹ß°ß(To DB)
		EVENTMISSION_SD_RAISE,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// USERID			UserID;				// UserÀÇ DBÅ°
		// CHARID			CharID;				// PCÀÇ DBÅ°
		// int				iMissionID;			// ÀÌº¥Æ®¹Ì¼Ç¾ÆÀÌµð
		// UINT8			iMissionType;		// ÀÌº¥Æ®¹Ì¼ÇÅ¸ÀÔ
		// int				iMissionFlag;		// ÀÌº¥Æ®¹Ì¼ÇÇÃ·¡±×
		// int				arrMissionFlag[];	// ÀÌº¥Æ®¹Ì¼Çµ¥ÀÌÅÍ
		// int				iItemCnt;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...									// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­

		// ÀÌº¥Æ®¹Ì¼Ç ¹ß°ß °á°ú(From DB)
		EVENTMISSION_DS_RAISE,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// UINT8			uiResult;			// ¼º°ø/½ÇÆÐ
		// int				iMissionID;			// ÀÌº¥Æ®¹Ì¼Ç¾ÆÀÌµð
		// UINT8			iMissionType;		// ÀÌº¥Æ®¹Ì¼ÇÅ¸ÀÔ
		// int				iMissionFlag;		// ÀÌº¥Æ®¹Ì¼ÇÇÃ·¡±×
		// int				iItemCnt;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// DBPCItem			stDBPCItem;			// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸
		// ...									// º¸»ó¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö¸¸Å­

	//////////////////////////////////////////////////////////////////////////
	//
	//	Gamble
	//
		PI_SS_GAMBLE = PI_SS_LOGIC + 3300,

		// »Ì±â
		GAMBLE_SD_REQ = PI_SS_GAMBLE,

		GAMBLE_DS_REQ ,


	//////////////////////////////////////////////////////////////////////////
	//
	//	PVP
	//
		PI_SS_PVP = PI_SS_LOGIC + 3400,

		// PVP µî·Ï
		PVP_GM_REGIST = PI_SS_PVP,
		// PVPWAIT			stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
		// UINT8			byPVPType;							// (1:FDEATH, 2:FTIME, 3:PDEATH, 4:PTIME, 5:GDEATH, 6:GTIME)
		// UINT32			uiPVPScale;							// ¸îÀÎ¿ëÀÎÁö. (1:2ÀÎ¿ë, 2:4ÀÎ¿ë, 4:6ÀÎ¿ë, 8:8ÀÎ¿ë)

		// PVP µî·Ï °á°ú
		PVP_MG_REGIST,
		// PVPWAIT			stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

		// PVP µî·Ï Ãë¼Ò
		PVP_GM_CANCEL,
		// PVPWAIT			stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸

		// PVP µî·Ï Ãë¼Ò °á°ú
		PVP_MG_CANCEL,
		// PVPWAIT			stActPVPWait;						// ¿äÃ»ÀÚÀÇ PVP´ë±âÀÚÁ¤º¸
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð

		// PVP¼­¹ö¿¡ ÀÎ´ø »ý¼º / ´ë±âÀÚ ÀÔÀå ¿¹¾à(¸ÅÄªÀÌ µÇ¾î¼­ PVPÀÎ´øÀ» »ý¼º)
		PVP_MG_RESERVE,
		// PVPIN			stPVPIn;							// PVPÀÔÀåÁ¤º¸
		// INT32			iMemberCnt;							// ´ë±âÀÚ ¼ö
		// PVPWAIT			stPVPWait;							// PVP´ë±âÀÚÁ¤º¸
		// ...

		// PVP¼­¹ö¿¡ ÀÎ´ø »ý¼º / ´ë±âÀÚ ÀÔÀå ¿¹¾à °á°ú
		PVP_GM_RESERVE,
		// PVPIN			stPVPIn;							// PVPÀÔÀåÁ¤º¸
		// INT32			iMemberCnt;							// ´ë±âÀÚ ¼ö
		// PVPWAIT			stPVPWait;							// PVP´ë±âÀÚÁ¤º¸
		// ...
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
			
		// ¸ÅÄª¿Ï·á / PVP¹æ »ý¼ºÈÄ ´ë±âÀÚµé¿¡°Ô ÀÎ´ø ÀÔÀå ¿äÃ»
		PVP_MG_IN,
		// INSTANCE_ID		ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID	ErrorID;							// ¿¡·¯¾ÆÀÌµð
		// PVPIN			stPVPIn;							// PVPÀÔÀåÁ¤º¸

		// PVP¹æÆÄ±«Åëº¸
		PVP_GM_DESTROY,
		// UINT32			uiIndunID;							// PVP¹æ ÀÎ½ºÅÏÆ® ¾ÆÀÌµð

		// PVP°á°ú ÀúÀå(DB)
		PVP_SD_FINISH,
		// CHARID			CharID;								// PCÀÇ DBÅ°
		// PVP_STATUS		stPVPStatus;						// PCÀÇ PVPÁ¤º¸


		//////////////////////////////////////////////////////////////////////////
		//
		//	Chat Room
		//
		PI_SS_CHATROOM = PI_SS_LOGIC + 3500,

		// ´ëÈ­¹æ »ý¼º ¿äÃ»
		CHATROOM_GM_CREATE = PI_SS_CHATROOM,
		// UINT16				wWorldID							// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16				wServerID							// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN				stIndunIn;							// ÀÎ´ø ÀÔÀå Á¤º¸
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
		// UINT8				iAdvert;							// ±¤°í ¿©ºÎ (0, 1)
		// if(1 == iAdvert)
			// TRASH_ITEM		stConsumeItem;						// ±¤°í »ç¿ë½Ã ¼ÒºñµÇ´Â ¾ÆÀÌÅÛ
			// UINT8			iAdvertLen;							// ±¤°í ¸Þ¼¼ÁöÀÇ ±æÀÌ
			// TCHAR			szAdvert[iAdvertLen]				// ±¤°í ¸Þ¼¼Áö

		// ´ëÈ­¹æ ÀÔÀå ¿äÃ»
		CHATROOM_GM_JOIN,
		// UINT16				wWorldID							// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16				wServerID							// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN				stIndunIn;							// ÀÎ´ø ÀÔÀå Á¤º¸
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// ÀÎ´ø¼­¹ö¿¡ ´ëÈ­¹æ »ý¼º(ÀÔÀåÀÚ¿¹¾àÆ÷ÇÔ) ¶Ç´Â ÀÔÀåÀÚ¿¹¾à
		CHATROOM_MG_RESERVE,
		// UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
		// UINT8				byIsCreate;							// ´ëÈ­¹æ ÀÔÀå¿¡ µû¸¥ ÀÎ´ø »ý¼º ¿©ºÎ
		// CHATROOM_INFO		stChatRoom_Info;					// ´ëÈ­¹æ Á¤º¸
		// if(1 == iAdvert)
			// TRASH_ITEM		stConsumeItem;						// ±¤°í »ç¿ë½Ã ¼ÒºñµÇ´Â ¾ÆÀÌÅÛ
			// UINT8			iAdvertLen;							// ±¤°í ¸Þ¼¼ÁöÀÇ ±æÀÌ
			// TCHAR			szAdvert[iAdvertLen]				// ±¤°í ¸Þ¼¼Áö

		// ´ëÈ­¹æ ÀÔÀåÀÚ ¿¹¾à °á°ú
		CHATROOM_GM_RESERVE,
		// UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT8				byIsCreate;							// ´ëÈ­¹æ ÀÔÀå¿¡ µû¸¥ ÀÎ´ø »ý¼º ¿©ºÎ
		// INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀåÁ¤º¸
		// GLOBAL_STRING_ID 	ErrorID;
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// ´ëÈ­¹æ »ý¼º °á°ú
		CHATROOM_MG_CREATE,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID		ErrorID;
		// if(0 == ErrorID)
			// UINT8				byIsCreate;							// ´ëÈ­¹æ ÀÔÀå¿¡ µû¸¥ ÀÎ´ø »ý¼º ¿©ºÎ
			// INDUNIN				stIndunIn;							// ÀÎ´ø ÀÔÀå Á¤º¸
			// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
			// UINT8				iAdvert;							// ±¤°í ¿©ºÎ (0, 1)
			// if(1 == iAdvert)
				// TRASH_ITEM		stConsumeItem;						// ±¤°í »ç¿ë½Ã ¼ÒºñµÇ´Â ¾ÆÀÌÅÛ
				// UINT8			iAdvertLen;							// ±¤°í ¸Þ¼¼ÁöÀÇ ±æÀÌ
				// TCHAR			szAdvert[iAdvertLen]				// ±¤°í ¸Þ¼¼Áö

		// ´ëÈ­¹æ ÀÔÀå °á°ú
		CHATROOM_MG_JOIN,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID		ErrorID;
		// if(0 == ErrorID)
			// UINT8				byIsCreate;							// ´ëÈ­¹æ ÀÔÀå¿¡ µû¸¥ ÀÎ´ø »ý¼º ¿©ºÎ
			// INDUNIN				stIndunIn;							// ÀÎ´ø ÀÔÀå Á¤º¸
			// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// ´ëÈ­»ó´ë Á¤º¸ ¿äÃ». (¿äÃ»ÀÚÀÇ GS -> MS)
		CHATROOM_GM_OTHERPC_INFO_REQ,
		// UINT16				wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// TCHAR				szTargetName[LEN_NAME+1];			// ´ë»óÀÇ ÀÌ¸§

		// ´ëÈ­»ó´ë Á¤º¸ ¿äÃ». (MS -> ´ë»óÀÚÀÇ GS)
		CHATROOM_MG_OTHERPC_INFO_REQ,
		// UINT16				wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// TCHAR				szTargetName[LEN_NAME+1];			// ´ë»óÀÇ ÀÌ¸§

		// ´ëÈ­»ó´ë Á¤º¸ °á°ú. (´ë»óÀÚÀÇ GS -> MS)
		CHATROOM_GM_OTHERPC_INFO_ANS,
		// GLOBAL_STRING_ID		ErrorID;
		// UINT16				wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// if(0 == ErrorID)
			// GU_ID				TargetID;
			// CHARACTER_INFO2		charInfo2;
			// UINT16				iTotalSize;
			// FIGURE_ITEM			stFigureItemList[iTotalSize];
			// PCSTATUS_STYLE		stStyle;

		// ´ëÈ­»ó´ë Á¤º¸ °á°ú. (MS -> ¿äÃ»ÀÚÀÇ GS)
		CHATROOM_MG_OTHERPC_INFO_ANS,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID		ErrorID;
		// if(0 == ErrorID)
			// GU_ID				TargetID;
			// CHARACTER_INFO2		charInfo2;
			// UINT16				iTotalSize;
			// FIGURE_ITEM			stFigureItemList[iTotalSize];
			// PCSTATUS_STYLE		stStyle;

		// ´ëÈ­ ÃÊ´ë ¿äÃ». (¿äÃ»ÀÚÀÇ GS -> MS)
		CHATROOM_GM_INVITE_REQ,
		// UINT16				wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// TCHAR				szActorName[LEN_NAME+1];			// ÃÊ´ë ¿äÃ»ÀÚÀÇ ÀÌ¸§
		// TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§
		// CHATROOM_INFO		stChatRoomInfo;						// ÃÊ´ëÇÏ´Â ´ëÈ­¹æÀÇ Á¤º¸.(¾øÀ»¶© »ý¼ºµÉ ¹æÀÇ Default Á¤º¸.)

		// ´ëÈ­ ÃÊ´ë ¿äÃ». (MS -> ´ë»óÀÚÀÇ GS)
		CHATROOM_MG_INVITE_REQ,
		// UINT16				wActPCWorldID;						// ¿äÃ»ÀÚÀÇ ¿ùµå¾ÆÀÌµð
		// UINT16				wActPCServerID;						// ¿äÃ»ÀÚÀÇ ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// TCHAR				szActorName[LEN_NAME+1];			// ÃÊ´ë ¿äÃ»ÀÚÀÇ ÀÌ¸§
		// TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§
		// CHATROOM_INFO		stChatRoomInfo;						// ÃÊ´ëÇÏ´Â ´ëÈ­¹æÀÇ Á¤º¸.(¾øÀ»¶© »ý¼ºµÉ ¹æÀÇ Default Á¤º¸.)

		// ´ëÈ­ ÃÊ´ë ¼ö¶ô ÈÄ ¿äÃ»ÀÚÀÇ ¹æÁ¤º¸ ¿äÃ». (MS -> ¿äÃ»ÀÚÀÇ IDS)
		CHATROOM_MG_INVITE_CHECK,
		// UINT16				wWorldID;							// ¿ùµå¾ÆÀÌµð
		// UINT16				wServerID;							// ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			PCIID = 0;							// InstanceID
		// TCHAR				szActorName[LEN_NAME+1];			// ÃÊ´ë ¿äÃ»ÀÚÀÇ ÀÌ¸§
		// UINT8				iAllowed;
		// TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§

		CHATROOM_GM_INVITE_CHECK,
		// UINT16				wWorldID;							// ¿ùµå¾ÆÀÌµð
		// UINT16				wServerID;							// ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			PCIID = 0;							// InstanceID
		// TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§
		// TCHAR				szActorName[LEN_NAME+1];			// ÃÊ´ë ¿äÃ»ÀÚÀÇ ÀÌ¸§
		// GLOBAL_STRING_ID		ErrorID;
		// if(ErrorID == 0)
			// CHATROOM_INFO		stChatRoomInfo;

		// ´ëÈ­ ÃÊ´ë °á°ú. (´ë»óÀÚÀÇ GS -> MS)
		CHATROOM_GM_INVITE_ANS,
		// UINT16				wWorldID;							// ¿ùµå¾ÆÀÌµð
		// UINT16				wServerID;							// ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID			PCIID;								// InstanceID
		// TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§
		// UINT8				iAllowed;
		// TCHAR				szActorName[LEN_NAME+1];			// ÃÊ´ë ¿äÃ»ÀÚÀÇ ÀÌ¸§
		// CHATROOM_INFO		stChatRoomInfo;

		// ´ëÈ­ ÃÊ´ë °á°ú. (MS -> ¿äÃ»ÀÚÀÇ GS)
		CHATROOM_MG_INVITE_ANS,
		// INSTANCE_ID			PCIID;								// InstanceID
		// TCHAR				szTargetName[LEN_NAME+1];			// ÃÊ´ë ´ë»óÀÇ ÀÌ¸§
		// GLOBAL_STRING_ID		ErrorID;

		PI_SS_CHATROOM_MANAGER = PI_SS_LOGIC + 3550,

		// ´ëÈ­¹æ »ý¼º °á°ú ÅëÁö.
		//CHATROOM_GR_CREATE = PI_SS_CHATROOM_MANAGER,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN				stIndunIn;							// ÀÎ´ø ÀÔÀå Á¤º¸
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
		// UINT8				iAdvert;							// ±¤°í ¿©ºÎ (0, 1)
		// if(1 == iAdvert)
			// TRASH_ITEM		stConsumeItem;						// ±¤°í »ç¿ë½Ã ¼ÒºñµÇ´Â ¾ÆÀÌÅÛ
			// UINT8			iAdvertLen;							// ±¤°í ¸Þ¼¼ÁöÀÇ ±æÀÌ
			// TCHAR			szAdvert[iAdvertLen]				// ±¤°í ¸Þ¼¼Áö

		// ´ëÈ­¹æ »ý¼º °á°ú ÅëÁö È®ÀÎ.
		//CHATROOM_RG_CREATE,
		// GLOBAL_STRING_ID		ErrorID;
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// INDUNIN				stIndunIn;							// ÀÎ´ø ÀÔÀå Á¤º¸
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
		// UINT8				iAdvert;							// ±¤°í ¿©ºÎ (0, 1)
		// if(1 == iAdvert)
			// TRASH_ITEM		stConsumeItem;						// ±¤°í »ç¿ë½Ã ¼ÒºñµÇ´Â ¾ÆÀÌÅÛ
			// UINT8			iAdvertLen;							// ±¤°í ¸Þ¼¼ÁöÀÇ ±æÀÌ
			// TCHAR			szAdvert[iAdvertLen]				// ±¤°í ¸Þ¼¼Áö

		// ´ëÈ­¹æ »ý¼º ¹× ÀÔÀå °á°ú Àü¼Û.
		CHATROOM_GR_RESULT,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT8				byIsCreate;							// ´ëÈ­¹æ ÀÔÀå¿¡ µû¸¥ ÀÎ´ø »ý¼º ¿©ºÎ
		// ROOM_MEMBER			stRoomMember;						// ´ëÈ­¹æ »ý¼º ¶Ç´Â ÀÔÀå ÀÚÀÇ Á¤º¸
		// INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀå Á¤º¸
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
		// UINT8				iAdvert;							// ±¤°í ¿©ºÎ (0, 1)
		// if(1 == iAdvert)
			// TRASH_ITEM		stConsumeItem;						// ±¤°í »ç¿ë½Ã ¼ÒºñµÇ´Â ¾ÆÀÌÅÛ
			// UINT8			iAdvertLen;							// ±¤°í ¸Þ¼¼ÁöÀÇ ±æÀÌ
			// TCHAR			szAdvert[iAdvertLen]				// ±¤°í ¸Þ¼¼Áö

		// ´ëÈ­¹æ »ý¼º ¹× ÀÔÀå °á°ú Àü¼Û È®ÀÎ.
		CHATROOM_RG_RESULT,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID		ErrorID;
		// UINT8				byIsCreate;							// ´ëÈ­¹æ ÀÔÀå¿¡ µû¸¥ ÀÎ´ø »ý¼º ¿©ºÎ
		// if(0 == ErrorID)
			// INDUNIN				stIndunIn;							// ÀÎ´øÀÔÀå Á¤º¸
			// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
			// UINT32				iNowNum;							// ´ëÈ­¹æ ÇöÀç ÀÎ¿ø¼ö
			// UINT8				iAdvert;							// ±¤°í ¿©ºÎ (0, 1)
			// if(1 == iAdvert)
				// TRASH_ITEM		stConsumeItem;						// ±¤°í »ç¿ë½Ã ¼ÒºñµÇ´Â ¾ÆÀÌÅÛ
				// UINT8			iAdvertLen;							// ±¤°í ¸Þ¼¼ÁöÀÇ ±æÀÌ
				// TCHAR			szAdvert[iAdvertLen]				// ±¤°í ¸Þ¼¼Áö
			

		// ´ëÈ­¹æ ÀÔÀå Àü ¹æÁ¤º¸ È®ÀÎ.
		CHATROOM_GR_ROOMINFO_CHECK,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32				uiRoomNo;							// ´ëÈ­¹æ ¹øÈ£.

		// ´ëÈ­¹æ ÀÔÀå Àü ¹æÁ¤º¸ °á°ú.
		CHATROOM_RG_ROOMINFO_CHECK,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32				uiRoomNo;							// ´ëÈ­¹æ ¹øÈ£.
		// GLOBAL_STRING_ID		ErrorID;
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// ´ëÈ­¹æ ¹æ Á¤º¸ °»½Å.
		CHATROOM_GR_ROOMINFO_UPDATE,

		// ³» Á¤º¸ °Ë»ö Çã¿ë Ã¼Å© PC Á¤º¸ Àü¼Û.
		CHATROOM_GR_PCINOUT,
		// UINT32				uiCharID;							// Ä³¸¯ÅÍ DB Key
		// UINT8				uiInOut;							// 1: °Ë»ö Çã¿ë, 0: °Ë»ö °ÅºÎ
		// CHARACTER_BASICINFO	stCharacter_BasicInfo;

		// ´ëÈ­¹æ ¼öÁ¤ ¿äÃ»
		CHATROOM_GR_MODIFY,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32				uiPCCharID;							// ¹æÀåÀÇ Ä³¸¯ÅÍ DB Key.
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// ´ëÈ­¹æ ¼öÁ¤ °á°ú
		CHATROOM_RG_MODIFY,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID		ErrorID;
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// ´ëÈ­¹æ ÅðÀå ¿äÃ»
		//CHATROOM_GR_OUT,
		// UINT32				uiCharID;							// ¿äÃ»ÀÚÀÇ Ä³¸¯ÅÍ DB Key.
		// UINT32				uiRoomID;							// ´ëÈ­¹æ ID
		// UINT32				uiCategory;							// ´ëÈ­¹æ Ä«Å×°í¸®
		// UINT32				uiNewMaster;						// ¹æÀåÀÌ ³ª°£°æ¿ì »õ·Î¿î ¹æÀåÀÇ Ä³¸¯ÅÍ DB Key.

		// ´ëÈ­¹æ ÅðÀå °á°ú
		//CHATROOM_RG_OUT,
		// UINT32				uiCharID;							// ¿äÃ»ÀÚÀÇ Ä³¸¯ÅÍ DB Key.
		// GLOBAL_STRING_ID		ErrorID;
		// UINT32				uiRoomID;							// ´ëÈ­¹æ ID
		// UINT32				uiNowNum;							// ´ëÈ­¹æ ÇöÀçÀÎ¿ø ¼ö
		// UINT32				uiNewMasterID;						// »õ·Î¿î ¹æÀåÀÇ Ä³¸¯ÅÍ DB Key.
		// UINT8				iOtherChatRoom;						// ¹æ ÅðÀåÀ¸·Î °ÔÀÓ¼­¹ö·Î °¡°Ô µÉ°æ¿ì¿Í ´Ù¸¥ ´ëÈ­¹æÀ¸·Î °¡°Ô µÉ °æ¿ì¸¦ À§ÇÑ ÇÃ·¡±×

		// ´ëÈ­¹æ ³»ÀÇ ÀÌ»óÇü Á¤º¸ DB ÀúÀå.
		CHATROOM_SD_SET_PCSTYLE,
		// CHARID				CharID;								// PCÀÇ DBÅ°
		// PCSTATUS_STYLE		stStyle;							// ÀúÀåÇÒ ½ºÅ¸ÀÏ Á¤º¸

		// ´ëÈ­¹æ ³»ÀÇ ÀÌ»óÇü Á¤º¸ DB ·Îµå ¿äÃ».
		CHATROOM_SD_GET_PCSTYLE,
		// CHARID				CharID;								// PCÀÇ DBÅ°

		// º¯°æµÈ ½ºÅ¸ÀÏ Á¤º¸ Àü¼Û.
		CHATROOM_GR_PCINFO_MODIFY,
		// UINT32				uiCharID;							// PCÀÇ DBÅ°
		// CHARACTER_BASICINFO stCharacter_BasicInfo;				// º¯°æµÉ ½ºÅ¸ÀÏ Á¤º¸

		// ÇØ´ç ¼­¹ö¿¡°Ô µî·ÏÇÒ °ÍÀ» ¿äÃ»
		RG_REGISTER_SERVER_REQ,

		// ¼­¹ö µî·Ï
		GR_REGISTER_SERVER,
		// SERVER_INFO			serverInfo;

		// ¼­¹ö µî·Ï °á°ú
		RG_REGISTER_SERVER,
		// RESULTCODE			resultCode;							// LT_NO_ERROR, LT_ERROR_FAILED

		// Global Sys Data..
		CHATROOM_GR_DEFINE,
		// int					nMaxRoomCount;
		// int					nMAXMemberinRoom;
		// int					nMAXUser_Search;

		// À¯Àú Á¤º¸ µî·Ï.
		CHATROOM_GR_USER_REGISTER,
		// int					iCnt;
		// CHARACTER_BASICINFO	stUser[iCnt];

		// ´ëÈ­¹æ Á¤º¸ µî·Ï.
		CHATROOM_GR_ROOM_REGISTER,
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸
		// UINT32				uiMemberCount;
		// ROOM_MEMBER			stRoomMember[uiMemberCount];
		// UINT32				uiBanMemberCount;
		// BAN_MEMBER			stBanMember[uiBanMemberCount];

		// ´ëÈ­¹æ ¸ñ·Ï ¿äÃ».
		CHATROOM_GR_ROOMLIST,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT8				iCategory;							// ´ëÈ­¹æ Ä«Å×°í¸®

		// ´ëÈ­¹æ ¸ñ·Ï °á°ú.
		CHATROOM_RG_ROOMLIST,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID		ErrorID;
		// if(0 == ErrorID)
			// UINT8				iCategory;							// ´ëÈ­¹æ Ä«Å×°í¸®
			// int					iCount;
			// CHATROOM_INFO		stChatRoomInfo[iCount];				// ´ëÈ­¹æ Á¤º¸

		// ´ëÈ­ »ó´ë °Ë»ö ¿äÃ».
		CHATROOM_GR_USERLIST,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT8				uiSex;
		// UINT16				uiMinLv;
		// UINT16				uiMaxLv;
		// PCSTATUS_STYLE		stStyle;

		// ´ëÈ­ »ó´ë °Ë»ö °á°ú.
		CHATROOM_RG_USERLIST,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// GLOBAL_STRING_ID		ErrorID;
		// if(0 == ErrorID)
			// UINT32				iCount;
			// CHARACTER_BASICINFO	stCharInfo[iCount];

		// ¹æÀå ¾çµµ·Î ÀÎÇÑ ¹æÁ¤º¸ ¼öÁ¤.
		//CHATROOM_GR_CHANGEMASTER,
		// INSTANCE_ID			ActPCIID;							// ¿äÃ»ÀÚÀÇ InstanceID
		// UINT32				uiCharID;							// PCÀÇ DBÅ°
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// °­Á¦ ÅðÀå.
		//CHATROOM_GR_FORCEOUT,
		// UINT32				uiRoomID;
		// UINT8				iCategory;
		// UINT32				uiMasterID;
		// UINT32				uiTargetID;

		// ´ëÈ­¹æ ¿ÀºêÁ§Æ® Á¤º¸ µî·Ï.
		CHATROOM_GR_OBJECT,
		// UINT32				uiRoomID;
		// UINT8				iCategory;
		// SERVER_ID			iServerID;							// ´ëÈ­¹æ ¿ÀºêÁ§Æ®°¡ À§Ä¡ÇÑ Ã¤³Î ¼­¹ö ¾ÆÀÌµð
		// SERVER_ID			iIndunServerID;						// ÇØ´ç ´ëÈ­¹æÅ¸ÀÔÀÇ ÀÎ´øÀÌ À§Ä¡ÇÑ ÀÎ´ø ¼­¹ö ¾ÆÀÌµð
		// GU_ID				uiObjectID;

		// ´ëÈ­¹æ ¿ÀºêÁ§Æ® Á¤º¸ µî·Ï.
		CHATROOM_RG_OBJECT,
		// UINT32				uiRoomID;
		// UINT8				iCategory;
		// SERVER_ID			iServerID;
		// GU_ID				uiObjectID;

		// ´ëÈ­¹æ ¿ÀºêÁ§Æ® Á¤º¸ ¼öÁ¤.
		CHATROOM_RG_OBJECT_MODIFY,
		// GU_ID				uiObjectID;
		// UINT32				uiNowNum;
		// CHATROOM_INFO		stChatRoomInfo;						// ´ëÈ­¹æ Á¤º¸

		// ´ëÈ­¹æ ÆÄ±«.
		CHATROOM_GR_DESTROY,
		// UINT32				uiRoomID;
		// UINT8				iCategory;

		// ´ëÈ­¹æ ¿ÀºêÁ§Æ® ÆÄ±«.
		CHATROOM_RG_OBJECT_DESTROY,
		// GU_ID				uiObjectID;

		//////////////////////////////////////////////////////////////////////////
		//
		//	Auction
		//
		PI_SS_AUCTION = PI_SS_LOGIC + 3600,

		//------------------------------- °æ¸Å¼­¹ö ½ÃÀÛ
		AUCTION_SD_START = PI_SS_AUCTION,
		AUCTION_DS_GET,
		AUCTION_DS_START,
		AUCTION_BG_START,				// °ÔÀÓ¼­¹ö¿¡ °æ¸Å½ÃÀÛµÊÀ» ¾Ë¸²
		
		AUCTION_GB_BLOCK_RELEASE,		// ºí·°µÈ µ¥ÀÌÅ¸¸¦ Ç®¾îÁÜ

		//------------------------------ µî·Ï		
		AUCTION_SD_CREATE,				
		AUCTION_DS_CREATE ,
		AUCTION_GB_CREATE ,

		//------------------------------ ÀÔÂû
		AUCTION_GB_BID_REQ,				
		AUCTION_BG_BID_REQ,				
		AUCTION_SD_BID,					// µðºñ(ÀÔÂû/¸ÞÀÏ)
		AUCTION_DS_BID,				
		AUCTION_GB_BID,					// ÀÔÂû ¼º°ø½Ã °æ¸Å¼­¹ö¿¡ µ¿±âÈ­
		AUCTION_GM_BID,					// ÀÔÂû 2¼øÀ§ÀÚ¿ë
		AUCTION_MG_BID,
		AUCTION_GM_BIDDEL,				// ÀÔÂû Á¤º¸Áö¿ò
		AUCTION_MG_BIDDEL,				// 

		//------------------------------ Áï±¸
		AUCTION_GB_BUYOUT_REQ,
		AUCTION_BG_BUYOUT_REQ,
		AUCTION_SD_BUYOUT,
		AUCTION_DS_BUYOUT,
		AUCTION_GB_BUYOUT,					// Áï±¸¼º°ø½Ã °æ¸Å¼­¹ö¿¡ µ¿±âÈ­
	
		//------------------------------- µî·ÏÀÚ°¡ µî·ÏÀ» Ãë¼ÒÇÒ¶§
		AUCTION_GB_CANCEL,				
		AUCTION_BG_CANCEL,			
		AUCTION_SD_CANCEL,			
		AUCTION_DS_CANCEL,			

		//------------------------------- Ä³¸¯ÅÍÀÇ µî·Ï¸®½ºÆ® ¿äÃ»
		AUCTION_GB_INFO_4SELLER,
		AUCTION_BG_INFO_4SELLER,
		AUCTION_BG_SELLLIST,

		//------------------------------- Ä³¸¯ÅÍÀÇ ÀÔÂû¸®½ºÆ® ¿äÃ»
		AUCTION_GB_INFO_4BIDDER,
		AUCTION_BG_INFO_4BIDDER,
		AUCTION_BG_BIDLIST,

		//------------------------------- ³«Âû
		AUCTION_SD_FINISH_SELL,		
		AUCTION_DS_FINISH_SELL,		
		AUCTION_GM_FINISH_SELL,
		AUCTION_MG_FINISH_SELL,

		//------------------------------- À¯Âû
		AUCTION_SD_FINISH_CANCEL,		
		AUCTION_DS_FINISH_CANCEL,		

		AUCTION_GM_FINISH,
		AUCTION_MG_FINISH,

		//------------------------------- °Ë»ö/¼ÒÆ®/
		AUCTION_GB_SEARCH,
		AUCTION_BG_SEARCH,
		AUCTION_GB_SORTING,
		AUCTION_GB_GETNEXT,
		AUCTION_GB_CACHE_CLEAR,			// À¯ÀúÄ³½Ìµ¥ÀÌÅ¸ ÃÊ±âÈ­


	//////////////////////////////////////////////////////////////////////////
	//
	//	COOLTIME
	//
		PI_SS_COOLTIME = PI_SS_LOGIC + 3700,

		COOLTIME_SD_SET	= PI_SS_COOLTIME,
		//CHARID		iCharID;
		//int			iCoolTimeID;
		//int			iApplyCoolTime;

	//	°Ù±¦ÏäÏµÍ³ÏûÏ¢
		PI_SS_GAMBLE_CH = PI_SS_LOGIC + 3800,

		//°Ù±¦Ïä³õÊ¼»¯
		MG_GAMBLE_INITIAL = PI_SS_GAMBLE_CH,
		//	UINT64				GambleVersion;
		//	UNSIGNED SHORT      usServerPoit;		//	ÊÇ·ñÊÇ·þÎñÆ÷½Úµã¹ºÂò

		//	»ñÈ¡°Ù±¦ÏäÄ¿Ç°µÄ×´¿ö
		GM_GAMBLE_STATUS,
		//	SERVER_ID worldID;
		//	SERVER_ID channelID;

		MG_GAMBLE_STATUS,
		//	GLOBAL_STRING_ID	ErrID;
		//	unsigned short		usFinished;    // ÊÇ·ñ·¢ËÍÍê±Ï
		//	UINT64				GambleVersion;
		//	UNSIGNED SHORT      usServerPoit;		//	ÊÇ·ñÊÇ·þÎñÆ÷½Úµã¹ºÂò
		//	UINT				count;
		//  t_Gamble_Status		status[];

		MG_GAMBLE_NAME,		
		//	UINT uCount;
		//	t_Gamble_Name_Com gnc[];	//	Î´¶¨Òå³¤¶È
		
		//	Íæ¼Ò¹ºÂò
		GM_GAMBLE_BUY,
		//	SERVER_ID  worldID;
		//	SERVER_ID  channelID;
		//	UINT64		GambleVersion;		//	¹ºÂòµÄ°æ±¾µÄ±àºÅ
		//	UINT32	   charID;				//	Íæ¼ÒµÄID
		//	UINT	   uIndex;
		//	CONTAINER_SLOT containerSlot;
		//	ITEMNO		itemIndex;

		MG_GAMBLE_BUY,
		//  GLOBAL_STRING_ID	ErrID
		//	SERVER_ID			worldID;
		//	SERVER_ID			channelID;
		//	UINT32				charID;			//	Íæ¼ÒµÄID
		//	UINT64				GambleVersion;
		//	unsigned short		usResult;			//	0ÎªÆÕÍ¨¹ºÂò£¬1Îª·þÎñÆ÷½Úµã¹ºÂò£¬2ÎªÒÑ±»ËûÈË¹ºÂò£¬3ÎªÎ´Öª´íÎó
		//	t_Gamble_Status		status;		
		//	CONTAINER_SLOT containerSlot;
		//	ITEMNO		itemIndex;


		//	¸üÐÂ·þÎñÆ÷ÐÅÏ¢£¬¸üÐÂÍæ¼Ò¹ºÂòÖ®ºó»ñµÃµÄÎïÆ·
		GM_GAMBLE_STATUS_UPDATE,
		//	SERVER_ID			worldID;
		//	SERVER_ID			channelID;
		//	UINT64				GambleVersion;
		//	UINT				uIndex;
		//	ITEMID				itemID;
		//	UINT32				SetID;
		//	char				szName[LEN_NAME];

		MG_GAMBLE_STATUS_UPDATE,
		//	UINT64				GambleVersion;
		//	UINT				uIndex;
		//	ITEMID				itemID;
		//	UINT32				SetID;
		//	char				szName[LEN_NAME];

		//	²»¹ºÂòÄ³¸ö°Ù±¦Ïä
		GM_GAMBLE_UN_BUY,
		//	SERVER_ID			worldID;
		//	SERVER_ID			channelID;
		//	UINT64				GambleVersion;
		//	UINT				uIndex;
		MG_GAMBLE_UN_BUY,
		//	UINT64				GambleVersion;
		//	UINT				uIndex;

		GM_GAMBLE_BROADCAST_GETTED_ITEM,		// ¹ã²¥Íæ¼Ò»ñµÃµÄÎïÆ·
		//	char szName[LEN_NAME + 1];
		//  t_Gamble_Getted_Item itemID;

		MG_GAMBLE_BROADCAST_GETTED_ITEM,		// ¹ã²¥Íæ¼Ò»ñµÃµÄÎïÆ·
		//	char szName[LEN_NAME + 1];
		//  t_Gamble_Getted_Item itemID;

		PI_SS_PET_SHOP = PI_SS_LOGIC + 3900,
		GM_CLOSE_PET_SHOP = PI_SS_PET_SHOP,
		//	ITEMNO itemNo;	//	¿ªÉÌµêµÄ³èÎïµÄID
		//	USERID userID;
		//	CHARID charID;	// Íæ¼ÒµÄID
		MG_CLOSE_PET_SHOP,
		//	ITEMNO itemNo;	//	¿ªÉÌµêµÄ³èÎïµÄID
		//	USERID userID;
		//	CHARID charID;	// Íæ¼ÒµÄID

		GM_PET_USE_SSP,
		//	CHARID charID;
		//	ITEMNO itemNo;
		//	int    nNowSsp;		//	µ±Ç°µÄSSPÖµ
		MG_PET_USE_SSP,
		//	CHARID charID;
		//	ITEMNO itemNo;
		//	int    nNowSsp;		//	µ±Ç°µÄSSPÖµ

		GM_PET_ADD_SSP,
		//	CHARID charID;
		//	ITEMNO itemNo;
		//	int    nAddedSsp;
		MG_PET_ADD_SSP,
		//	CHARID charID;
		//	ITEMNO itemNo;
		//	int    nAddedSsp;

		GM_PET_SHOUT,
		//	ITEMNO  itemNo;
		//	char    szContent[50];
		MG_PET_SHOUT,
		//	ITEMNO  itemNo;
		//	char    szContent[50];

		GM_PET_SHOP_CLOSED,	//	³èÎïÉÌµê±»¹Ø±ÕµÄÍ¨Öª
		//	ITEMNO itemNo;
		//	CHARID charID;
		MG_PET_SHOP_CLOSED,
		//	ITEMNO itemNo;
		//	CHARID charID;
	//////////////////////////////////////////////////////////////////////////
	//
	//	WEDDING
	//
#ifdef __ADD_WEDDING
		PI_SS_WEDDING = PI_SS_LOGIC + 4000,

		WEDDING_GM_INITIAL	= PI_SS_WEDDING,

		WEDDING_MG_ADD,		// Ìí¼Ó¶©»éµÄÐÅÏ¢
		//	UINT8			nCounts;		// t_WeddingInfoÊýÁ¿
		//	t_WeddingInfo	info;			// ¶©»éÐÅÏ¢

		WEDDING_MG_REMOVE,	// É¾³ý¶©»éµÄÐÅÏ¢
		//	UINT32	uiWeddingID;

		WEDDING_SD_COUPLE,	// ½á»é
		//	DBMARRIAGE		stDBMarriage;		// ½á»éµÇ¼ÇÐÅÏ¢

		WEDDING_DS_COUPLE,	// ½á»é
		//	UINT32			uiError;			// ·µ»ØÖµ£¬0±íÊ¾³É¹¦£¬ÆäËûÊ§°Ü
		//	DBMARRIAGE		stDBMarriage;		// ½á»éµÇ¼ÇÐÅÏ¢

		GM_MARRIAGE_BROADCAST,
		//	DBMARRIAGE		stDBMarriage;		// ½á»éµÇ¼ÇÐÅÏ¢
		MG_MARRIAGE_BROADCAST,
		//	DBMARRIAGE		stDBMarriage;		// ½á»éµÇ¼ÇÐÅÏ¢

		WEDDING_SD_DIVORCE,	// Àë»é
		//	DBDIVORCE		stDBDivorce;		// Àë»éÐÅÏ¢

		WEDDING_DS_DIVORCE,
		//	UINT32			uiError;			// ·µ»ØÖµ£¬0±íÊ¾³É¹¦
		//	DBDIVORCE		stDBDivorce;		// Àë»éÐÅÏ¢

		WEDDING_SD_DEL_DIVORCE,
		//	UINT32			uiDivorceID;		// Àë»éID
		//	UINT32			uiCharID;			// Íæ¼ÒµÄCharID

		GM_DIVORCE_BROADCAST,
		//	DBDIVORCE		stDBDivorce;		// Àë»éÐÅÏ¢

		MG_DIVORCE_BROADCASE,
		//	DBDIVORCE		stDBDivorce;		// Àë»éÐÅÏ¢

		WEDDING_SD_GET_DIVORCEINFO,				// ¸üÐÂÍæ¼ÒµÄÀë»éÐÅÏ¢ÇëÇó
		//	UINT32			uiCharID;			// Íæ¼ÒµÄCharID

		WEDDING_DS_GET_DIVORCEINFO,				// ·µ»Ø
		//	UINT32			uiError;
		//	UINT32			iNumOfDBDivorce;	// ÊýÁ¿
		//	DBDIVORCEINFO	stDBDivorceData;	// ½á»éÐÅÏ¢
#endif // __ADD_WEDDING
	//////////////////////////////////////////////////////////////////////////
	//
	//	WEDDING
	//
		PI_SS_WEDDING = PI_SS_LOGIC + 4200,

		WEDDING_GM_REQUEST = PI_SS_WEDDING,
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// INT32			iActCharID;						// ¿äÃ»ÀÚÄ³¸¯ÅÍDBÅ°
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// UINT8			ActGender;

		WEDDING_MG_REQUEST,
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID	ErrorID;						// ¿¡·¯¾ÆÀÌµð

		WEDDING_MG_REQUEST_RECV,
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// INSTANCE_ID		RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í

		WEDDING_GM_REQUEST_RECV,
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID	ErrorID;	


		WEDDING_GM_RESPONSE,
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// INT32			iRcvCharID;						// ´ë»óÀÚÄ³¸¯ÅÍDBÅ°
		// UINT16			wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð


		WEDDING_MG_RESPONSE,
		// UINT16					wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char						szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// INSTANCE_ID				RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
		// CHARID					RcvCharID;						// ´ë»óÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// UINT16					wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
		// char						szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// UINT8					iAccept;						// ¼ö¶ô¿©ºÎ
		// GLOBAL_STRING_ID			ErrorID;						// ¿¡·¯¾ÆÀÌµð

		WEDDING_GM_RESPONSE_RECV,
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// INT32			iActCharID;						// ¿äÃ»ÀÚÀÚÄ³¸¯ÅÍDBÅ°
		// UINT16			wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID		ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// GLOBAL_STRING_ID	ErrorID;						// ¿¡·¯¾ÆÀÌµð
		// UINT64			iWeddingID;						// WeddingID

		WEDDING_MG_RESPONSE_RECV,
		// UINT16					wActServerID;					// ¿äÃ»ÀÚ¼­¹ö¾ÆÀÌµð
		// INSTANCE_ID				ActPCIID;						// ¿äÃ»ÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð
		// char						szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// INSTANCE_ID				RcvPCIID;						// ´ë»óÀÚÀÎ½ºÅÏ½º¾ÆÀÌµð(´ë»óÀÚ¼­¹ö¿¡¼­ °Ë»ö¿ë)
		// UINT16					wRcvServerID;					// ´ë»óÀÚ¼­¹ö¾ÆÀÌµð
		// char						szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// GLOBAL_STRING_ID			ErrorID;						// ¿¡·¯¾ÆÀÌµð
		// UINT64					iWeddingID;						// ¼ö¶ô¿©ºÎ


		WEDDING_SD_RESPONSE,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// CHARID			ActCharID;				// ¿äÃ»ÀÚ PCÀÇ DBÅ°
		// CHARID			RcvCharID;				// ´ë»óÀÚ PCÀÇ DBÅ°
		// char				szActCharName[LEN_NAME+1];		// ¿äÃ»ÀÚÄ³¸¯ÅÍ¸í
		// char				szRcvCharName[LEN_NAME+1];		// ´ë»óÀÚÄ³¸¯ÅÍ¸í
		// UINT64			iEly;
		// int				iDBPCDelItemCnt;	// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸

		WEDDING_DS_RESPONSE,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// CHARID			CharID;				// PCÀÇ DBÅ°
		// UINT64			iEly;
		// int				iDBPCDelItemCnt;	// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸ °³¼ö
		// DBPCItem			stDBPCDelItem;		// »èÁ¦¿ë DB¾ÆÀÌÅÛ Á¤º¸

		WEDDING_GM_UPDATEMEMBER,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// CHARID			CharID;				// ¹è¿ìÀÚÀÇ DBÅ°

		WEDDING_MG_UPDATEMEMBER,
		// INSTANCE_ID		InstanceID;			// PCÀÇ Å°
		// UINT8			iServerID;			// ¼­¹ö¾ÆÀÌµð, ¿ÀÇÁ¶óÀÎÀÏ°æ¿ì 0


		WEDDING_SD_LEVELUP,
		// UINT64			iWeddingID;				
		// UINT8			iLv;

		WEDDING_SD_UPDATE_LP,
		// UINT64			iWeddingID;				
		//CHARID			CharID;
		// int				iLP;

		WEDDING_SD_PARTING,
		// UINT64			iWeddingID;				
		// CHARID			ActCharID;
		// CHARID			PartCharID;
		// UINT64			iEly;

		WEDDING_GM_PARTING,
		// CHARID			ActCharID;			// ¿äÃ»ÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// CHARID			PartCharID;			// »ó´ëÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð

		WEDDING_MG_PARTING,
		// CHARID			ActCharID;			// ¿äÃ»ÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// CHARID			PartCharID;			// »ó´ëÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð

		WEDDING_SD_UPDATE_LPM,
		// UINT64			iWeddingID;
		// int				iLPM;
		// UINT8			iLPMUpdateTime;

		WEDDING_GM_PARTLOGIN,
		// CHARID			ActCharID;			// ¿äÃ»ÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// CHARID			PartCharID;			// »ó´ëÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð

		//ÆÄÆ®³ÊÇÑÅ×¸¸ º¸³½´Ù
		WEDDING_MG_PARTLOGIN,
		// CHARID			ActCharID;			// ¿äÃ»ÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// CHARID			PartCharID;			// »ó´ëÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð

		WEDDING_GM_UPDATE_LPM,
		// CHARID			ActCharID;			// ¿äÃ»ÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// CHARID			PartCharID;			// »ó´ëÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// int				iLPM;

		WEDDING_MG_UPDATE_LPM,
		// CHARID			ActCharID;			// ¿äÃ»ÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// CHARID			PartCharID;			// »ó´ëÀÚ Ä³¸¯ÅÍ¾ÆÀÌµð
		// int				iLPM;

		WEDDING_DS_PARTING,
		// UINT64			iWeddingID;
		// TIMESTAMP_STRUCT partingTime;
		// CHARID			ActCharID;
		// CHARID			PartCharID;

		WEDDING_SD_CHAT,
		// UINT64			iWeddingID;
		
};


//////////////////////////////////////////////////////////////////////////
// MW °ü·Ã ÆÐÅ¶ ¸ðÀ½ : Localizing,SystemError(GameLog),...

// GamePot,Sanda,...
enum PACKETID_SS_SITE
{
	PI_SS_SITE_BASE = PI_SS_SITE,
	
	// S(LS/LBS/GS) <--> MW

	// °ÔÀÓ ¿À·ù ·Î±ë
	//{
		// Game Log (Error,Warning,...)
		LOG_SMW_SYSERROR,
		// BYTE			cLogType;			// 'E'rror, 'W'arning, 'T'race
		// UINT16		uiServerID;
		// time_t		tmsRaisedTime;
		// UINT8		len;
		// TCHAR		szLogMsg[];		// MAX_LEN == 256

	//}


	// À¯Àú ÀÎÁõ
	//{
		// ÀÎÁõ ¿äÃ»(GAMEPOT Only)
		AUTH_SMW_LOGIN,
		// TCHAR		szID[LEN_ID+1];
		// TCHAR		szPW[LEN_PW+1];
		// TCHAR		szIP[LEN_IP+1];
		// UINT32		uiSessionID;

		// ÀÎÁõ °á°ú
		AUTH_MWS_LOGIN,
		// RESULTCODE	resultCode;
		// UINT32		uiSessionID;
		// TCHAR		szID[LEN_ID+1];
		// int			iCafeID;

		AUTH_SD_LOGIN,
		// TCHAR		szID[LEN_ID+1];
		// TCHAR		szPW[LEN_PW+1];
		// TCHAR		szIP[LEN_IP+1];
		// UINT32		uiSessionID;
		// UINT32		uiSvrSessionID;			// LS/LBS/GS
		
		AUTH_DS_LOGIN,
		// RESULTCODE	resultCode;
		// UINT32		uiSessionID;
		// UINT32		uiSvrSessionID;			// LS/LBS/GS
		// TCHAR		szID[LEN_ID+1];
		// int			iCafeID;


		AUTH_SMW_EKEY,
		// UINT8		lenID;
		// TCHAR		szID[];
		// UINT8		lenChallenge;
		// TCHAR		szChallenge[];
		// UINT8		lenEKey;	
		// TCHAR		szEKey[];
		// UINT32		uiSessionID;

		AUTH_MWS_EKEY,
		// RESULTCODE	resultCode;
		// UINT32		uiSessionID;

		// if resultCode != LT_NO_ERROR;
			// int		errorValue;				// Sanda errorCode


		// ÀÎÁõ ¿äÃ»
		AUTH_SMW_LOGIN2,
		// UINT8		lenParam1;
		// TCHAR		szParam1[];
		// UINT8		lenParam2;	
		// TCHAR		szParam2[];
		// TCHAR		szIP[LEN_IP+1];
		// UINT32		uiSessionID;

	//}

	// ·Î±×¾Æ¿ô Á¤º¸ ³²±è
	//{
		AUTH_SMW_LOGOUT,
		// TCHAR		szID[MAX_LEN_ID];
		// TCHAR		szIP[LEN_IP+1];
		// int			iCafeID;
		// UINT16		uiSeverID;
		// TIMESTAMP_STRUCT	tmLogin;
		// int			iPlayMinute;
		
		AUTH_SD_LOGOUT,
		// TCHAR		szID[MAX_LEN_ID];
		// TCHAR		szIP[LEN_IP+1];
		// int			iCafeID;
		// UINT16		uiSeverID;
		// TIMESTAMP_STRUCT	tmLogin;
		// int			iPlayMinute;
	//}

	//{

		AUTH_SD_LOGIN2,
		// UINT8		lenID;
		// TCHAR		szID[];
		// UINT8		lenPW;
		// TCHAR		szPW[];
		// TCHAR		szIP[LEN_IP+1];
		// UINT32		uiSessionID;
		// UINT32		uiSvrSessionID;			// LS/LBS/GS

		AUTH_DS_LOGIN2,
		// RESULTCODE	resultCode;
		// UINT32		uiSessionID;
		// UINT32		uiSvrSessionID;			// LS/LBS/GS
		// UINT8		lenID;
		// TCHAR		szID[];
		// int			iCafeID;

		// UINT8		lenID;					// for billing
		// TCHAR		szToken[];


		AUTH_MWS_LOGIN2,
		// RESULTCODE	resultCode;
		// UINT32		uiSessionID;
		// UINT8		lenID;
		// TCHAR		szID[];
		// int			iCafeID;

		// UINT8		lenID;					// for billing
		// TCHAR		szToken[];

	//}

};


#pragma pack(push,1)

typedef struct _SESSION_INFO
{
	CHARID	charID;
	USERID	userID;
	TCHAR	name[LEN_NAME+1];
	TCHAR	ip[LEN_IP+1];
	int		port;
	SOCKET	sock;

}SESSION_INFO,*PSESSION_INFO;

typedef struct _PET_SHOP_INFO
{
	FM_VIEWITEM viewItem;
	UINT8		uSelledFlag;
}t_Pet_Shop_Info;

typedef struct _Pet_Shop_Info_To_House
{
	CONTAINER_SLOT slot;
	ITEMNO itemNo;
}t_Pet_Shop_Info_To_House;


#pragma pack(pop)

