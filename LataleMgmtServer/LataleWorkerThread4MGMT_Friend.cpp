// // LataleWorkerThread4MGMT_Noti.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"

#include "OnlineFriendManager.h"
#include "GuildManager.h"

DEFINE_PACKET_PROC(FRIEND_GM_ADD)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32	uiRequesterUserID = 0;
	UINT32	uiRequesterCharID = 0;
	TCHAR	szRequesterName[LEN_NAME+1] = {0,};
	TCHAR	szAccepterName[LEN_NAME+1] = {0,};

	GETVALUE(uiRequesterUserID);
	GETVALUE(uiRequesterCharID);
	GETDATA(szRequesterName, LEN_NAME);
	GETDATA(szAccepterName, LEN_NAME);

	// 요청자
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiRequesterUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ADD -- if(!pUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiRequesterUserID = %d, uiRequesterCharID = %d, szRequesterName = %s \n", uiRequesterUserID, uiRequesterCharID, szRequesterName);
		SC_ERROR(szError);
		return;	
	}


	// 친구 정보를 얻기
	COnlineUserInfo* pAccepter = GetOnlineUserListManager()->FindByCharName(szAccepterName);
	if(!pAccepter)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ADD -- if(!pAccepter) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szAccepterName = %s , szRequesterName = %s\n", szAccepterName, szRequesterName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(FRIEND_MG_ADD);
		packet << (GLOBAL_STRING_ID) 5006000; 
		packet << uiRequesterUserID;
		packet << uiRequesterCharID;
		packet.PushBack(szRequesterName, LEN_NAME);
		packet.PushBack(szAccepterName, LEN_NAME);
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pAccepter->GetServerID());
	if(!pServerInfo || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ADD_RECV -- if(!pServerInfo || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiRequesterUserID = %d, uiRequesterCharID = %d, szRequesterName = %s , szAccepterName = %s \n", uiRequesterUserID, uiRequesterCharID, szRequesterName, szAccepterName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(FRIEND_MG_ADD);
		packet << (GLOBAL_STRING_ID) 5006000; 
		packet << uiRequesterUserID;
		packet << uiRequesterCharID;
		packet.PushBack(szRequesterName, LEN_NAME);
		packet.PushBack(szAccepterName, LEN_NAME);
		SENDPACKET_PLAINTEXT(packet);
		return ;
	}

	// MG->GS 친구에게 요청 패킷 보내기
	CPacketComposer packet(FRIEND_MG_ADD_RECV);
	packet << uiRequesterUserID;
	packet << uiRequesterCharID;
	packet.PushBack(szRequesterName, LEN_NAME);
	packet << pAccepter->GetUserID();
	packet << pAccepter->GetCharID();
	packet.PushBack(szAccepterName, LEN_NAME);
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	return;	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(FRIEND_GM_ADD_RECV)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	GLOBAL_STRING_ID iErrorMsg = 0;

	UINT32	uiRequesterUserID = 0;
	UINT32	uiRequesterCharID = 0;
	TCHAR	szRequesterName[LEN_NAME+1] = {0,};
	
	UINT32	uiAccepterUserID = 0;
	UINT32	uiAccepterCharID = 0;
	TCHAR	szAccepterName[LEN_NAME+1] = {0,};

	GETVALUE(iErrorMsg);

	GETVALUE(uiRequesterUserID);
	GETVALUE(uiRequesterCharID);
	GETDATA(szRequesterName, LEN_NAME);

	GETVALUE(uiAccepterUserID);
	GETVALUE(uiAccepterCharID);
	GETDATA(szAccepterName, LEN_NAME);

	// 요청자
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiRequesterUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ADD_RECV -- if(!pUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiRequesterUserID = %d, uiRequesterCharID = %d, szRequesterName = %s \n", uiRequesterUserID, uiRequesterCharID, szRequesterName);
		SC_ERROR(szError);
		return;	
	}

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetServerID());
	if(!pServerInfo || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ADD_RECV -- if(!pServerInfo || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiRequesterUserID = %d, uiRequesterCharID = %d, szRequesterName = %s \n", uiRequesterUserID, uiRequesterCharID, szRequesterName);
		SC_ERROR(szError);

		return ;
	}

	// 요청자에게 요청 결과 보내기
	CPacketComposer packet(FRIEND_MG_ADD);
	packet << iErrorMsg; 
	packet << uiRequesterUserID;
	packet << uiRequesterCharID;
	packet.PushBack(szRequesterName, LEN_NAME);
	packet.PushBack(szAccepterName, LEN_NAME);
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	return;	
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(FRIEND_GM_ACCEPT)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT8   iFlag = 0;
	GLOBAL_STRING_ID iErrorMsg = 0;
	UINT32	uiRequesterUserID = 0;
	UINT32	uiRequesterCharID = 0;
	TCHAR	szRequesterName[LEN_NAME+1] = {0,};
	UINT32	uiAccepterUserID = 0;
	UINT32	uiAccepterCharID = 0;
	TCHAR	szAccepterName[LEN_NAME+1] = {0,};

	GETVALUE(iFlag);
	GETVALUE(iErrorMsg);
	GETVALUE(uiRequesterUserID);
	GETVALUE(uiRequesterCharID);
	GETDATA(szRequesterName, LEN_NAME);
	GETVALUE(uiAccepterUserID);
	GETVALUE(uiAccepterCharID);
	GETDATA(szAccepterName, LEN_NAME);

	FRIEND_INFO friendInfoForRequester = {0,};
	FRIEND_INFO friendInfoForAccepter = {0,};
	//
	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiAccepterUserID);
	if(!pUser)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ACCEPT -- if(!pUser) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiRequesterUserID = %d, uiRequesterCharID = %d, szRequesterName = %s \n", uiRequesterUserID, uiRequesterCharID, szRequesterName);
		SC_ERROR(szError);
		return;	
	}

	// for requester
	friendInfoForRequester.uiClassType	= pUser->GetClassType();
	friendInfoForRequester.uiLevel		= pUser->GetLevel();
	friendInfoForRequester.uiServerID	= pUser->GetServerID();
	friendInfoForRequester.friendCharID = uiAccepterCharID;
	strcpy(friendInfoForRequester.szCharName, szAccepterName);

	// for accepter
	friendInfoForAccepter.friendCharID = uiRequesterCharID;
	strcpy(friendInfoForAccepter.szCharName, szRequesterName);

	// 친구 정보를 얻기
	COnlineUserInfo* pRequester = GetOnlineUserListManager()->Find(uiRequesterUserID);
	if(!pRequester)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ADD -- if(!pRequester) \n");
		SC_ERROR(szError);
		sprintf(szError, "    szAccepterName = %s , szRequesterName = %s\n", szAccepterName, szRequesterName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(FRIEND_MG_ACCEPT);
		packet << iFlag ;
		packet << (GLOBAL_STRING_ID) 5006000; 
		packet.PushBack(szAccepterName, LEN_NAME);
		packet.PushBack(&friendInfoForAccepter, sizeof(FRIEND_INFO));
		SENDPACKET_PLAINTEXT(packet);
		return;	
	}

	friendInfoForAccepter.uiClassType	= pRequester->GetClassType();
	friendInfoForAccepter.uiLevel		= pRequester->GetLevel();
	friendInfoForAccepter.uiServerID	= pRequester->GetServerID();

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pRequester->GetServerID());
	if(!pServerInfo || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS)
	{
		char szError[512] = {0,};
		sprintf(szError, "FRIEND_GM_ADD_RECV -- if(!pServerInfo || pServerInfo->GetServerType() != PEERTYPE_SERVER_GS) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiRequesterUserID = %d, uiRequesterCharID = %d, szRequesterName = %s , szAccepterName = %s \n", uiRequesterUserID, uiRequesterCharID, szRequesterName, szAccepterName);
		SC_ERROR(szError);

		// GS 에 유저없음 결과 보내기
		CPacketComposer packet(FRIEND_MG_ACCEPT);
		packet << iFlag ;
		packet << (GLOBAL_STRING_ID) 5006000; 
		packet.PushBack(szAccepterName, LEN_NAME);
		packet.PushBack(&friendInfoForAccepter, sizeof(FRIEND_INFO));
		SENDPACKET_PLAINTEXT(packet);		
		return ;
	}

	// MG->GS 동의자에게 동의 패킷 보내기
	if(!iErrorMsg)
	{
		CPacketComposer packet(FRIEND_MG_ACCEPT);
		packet << iFlag ;
		packet << iErrorMsg;
		packet.PushBack(szAccepterName, LEN_NAME);
		packet.PushBack(&friendInfoForAccepter, sizeof(FRIEND_INFO));
		SENDPACKET_PLAINTEXT(packet);	
	}

	// MG->GS 요청자에게 수락 패킷 보내기
	if(iFlag == 2 && iErrorMsg == 5006001 ) iErrorMsg = 0;

	CPacketComposer packet(FRIEND_MG_ACCEPT);
	packet << iFlag ;
	packet << iErrorMsg;
	packet.PushBack(szRequesterName, LEN_NAME);
	packet.PushBack(&friendInfoForRequester, sizeof(FRIEND_INFO));
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());

	return;	
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(FRIEND_GM_ACCEPT_RECV)
//{
//	UNREFERENCED_PARAMETER(pSessionContext);
//
//	GLOBAL_STRING_ID iErrorMsg = 0;
//	UINT32	uiRequesterUserID = 0;
//	UINT32	uiRequesterCharID = 0;
//	TCHAR	szRequesterName[LEN_NAME+1] = {0,};
//	TCHAR	szAccepterName[LEN_NAME+1] = {0,};
//
//	GETVALUE(iErrorMsg);
//	GETVALUE(uiRequesterUserID);
//	GETVALUE(uiRequesterCharID);
//	GETDATA(szRequesterName, LEN_NAME);
//	GETDATA(szAccepterName, LEN_NAME);
//
//	// 요청자
//	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiRequesterUserID);
//	if(!pUser)
//	{
//		char szError[512] = {0,};
//		sprintf(szError, "FRIEND_GM_ADD -- if(!pUser) \n");
//		SC_ERROR(szError);
//		sprintf(szError, "   uiRequesterUserID = %d, uiRequesterCharID = %d, szRequesterName = %s \n", uiRequesterUserID, uiRequesterCharID, szRequesterName);
//		SC_ERROR(szError);
//		return;	
//	}
//
//	// GS 에 유저없음 결과 보내기
//	CPacketComposer packet(FRIEND_MG_ADD);
//	packet << iErrorMsg; 
//	packet << uiRequesterUserID;
//	packet << uiRequesterCharID;
//	packet.PushBack(szRequesterName, LEN_NAME);
//	packet.PushBack(szAccepterName, LEN_NAME);
//	SENDPACKET_PLAINTEXT(packet);
//	return;	
//}
//DEFINE_PACKET_END()


// 친구목록상의 캐릭터의 상태(ON-OFF,level,...)
DEFINE_PACKET_PROC(FRIEND_GM_REFRESH_STATUS_REQ)
{
	USERID	uiUserID= 0;
	CHARID	uiCharID = 0;
	UINT8	nFriendCharIDs = 0;
	//UINT8	nFriendCharIDs = 0;
	//CHARID	uiFriendCharIDs[MAX_FRIEND_LIST] = {0,};
	TCHAR	szFriendNames[MAX_FRIEND_LIST][LEN_NAME+1];
	memset(szFriendNames,0,sizeof(szFriendNames));

	
	GETVALUE(uiUserID);
	GETVALUE(uiCharID);
	GETVALUE(nFriendCharIDs);
	nFriendCharIDs = BETWEEN(0,nFriendCharIDs,MAX_FRIEND_LIST);
	if(nFriendCharIDs > 0)
	{
		//GETDATA(uiFriendCharIDs,sizeof(CHARID)*nFriendCharIDs);
		GETDATA(szFriendNames,sizeof(TCHAR)*(LEN_NAME+1)*nFriendCharIDs);
	}

	FRIEND_INFO	friendInfo[MAX_FRIEND_LIST] = {0,};
	int nReturnFriendIDs = 0;
	COnlineFriendManager* pFriendMgr = GetOnlineFriendManager();

	CPacketComposer packet(FRIEND_MG_REFRESH_STATUS_RES);
	packet << uiUserID<< uiCharID;
	for(int i=0;i<nFriendCharIDs;++i)
	{
		//COnlineUserInfo* pUser = GetOnlineUserListManager()->FindByCharID(uiFriendCharIDs[i]);
		COnlineUserInfo* pUser = GetOnlineUserListManager()->FindByCharName(szFriendNames[i]);
		if(pUser)
		{
			_tcsncpy(friendInfo[nReturnFriendIDs].szCharName,pUser->GetCharName(),LEN_NAME);
			friendInfo[nReturnFriendIDs].friendCharID = pUser->GetCharID();

			if(pFriendMgr->IsFriend(uiCharID,pUser->GetCharID()))		//단방향 친구 등록일 경우, 친구 상태 정보 보기 불가
			{
				friendInfo[nReturnFriendIDs].uiClassType = pUser->GetClassType();
				friendInfo[nReturnFriendIDs].uiLevel = (UINT8)pUser->GetLevel();
				friendInfo[nReturnFriendIDs].uiServerID = pUser->GetServerID();
			}
			else
			{
				friendInfo[nReturnFriendIDs].uiClassType = 0;
				friendInfo[nReturnFriendIDs].uiLevel = 0;
				friendInfo[nReturnFriendIDs].uiServerID = 0;
			}
		}
		else
		{
			_tcsncpy(friendInfo[nReturnFriendIDs].szCharName,szFriendNames[i],LEN_NAME);
			friendInfo[nReturnFriendIDs].friendCharID = 0;
			friendInfo[nReturnFriendIDs].uiClassType = 0;
			friendInfo[nReturnFriendIDs].uiLevel = 0;
			friendInfo[nReturnFriendIDs].uiServerID = 0;
		}
		nReturnFriendIDs++;
	}

	packet << (UINT8)nReturnFriendIDs;

	if(nReturnFriendIDs > 0)
		packet.PushBack(&friendInfo,sizeof(FRIEND_INFO)*nReturnFriendIDs);

	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()
