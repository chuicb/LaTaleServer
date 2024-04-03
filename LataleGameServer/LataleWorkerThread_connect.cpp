// LataleWorkerThread_connect.cpp

#include "stdafx.h"
#include "basetypes.h"

#include <time.h>
#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCMain.h"
#include "PCManager.h"

#include "WaitingListManager.h"
#include "ConnectorGS2MS.h"

#include "../LataleMapLoader/LataleVersionDef.h"

#include "../Common/ServerLog.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern UINT16 g_uiVersionMajor;
extern UINT16 g_uiVersionMinor;

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;

extern CConnectorGS2MS g_Connector2MS;
extern DWORD g_dwMaxClientCounts;
extern float g_fFPS_Tm;
extern float g_fFPS_Tdb;

#include "packetID4GM.h"
#include "../Common/OnlineUserInfo.h"
#include "../Common/ServerStatistics.h"

#include "../LataleGameLogic/IndunManager.h"
#include ".\marriageinfo.h"

#ifdef _USING_NPROTECT
	// ½Ç½Ã°£À¸·Î º¯°æ °¡´ÉÇÏ°Ô ÇÏ¿© NProtect¿¡ ´ëÇÑ ¹®Á¦ ¹ß»ý½Ã, bypassÅä·Ï ÇÑ´Ù.
	extern int g_iCheckNProtectAuthAnswer;
#endif

extern int g_iServerType;
extern int g_iHotCashShopMode;



//////////////////////////////////////////////////////////////////////////
//
//	GAME CLIENT -> GAME SERVER
//


DEFINE_PACKET_PROC(PROTOCOL_CS_START_RES)
{
	GLOBAL_STRING_ID itemID = DEFAULT_ERROR_ID;
	UINT8	uiStartDataLen = 0;
	GETVALUE(uiStartDataLen);
	
#ifdef _USING_NPROTECT

	if(g_iCheckNProtectAuthAnswer)
	{
		GG_AUTH_DATA authData = {0,};

		itemID = 7000004;

		if(uiStartDataLen == sizeof(GG_AUTH_DATA))
		{
			GETDATA(&authData,sizeof(GG_AUTH_DATA));
#if 0		
			//if(pSessionContext && pSessionContext->pCSA)
			//{
			//	pSessionContext->pCSA->m_AuthAnswer = authData;
			//	DWORD dwRet = pSessionContext->pCSA->CheckAuthAnswer();
			//	if(dwRet == 0)
			//	{
			//		// success
			//		itemID = 0;
			//	}
			//}
#else
			if(pSessionContext)
			{
				pSessionContext->csa.m_AuthAnswer = authData;
				DWORD dwRet = pSessionContext->csa.CheckAuthAnswer();
				if(dwRet == 0)
				{
					// success
					itemID = 0;
				}
			}
#endif

		}
	}
	else
	{
		itemID = 0;
	}
#else
	itemID = 0;
#endif

	CPacketComposer packet(PROTOCOL_SC_START);
	packet << itemID;
	SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(PROTOCOL_CS_CHECK_CLIENT_VALIDATION_RES)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;
	UINT32 uiValue1 = 0;
	UINT32 uiValue2 = 0;
	UINT32 uiValue3 = 0;
	UINT32 uiValue4 = 0;

	GETVALUE(uiValue1);
	GETVALUE(uiValue2);
	GETVALUE(uiValue3);
	GETVALUE(uiValue4);


	// MACRO ¿©ºÎ È®ÀÎÈÄ ¼¼¼Ç °­Á¦ Á¾·á Ã³¸® °¡´É

	UINT32 uiSum1 = uiValue1 + uiValue2;
	UINT32 uiSum2 = uiSum1 + uiValue3;

	if(uiSum1 == uiValue3 && uiSum2 == uiValue4)
	{
		// OK!!!
	}

}
DEFINE_PACKET_END()


// Å¬¶óÀÌ¾ðÆ®°¡ °ÔÀÓ Ã¤³Îµé¿¡ Ã³À½ ÀÔÀåÇÑ »óÅÂ : LBS -> GSs (ÀÎ´ø ¼­¹ö¿Í °°Àº º°µµÀÇ GSµé¿¡ ´ëÇÑ °í·Á ÇÊ¿ä)
DEFINE_PACKET_PROC(CHANNEL_CS_IN)
{
	UINT32 uiUserID = 0;
	UINT32 uiReservedParam = 0;

	GETVALUE(uiUserID);
	GETVALUE(uiReservedParam);

#ifndef _NOTIFICATION_FRIEND_IN_AND_OUT
	return;
#endif

	CPC* pPC = GetPCMgr()->Find(pSessionContext->GetInstanceID());
	if(pPC)
	{
		// Ä£±¸ ¸ñ·ÏÀ» MS¿¡ µî·Ï
		//{
			UINT8		nCount = 0;
			UINT32		uiFriendCharID[MAX_FRIEND_LIST] = {0,};

			CFriendList& listFriend = pPC->GetFriendList();
			if(!listFriend.IsDBLoaded()) 
			{
				return;
			}

			nCount = listFriend.GetCount();

			vector<UINT32> vFriendList;
			vFriendList.reserve(MAX_FRIEND_LIST);
			listFriend.GetList_CharID(vFriendList);

			for(int i=0;i<nCount;++i)
			{
				uiFriendCharID[i] = vFriendList[i];
			}

			if(nCount > 0)
			{
				CPacketComposer packet(NOTI_GM_FRIEND_REGISTER_LIST);
				packet << pPC->GetCharID();
				packet << nCount;
				packet.PushBack(uiFriendCharID,sizeof(UINT32)*nCount);
				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
		//}

		// Ä£±¸ ¾Ë¸®¹Ì 
		CPacketComposer packet(CHANNEL_GM_IN);
		packet << pPC->GetUserID() << pPC->GetCharID() << g_ServerID;
#ifdef __ADD_GUILD
		packet << pPC->GetGuild()->iGNum;
#endif
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
	else
	{
#ifdef _DEBUG
		DebugPrint("CHANNEL_CS_IN : pPC == NULL\n");
#endif
	}

}
DEFINE_PACKET_END()

// Å¬¶óÀÌ¾ðÆ®°¡ °ÔÀÓ Ã¤³Îµé¿¡¼­ ÅðÀåÇÏ´Â »óÅÂ : GSs -> LS, Disconnect
DEFINE_PACKET_PROC(CHANNEL_CS_OUT)
{
	UINT32 uiUserID = 0;
	UINT32 uiReservedParam = 0;

	GETVALUE(uiUserID);
	GETVALUE(uiReservedParam); 

#ifndef _NOTIFICATION_FRIEND_IN_AND_OUT
	return;
#endif

	CPC* pPC = GetPCMgr()->Find(pSessionContext->GetInstanceID());
	if(pPC)
	{
		CPacketComposer packet(CHANNEL_GM_OUT);
		packet << pPC->GetUserID() << pPC->GetCharID() << g_ServerID;
#ifdef __ADD_GUILD
		packet << pPC->GetGuild()->iGNum;
#endif
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

		packet.Init(NOTI_GM_FRIEND_UNREGISTER_LIST);
		packet << pPC->GetCharID();
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
	else
	{
#ifdef _DEBUG
		DebugPrint("CHANNEL_CS_OUT : pPC == NULL\n");
#endif
	}
}
DEFINE_PACKET_END()


// °ÔÀÓ¼­¹ö¿¡ À¯Àú°¡ ·Î±×ÀÎÇÑ´Ù°í ¾Ë¸³´Ï´Ù.(·Î±×ÀÎ, ·Îºñ, °ÔÀÓ)
DEFINE_PACKET_PROC(USER_CS_IN)
{
	UINT32		uiUserID;
	PASSPORT	uiPassport;

	GETVALUE(uiUserID);
	GETVALUE(uiPassport);

	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	GETDATA(szIP,LEN_IP);

	// PLAYSTEP_AUTH ÀÏ¶§¸¸ USERIN_TYPE_CREATE ·Î ¼³Á¤ÇÕ´Ï´Ù. (·Î±×ÀÎ°úÁ¤À¸·Î µé¾î¿Â°æ¿ì)
	UINT8 byType = USERIN_TYPE_UPDATE;
	if(PLAYSTEP_INIT == GET_PLAYSTEP(pSessionContext))
	{
		byType = USERIN_TYPE_UPDATE;
	}
	else // ±×¿ÜÀÇ »óÅÂÀÌ¸é ¹«½ÃÇÕ´Ï´Ù.
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(PLAYSTEP_INIT == GET_PLAYSTEP(pSessionContext))\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", uiUserID,pSessionContext->GetSessionID());
		SC_ERROR(szError);
		return;
	}

	// uiUserID °Ë»ç
	CPC* pPC = GetPCMgr()->FindByUserID(uiUserID);
	if(pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_IN) -- if(pPC) by uiUserID\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiUserID = %u, uiSessionID = %u\n", uiUserID,pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// ¿¡·¯ ¼Û½Å
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_SC_IN);
		packet << uiErrorID;
		SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
		return;
	}

	ONLINE_USER_INFO stUser = {0,};

	stUser.usPeerPort = 0;
	_tcsncpy(stUser.szPeerIPAddress,pSessionContext->GetIP(),LEN_IP);

	stUser.uiWorldID = g_WorldID;
	stUser.uiServerID = g_ServerID;
	stUser.uiUserID = uiUserID;
	time(&stUser.tmConnectDateTime);
	stUser.uiSessionID = pSessionContext->GetSessionID();
	stUser.pSessionContext = NULL;
	stUser.uiPassport = uiPassport;

	CPacketComposer packet(USER_GM_IN);
	//packet << byType; // »èÁ¦µÊ
	packet.PushBack(&stUser, sizeof(ONLINE_USER_INFO));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()


// °ÔÀÓ¼­¹ö¿¡ À¯Àú°¡ ÀÌµ¿ÇÑ´Ù°í ¾Ë¸³´Ï´Ù.(·Î±×ÀÎ->·Îºñ, ·Îºñ->°ÔÀÓ, °ÔÀÓ->°ÔÀÓ, °ÔÀÓ->·Î±×ÀÎ, ·Îºñ->·Î±×ÀÎ)
DEFINE_PACKET_PROC(USER_CS_MOVE)
{
	UINT16 wDstServerID;

	GETVALUE(wDstServerID);

	// PLAYSTEP_MOVE »óÅÂ¸¦ °Ë»çÇÏ¿© USER_CS_MOVEÆÐÅ¶ÀÌ ¿©·¯¹ø¿À´Â°ÍÀ» ¸·½À´Ï´Ù.
	if(PLAYSTEP_MOVE <= GET_PLAYSTEP(pSessionContext))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_MOVE) -- if(PLAYSTEP_MOVE <= GET_PLAYSTEP(pSessionContext))\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiInstanceID = %u, uiSessionID = %u\n", pSessionContext->GetInstanceID(),pSessionContext->GetSessionID());
		SC_ERROR(szError);
		return;
	}

	// uiUserID °Ë»ç
	CPC* pPC = GetPCMgr()->Find(pSessionContext->GetInstanceID());
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(USER_CS_MOVE) -- if(!pPC) by pSessionContext->GetInstanceID()\n");
		SC_ERROR(szError);
		sprintf(szError, "    uiInstanceID = %u, uiSessionID = %u\n", pSessionContext->GetInstanceID(),pSessionContext->GetSessionID());
		SC_ERROR(szError);

		// ¿¡·¯ ¼Û½Å
		GLOBAL_STRING_ID uiErrorID = DEFAULT_ERROR_USERIN;
		CPacketComposer packet(USER_SC_MOVE);
		packet << uiErrorID;
		SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
		return;
	}

	// ÀÌµ¿»óÅÂ·Î ¼³Á¤ÇÕ´Ï´Ù.
	SET_PLAYSTEP(pSessionContext, PLAYSTEP_MOVE);

	// ¼Û½Å
	CPacketComposer packet(USER_GM_MOVE);
	packet << pPC->GetUserID();
	packet << g_ServerID;
	packet << pPC->GetSessionID();
	packet << wDstServerID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

// ¿ùµå/Ã¤³Î ¼±ÅÃÈÄ, Ä³¸¯ÅÍ ¼±Á¤À» À§ÇØ °ÔÀÓ ¼­¹ö·Î Á¢¼Ó
DEFINE_PACKET_PROC(WORLD_CS_ENTER)
{
	// added by hoshim at 2005/12/13
	// PC »ý¼º½Ã session À¯È¿¼º °Ë»ç  ==> ºñÁ¤»ó Á¢¼Ó¿¡ ÀÇÇÑ Á»ºñ Ä³¸¯ÅÍ »ý¼º ¹æÁö ¸ñÀû

	CSessionContext* pSessionContext2 = GetSessionMgr2()->Find(pSessionContext->GetSessionID());
	if(pSessionContext2 == NULL)
	{
		// ÀÌ¹Ì ²÷¾îÁø ¼¼¼ÇÀÌ¹Ç·Î bypass;
		DebugPrint("WORLD_CS_ENTER :: Session aleady disconnected\n");
		return;
	}

	RESULTCODE	resultCode = LT_ERROR_FAILED;

	USERID		userID = 0;
	PASSPORT	passport = 0;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	WORLD_ID worldID = 0;

	GETVALUE(userID);
	GETVALUE(passport);
	GETVALUE(worldID);
	GETDATA(&szCharName,LEN_NAME);
	GETDATA(&szID,MAX_LEN_ID);

	// ÀÎ´ø¼­¹öÀÎ °æ¿ì´Â ÀÎ´øÀÎ½ºÅÏ½º¾ÆÀÌµð¸¦ º¸³»ÁÖ±â·Î ¾à¼ÓÇÕ´Ï´Ù.
	// ÀÎ´ø¼­¹öÀÎ °æ¿ì´Â ÀÎ´øÀÎ½ºÅÏ½º¾ÆÀÌµð¸¦ ÀÌ¿ëÇÏ¿© ÇØ´ç ÀÎ´øÀ¸·Î ÀÔÀåÇÏ°Ô ÇÕ´Ï´Ù.
	UINT32		uiIndunID;
	GETVALUE(uiIndunID);

	Trim(szCharName);
	Trim(szID);

	// Step1 : WaitingUserList¿¡¼­ ÇØ´ç À¯ÀúÀÇ Á¤º¸·Î À¯Àú ÀÎÁõ ¼öÇà
	// Step2 : ÀÎÁõµÈ À¯Àú instance¸¦ »ý¼º
	// Step3 : À¯Àú Á¤º¸ DB·Î ºÎÅÍ Query
	// Step4 : ÀÎÁõ °á°ú Àü¼Û

	CPC* pPC = NULL;
	pPC = GetPCMgr()->Find(szCharName);		// Ã¤³Î³» Áßº¹ ·Î±ä Ã¼Å©
	if(pPC) 
	{
		//DebugPrint("WORLD_CS_ENTER :: resultCode=[LT_ERROR_DUPLICATED]\n");

		resultCode = LT_ERROR_DUPLICATED;
	}
	else
	{
		//DebugPrint("WORLD_CS_ENTER :: resultCode=[LT_NO_ERROR]\n");

		if(GET_PLAYSTEP(pSessionContext) != PLAYSTEP_USERIN)
		{
			Log_WriteToFile(CLogManager2::LOG_ERROR,"WORLD_CS_ENTER :: GET_PLAYSTEP(pSessionContext) != PLAYSTEP_USERIN\n");

			CPacketComposer packet(WORLD_SC_ENTER);
			packet.PushBack((RESULTCODE)LT_ERROR_FAILED);
			SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
			return;
		}
		SET_PLAYSTEP(pSessionContext,PLAYSTEP_LOGIN);


		resultCode = LT_ERROR_FAILED;


		//PWAITINGLIST_ENTRY pWaitingListEntry = GetWaitingListManager()->Find(userID);
		//if(pWaitingListEntry && pWaitingListEntry->Compare(passport) == 0 && !pWaitingListEntry->IsTimeout(::GetTickCount()))
		{
			//GetWaitingListManager()->Delete(userID);
			//pPC = GetPCMgr()->New();

			pPC = GetPCMgr()->FindByUserID(userID);
			CLTAutoPtr<CPC> apPC(pPC);
			if(pPC)
			{
				// USER_MG_IN ¿¡¼­ ¼³Á¤ÇÑ °ª Á¦¿Ü½ÃÅ´
				//pSessionContext->GetInstanceID() = pPC->GetID();
				//SETPC(pPC);
				//pPC->SetUserID(userID);
				pPC->SetName(szCharName,(int)_tcslen(szCharName));
				pPC->SetWorldID(worldID);
				pPC->SetLoginID(szID);

				pSessionContext->SetID(szID);

				pPC->SetPeerIPAddress(pSessionContext->GetIP());
				pPC->InitLoginTime();

				// ÀÎ´ø¾Æµðµð¸¦ ÀúÀåÇÕ´Ï´Ù.
				if(PEERTYPE_SERVER_IDS == g_iServerType || PEERTYPE_SERVER_PS == g_iServerType)
				{
					pPC->SetIndunID(uiIndunID);
				}

				// Á¢¼Ó ·Î±× ³²±è
				Log_Connect(szID,szCharName,pSessionContext->GetIP(),true,true);

				if(g_Connector2MS.IsConnected())
				{
					UINT16 curUserCount = (UINT16)GetPCMgr()->GetCount();
					UINT16 maxUserCount = g_dwMaxClientCounts;

					CPacketComposer packet(MGMT_GM_STATUS);
					packet << (UINT16)g_WorldID << (UINT16)g_ServerID;
					packet << curUserCount << maxUserCount;
					packet << g_fFPS_Tm << g_fFPS_Tdb;
					g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
				}

				CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
				if(pMsg)
				{
					pMsg->Init(WORLD_SD_ENTER);
					*pMsg << pPC->GetID(); // °ËÁõ¿ë
					*pMsg << userID;
					pMsg->PushBack(szCharName, LEN_NAME);
					pMsg->PushBack(szID, MAX_LEN_ID);

					if(GetDBJobQueueEx()->AddDBJob(pMsg))
					{
						// DBJobQueue¸¦ ÅëÇØ¼­ CHAR_SC_SELECT(charInfo,posInfo,...) °¡ Àü¼ÛµÈ´Ù.
						return;
					}
					GetDBJobQueueEx()->Free(pMsg);
				}
			}
		}
	}

	// LT_ERROR_FAILED
	CPacketComposer packet(WORLD_SC_ENTER);
	packet.PushBack(resultCode);
	SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(WORLD_CS_LEAVE,pPC)
{
	SET_PLAYSTEP(pSessionContext,PLAYSTEP_LOGOUT);

	USERID			uid;
	PASSPORT		passport;

	GETVALUE(uid);
	GETVALUE(passport);

	CLTAutoPtr<CPC> apPC(pPC);

	CPacketComposer packet(WORLD_SC_LEAVE);
	packet << (RESULTCODE)LT_NO_ERROR;
	SENDPACKET2(pPC,packet);
}
DEFINE_PACKET_END()

// 2006.07.18 dhpark EnterStage()°¡ ÀÌ ±â´ÉÀ» ´ë½ÅÇÏ´Â ±¸Á¶·Î º¯°æÇÕ´Ï´Ù.
// Å¬¶óÀÌ¾ðÆ®¿¡¼­ º¸³»Áö ¾Ê¾Æ¾ßÇÏ´Â ÆÐÅ¶ÀÔ´Ï´Ù.
DEFINE_PACKET_PROC2(GAME_CS_START,pPC)
{
	//CLTAutoPtr<CPC> apPC(pPC);

	//SET_PLAYSTEP(pSessionContext,PLAYSTEP_PLAYING);

	//RESULTCODE resultCode = LT_NO_ERROR;

	//if(pPC)
	//{
	//	CPacketComposer packet(GAME_SC_START);
	//	packet << resultCode;
	//	SENDPACKET2(pPC,packet);

	//	// 2005.12.22 dhpark Å¬¶óÀÌ¾ðÆ®ÀÇ ·ÎµùÀÌ ³¡³ª°í PC¸¦ ¸Ê¿¡ Ãß°¡ÇÕ´Ï´Ù.
	//	pPC->EnterMap(pPC->GetStageID(),pPC->GetMapGroupID(),(UINT)pPC->GetPosX(),(UINT)pPC->GetPosY());

	//	// 2005.12.22 dhpark ¸Ê¿¡ Ãß°¡µÈ PC´Â CMovingObject::Synch()¿¡ ÀÇÇØ¼­ ÁÖÀÇ»ç¶÷µé¿¡°Ô ¾Ë·ÁÁö°í ÁÖÀ§»ç¶÷µéÀÇ Á¤º¸¸¦ ¹Þ½À´Ï´Ù.
	//	// ±×·¡¼­ ÇöÀç ÁÖ¼®Ã³¸® ÈÄ Å×½ºÆ®ÇÒ ¿¹Á¤
	//	/*
	//	CPCMain pcMain;
	//	if(pcMain.MakePacket(pPC,NAV_SC_INSIGHT,packet))
	//	{
	//		CPCMain::SendPacketToAroundRegions(pPC,packet,pPC->GetID());
	//		resultCode = LT_NO_ERROR;
	//	}
	//	else
	//	{
	//		resultCode = LT_ERROR_FAILED;
	//	}

	//	pcMain.RecvPacketFromAroundPCs(pPC,NAV_SC_INSIGHT,true);
	//	*/

	//	// 2005.11.01 dhpark ½Ã½ºÅÛ»óÅÂ¸¦ ÇÃ·¹ÀÌÁßÀ¸·Î º¯°æ
	//	pPC->SetDoing(DOING_PLAY);
	//}
}
DEFINE_PACKET_END()

// OnDisconnect --> MsgQ --> MainLogicThread
DEFINE_PACKET_PROC(WORLD_SS_LEAVE)
{
	// 2005.12.21 dhpark *** ÁÖÀÇ : ÀÌ¹Ì pSessionContext°¡ »èÁ¦µÇ¾úÀ¸¹Ç·Î Àý´ë »ç¿ëÇÏÁö ¸¶¼¼¿ä. ^^
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32 uiInstanceID;
	UINT32 uiSessionID;

	GETVALUE(uiInstanceID);
	GETVALUE(uiSessionID);

	CPC* pPC = GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
#ifdef __USE_LOGOUT_BLOCK
		if(pPC->GetLogoutBlock())
		{
			pPC->SetLogout();
			return;
		}
#endif 
		//static s_iDisCnt = 0;
		//DebugPrint("PC Disconnect Cnt = %d, CharName = %s[%d]\n", ++s_iDisCnt, pPC->GetName(), pPC->GetCharID());
		//// --------------- end

		pPC->OnDisconnect();

		// 2005.12.22 dhpark PCÀÇ ·Î±×¾Æ¿ô Á¤º¸ÀúÀå½Ã CharID°¡ 0ÀÌ¸é ÀúÀåÇÏÁö ¾Ê½À´Ï´Ù.
		if(0 < pPC->GetCharID())
		{
#ifdef __ADD_CHATROOM		//- 2008.04.14 Hoony
			CIndun* pIndun = GetIndunMgr()->Find(pPC->GetIndunID());
			INDUNIN *pIndunIn = NULL;
			if(pIndun)
				pIndunIn = pIndun->GetIndunIn();
			if(pIndunIn)
			{
				if(pIndunIn->byType == INDUN_TYPE_CHATROOM)	// ÀÌ¹Ì ¾Æ¿ô Ã³¸®µÈ Ä³¸¯ÅÍÀÏ¼öµµ ÀÖÀ¸³ª °­Á¦ Á¾·áµîÀÇ °æ¿ì¸¦ À§ÇÔ.
				{
					CChatRoomIndun *pChatRoomIndun = static_cast<CChatRoomIndun*>(pIndun);
					if(pChatRoomIndun)
					{
						if(pChatRoomIndun->FindRoomMember(pPC->GetCharID()))
						{
							CPCMain::CHATROOM_Out_Processing(pPC, 0, pIndun);
							/*CHATROOM_INFO *pChatRoomInfo = pChatRoomIndun->GetChatRoomInfo();
							if(pChatRoomInfo)
							{
								CPCMain::SendPacket_CHATROOM_GR_OUT(pPC, pIndun->GetID(), pChatRoomInfo->iCategory, 0);
							}*/
						}
					}
				}
			}
			// ´ëÈ­¹æ ¼­¹ö¿¡¼­ Ä³¸¯ÅÍ Á¤º¸ »èÁ¦
			if(pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_UNUSED) && !pPC->CheckPermission(CHEAT_CS_COMMAND))
				CPCMain::SendPacket_CHATROOM_GR_PCINOUT(pPC, g_WorldID, g_ServerID, 0);

			//if( PEERTYPE_SERVER_GS == g_iServerType )		// PC ÇöÀç À§Ä¡Á¤º¸¸¦ ÀÌÀü À§Ä¡ Á¤º¸¿¡ ÀúÀå
			//{
			//	PCSTATUS_POS stPos;
			//	((CPC*)pPC)->MakePos(&stPos);
			//	CPCMain::SendPacket_PCSTATUS_SD_PREVIOUS_POS(pPC, &stPos); // Send To DB
			//}
			//else		// ÀÌÀü À§Ä¡ Á¤º¸¸¦ °¡Á®¿Í »ç¿ëµÉ À§Ä¡ Á¤º¸¿¡ °»½Å½ÃÅ²´Ù.
			//{
			//	CPCMain::SendPacket_PCSTATUS_SD_MERGING_POS_WITH_PREV_POS(pPC);

			//	// CHATROOM_SC_OUT (´ëÈ­¹æ ÅðÀå ¿äÃ»ÀÚ¿¡°Ô °á°ú Åëº¸.)
				//CPCMain::SendPacket_CHATROOM_SC_OUT(pPC, 0);
			//}
#endif
			// WORLD_SC_LEAVE and NAV_SC_OUTOFSIGHT Àü¼Û
			// PCÀÇ °»½Å Á¤º¸µé ÀúÀå.
			CPCMain::LeaveGameWorld(pPC,uiSessionID, false);

			// *** ÁÖÀÇ -- À§ÀÇ LeaveGameWorld()ÇÔ¼ö¿¡ PCÀÇ »óÅÂ¸¦ °¡Áö°í ÀúÀå¿©ºÎ¸¦ °áÁ¤ÇÏ´Â ÄÚµå°¡ ÀÖÀ¸¹Ç·Î
			//			   ²À LeaveGameWorld()ÈÄ¿¡ »óÅÂ¸¦ ·Î±×¾Æ¿ôÀ¸·Î º¯°æÇØ¾ßÇÕ´Ï´Ù.
			pPC->SetDoing(DOING_LOGOUT);
		}
		else // ÀúÀåÀ» ¾ÈÇÏ¸é MServer¿¡ À¯ÀúÁ¤º¸¸¦ »èÁ¦ÇÏ¶ó°í Áï½Ã º¸³À´Ï´Ù.
		{
			pPC->SetDoing(DOING_LOGOUT);

			// logout ·Î±× ³²±è
			{
				TCHAR szUserID[20],szCharID[20];
				_itot(pPC->GetUserID(),szUserID,10);
				_itot(pPC->GetCharID(),szCharID,10);
				Log_Connect(szUserID,szCharID,pPC->GetName(),false,true);
			}

			// MServer¿¡ ¾Æ¿ôÆÐÅ¶À» ¼Û½ÅÇÕ´Ï´Ù.
			CPacketComposer packet(USER_GM_OUT);
			packet << pPC->GetUserID();
			packet << g_ServerID;
			packet << uiSessionID;
			g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		
			GetPCMgr()->Logout(uiInstanceID);		// PCMgr::LogoutPCs()¿¡¼­ Ã³¸®
		}
	}
	else
	{
		if(0 == uiInstanceID)
		{
			char szError[512] = {0,};
			sprintf(szError, "**********  DEFINE_PACKET_PROC(WORLD_SS_LEAVE) -- if(0 == uiInstanceID)\n");
			SC_ERROR(szError);
			sprintf(szError, "    uiSessionID = %u\n", uiSessionID);
			SC_ERROR(szError);

			if(uiSessionID)
			{
				CPC* pPC = GetPCMgr()->FindBySessionID(uiSessionID);
				if(pPC)
				{
					ErrorLog("**********  DEFINE_PACKET_PROC(WORLD_SS_LEAVE) -- if(pPC) uiSessionID=[%u], InstanceID = %u, uiUserID = %u\n",uiSessionID,
						pPC->GetID(), pPC->GetUserID());
				}
			}
		}
	}
}
DEFINE_PACKET_END()


//////////////////////////////////////////////////////////////////////////
//
//
// DATABASE -> GAMESERVER
//
//

// DBJobQThread --> MsgQ --> LogicThread
DEFINE_PACKET_PROC(PCSTATUS_DS_LOGOUT)
{
	CHARID	charID = 0;
	UINT32	uiSessionID;

	GETVALUE(charID);
	GETVALUE(uiSessionID);

	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		// logout ·Î±× ³²±è
		{
			TCHAR szUserID[20],szCharID[20];
			_itot(pPC->GetUserID(),szUserID,10);
			_itot(pPC->GetCharID(),szCharID,10);
			Log_Connect(szUserID,szCharID,pPC->GetName(),false,true);
		}

		// MServer¿¡ ¾Æ¿ôÆÐÅ¶À» ¼Û½ÅÇÕ´Ï´Ù.
		CPacketComposer packet(USER_GM_OUT);
		packet << pPC->GetUserID();
		packet << g_ServerID;
		packet << uiSessionID;
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

		GetPCMgr()->Logout(pPC->GetID());
	}
	else
	{
		ErrorLog("******PCSTATUS_DS_LOGOUT:: if(!pPC) -- uiSessionID = %u, charID = %u\n", uiSessionID, charID);
	}
}
DEFINE_PACKET_END()


// PC Á¤º¸ ·Îµù.
DEFINE_PACKET_PROC(WORLD_DS_ENTER_BASIC)
{
	INSTANCE_ID iInstanceID = 0;
	USERID		iUserID = 0;
	DBDataPC	tPCData = {0,};
	CHAR	CharName[LEN_NAME+1] ={0,};
	
	GETVALUE(iUserID);
	GETVALUE(iInstanceID);
	GETDATA(CharName, LEN_NAME);
	GETDATA(&tPCData, sizeof(DBDataPC));

	CPC *pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
		if(DOING_LOGIN != pPC->GetDoing()) return;

		pPC->SetUserID(iUserID);
		pPC->SetDBData(&tPCData);
		//pPC->SetBasicInfo(&tPCData);
	}
}
DEFINE_PACKET_END()

// Àü¹®±â¼ú ¼÷·Ãµµ
DEFINE_PACKET_PROC(WORLD_DS_ENTER_PROFESSION)
{
	INSTANCE_ID iInstanceID = 0;
	ITEMMIX_INFO	stItemMixInfo = {0,};

	GETVALUE(iInstanceID);
	GETDATA(&stItemMixInfo, sizeof(ITEMMIX_INFO));

	CPC *pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->GetItemMixInfo()->iLv = stItemMixInfo.iLv;
		pPC->GetItemMixInfo()->iCurExp = stItemMixInfo.iCurExp;
	}
}
DEFINE_PACKET_END()

// PCÀÇ PVP Á¤º¸
DEFINE_PACKET_PROC(WORLD_DS_ENTER_PCPVP)
{
	INSTANCE_ID iInstanceID = 0;
	PVP_STATUS	stPVPStatus = {0,};

	GETVALUE(iInstanceID);
	GETDATA(&stPVPStatus, sizeof(PVP_STATUS));

	CPC *pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->GetPVPStat().iLv = stPVPStatus.iLv;
		pPC->GetPVPStat().iGlory = stPVPStatus.iGlory;
		pPC->GetPVPStat().iPoint = stPVPStatus.iPoint;

	}
}
DEFINE_PACKET_END()

// 2007.12.14 dhpark Account Ã¤³Î¸µÀ» À§ÇÑ ProviderNoÁ¤º¸
DEFINE_PACKET_PROC(WORLD_DS_ENTER_PROVIDERNO)
{
	INSTANCE_ID iInstanceID = 0;
	INT32 iProviderNo = 0;

	GETVALUE(iInstanceID);
	GETVALUE(iProviderNo);

	CPC *pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->SetProviderNo(iProviderNo);
	}
}
DEFINE_PACKET_END()

// À¯·áÈ­ °ü·Ã Ãß°¡ÀûÀÎ Á¤º¸ ·Îµù : for SANDA & BUDDYBUDDY
DEFINE_PACKET_PROC(WORLD_DS_ENTER_ADDITIONAL_INFO)
{
	INSTANCE_ID iInstanceID = 0;
	int iEnableCashshopFlag = FALSE;
	int iGender = 99;
	__int64 iDID = 0;

	DECLARE_VAR(TCHAR,szSSN,MAX_LEN_NAME);
	DECLARE_VAR(TCHAR,szRealName,MAX_LEN_NAME);
	DECLARE_VAR(TCHAR,szDBID,MAX_LEN_ID);

	GETVALUE(iInstanceID);
	GETVALUE(iEnableCashshopFlag);
	GETVALUE(iDID);
	GETVALUE(iGender);
	GETDATA(szSSN, MAX_LEN_NAME);
	GETDATA(szRealName, MAX_LEN_NAME);

	CPC *pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC && iEnableCashshopFlag)
	{
		pPC->SetEnableCashshopFlag(iEnableCashshopFlag);
		pPC->SetDID(iDID);
		pPC->SetRealGender(iGender);
		pPC->SetSSN(szSSN);
		pPC->SetRealName(szRealName);

		GETDATA(szDBID, MAX_LEN_ID);

		//// Account ID °Ë»ç
		//if(0 != stricmp(szDBID, pPC->GetLoginID()))
		//{
		//	pPC->SetLoginID(szDBID);
		//	pSessionContext->SetID(szDBID);
		//}
	}
}
DEFINE_PACKET_END()

// ¾ÆÀÌÅÛ Á¤º¸ ·Îµù.
DEFINE_PACKET_PROC(WORLD_DS_ENTER)
{
	RESULTCODE	resultCode = LT_ERROR_FAILED;
	INSTANCE_ID iInstanceID = 0;
	int			iResult = -1;

	GETVALUE(iInstanceID);
	GETVALUE(iResult);

	CPC *pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
		if(DOING_LOGIN != pPC->GetDoing()) return;


		int Error = ErrNoError;
		if(0 != iResult) Error = ErrDBError;

		if(ErrNoError != Error) 
		{
			// ·Îµù ¿¡·¯ ·Î±× ³²±â±â. 2005. 10. 22 ¼ÕÁ¤ÀÌ
			char szError[512] = {0,};
			sprintf(szError, 
				"Error[%d] : PC WORLD_DS_ENTER [%d, %d, %s, %d, %d, %I64d, %d, %d, %d, %d, %I64d, %d, %d] \n", 
				Error, 
				pPC->GetUserID(),
				pPC->GetCharID(), 
				pPC->GetName(),
				pPC->GetLevel(),
				pPC->GetGender(),
				pPC->GetMoney(),
				pPC->GetClass(),
				pPC->GetRevivalMap(),
				pPC->GetHP(),
				pPC->GetSP(),
				pPC->GetCurrExp(),
				pPC->GetSkillPoint(),
				pPC->GetMapGroupID()
			);

			SC_ERROR(szError);
			DebugPrint(szError);

			resultCode = LT_ERROR_FAILED;
			CPacketComposer packet(WORLD_SC_ENTER);
			packet.PushBack(resultCode);
			SENDPACKET2(pPC,packet);
		}
		else
		{
#ifdef __USE_FIELD_CASH
			pPC->SetHotInfo(g_iHotCashShopMode);
#endif
#ifdef __ADD_UI_CASH
			pPC->SetCash(0, 0);
			// Ä³½¬ Ã¼Å© mijin 20080305
			CPCMain::Proc_CASHSHOP_SS_CASH_INFO(pPC);
#endif
			//if(iError) 
			//{
			//	//osp ¿¡·¯°¡ ¿ÔÀ»¶§ ÀÏ´Ü °ÔÀÓÀº ÁøÇàµÇµµ·Ï ÇÑ´Ù
			//	pPC->SetCash(0, 0);

			//	// MServerÀÇ À¯ÀúÁ¤º¸¸¦ ¾÷µ¥ÀÌÆ®ÇÕ´Ï´Ù.
			//	pPC->GetUser()->uiCharID = pPC->GetCharID();
			//	_tcsncpy(pPC->GetUser()->szID, pPC->GetLoginID(),MAX_LEN_ID);
			//	_tcsncpy(pPC->GetUser()->szCharName, pPC->GetName(),MAX_LEN_NAME);
			//	pPC->GetUser()->uiPCInstanceID = pPC->GetID(); // 2007.06.21 dhpark MS¿¡¼­ Æ¯Á¤PC¿¡ ´ëÇÑ ¾×¼ÇÀ» È¿À²ÀûÀ¸·Î ÇÏ±âÀ§ÇØ¼­ PCÀÇ ÀÎ½ºÅÏ½º¾ÆÀÌµð¸¦ Ãß°¡ÇÕ´Ï´Ù.
			//	pPC->GetUser()->byPCClass = (UINT8)pPC->GetClass();

			//	// Ä³¸¯ÅÍÀÇ °»½ÅÁ¤º¸¸¦ Àç¼³Á¤ÇÕ´Ï´Ù.
			//	pPC->UpdateUserInfo();

			//	CPacketComposer packet(WORLD_GM_ENTER);
			//	packet << iInstanceID;
			//	packet << pPC->GetUserID();
			//	packet.PushBack(pPC->GetUser(), sizeof(ONLINE_USER_INFO));
			//	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			//}

			// MServerÀÇ À¯ÀúÁ¤º¸¸¦ ¾÷µ¥ÀÌÆ®ÇÕ´Ï´Ù.
			pPC->GetUser()->uiCharID = pPC->GetCharID();
			_tcsncpy(pPC->GetUser()->szID, pPC->GetLoginID(),MAX_LEN_ID);
			_tcsncpy(pPC->GetUser()->szCharName, pPC->GetName(),MAX_LEN_NAME);
			pPC->GetUser()->uiPCInstanceID = pPC->GetID(); // 2007.06.21 dhpark MS¿¡¼­ Æ¯Á¤PC¿¡ ´ëÇÑ ¾×¼ÇÀ» È¿À²ÀûÀ¸·Î ÇÏ±âÀ§ÇØ¼­ PCÀÇ ÀÎ½ºÅÏ½º¾ÆÀÌµð¸¦ Ãß°¡ÇÕ´Ï´Ù.
			pPC->GetUser()->byPCClass = (UINT8)pPC->GetClass();

			// Ä³¸¯ÅÍÀÇ °»½ÅÁ¤º¸¸¦ Àç¼³Á¤ÇÕ´Ï´Ù.
			pPC->UpdateUserInfo();

			CPacketComposer packet(WORLD_GM_ENTER);
			packet << iInstanceID;
			packet << pPC->GetUserID();
			packet.PushBack(pPC->GetUser(), sizeof(ONLINE_USER_INFO));
			g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

		}
	}		
}
DEFINE_PACKET_END()

// DB Item µ¥ÀÌÅ¸¸¦ ¸Þ¸ð¸®¿¡ ¹Ý¿µÇÑ´Ù.
DEFINE_PACKET_PROC(WORLD_DS_ENTER_ITEM)
{
	USERID				iUserID = 0;
	int					iNumOfDBPCItem = 0;
	DBPCItem			tPCItem = {0,};
	TIMESTAMP_STRUCT	CurrTime = {0,	};
	CHAR				CharName[LEN_NAME+1] ={0,};

	GETVALUE(iUserID);
	GETDATA(CharName, LEN_NAME);
	GETDATA(&CurrTime, sizeof(TIMESTAMP_STRUCT));
	GETVALUE(iNumOfDBPCItem);

	if(iNumOfDBPCItem > 0)
	{
		CPC *pPC = GetPCMgr()->Find(CharName);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
			if(DOING_LOGIN != pPC->GetDoing()) return;

			for(int i= 0; i< iNumOfDBPCItem; ++i)
			{
				GETDATA(&tPCItem, sizeof(DBPCItem));
				if(tPCItem.ItemData.iTimeType == 1) // Á¤¾×Á¦ÀÎ °æ¿ì ³²Àº ½Ã°£ Á¦°è»ê
				{
					tm tmStartTime = {
							tPCItem.ItemData.StartTime.second,
							tPCItem.ItemData.StartTime.minute,
							tPCItem.ItemData.StartTime.hour,
							tPCItem.ItemData.StartTime.day,
							tPCItem.ItemData.StartTime.month-1,
							tPCItem.ItemData.StartTime.year-1900,0,0
					};

					tm tmCurrTime = {
							CurrTime.second,
							CurrTime.minute,
							CurrTime.hour,
							CurrTime.day,
							CurrTime.month-1 ,
							CurrTime.year-1900,0,0
					};

					time_t tStartTime = mktime(&tmStartTime);
					time_t tEndTime = tStartTime + tPCItem.ItemData.iLifeTime;
					time_t tCurrTime = mktime(&tmCurrTime);

					// ³²Àº ½Ã°£Á¦°è»ê
					if(tCurrTime < tEndTime )
						tPCItem.ItemData.iLifeTime = tEndTime - tCurrTime;
					else 
						tPCItem.ItemData.iLifeTime = 0;

				}
				pPC->LoadItem(&tPCItem, CurrTime);
			}
		}
	}
}
DEFINE_PACKET_END()

// DB Effect µ¥ÀÌÅ¸¸¦ ¸Þ¸ð¸®¿¡ ¹Ý¿µÇÑ´Ù.
DEFINE_PACKET_PROC(WORLD_DS_ENTER_EFFECT)
{
	INSTANCE_ID iInstanceID = 0;
	int			iNumOfDBPCEffect = 0;
	EFFECT_DATA	tPCEffect[20] = {0,};

	GETVALUE(iInstanceID);
	GETVALUE(iNumOfDBPCEffect);

	//CPCMain pcMain;

	if(iNumOfDBPCEffect > 20)
	{
		/** ¹Ì°á : ·Î±× */
		iNumOfDBPCEffect= 20;
	}
	GETDATA(&tPCEffect, sizeof(EFFECT_DATA)*iNumOfDBPCEffect);
	if(iNumOfDBPCEffect > 0)
	{
		CPC *pPC = GetPCMgr()->Find(iInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
			if(DOING_LOGIN != pPC->GetDoing()) return;

			for(int i= 0; i< iNumOfDBPCEffect; ++i)
			{
				CPCMain::SetCharEffect(pPC, tPCEffect[i], false);
			}
		}
	}
}
DEFINE_PACKET_END()


// ÄðÅ¸ÀÓ ·Îµù
DEFINE_PACKET_PROC(WORLD_DS_ENTER_COOLTIME)
{
	INSTANCE_ID		iInstanceID = 0;
	int				iNumOfDBPCCoolTime = 0;
	COOLTIME_DATA	tPCCoolTime[100] = {0,};

	GETVALUE(iInstanceID);
	GETVALUE(iNumOfDBPCCoolTime);

	if(iNumOfDBPCCoolTime > 100)
	{
		/** ¹Ì°á : ·Î±× */
		iNumOfDBPCCoolTime= 100;
	}
	GETDATA(&tPCCoolTime, sizeof(COOLTIME_DATA)*iNumOfDBPCCoolTime);
	if(iNumOfDBPCCoolTime > 0)
	{
		CPC *pPC = GetPCMgr()->Find(iInstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
			if(DOING_LOGIN != pPC->GetDoing()) return;

			for(int i= 0; i< iNumOfDBPCCoolTime; ++i)
			{
				if(tPCCoolTime[i].iApplyCoolTime > 0)
				{
				
#ifdef __USE_UINT64_TIMER
					APPLY_COOL_TIME ApplyCoolTime = tPCCoolTime[i].iApplyCoolTime + GetTimerQueue()->TimerGetTickCount();
#else
					APPLY_COOL_TIME ApplyCoolTime = tPCCoolTime[i].iApplyCoolTime + GetCurrentTime();
#endif

					pPC->m_CoolTimeHandler.ApplyCoolTime(tPCCoolTime[i].iCoolTimeID, ApplyCoolTime);


					//Å¬¶óÀÌ¾ðÆ®¿¡ º¸³»±â À§ÇØ ÀúÀåÇÑ´Ù.
					//±âÁ¸ÀÇ mapÀº gettickcount¸¦ ÇÕ»ê¿¡¼­ ³Ö°Ô µÇ¾îÀÖ¾î¼­
					pPC->m_CoolTimeHandler.SaveCoolTime(tPCCoolTime[i]);
				}
			}
		}
	}
}
DEFINE_PACKET_END()



// ½ºÅ³ Á¤º¸ ·Îµù
DEFINE_PACKET_PROC(WORLD_DS_ENTER_SKILL)
{
	USERID		iUserID = 0;
	CHAR	CharName[LEN_NAME+1] ={0,};
	int iNumOfDBPCSkill;

	GETVALUE(iUserID);
	GETDATA(CharName, LEN_NAME);
	GETVALUE(iNumOfDBPCSkill);
	
	CHAR_SKILL tCharSkill = {0,};
	
	//CPCMain pcMain;
	if(iNumOfDBPCSkill > 0)
	{
		CPC *pPC = GetPCMgr()->Find(CharName);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
			if(DOING_LOGIN != pPC->GetDoing()) return;

			for(int i= 0; i< iNumOfDBPCSkill; ++i)
			{
				GETDATA(&tCharSkill, sizeof(CHAR_SKILL));

				CSkill *pSkill = pPC->GetSkill(tCharSkill.iSkillID);
				if(pSkill)
				{
					pSkill->Learn(tCharSkill.iSkillID, tCharSkill.iSkillLv, tCharSkill.iSkillNo);
					pPC->SetLastSkillNo(pSkill->GetNo());
				}
				else
				{
					pSkill = new CSkill;
					if(pSkill)
					{
						pSkill->Learn(tCharSkill.iSkillID, tCharSkill.iSkillLv, tCharSkill.iSkillNo);
						pPC->SetLastSkillNo(pSkill->GetNo());
						pPC->AddSkillList(pSkill);
					}
					else
					{
						/* ½ºÅ³ ¸®´º¾ó ¹Ì°á : ·Î±×*/
					}
				}
				CPCMain::UsePassiveSkill(pPC, pSkill); // ³»ºÎ¿¡¼­ ÆÐ½ÃºÎ ½ÃÅ³ÀÎÁö¸¦ °Ë»ç.
			}
		}
	}

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(WORLD_DS_ENTER_QUICKSLOT)
{
	INSTANCE_ID InstanceID = 0;
	QUICK_SLOT	arrQuickSlotPack[MAX_QUICK_SLOT] = {0,};

	GETVALUE(InstanceID);
	GETDATA(arrQuickSlotPack, sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	memcpy(pPC->GetQuickSlotInfo().m_QuickSlot, arrQuickSlotPack, sizeof(QUICK_SLOT)*MAX_QUICK_SLOT);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_SLOT)
{
	CHAR CharName[LEN_NAME+1]={0,};
	CONTAINER_SLOT_INFO ExtendInfo[DB_MAX_EXTEND_CONTANER_INFO] ={CONTAINER_TYPE_INVALID,0,0,} ;

	GETDATA(CharName, LEN_NAME);
	GETDATA(ExtendInfo, sizeof(CONTAINER_SLOT_INFO)*DB_MAX_EXTEND_CONTANER_INFO);

	CPC *pPC = GetPCMgr()->Find(CharName);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
		if(DOING_LOGIN != pPC->GetDoing()) return;

		// i : Container Type
		for(int i = 0; i< DB_MAX_EXTEND_CONTANER_INFO ; ++i)
		{
			// Ã¢°í Å¸ÀÔÀ» Á¦¿ÜÇÑ Å¸ÀÔÀ» ¼¼ÆÃÇÑ´Ù.
			if((CONTAINER_TYPE)i != STORAGE && ExtendInfo[i].iOptionalSlot)
			{
				CContainer *pContainer = pPC->GetContainer((CONTAINER_TYPE)i);

				if(!pContainer) return;

				pContainer->ExtendSlot(ExtendInfo[i].iOptionalSlot);

			}
		}
	}

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_WORLDSHARED)
{
	INSTANCE_ID InstanceID = 0;
	UINT64		uiStorageMoney = 0;
	int			iOptionalSlot = 0;

	GETVALUE(InstanceID);
	GETVALUE(uiStorageMoney);
	GETVALUE(iOptionalSlot);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	pPC->SetStorageMoney(uiStorageMoney);

	CContainer *pContainer = pPC->GetContainer(STORAGE);
	if(!pContainer) return;
	if(iOptionalSlot > 0)
		pContainer->ExtendSlot(iOptionalSlot);

	//CPCMain pcMain;
	//pcMain.ExtendedContainer(pPC, STORAGE, iOptionalSlot);

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_FESTIVAL)
{
#ifdef __USE_FESTIVAL
	INSTANCE_ID InstanceID	= 0;
	FESTIVAL	tFestival	= {0,};
	
	GETVALUE(InstanceID);
	GETDATA(&tFestival, sizeof(FESTIVAL));
	
	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	// ÃÖÁ¾ ÇÃ·¡ÀÌ Çß´ø ·Î±ä ½Ã°£ ¼¼ÆÃÇÏ±â.
 	pPC->SetFestival(tFestival);
	//CPCMain pcMain;
	if(!CPCMain::SendSaveLastLoginTime(pPC))
	{
		return ;
	}
#endif

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_TITLE)
{
	// ÀÌÆÐÅ¶Àº ¿©·¯¹ø ¿Ã ¼ö ÀÖ½À´Ï´Ù. ÆÐÅ¶´ç ÃÖ´ë¼ö¸¸Å­¸¸ ¼Û½ÅÇÏ±â¶§¹®ÀÔ´Ï´Ù. ÃÊ±âÈ­±ÝÁö

	INSTANCE_ID InstanceID = 0;
	int			iCount = 0;
	UINT32		uiTitleID = 0;

	GETVALUE(InstanceID);
	GETVALUE(iCount);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	for(int i=0; i<iCount; i++)
	{
		GETVALUE(uiTitleID);
		if(!pPC->GetTitleList()->Add(uiTitleID))
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(WORLD_DS_ENTER_TITLE) -- if(!pPC->GetTitleList()->Add(uiTitleID)) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiTitleID = %u\n", pPC->GetName(), pPC->GetCharID(), uiTitleID);
			SC_ERROR(szError);
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_QUEST)
{
	// ÀÌÆÐÅ¶Àº ¿©·¯¹ø ¿Ã ¼ö ÀÖ½À´Ï´Ù. ÆÐÅ¶´ç ÃÖ´ë¼ö¸¸Å­¸¸ ¼Û½ÅÇÏ±â¶§¹®ÀÔ´Ï´Ù. ÃÊ±âÈ­±ÝÁö

	INSTANCE_ID InstanceID = 0;
	int			iCount = 0;
	QUEST		stQuest = {0,};

	GETVALUE(InstanceID);
	GETVALUE(iCount);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	// PCMainÀÇ ÇÔ¼ö·Î ¸¸µé°æ¿ì ÆÄ¶ó¹ÌÅÍ·Î ¸®½ºÆ®¸¦ º¸³»´Â°ÍÀÌ ºñÈ¿À²ÀûÀ¸·Î ÆÇ´ÜµÇ¾î Á÷Á¢ PC¿¡ Á¢±ÙÇÏ¿© ÀúÀåÇÏµµ·Ï Ã³¸®ÇÔ
	QUEST* pQuest = NULL;
	for(int i=0; i<iCount; i++)
	{
		GETDATA(&stQuest, sizeof(QUEST));
		pQuest = new QUEST;
		*pQuest = stQuest;
		if(!pPC->GetQuestList()->Add(stQuest.uiQuestID, pQuest))
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(WORLD_DS_ENTER_QUEST) -- if(!pPC->GetQuestList()->Add(stQuest.uiQuestID, pQuest)) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiQuestID = %u\n", pPC->GetName(), pPC->GetCharID(), stQuest.uiQuestID);
			SC_ERROR(szError);
			delete pQuest;
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_MISSION)
{
	// ÀÌÆÐÅ¶Àº ¿©·¯¹ø ¿Ã ¼ö ÀÖ½À´Ï´Ù. ÆÐÅ¶´ç ÃÖ´ë¼ö¸¸Å­¸¸ ¼Û½ÅÇÏ±â¶§¹®ÀÔ´Ï´Ù. ÃÊ±âÈ­±ÝÁö

	INSTANCE_ID InstanceID = 0;
	int			iCount = 0;
	MISSION		stMission = {0,};

	GETVALUE(InstanceID);
	GETVALUE(iCount);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	// PCMainÀÇ ÇÔ¼ö·Î ¸¸µé°æ¿ì ÆÄ¶ó¹ÌÅÍ·Î ¸®½ºÆ®¸¦ º¸³»´Â°ÍÀÌ ºñÈ¿À²ÀûÀ¸·Î ÆÇ´ÜµÇ¾î Á÷Á¢ PC¿¡ Á¢±ÙÇÏ¿© ÀúÀåÇÏµµ·Ï Ã³¸®ÇÔ
	MISSION* pMission = NULL;
	for(int i=0; i<iCount; i++)
	{
		GETDATA(&stMission, sizeof(MISSION));
		pMission = new MISSION;
		*pMission = stMission;
		if(!pPC->GetMissionList()->Add(stMission.uiMissionType, stMission.uiValueID, pMission))
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(WORLD_DS_ENTER_MISSION) -- if(!pPC->GetMissionList()->Add(stMission.uiMissionType, stMission.uiValueID, pMission)) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], uiMissionType = %d, uiValueID = %u\n", pPC->GetName(), pPC->GetCharID(), stMission.uiMissionType, stMission.uiValueID);
			SC_ERROR(szError);
			delete pMission;
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_WISH)
{
	// ÀÌÆÐÅ¶Àº ¿©·¯¹ø ¿Ã ¼ö ÀÖ½À´Ï´Ù. ÆÐÅ¶´ç ÃÖ´ë¼ö¸¸Å­¸¸ ¼Û½ÅÇÏ±â¶§¹®ÀÔ´Ï´Ù. ÃÊ±âÈ­±ÝÁö

	INSTANCE_ID InstanceID = 0;
	int			iCount = 0;
	int			iPackageID = 0;

	GETVALUE(InstanceID);
	GETVALUE(iCount);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	for(int i=0; i<iCount; i++)
	{
		GETVALUE(iPackageID);

		// ÆÐÅ°Áö ¾ÆÀÌµð°¡ ¾ø´Ù¸é DB¿¡¼­ »èÁ¦ÇÏ°í ¸ñ·Ï¿¡ Ãß°¡ÇÏÁö ¾Ê½À´Ï´Ù.
		CCashShopInfo* pPackageInfo = GetCashShopInfoManager()->GetPackageInfo(iPackageID);
		if(!pPackageInfo)
		{
			CPCMain::SendPacket_CASHSHOP_SD_WISH_DEL(pPC, iPackageID);		// DBÀúÀå
			continue;
		}

		if(!pPC->GetWishList()->Add(iPackageID))
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_PACKET_PROC(WORLD_DS_ENTER_WISH) -- if(!pPC->GetWishList()->Add(iPackageID)) *** Fatal Error ***\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], iPackageID = %d\n", pPC->GetName(), pPC->GetCharID(), iPackageID);
			SC_ERROR(szError);
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_WAYPOINT)
{
	INSTANCE_ID InstanceID = 0;
	int			arrWayPoint[WAYPOINT_SIZE_DATA] = {0,};

	GETVALUE(InstanceID);
	GETDATA(arrWayPoint, sizeof(int)*WAYPOINT_SIZE_DATA);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	pPC->SetWayPoint(arrWayPoint);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_GUILD)
{
	INSTANCE_ID InstanceID = 0;
	DBPCGUILD stDBPCGuild;
	memset(&stDBPCGuild, 0, sizeof(DBPCGUILD));

	GETVALUE(InstanceID);
	GETDATA(&stDBPCGuild, sizeof(DBPCGUILD));

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	// DB¿¡¼­ °¡Á®¿Â µ¥ÀÌÅÍ·Î PC¿ë µ¥ÀÌÅÍ¸¦ ¼³Á¤ÇÕ´Ï´Ù. ½Ã°£°è»ê µîµî...
	pPC->SetGuild(&stDBPCGuild);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_EVENTMISSION)
{
	INSTANCE_ID InstanceID = 0;
	int			arrMissionFlag[MAX_EVENT_MISSION_DATA] = {0,};

	GETVALUE(InstanceID);
	GETDATA(arrMissionFlag, sizeof(int)*MAX_EVENT_MISSION_DATA);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// DOING_LOGIN»óÅÂ¿¡¼­¸¸ DBÁ¤º¸¸¦ ¼³Á¤ÇÕ´Ï´Ù.
	if(DOING_LOGIN != pPC->GetDoing()) return;

	pPC->SetMissionFlag(arrMissionFlag);
}
DEFINE_PACKET_END()

#ifdef __ADD_WEDDINGDEFINE_PACKET_PROC(WORLD_DS_ENTER_MARRIAGE){	INSTANCE_ID			InstanceID = 0;
	DBMARRIAGE			stDBMarriage;

	memset(&stDBMarriage, 0, sizeof(stDBMarriage));
	GETVALUE(InstanceID);
	GETDATA(&stDBMarriage, sizeof(stDBMarriage));

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	if(DOING_LOGIN != pPC->GetDoing()) return;

	if (stDBMarriage.uiMarriageID == 0)//	Ã»ÓÐ½á»éÐÅÏ¢£¬·µ»Ø
	{
		return ;
	}
	//	ÉèÖÃÍæ¼Ò½á»éÐÅÏ¢
	t_Marriage_Info MarriageInfo;
	memset(&MarriageInfo, 0, sizeof(MarriageInfo));
	if (pPC->GetCharID() == stDBMarriage.uiCharID1)
	{
		MarriageInfo.charID			= stDBMarriage.uiCharID2;
		MarriageInfo.classID		= stDBMarriage.byClass2;
		MarriageInfo.nLevel			= stDBMarriage.wLevel2;
		memcpy(MarriageInfo.szName, stDBMarriage.szName2, LEN_NAME);
	}
	else
	{
		MarriageInfo.charID			= stDBMarriage.uiCharID1;
		MarriageInfo.classID		= stDBMarriage.byClass1;
		MarriageInfo.nLevel			= stDBMarriage.wLevel1;
		memcpy(MarriageInfo.szName, stDBMarriage.szName1, LEN_NAME);
	}
	//MarriageInfo.iConsanguinityPoint
	MarriageInfo.uMarriageID	= stDBMarriage.uiMarriageID;
	MarriageInfo.uMarriageNo	= stDBMarriage.uiCertificateCode;

	pPC->GetMarriageInfo().SetMarriageInfo(MarriageInfo);
	pPC->GetMarriageInfo().SetMarried(true);

	CPacketComposer packet(MARRY_SC_MARRIAGE_INFO);
	t_Marriage_Info_For_Com MarriageInfoToClient;
	memset(&MarriageInfoToClient, 0, sizeof(MarriageInfoToClient));
	MarriageInfoToClient.charID2		= MarriageInfo.charID;
	MarriageInfoToClient.classID2		= MarriageInfo.classID;
	MarriageInfoToClient.nLevel2		= MarriageInfo.nLevel;
	memcpy(MarriageInfoToClient.szName2, MarriageInfo.szName, LEN_NAME);
	MarriageInfoToClient.uMarriageNo	= MarriageInfo.uMarriageNo;
	MarriageInfoToClient.timeMarriage	= MarriageInfo.timeMarriage;
	packet.PushBack(&MarriageInfoToClient, sizeof(MarriageInfoToClient));
	SENDPACKET2(pPC, packet);
}DEFINE_PACKET_END()

DEFINE_PACKET_PROC(WORLD_DS_ENTER_DIVORCE){
	INSTANCE_ID			InstanceID = 0;
	UINT32				iNumOfDBDivorce;	// ÊýÁ¿
	DBDIVORCEINFO		arrDBDivorcePack[MAX_DBDIVORCE_COUNT];	// ½á»éÐÅÏ¢

	memset(&arrDBDivorcePack, 0, sizeof(arrDBDivorcePack));

	GETVALUE(InstanceID);
	GETVALUE(iNumOfDBDivorce);

	if (iNumOfDBDivorce < 0)
		return;
	if (iNumOfDBDivorce >= MAX_DBDIVORCE_COUNT)		iNumOfDBDivorce	= MAX_DBDIVORCE_COUNT;

	if (iNumOfDBDivorce > 0)
	{
		GETDATA(arrDBDivorcePack, sizeof(arrDBDivorcePack[0])*iNumOfDBDivorce);
	}

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	if(DOING_LOGIN != pPC->GetDoing()) return;
	for (BYTE byIndex = 0; byIndex < iNumOfDBDivorce; ++byIndex)
	{
		//	¸øÍæ¼Ò²¹³¥ÎïÆ·
		CPCMain::DivorceCompensate(pPC, arrDBDivorcePack[byIndex]);
	}
}
DEFINE_PACKET_END()
#endif
/////////////////////////////////////////////////////////////////////////
//
//
//
//// °ÔÀÓ °¡µå ÀÎÁõ ¿äÃ»¿¡ ´ëÇÑ Å¬¶óÀÌ¾ðÆ®ÀÇ ÀÀ´ä Ã³¸®
//DEFINE_PACKET_PROC(NRPTOECT_CS_CHECK_RES)
//{
//	if(pSessionContext && pSessionContext->pCSA)
//	{
//		memset(&pSessionContext->pCSA->m_AuthAnswer,0,sizeof(GG_AUTH_DATA));
//		GETDATA(pSessionContext->pCSA->m_AuthAnswer,sizeof(GG_AUTH_DATA));
//
//		DWORD dwRet = pSessionContext->pCSA->CheckAuthAnswer();
//		if(dwRet != 0)
//		{
//			ErrorLog("NRPTOECT_CS_CHECK_RES : pCSA->CheckAuthAnswer() failed. error=[%d]\n",dwRet);
//			return;
//		}
//	}
//	else
//	{
//		// socket close
//	}
//
//	CPacketComposer packet(NRPTOECT_CS_CHECK_RES);
//	packet << resultCode;
//	SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
//}
//DEFINE_PACKET_END()
// PCÀÇ WEDDING Á¤º¸
DEFINE_PACKET_PROC(WORLD_DS_ENTER_PCWEDDING)
{
	INSTANCE_ID			iInstanceID = 0;
	DBDataPCWedding		tPCWeddingData = {0,};

	TIMESTAMP_STRUCT	initPartingTime = {0,	};

	GETVALUE(iInstanceID);
	GETDATA(&tPCWeddingData, sizeof(DBDataPCWedding));

	CPC *pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->GetWedding()->SetStatus(tPCWeddingData.uiStatus);

		if(tPCWeddingData.uiPartingNum > 0 && tPCWeddingData.uiPartingNum/60 < GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_PENALTY_TIME))
		{
			pPC->GetWedding()->SetPartingNum(tPCWeddingData.uiPartingNum);
			pPC->GetWedding()->SetPartingTime(tPCWeddingData.tmPartingTime);
		}
		else
		{
			pPC->GetWedding()->SetPartingNum(GET_GLOBAL_VALUE(LOGIC_VALUE_WEDDING_PARTING_PENALTY_TIME)*60);
			pPC->GetWedding()->SetPartingTime(initPartingTime);
		}
		
		if(pPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE)
		{
			if(pPC->GetCharID() == tPCWeddingData.uiCharID1)
			{
				pPC->GetWedding()->SetLP(tPCWeddingData.uiLP1);
				pPC->GetWedding()->SetPartName(tPCWeddingData.szName2, LEN_NAME+1);
				pPC->GetWedding()->SetPartCharID(tPCWeddingData.uiCharID2);
			}
			else if(pPC->GetCharID() == tPCWeddingData.uiCharID2)
			{
				pPC->GetWedding()->SetLP(tPCWeddingData.uiLP2);
				pPC->GetWedding()->SetPartName(tPCWeddingData.szName1, LEN_NAME+1);
				pPC->GetWedding()->SetPartCharID(tPCWeddingData.uiCharID1);
			}
			else
				return;

			pPC->GetWedding()->SetPartingNum(tPCWeddingData.uiPartingNum);
			pPC->GetWedding()->SetPartingTime(tPCWeddingData.tmPartingTime);
		}
		else
		{
			pPC->GetWedding()->SetLP(tPCWeddingData.uiLP1);
			pPC->GetWedding()->SetPartName(tPCWeddingData.szName2, LEN_NAME+1);
			pPC->GetWedding()->SetPartCharID(tPCWeddingData.uiCharID1);
		}

		pPC->GetWedding()->SetLv(tPCWeddingData.uiLv);
		pPC->GetWedding()->SetLPM(tPCWeddingData.uiLPM);

		if(pPC->GetWedding()->GetStatus() != WEDDING_STATUS_NONE && pPC->GetWedding()->SetInitLv()) //·¹º§ÀÌ º¯°æµÇ¾îÀÖÀ»°æ¿ì µðºñ¿¡ ¾÷µ¥ÀÌÆ®º¸³½´Ù
			CPCMain::SendPacket_WEDDING_SD_LEVELUP(pPC);

		pPC->GetWedding()->SetDay(tPCWeddingData.iDay);

		pPC->GetWedding()->SetLPMUpdateDay(tPCWeddingData.iLPMUpdateDay);

		pPC->GetWedding()->SetChat((bool)tPCWeddingData.uiChat);
	
	}

}
DEFINE_PACKET_END()
