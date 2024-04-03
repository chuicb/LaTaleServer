// LataleWorkerThread_FriendBlockList.cpp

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

DEFINE_PACKET_PROC2(FRIEND_CS_GETLIST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::FriendList_GetList(pPC);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(FRIEND_CS_ADD,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szFriendName,MAX_LEN_NAME);
	GETVALUE(len);
	len = min(len,LEN_NAME);
	GETDATA(szFriendName,len);
	Trim(szFriendName);

	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_FRIEND_CS_ADD(pPC,szFriendName);
	if(iErrorMsg)
		CPCMain::SendPacket_FRIEND_SC_ADD(pPC, iErrorMsg, szFriendName);
}
DEFINE_PACKET_END()

#ifdef __NEW_FRIEND
DEFINE_PACKET_PROC2(FRIEND_CS_ACCEPT, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			iFlag						= 0;				// 0: 취소 1: 거부 2: 동의
	USERID			iRequesterUserID			= 0;
	CHARID			iRequesterCharID			= 0;
	UINT8			iLen						= 0;
	TCHAR			szRequesterName[LEN_NAME+1] = {0,};;

	GETVALUE(iFlag);
	GETVALUE(iRequesterUserID);
	GETVALUE(iRequesterCharID);
	GETVALUE(iLen);
	iLen = min(iLen,LEN_NAME);
	GETDATA(szRequesterName, iLen);

	GLOBAL_STRING_ID iErrorMsg = 0;

	iErrorMsg = CPCMain::Proc_FRIEND_CS_ACCEPT(pPC, iFlag, iRequesterUserID, iRequesterCharID, szRequesterName);

	if(iErrorMsg)
	{
		// For Accepter
		FRIEND_INFO friendInfoForAccepter = {0,};
		strcpy(friendInfoForAccepter.szCharName, szRequesterName);
		CPCMain::SendPacket_FRIEND_SC_ACCEPT(pPC, iErrorMsg, friendInfoForAccepter);

		// For Target
		CPC* pTarget = GetPCMgr()->Find(szRequesterName);
		CLTAutoPtr<CPC> apPC2(pTarget);
		if(!pTarget)
		{
			// 위로 올려보냄
			CPacketComposer packet(FRIEND_GM_ACCEPT);
			packet << iFlag;
			packet << iErrorMsg;
			packet << iRequesterUserID;
			packet << iRequesterCharID;
			packet.PushBack(szRequesterName, LEN_NAME);
			packet << pPC->GetUserID();
			packet << pPC->GetCharID();
			packet.PushBack(pPC->GetName(), LEN_NAME);
			g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

		}
		else
		{
			if(iFlag == 1) iErrorMsg = 5016014;
			FRIEND_INFO friendInfoForRequester = {0,};
			strcpy(friendInfoForRequester.szCharName, pPC->GetName());
			CPCMain::SendPacket_FRIEND_SC_ACCEPT(pTarget, iErrorMsg, friendInfoForRequester);
		}
	}
}
DEFINE_PACKET_END()
#else
DEFINE_PACKET_PROC2(FRIEND_CS_ACCEPT, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			iFlag						= 0;				// 0: 취소 1: 거부 2: 동의
	USERID			iRequesterUserID			= 0;
	CHARID			iRequesterCharID			= 0;
	UINT8			iLen						= 0;
	TCHAR			szRequesterName[LEN_NAME+1] = {0,};;

	GETVALUE(iFlag);
	GETVALUE(iRequesterUserID);
	GETVALUE(iRequesterCharID);
	GETVALUE(iLen);
	iLen = min(iLen,LEN_NAME);
	GETDATA(szRequesterName, iLen);

	GLOBAL_STRING_ID iErrorMsg = 0;

	CPC* pTarget = GetPCMgr()->Find(szRequesterName);
	CLTAutoPtr<CPC> apPC2(pTarget);

	if(iFlag == 0 )  // 클라이언트 상황이 안좋아서 취소된경우
	{
		iErrorMsg = 5016021;
	}
	else if(iFlag == 1) // 거부
	{
		iErrorMsg = 5016014;
	}
	else if(iFlag == 2) // 수락
	{
		if(pTarget)
		{
			if(iRequesterCharID == pTarget->GetCharID() && iRequesterUserID == pTarget->GetUserID())
				iErrorMsg = CPCMain::Proc_FRIEND_CS_ACCEPT(pPC, pTarget);
			else
				iErrorMsg = DEFAULT_ERROR_ID;
		}
		else
			iErrorMsg = 5016021;
	}
	else 
		iErrorMsg = DEFAULT_ERROR_ID;

	if(iErrorMsg)
	{
		if(pTarget)
		{
			FRIEND_INFO friendInfoForRequester = {0,};
			strcpy(friendInfoForRequester.szCharName, pPC->GetName());
			CPCMain::SendPacket_FRIEND_SC_ACCEPT(pTarget, iErrorMsg, friendInfoForRequester);
		}

		if(iFlag == 1) iErrorMsg = 5016024;

		FRIEND_INFO friendInfoForAccepter = {0,};
		strcpy(friendInfoForAccepter.szCharName, szRequesterName);

		CPCMain::SendPacket_FRIEND_SC_ACCEPT(pPC, iErrorMsg, friendInfoForAccepter);
	}
}
DEFINE_PACKET_END()

#endif


DEFINE_PACKET_PROC2(FRIEND_CS_DELETE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szFriendName,MAX_LEN_NAME);
	GETVALUE(len);
	len = min(len,LEN_NAME);
	GETDATA(szFriendName,len);
	Trim(szFriendName);

	UINT32 uiFriendCharID = 0;

	if(pPC)
	{
		CFriendList& listFriend = pPC->GetFriendList();
		PFRIEND_INFO pFriendInfo = listFriend.GetFrindInfo(szFriendName);
		if(pFriendInfo)
		{
			uiFriendCharID = pFriendInfo->friendCharID;
		}
	}

	if(CPCMain::FriendList_Delete(pPC,szFriendName))
	{
#ifdef _NOTIFICATION_FRIEND_IN_AND_OUT

		// 친구 삭제를 MS에 알림
		CPacketComposer packet(NOTI_GM_FRIEND_DELETE);
		packet << pPC->GetCharID() << uiFriendCharID;
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
#endif
	}
}
DEFINE_PACKET_END()

// 친구 목록상의 해당 PC들의 최신 상태(Level,On-Off) 갱신 요청
DEFINE_PACKET_PROC2(FRIEND_CS_REFRESH_STATUS,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8 nCount = 0;
	TCHAR szFriendName[MAX_FRIEND_LIST][MAX_LEN_NAME] = {0,};

	GETVALUE(nCount);
	nCount = min(nCount,MAX_FRIEND_LIST);
	int i=0;
	for(i=0;i<(int)nCount;++i)
	{
		GETDATA(szFriendName[i],LEN_NAME);
		Trim(szFriendName[i]);
	}

	//FRIEND_SC_REFRESH_STATUS,

	// UINT8			uiRefreshPeriodSec;		// 1<= uiNextRequestSec<=255.  // 0(disable)
	// UINT8			nCount;
	// FRIEND_INFO		friendInfo[];

	//CPCMain::FriendList_Status(pPC,szFriendName);
	//{

	int		nFriends = 0;
	CPC*	pFriendPC = NULL;
	CFriendList& friendList = pPC->GetFriendList();
	FRIEND_INFO friendInfo[MAX_FRIEND_LIST] = {0,};


	// 타 channel에 있는 친구 관리 용도
	UINT8	nFriend2 = 0;
	//CHARID	uiFriendCharIDs[MAX_FRIEND_LIST] = {0,};
	TCHAR	szFriendNames[MAX_FRIEND_LIST][LEN_NAME+1];
	memset(szFriendNames,0,sizeof(szFriendNames));

	FRIEND_INFO* pFriendInfo2 = NULL;
	
	//Step 1 : 현 채널내의 친구들 상태 전송

	CPacketComposer packet(FRIEND_SC_REFRESH_STATUS);
	packet.Init(FRIEND_SC_REFRESH_STATUS);
	packet << friendList.GetRefreshStatusPeriodSec();

	for(i=0;i<(int)nCount;++i)
	{
		pFriendPC = GetPCMgr()->Find(szFriendName[i]);
		if(pFriendPC)
		{
			pFriendInfo2 = pFriendPC->GetFriendList().GetFrindInfo(pPC->GetName());	

			// 현재 서버에 있는 친구 상태들만 reply한다.
			{
				_tcsncpy(friendInfo[nFriends].szCharName,szFriendName[i],LEN_NAME);
				friendInfo[nFriends].friendCharID = pFriendPC->GetCharID();

				if(pFriendInfo2)														// 양방향 친구 등록시에만 상태 알림
				{
					friendInfo[nFriends].uiClassType = (UINT8)pFriendPC->GetClass();
					friendInfo[nFriends].uiLevel = (UINT8)pFriendPC->GetLevel();
					friendInfo[nFriends].uiServerID = g_ServerID;
				}
				++nFriends;
			}	
		}
		else
		{
			// Step 2 진행 : 현 서버상에 없는 친구에 대한 처리 ==> Step2가 진행되어 정보가 갱신되도록 한다
			//PFRIEND_INFO pFriendInfo = friendList.GetFrindInfo(szFriendName[i]);
			//if(pFriendInfo)
			//{
			//	uiFriendCharIDs[nFriend2++] = pFriendInfo->friendCharID;
			//}
			_tcsncpy(szFriendNames[nFriend2++],szFriendName[i],LEN_NAME);
		}
	}

	if(nFriends > 0)
	{
		packet <<(UINT8)nFriends;
		packet.PushBack(&friendInfo,sizeof(FRIEND_INFO)*i);
		SENDPACKET2(pPC,packet);
	}

	//}

	//Step 2 : 타 채널내의 친구들 상태 요구 ==> MServer
	if(nFriend2 > 0)
	{
		CPacketComposer packet(FRIEND_GM_REFRESH_STATUS_REQ);
		packet << pPC->GetUserID() << pPC->GetCharID();
		packet << nFriend2;
		//packet.PushBack(&uiFriendCharIDs,sizeof(CHARID)*nFriend2);
		packet.PushBack(szFriendNames,sizeof(TCHAR)*(LEN_NAME+1)*nFriend2);
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(BLOCK_CS_GETLIST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::BlockList_GetList(pPC);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(BLOCK_CS_ADD,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	GETVALUE(len);
	len = min(len,LEN_NAME);
	GETDATA(szCharName,len);
	Trim(szCharName);

	CPCMain::BlockList_Add(pPC,szCharName);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(BLOCK_CS_DELETE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	GETVALUE(len);
	len = min(len,LEN_NAME);
	GETDATA(szCharName,len);
	Trim(szCharName);

	CPCMain::BlockList_Delete(pPC,szCharName);
}
DEFINE_PACKET_END()

// 상태보기패킷임.
DEFINE_PACKET_PROC2(BLOCK_CS_ISBLOCKED,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szTargetName,MAX_LEN_NAME);
	GETVALUE(len);
	len = min(len,LEN_NAME);
	GETDATA(szTargetName,len);
	Trim(szTargetName);

	CPCMain::BlockList_IsBlocked(pPC,szTargetName);
}
DEFINE_PACKET_END()

/////////////////////////////////////////////////////////////////
// DBJobQ ==> MsgQ  --> Client

DEFINE_PACKET_PROC(FRIEND_DS_GETLIST)
{
	CHARID	uiCharID;
	GETVALUE(uiCharID);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPCMain::FriendList_GetList(pPC);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(BLOCK_DS_GETLIST)
{
	CHARID	uiCharID;
	GETVALUE(uiCharID);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPCMain::BlockList_GetList(pPC);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(FRIEND_DS_ADD)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	CHARID	uiCharID = 0;

	GLOBAL_STRING_ID itemID = 0;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값
	FRIEND_INFO friendInfo;
	memset(&friendInfo,0,sizeof(FRIEND_INFO));

	GETVALUE(resultCode);
	GETVALUE(uiCharID);
	GETDATA(&friendInfo,sizeof(FRIEND_INFO));

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(resultCode == LT_NO_ERROR)
		{
			CPC* pTarget = GetPCMgr()->Find(friendInfo.szCharName);
			CLTAutoPtr<CPC> apPC2(pTarget);
			if(pTarget)
			{
				friendInfo.uiClassType = (UINT8)pTarget->GetClass();
				friendInfo.uiLevel = (UINT8)pTarget->GetLevel();
				friendInfo.uiServerID = g_ServerID;
				friendInfo.friendCharID = pTarget->GetCharID();
			}

			int iResultCode = pPC->GetFriendList().Add(friendInfo.szCharName,&friendInfo);
			if(iResultCode != LT_NO_ERROR)
			{
				ErrorLog("GetFriendList().Add() failed. ErrCode=[%d] [%s][%s]\n",iResultCode,pPC->GetName(),friendInfo.szCharName);
				itemID = DEFAULT_ERROR_ID;
			}
		}
		else
		{
			itemID = 5006000;				// 없는 캐릭터이름을 등록 시도.   LT_ERROR_NOT_FOUND
		}

		CPacketComposer packet(FRIEND_SC_ADD);
		packet << itemID;
		if(itemID == 0)
		{
			packet.PushBack(&friendInfo,sizeof(FRIEND_INFO));
		}
		SENDPACKET2(pPC,packet);
	}

	// 친구 추가를 MS에 알림
	if(resultCode == LT_NO_ERROR)
	{
#ifdef _NOTIFICATION_FRIEND_IN_AND_OUT
		CPacketComposer packet(NOTI_GM_FRIEND_ADD);
		packet << uiCharID << friendInfo.friendCharID;
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
#endif
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(BLOCK_DS_ADD)
{
	RESULTCODE resultCode = LT_NO_ERROR;
	CHARID	uiCharID = 0;
	UINT8	len = 0;
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);
	GLOBAL_STRING_ID	itemID = 0;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값

	GETVALUE(resultCode);
	GETVALUE(uiCharID);
	GETVALUE(len);
	len = min(len,LEN_NAME);
	GETDATA(szCharName,len);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(resultCode == LT_NO_ERROR)
		{
			int iResultCode = pPC->GetBlockList().Add(szCharName);
			if(iResultCode != LT_NO_ERROR)
			{
				SC_ERROR("GetBlockList().Add() failed\n");
				itemID = DEFAULT_ERROR_ID;
			}
		}
		else
		{
			itemID = 5006000;				// 없는 캐릭터이름을 등록 시도.   LT_ERROR_NOT_FOUND
		}

		CPacketComposer packet(BLOCK_SC_ADD);
		packet << itemID;
		packet << len;
		packet.PushBack(&szCharName,len);
		SENDPACKET2(pPC,packet);	
	}
}
DEFINE_PACKET_END()
