// PCMain_FriendBlockList.cpp

#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"
#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2MS g_Connector2MS;
extern int g_iServerType;


int CPCMain::FriendList_GetList(CPC* pPC)
{
	if(!pPC)
	{
		assert(pPC);
		return false;
	}
	else
	{
		CPacketComposer packet(FRIEND_SC_GETLIST);
		if(pPC->GetFriendList().IsDBLoaded())
		{
			pPC->GetFriendList().MakePacketForGetList(&packet);
			SENDPACKET2(pPC,packet);
		}
		else
		{
			CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(pMsg)
			{	
				pMsg->Init(FRIEND_SD_GETLIST);
				*pMsg << pPC->GetCharID();
				if(!GetDBJobQueueEx()->AddDBJob(pMsg))
				{
					GetDBJobQueueEx()->Free(pMsg);
				}
			}
			else
			{
				SC_ERROR("pMsg == NULL\n");
			}
		}
	}

	return true;
}

void CPCMain::SendPacket_FRIEND_SC_ADD(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, TCHAR* pszAccepterName)
{
	UINT8 iLen = min(strlen(pszAccepterName),LEN_NAME);
	CPacketComposer packet(FRIEND_SC_ADD);
	packet << iErrorMsg;
	packet << iLen;
	packet.PushBack(pszAccepterName, iLen);
	SENDPACKET2(pPC,packet);
}

void CPCMain::SendPacket_FRIEND_SC_ACCEPT(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, FRIEND_INFO& tFriendInfo)
{
	CPacketComposer packet(FRIEND_SC_ACCEPT);
	packet << iErrorMsg;
	packet.PushBack(&tFriendInfo, sizeof(tFriendInfo));
	SENDPACKET2(pPC,packet);
}

void CPCMain::SendPacket_FRIEND_SC_ADD_RECV(CPC* pPC, GLOBAL_STRING_ID iErrorMsg, USERID iRequesterUserID, CHARID iRequesterCharID, TCHAR* pszRequesterName)
{
	UINT8 iLen = min(strlen(pszRequesterName),LEN_NAME);
	CPacketComposer packet(FRIEND_SC_ADD_RECV);
	packet << iErrorMsg;
	packet << iRequesterUserID;
	packet << iRequesterCharID;
	packet << iLen;
	packet.PushBack(pszRequesterName, iLen);
	iLen = min(strlen(pszRequesterName),LEN_NAME);
	SENDPACKET2(pPC,packet);
}

GLOBAL_STRING_ID CPCMain::AvailableFriendAdd(CPC* pPC,TCHAR* pszCharName)
{
	// 본인을 친구로 등록 하려는지
	if(_tcsicmp(pszCharName,pPC->GetName()) == 0) return 5006001;

	// 최대 등록 갯수 초과 
	if(MAX_FRIEND_LIST <= pPC->GetFriendList().GetCount())	return 5006002;	// 제한 초과(99)

	// 기존에 추가된 아이디 인지체크
	if(pPC->GetFriendList().GetFrindInfo(pszCharName)) return 5006001;

	// 차단 리스트에 올라있는 경우
	if(pPC->GetBlockList().IsBlocked(pszCharName)) return 5016016;

	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_FRIEND_CS_ADD(CPC* pRequester,TCHAR* pszCharName)
{
	assert(pRequester);

	GLOBAL_STRING_ID iErrorMsg = AvailableFriendAdd(pRequester, pszCharName);
	if(iErrorMsg) return iErrorMsg; 

	// pRequester 상태 검사 바쁜 상태
	if(!pRequester->CheckDoing(DOING_PLAY | DOING_TRADE | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM) ) 	return DEFAULT_ERROR_ID;

	// 2007.12.11 dhpark 자신이 PVP서버에 있는지 검사
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		return 51000021;
	}

	///------------------------------------------------------------------------
	// 해당 채널에 존재하지 않는 경우.
	///------------------------------------------------------------------------
	CPC* pAccepter = GetPCMgr()->Find(pszCharName);
	CLTAutoPtr<CPC> apPC2(pAccepter);
	if(!pAccepter)
	{
#ifdef __NEW_FRIEND

		CPacketComposer packet(FRIEND_GM_ADD);
		packet << pRequester->GetUserID();
		packet << pRequester->GetCharID();
		packet.PushBack(pRequester->GetName(), LEN_NAME);
		packet.PushBack(pszCharName, LEN_NAME);
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		return 0;
#else
		return 5006000;
#endif

	}
	///------------------------------------------------------------------------
	// 해당 채널에 존재하는 경우.
	///------------------------------------------------------------------------

	// 차단 리스트에 올라있는 경우
	if(pAccepter->GetBlockList().IsBlocked(pRequester->GetName())) return 5016016;

	// 본인을 친구로 등록 하려는지
	if(_tcsicmp(pRequester->GetName(),pAccepter->GetName()) == 0) return 5006001;

	// 기존에 추가된 아이디 인지체크
	if(pAccepter->GetFriendList().GetFrindInfo(pRequester->GetName()))
	{
#ifdef __NEW_FRIEND
		FRIEND_INFO stFriendInfo = {0,};
		stFriendInfo.friendCharID = pAccepter->GetCharID();
		stFriendInfo.uiClassType = pAccepter->GetClass();
		stFriendInfo.uiLevel = pAccepter->GetLevel();
		stFriendInfo.uiServerID = g_ServerID;
		strcpy(stFriendInfo.szCharName, pAccepter->GetName());
		return Proc_FRIEND_MG_ACCEPT(pRequester, &stFriendInfo);
#else
		return Proc_FRIEND_CS_ACCEPT(pAccepter, pRequester);
#endif
	}
	else
	{
		// 옵션상태
		if(!pAccepter->ActionRestrict_IsAllowed(SSO_REQ_FRIEND)) return 5017001;

		// 최대 등록 갯수 초과 
		if(MAX_FRIEND_LIST <= pAccepter->GetFriendList().GetCount())	return 5006002;	// 제한 초과(99)

		// 죽어있는 경우
		if(pAccepter->IsDead()) return 5016017;

		// 캐쉬샵 상태인경우
		if(pAccepter->CheckDoing(DOING_CASHSHOP)) return 5016018;

		// pAccepter 상태 검사 바쁜 상태
		if(!pAccepter->CheckDoing(DOING_PLAY)) 	return 5016017;

		SendPacket_FRIEND_SC_ADD_RECV(pAccepter, 0, pRequester->GetUserID(), pRequester->GetCharID(), pRequester->GetName());
		SendPacket_FRIEND_SC_ADD(pRequester, 0, pAccepter->GetName());
	}
	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_FRIEND_MG_ADD_RECV(CPC* pAccepter, USERID uiUserID, CHARID uiCharID, TCHAR* pszCharName)
{
	if(!pAccepter) return DEFAULT_ERROR_ID;

	if(_tcsicmp(pszCharName,pAccepter->GetName()) == 0) return 5006001;

	// 차단 리스트에 올라있는 경우
	if(pAccepter->GetBlockList().IsBlocked(pszCharName)) return 5016016;

	// 기존에 추가된 아이디 인지체크
	if(pAccepter->GetFriendList().GetFrindInfo(pszCharName))
	{
		// 위로 올려보냄
		CPacketComposer packet(FRIEND_GM_ACCEPT);
		packet << (UINT8)2; // 자동동의
		packet << (GLOBAL_STRING_ID)5006001;
		packet << uiUserID;
		packet << uiCharID;
		packet.PushBack(pszCharName, LEN_NAME);
		packet << pAccepter->GetUserID();
		packet << pAccepter->GetCharID();
		packet.PushBack(pAccepter->GetName(), LEN_NAME);
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		
	}
	else
	{
		if(MAX_FRIEND_LIST <= pAccepter->GetFriendList().GetCount()) return 5006002;
			// 옵션상태
		if(!pAccepter->ActionRestrict_IsAllowed(SSO_REQ_FRIEND)) return 5017001;

		// 죽어있는 경우
		if(pAccepter->IsDead()) return 5016017;

		// 캐쉬샵 상태인경우
		if(pAccepter->CheckDoing(DOING_CASHSHOP)) return 5016018;

		// pAccepter 상태 검사 바쁜 상태
		if(!pAccepter->CheckDoing(DOING_PLAY)) 	return 5016017;

		CPacketComposer packet(FRIEND_GM_ADD_RECV);
		packet << (GLOBAL_STRING_ID)0; 
		packet << uiUserID;
		packet << uiCharID;
		packet.PushBack(pszCharName, LEN_NAME);
		packet << pAccepter->GetUserID();
		packet << pAccepter->GetCharID();
		packet.PushBack(pAccepter->GetName(), LEN_NAME);
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

		SendPacket_FRIEND_SC_ADD_RECV(pAccepter, 0, uiUserID, uiCharID, pszCharName);
	}

	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_FRIEND_CS_ACCEPT(CPC* pAccepter,  UINT8 iFlag, USERID iRequesterUserID, CHARID iRequesterCharID,TCHAR* pszCharName)
{
	if(iRequesterUserID == 0 || iRequesterCharID == 0 ) return DEFAULT_ERROR_ID;
	if(iFlag == 0 ) return 5016021;// 클라이언트 상황이 안좋아서 취소된경우
	if(iFlag == 1) return 5016024; //5016014;// 거부
	if(iFlag != 2) return DEFAULT_ERROR_ID; // 수락

	GLOBAL_STRING_ID iErrorMsg = AvailableFriendAdd(pAccepter, pszCharName);
	if(iErrorMsg) return iErrorMsg;

	///------------------------------------------------------------------------
	CPC* pRequester = GetPCMgr()->Find(pszCharName);
	CLTAutoPtr<CPC> apPC2(pRequester);
	if(!pRequester)
	{
		// 위로 올려보냄
		CPacketComposer packet(FRIEND_GM_ACCEPT);
		packet << iFlag;
		packet << iErrorMsg;
		packet << iRequesterUserID;
		packet << iRequesterCharID;
		packet.PushBack(pszCharName, LEN_NAME);
		packet << pAccepter->GetUserID();
		packet << pAccepter->GetCharID();
		packet.PushBack(pAccepter->GetName(), LEN_NAME);
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

		return 0;
	}

	// 요청자
	iErrorMsg = AvailableFriendAdd(pRequester, pAccepter->GetName());
	if(iErrorMsg)	return iErrorMsg; 

	// 친구추가
	FRIEND_INFO friendInfoForAccepter = {0,};
	friendInfoForAccepter.uiClassType	= pRequester->GetClass();
	friendInfoForAccepter.uiLevel		= pRequester->GetLevel();
	friendInfoForAccepter.uiServerID	= g_ServerID;
	friendInfoForAccepter.friendCharID = pRequester->GetCharID();
	strcpy(friendInfoForAccepter.szCharName, pRequester->GetName());

	Proc_FRIEND_MG_ACCEPT(pAccepter, &friendInfoForAccepter);

	FRIEND_INFO friendInfoForRequester = {0,};
	friendInfoForRequester.uiClassType	= pAccepter->GetClass();
	friendInfoForRequester.uiLevel		= pAccepter->GetLevel();
	friendInfoForRequester.uiServerID	= g_ServerID;
	friendInfoForRequester.friendCharID = pAccepter->GetCharID();
	strcpy(friendInfoForRequester.szCharName, pAccepter->GetName());

	Proc_FRIEND_MG_ACCEPT(pRequester, &friendInfoForRequester);

	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_FRIEND_CS_ACCEPT(CPC* pAccepter, CPC* pRequester)
{
	if(!pRequester) return 5016021;

	// 수락자 : 이미있을수도 있음
	// 차단 리스트에 올라있는 경우
	if(pAccepter->GetBlockList().IsBlocked(pRequester->GetName())) return 5016016;

	// 요청자
	GLOBAL_STRING_ID iErrorMsg = AvailableFriendAdd(pRequester, pAccepter->GetName());
	if(iErrorMsg)	return iErrorMsg; 

	// 친구추가
	FRIEND_INFO friendInfoForAccepter = {0,};
	friendInfoForAccepter.uiClassType	= pRequester->GetClass();
	friendInfoForAccepter.uiLevel		= pRequester->GetLevel();
	friendInfoForAccepter.uiServerID	= g_ServerID;
	friendInfoForAccepter.friendCharID = pRequester->GetCharID();
	strcpy(friendInfoForAccepter.szCharName, pRequester->GetName());

	FRIEND_INFO friendInfoForRequester = {0,};
	friendInfoForRequester.uiClassType	= pAccepter->GetClass();
	friendInfoForRequester.uiLevel		= pAccepter->GetLevel();
	friendInfoForRequester.uiServerID	= g_ServerID;
	friendInfoForRequester.friendCharID = pAccepter->GetCharID();
	strcpy(friendInfoForRequester.szCharName, pAccepter->GetName());

	int iResultCode = pAccepter->GetFriendList().Add(friendInfoForAccepter.szCharName,&friendInfoForAccepter);
	if(iResultCode != LT_NO_ERROR && iResultCode != LT_ERROR_ALREADY_EXIST ) return DEFAULT_ERROR_ID;
	if(iResultCode != LT_NO_ERROR)
	{
		// 최대 등록 갯수 초과 
		if(MAX_FRIEND_LIST <= pAccepter->GetFriendList().GetCount())	return 5006002;	// 제한 초과(99)
	}

	iResultCode = pRequester->GetFriendList().Add(friendInfoForRequester.szCharName,&friendInfoForRequester);
	if(iResultCode != LT_NO_ERROR)
	{
		pAccepter->GetFriendList().Delete(friendInfoForAccepter.szCharName);
		return DEFAULT_ERROR_ID;
	}

	// 친구 추가를 MS에 알림
	CPacketComposer packet(NOTI_GM_FRIEND_ADD);
	packet << pAccepter->GetCharID() << pRequester->GetCharID();
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	CPacketComposer packet2(NOTI_GM_FRIEND_ADD);
	packet2 << pRequester->GetCharID() << pAccepter->GetCharID();
	g_Connector2MS.SendBufferEx(packet2.GetBuffer(),packet2.GetLength());

	// SaveDB_FrieldList_Add
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(pMsg)
	{	
		pMsg->Init(FRIEND_SD_ADD);
		pMsg->PushBack(&friendInfoForAccepter,sizeof(FRIEND_INFO));
		pMsg->PushBack(&friendInfoForRequester, sizeof(FRIEND_INFO));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			SC_ERROR("AddDBJob() failed.\n");
			return DEFAULT_ERROR_ID;
		}
	}
	else
	{
		SC_ERROR("pMsg == NULL\n");
		return DEFAULT_ERROR_ID;
	}

	SendPacket_FRIEND_SC_ACCEPT(pAccepter, 0, friendInfoForAccepter);
	SendPacket_FRIEND_SC_ACCEPT(pRequester, 0, friendInfoForRequester);

	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_FRIEND_MG_ACCEPT(CPC* pPC, FRIEND_INFO* pFriendInfo )
{
	// 수락자 : 이미있을수도 있음
	// 차단 리스트에 올라있는 경우
	if(pPC->GetBlockList().IsBlocked(pFriendInfo->szCharName)) return 5016016;

	int iResultCode = pPC->GetFriendList().Add(pFriendInfo->szCharName,pFriendInfo);
	if(iResultCode != LT_NO_ERROR && iResultCode != LT_ERROR_ALREADY_EXIST ) return 5006001;
	if(iResultCode != LT_NO_ERROR)
	{
		// 최대 등록 갯수 초과 
		if(MAX_FRIEND_LIST <= pPC->GetFriendList().GetCount())	return 5016025;	// 제한 초과(99)
	}

	// 친구 추가를 MS에 알림
	CPacketComposer packet(NOTI_GM_FRIEND_ADD);
	packet << pPC->GetCharID() <<pFriendInfo->friendCharID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

	// SaveDB_FrieldList_Add
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(pMsg)
	{	
		pMsg->Init(FRIEND_SD_ADD);
		(*pMsg) << pPC->GetCharID();
		pMsg->PushBack(pFriendInfo, sizeof(FRIEND_INFO));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			SC_ERROR("AddDBJob() failed.\n");
			return DEFAULT_ERROR_ID;
		}
	}
	else
	{
		SC_ERROR("pMsg == NULL\n");
		return DEFAULT_ERROR_ID;
	}

	SendPacket_FRIEND_SC_ACCEPT(pPC, 0, *pFriendInfo);
	return 0;
}

//int CPCMain::FriendList_Add(CPC* pPC,TCHAR* pszCharName)
//{
//	assert(pPC);
//
//	GLOBAL_STRING_ID	itemID = DEFAULT_ERROR_ID;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값
//	FRIEND_INFO friendInfo = {0,};
//
//	if(_tcsicmp(pszCharName,pPC->GetName()) == 0)
//	{
//		itemID = 5006001;								// 적절한 오류 메세지로 수정 필요.  자기 자신을 등록하려함
//	}
//	else
//	{
//		if(MAX_FRIEND_LIST <= pPC->GetFriendList().GetCount())		// 제한 초과(99)
//		{
//			itemID = 5006002;
//		}
//		else
//		{
//			// SaveDB_FrieldList_Add
//			CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
//			if(pMsg)
//			{	
//				pMsg->Init(FRIEND_SD_ADD);
//
//				*pMsg << pPC->GetCharID();
//				UINT8 len = min(_tcslen(pszCharName),LEN_NAME);
//				*pMsg << len;
//				pMsg->PushBack(pszCharName,len);
//
//				if(GetDBJobQueueEx()->AddDBJob(pMsg))
//				{
//					itemID = 0;
//					return true;
//				}
//				else
//				{
//					GetDBJobQueueEx()->Free(pMsg);
//					SC_ERROR("AddDBJob() failed.\n");
//				}
//			}
//			else
//			{
//				SC_ERROR("pMsg == NULL\n");
//			}
//		}
//
//		//CPC* pTarget = GetPCMgr()->Find(pszCharName);
//		//CLTAutoPtr<CPC> apPC2(pTarget);
//		//if(pTarget)
//		//{
//		//	friendInfo.uiClassType = pTarget->GetClass();
//		//	friendInfo.uiLevel = pTarget->GetLevel();
//		//	friendInfo.uiServerID = g_ServerID;
//		//	friendInfo.friendCharID = pTarget->GetCharID();
//
//		//	_tcscpy(friendInfo.szCharName,pszCharName);
//
//		//	int iResultCode = pPC->GetFriendList().Add(pszCharName,&friendInfo);
//		//	if(iResultCode == LT_NO_ERROR)
//		//	{
//		//		itemID = 0;
//
//		//		// SaveDB_FrieldList_Add
//		//		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
//		//		if(pMsg)
//		//		{	
//		//			pMsg->Init(FRIEND_SD_ADD);
//
//		//			*pMsg << pPC->GetCharID();
//		//			UINT8 len = min(_tcslen(pszCharName),LEN_NAME);
//		//			*pMsg << len;
//		//			pMsg->PushBack(pszCharName,len);
//
//		//			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
//		//			{
//		//				SC_ERROR("AddDBJob() failed\n");
//		//				GetDBJobQueueEx()->Free(pMsg);
//		//			}
//		//		}
//		//		else
//		//		{
//		//			SC_ERROR("pMsg == NULL\n");
//		//		}
//		//	}
//		//	else if(iResultCode == LT_ERROR_EXCEED_LIMIT)		// 제한 초과(99)
//		//	{
//		//		itemID = 5006002;
//		//	}
//		//	else if(iResultCode == LT_ERROR_ALREADY_EXIST)		// 친구 목록에 이미 등록된 캐릭터 이름
//		//	{
//		//		itemID = 5006001;
//		//	}
//		//	else 
//		//		itemID = 0;
//		//}
//		//else
//		//{
//		//	// DB 저장이후 클라이언트에 결과 전송
//
//		//	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
//		//	if(pMsg)
//		//	{	
//		//		pMsg->Init(FRIEND_SD_ADD);
//
//		//		*pMsg << pPC->GetCharID();
//		//		UINT8 len = min(_tcslen(pszCharName),LEN_NAME);
//		//		*pMsg << len;
//		//		pMsg->PushBack(pszCharName,len);
//
//		//		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
//		//		{
//		//			GetDBJobQueueEx()->Free(pMsg);
//		//			SC_ERROR("AddDBJob() failed\n");
//		//		}
//		//	}
//		//	else
//		//	{
//		//		SC_ERROR("pMsg == NULL\n");
//		//	}
//
//		//	return true;
//		//}
//	}
//
//	CPacketComposer packet(FRIEND_SC_ADD);
//	packet << itemID;
//	if(itemID == 0)
//	{
//		packet.PushBack(&friendInfo,sizeof(FRIEND_INFO));
//	}
//	SENDPACKET2(pPC,packet);
//
//	return true;
//}


int CPCMain::FriendList_Delete(CPC* pPC,TCHAR* pszCharName)
{
	assert(pPC);

	GLOBAL_STRING_ID	itemID = 0;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값

	int iResultCode = pPC->GetFriendList().Delete(pszCharName);
	if(iResultCode == LT_NO_ERROR)
	{
		itemID = 0;

		// SaveDB_FrieldList_Delete
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{	
			pMsg->Init(FRIEND_SD_DELETE);

			*pMsg << pPC->GetCharID();
			UINT8 len = min(_tcslen(pszCharName),LEN_NAME);
			*pMsg << len;
			pMsg->PushBack(pszCharName,len);

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
			}
		}
		else
		{
			SC_ERROR("pMsg == NULL\n");
		}
	}
	else if(iResultCode == LT_ERROR_NOT_FOUND)
	{
		itemID = 0;
	}
	else if(iResultCode == LT_ERROR_INVALID_PARAM)
	{
		itemID = 0;
	}
	else 
		itemID = 0;

	CPacketComposer packet(FRIEND_SC_DELETE);
	packet << itemID;
	SENDPACKET2(pPC,packet);

	return true;
}
//
//int CPCMain::FriendList_Status(CPC* pPC,TCHAR* pszCharName)
//{
//	assert(pPC);
//
//	GLOBAL_STRING_ID	itemID = 0;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값
//
//	FRIEND_INFO friendInfo = {0,};
//
//	int iResultCode = pPC->GetFriendList().GetStatus(pszCharName,&friendInfo);
//	if(iResultCode == LT_NO_ERROR)
//	{
//		itemID = 0;
//	}
//	else 
//		itemID = 5006000;						// 적절한 오류 메세지로 수정 필요
//
//	CPacketComposer packet(FRIEND_SC_STATUS);
//	packet << itemID;
//	packet.PushBack(&friendInfo,sizeof(FRIEND_INFO));
//	SENDPACKET2(pPC,packet);
//
//	return true;
//}

int CPCMain::BlockList_GetList(CPC* pPC)
{
	if(!pPC)
	{
		assert(pPC);
		return false;
	}
	else
	{
		CPacketComposer packet(BLOCK_SC_GETLIST);
		if(pPC->GetBlockList().IsDBLoaded())
		{
			pPC->GetBlockList().MakePacketForGetList(&packet);
			SENDPACKET2(pPC,packet);
		}
		else
		{
			CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(pMsg)
			{	
				pMsg->Init(BLOCK_SD_GETLIST);
				*pMsg << pPC->GetCharID();
				if(!GetDBJobQueueEx()->AddDBJob(pMsg))
				{
					GetDBJobQueueEx()->Free(pMsg);
				}
			}
			else
			{
				SC_ERROR("pMsg == NULL\n");
			}
		}
	}

	return true;
}

int CPCMain::BlockList_Add(CPC* pPC,TCHAR* pszBlockName)
{
	if(!pPC)
	{
		assert(pPC);
		return false;
	}

	GLOBAL_STRING_ID	itemID = 0;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값

	if(_tcsicmp(pszBlockName,pPC->GetName()) == 0)
	{
		itemID = 5006001;								// 적절한 오류 메세지로 수정 필요.  자기 자신을 등록하려함
	}
	else
	{
		if(MAX_FRIEND_LIST <= pPC->GetBlockList().GetCount())		// 제한 초과(99)
		{
			itemID = 5006002;
		}
		else
		{
			// SaveDB_BlockList_Add
			CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(pMsg)
			{	
				pMsg->Init(BLOCK_SD_ADD);

				*pMsg << pPC->GetCharID();
				UINT8 len = min(_tcslen(pszBlockName),LEN_NAME);
				*pMsg << len;
				pMsg->PushBack(pszBlockName,len);

				if(GetDBJobQueueEx()->AddDBJob(pMsg))
				{
					itemID = 0;
					return true;
				}
				else
				{
					GetDBJobQueueEx()->Free(pMsg);
					SC_ERROR("AddDBJob() failed.\n");
				}
			}
			else
			{
				SC_ERROR("pMsg == NULL\n");
			}
		}

		//int iResultCode = pPC->GetBlockList().Add(pszBlockName);
		//if(iResultCode == LT_NO_ERROR)
		//{
		//	itemID = 0;

		//	// SaveDB_BlockList_Add
		//	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		//	if(pMsg)
		//	{	
		//		pMsg->Init(BLOCK_SD_ADD);

		//		*pMsg << pPC->GetCharID();
		//		UINT8 len = min(_tcslen(pszBlockName),LEN_NAME);
		//		*pMsg << len;
		//		pMsg->PushBack(pszBlockName,len);

		//		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		//		{
		//			GetDBJobQueueEx()->Free(pMsg);
		//		}
		//	}
		//	else
		//	{
		//		SC_ERROR("pMsg == NULL\n");
		//	}
		//}
		//else if(iResultCode == LT_ERROR_EXCEED_LIMIT)		// 제한 초과(99)
		//{
		//	itemID = 5006002;
		//}
		//else if(iResultCode == LT_ERROR_ALREADY_EXIST)		// 이미 등록된 캐릭터 이름
		//{
		//	itemID = 5006003;
		//}
		//else if(iResultCode == LT_ERROR_NOT_FOUND)			// 없는 캐릭터이름을 등록 시도
		//{
		//	itemID = 5006000;
		//}
		//else if(iResultCode == LT_ERROR_INVALID_PARAM)
		//{
		//	itemID = 0;
		//}
		//else 
		//	itemID = 0;
	}

	CPacketComposer packet(BLOCK_SC_ADD);
	packet << itemID;
	SENDPACKET2(pPC,packet);

	return true;
}

int CPCMain::BlockList_Delete(CPC* pPC,TCHAR* pszBlockName)
{
	if(!pPC)
	{
		assert(pPC);
		return false;
	}

	GLOBAL_STRING_ID	itemID = 0;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값

	int iResultCode = pPC->GetBlockList().Delete(pszBlockName);
	if(iResultCode == LT_NO_ERROR)
	{
		itemID = 0;

		// SaveDB_BlockList_Delete
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{	
			pMsg->Init(BLOCK_SD_DELETE);

			*pMsg << pPC->GetCharID();
			UINT8 len = min(_tcslen(pszBlockName),LEN_NAME);
			*pMsg << len;
			pMsg->PushBack(pszBlockName,len);

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
			}
		}
		else
		{
			SC_ERROR("pMsg == NULL\n");
		}
	}
	else if(iResultCode == LT_ERROR_NOT_FOUND)
	{
		itemID = 5006000;
	}
	else if(iResultCode == LT_ERROR_INVALID_PARAM)
	{
		itemID = 0;
	}
	else 
		itemID = 0;

	CPacketComposer packet(BLOCK_SC_DELETE);
	packet << itemID;
	SENDPACKET2(pPC,packet);

	return true;
}

// 상태정보보기에서만 사용하고 있음. *** 주의 *** 
int CPCMain::BlockList_IsBlocked(CPC* pPC,TCHAR* pszTargetName)
{
	if(!pPC)
	{
		assert(pPC);
		return false;
	}

	GLOBAL_STRING_ID	itemID = 0;				// GLOBAL_STRING.LDT 상의 메세지를 itemID 값
	bool				bWedding = true;

	CPC* pTarget = GetPCMgr()->Find(pszTargetName);
	CLTAutoPtr<CPC> apPC2(pTarget);
	if(pTarget)
	{
		if(pPC->GetPermission() == CPermissionInfo::USER_NORMAL ) // 일반인인 경우만
		{
			if(pTarget->GetBlockList().IsBlocked(pPC->GetName()))
			{
				bWedding = false;
				itemID = 5006004;						// 해당 액션이 차단되었습니다. (적절한 오류값으로 수정 필요)
			}
			else if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_ALERT))// Game Option 상태보기 차단
			{
				bWedding = false;
				itemID = 5017002;
			}
#ifdef _ADD_WEDDING
			else if(!pTarget->ActionRestrict_IsAllowed(SSO_REQ_LOVE_INFO) || pTarget->GetWedding()->GetStatus() == WEDDING_STATUS_NONE)// 결혼정보보기 차단되었거나 교제(결혼상태가 아니거나)
			{
				bWedding = false;
			}
#endif
		}

		// 2007.12.11 dhpark 자신이 PVP서버에 있는지 검사
		if(PEERTYPE_SERVER_PS == g_iServerType)
		{
			// GLOBAL_STRING_ID 51000021 : 격투장에 있는 캐릭터들은 사용할 수 없습니다.
			bWedding = false;
			itemID = 51000021;
		}
	}
	else
	{
		bWedding = false;
		itemID = 5006000;
	}

	CPacketComposer packet(BLOCK_SC_ISBLOCKED);
	packet << itemID;
	packet << (UINT64)pPC->GetGUID();
#ifdef _ADD_WEDDING
	packet << (UINT8)bWedding;
	if(bWedding && pTarget)
	{
		packet << pTarget->GetWedding()->GetLv();
		packet << pTarget->GetWedding()->GetDay();
		UINT8 iLen = min(strlen(pTarget->GetWedding()->GetInfo()->szPartName),LEN_NAME+1);
		packet.PushBack(pTarget->GetWedding()->GetInfo()->szPartName, iLen);
	}
#endif
	SENDPACKET2(pPC,packet);

	return true;
}

