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


DEFINE_PACKET_PROC(CHATROOM_GR_ROOMINFO_CHECK)
{
	UINT32 uiID = 0;
	UINT32 uiRoomNo = 0;
	UINT8  iCategory = MAX_CHATROOM_CATEGORY, iFlag = 0;

	GLOBAL_STRING_ID ErrorID = 0;

	GETVALUE(uiID);
	GETVALUE(uiRoomNo);
	GETVALUE(iCategory);
	GETVALUE(iFlag);

	CChatRoom *pRoom = NULL;
	CHATROOM_INFO stChatRoomInfo, *pInfo = NULL;
	
	if(0 != uiRoomNo && 1 == iFlag)
		pRoom = GetChatRoomListMgr()->FindRoomByNumber(uiRoomNo);
	else
		pRoom = GetChatRoomListMgr()->FindRoom(uiID, iCategory);
		//pRoom = GetChatRoomListMgr()->FindRoom(uiID, -1);

	if(pRoom)
		pInfo = pRoom->GetChatRoomInfo();
	else
	{
		// Global String ID: 5008106 - 해당 대화방이 존재하지 않습니다. 새로 고침으로 방 정보를 갱신하세요.
		ErrorID = 5008106;
	}

	if(pInfo)
	{
		memcpy(&stChatRoomInfo, pInfo, sizeof(CHATROOM_INFO));
		// stChatRoomInfo.szPassword 변조해서 보내야 하나?
		//int nPasswordLen = min(_tcslen(stChatRoomInfo.szPassword), MAX_CHATROOM_PASSWORD_LEN);
		//if(0 < nPasswordLen)
		//{
		//	for (int i = 0; i < nPasswordLen; i++)
		//	{
		//		stChatRoomInfo.szPassword[i] = '*';			// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
		//	}
		//}
		if(0 < _tcslen(stChatRoomInfo.szPassword) && 1 == iFlag)
			_tcscpy(stChatRoomInfo.szPassword, "****");				// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
	}
	else
	{
		// 치명적인 에러!
		ErrorID = 5008106;
	}

	// response
	CPacketComposer packet(CHATROOM_RG_ROOMINFO_CHECK);
	packet << uiID;
	packet << uiRoomNo;
	packet << iFlag;
	packet << ErrorID;
	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_MODIFY)
{
	UINT32 uiID = 0;
	UINT32 uiCharID = 0;
	CHATROOM_INFO stChatRoomInfo = {0, };

	GETVALUE(uiID);
	GETVALUE(uiCharID);
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

	bool bResult = false;

	CChatRoom *pChatRoom = GetChatRoomListMgr()->FindRoom(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
	if(!pChatRoom)
		pChatRoom = GetChatRoomListMgr()->FindRoomByNumber(stChatRoomInfo.uiRoomNo);
	if(pChatRoom)
	{
		CHATROOM_INFO *pCRInfo = pChatRoom->GetChatRoomInfo();
		if(pCRInfo)
		{
			if(pCRInfo->iMasterCharID == uiCharID && pCRInfo->uiRoomNo == stChatRoomInfo.uiRoomNo)					// 방장확인...
			{
				//// 비밀번호만 변경시를 제외한 경우 강퇴 리스트 초기화!
				//if(pCRInfo->iSex != stChatRoomInfo.iSex || 
				//	pCRInfo->iAge != stChatRoomInfo.iAge ||
				//	pCRInfo->iLimitNum != stChatRoomInfo.iLimitNum ||
				//	_tcscmp(pCRInfo->szTitle, stChatRoomInfo.szTitle) != 0)
				//{
				//	pChatRoom->ClearBanMember();
				//}

				stChatRoomInfo.uiRoomNo = pCRInfo->uiRoomNo;
				// 방정보 수정 가능 목록 만 카피하자!
				pCRInfo->iSex = stChatRoomInfo.iSex;
				pCRInfo->iAge = stChatRoomInfo.iAge;
				pCRInfo->iLimitNum = stChatRoomInfo.iLimitNum;
				if(0 < _tcslen(stChatRoomInfo.szPassword))
					_tcscpy(pCRInfo->szPassword, stChatRoomInfo.szPassword);
				else
					memset(pCRInfo->szPassword, 0, MAX_CHATROOM_PASSWORD_LEN);
				_tcscpy(pCRInfo->szTitle, stChatRoomInfo.szTitle);

				// 대화방 오브젝트 수정.
				CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
				if(pObj)
				{
					CPacketComposer packet(CHATROOM_RG_OBJECT_MODIFY);
					packet << pObj->uiObjectID;
					packet << (UINT32)pChatRoom->GetMemberCount();
					packet.PushBack(pCRInfo, sizeof(CHATROOM_INFO));
					pThis->SendPacket2Server(pObj->ServerID, packet);
				}
				bResult = true;
			}
		}
	}

	// response
	CPacketComposer packet(CHATROOM_RG_MODIFY);
	packet << uiID;
	if(bResult) packet << (GLOBAL_STRING_ID)0;
	else packet << DEFAULT_ERROR_ID;
	packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(CHATROOM_GR_OUT)
//{
//	UINT32 uiCharID = 0;
//	UINT32 uiID = 0;
//	UINT32 uiCategory = 0;
//	UINT32 uiNewMaster = 0;
//	TCHAR	szCharName[LEN_NAME+1] = {0, };
//
//	GETVALUE(uiCharID);
//	GETVALUE(uiID);
//	GETVALUE(uiCategory);
//	GETVALUE(uiNewMaster);
//
//	UINT32 uiNowNum = 0;
//
//	CChatRoom *pRoom = GetChatRoomListMgr()->FindRoom(uiID, uiCategory);
//	if(pRoom)
//	{
////		if(pRoom->DeleteMember(uiCharID))
//		{
//			CHATROOM_INFO* pChatRoomInfo = pRoom->GetChatRoomInfo();
//			if(pChatRoomInfo)
//			{
//				uiNowNum = (UINT32)pRoom->GetMemberCount();
//				
//				if(uiNowNum > 0)
//				{
//					//if(pChatRoomInfo->iMasterCharID == uiCharID)				// 방장이 나가려고 한다.
//					if(0 < uiNewMaster)
//					{
//						//uiNewMaster = pRoom->ChangeMaster(uiCharID);
//						pChatRoomInfo->iMasterCharID = uiNewMaster;
//						/*ROOM_MEMBER *pMember = pRoom->FindMember(uiNewMaster);
//						if(pMember)
//							_tcscpy(pChatRoomInfo->szMasterName, pMember->szCharName);*/
//					}
//
//					// 대화방 오브젝트 수정.
//					CHATROOM_OBJECT* pObj = pRoom->GetObject();
//					if(pObj)
//					{
//						CPacketComposer packet(CHATROOM_RG_OBJECT_MODIFY);
//						packet << pObj->uiObjectID;
//						packet << uiNowNum;
//						packet.PushBack(pChatRoomInfo, sizeof(CHATROOM_INFO));
//						pThis->SendPacket2Server(pObj->ServerID, packet);
//					}
//				}
//				else
//				{
//					// 대화방 오브젝트 파괴.
//					CHATROOM_OBJECT* pObj = pRoom->GetObject();
//					if(pObj)
//					{
//						CPacketComposer packet(CHATROOM_RG_OBJECT_DESTROY);
//						packet << pObj->uiObjectID;
//						pThis->SendPacket2Server(pObj->ServerID, packet);
//					}
//
//					GetChatRoomListMgr()->DeleteRoom(uiID, (UINT8)uiCategory);
//				}
//			}
//
//			//// response
//			//CPacketComposer packet(CHATROOM_RG_OUT);
//			//packet << uiCharID;
//			//packet.PushBack(&szCharName, LEN_NAME+1);
//			//packet << (GLOBAL_STRING_ID)0;
//			//packet << uiID;
//			//packet << uiNowNum;
//			//packet << uiNewMaster;
//			//packet << iOtherChatRoom;
//			//SENDPACKET_PLAINTEXT(packet);
//			//return;
//		}
//	}
//
//	//// response
//	//CPacketComposer packet(CHATROOM_RG_OUT);
//	//packet << uiCharID;
//	//packet.PushBack(&szCharName, LEN_NAME+1);
//	//packet << DEFAULT_ERROR_ID;
//	//packet << uiID;
//	//packet << uiNowNum;
//	//packet << uiNewMaster;
//	//packet << iOtherChatRoom;
//	//SENDPACKET_PLAINTEXT(packet);
//}
//DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_RESULT)
{
	INSTANCE_ID			ActPCIID = 0;						// 요청자의 InstanceID
	GLOBAL_STRING_ID	ErrorID = 0;
//	ROOM_MEMBER*		pRoomMember = NULL;
	INDUNIN				stIndunIn;							// 인던입장 정보
	CHATROOM_INFO		stChatRoomInfo;

//	pRoomMember = new ROOM_MEMBER;

	UINT8	byIsCreate, iAdvert = 0;
	TRASH_ITEM	stConsumeItem;
	UINT8	iAdvertLen = 0;
	TCHAR	szAdvert[MAX_CHATROOM_ADVERT_LEN+1] = {0, };

	GETVALUE(ActPCIID);
	GETVALUE(byIsCreate);
//	GETDATA(pRoomMember, sizeof(ROOM_MEMBER));
	GETDATA(&stIndunIn, sizeof(INDUNIN));
	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
	GETVALUE(iAdvert);

	bool bResult = false;

	if(0 != iAdvert)
	{
		GETDATA(&stConsumeItem, sizeof(TRASH_ITEM));
		GETVALUE(iAdvertLen);
		if(iAdvertLen >= MAX_CHATROOM_ADVERT_LEN) iAdvertLen = MAX_CHATROOM_ADVERT_LEN;
		GETDATA(szAdvert, iAdvertLen);
	}

	CChatRoom *pChatRoom = NULL;
	if(1 == byIsCreate/* && stChatRoomInfo.iMasterCharID == pRoomMember->uiCharID*/)
	{
		// 방 생성 최대값을 넘는지 확인 후 생성.
		//if(MAX_ROOM_COUNT / 4 > GetChatRoomListMgr()->GetRoomCount(stChatRoomInfo.iCategory))
		if(MAX_ROOM_COUNT > GetChatRoomListMgr()->GetRoomCountAll())
		{
			stChatRoomInfo.uiRoomNo = GetChatRoomListMgr()->GetAssignRoomNumber();		// 방 번호 부여..
			//_tcscpy(stChatRoomInfo.szMasterName, pRoomMember->szCharName);
			stChatRoomInfo.iCurrentNum = 1;

			pChatRoom = new CChatRoom(&stChatRoomInfo);
			if(pChatRoom)
			{
				pChatRoom->SetServerID(stIndunIn.wServerID);
				bResult = GetChatRoomListMgr()->AddRoom(stChatRoomInfo.uiID, pChatRoom, stChatRoomInfo.iCategory);
			}

			if(!bResult)
			{
				SAFE_DELETE(pChatRoom);
				// Global String ID: 5008104 - 더 이상 방을 만들 수 없습니다.
				ErrorID = 5008104;
			}
			/*else
			{
				iNowNum = (UINT8)pChatRoom->GetMemberCount();
			}*/
		}
		else
		{
			// Global String ID: 5008104 - 더 이상 방을 만들 수 없습니다.
			ErrorID = 5008104;
		}
	}
//	else
	if(0 == ErrorID)
	{
		if(!pChatRoom)
			pChatRoom = GetChatRoomListMgr()->FindRoom(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);

		if(!pChatRoom)
			pChatRoom = GetChatRoomListMgr()->FindRoomByNumber(stChatRoomInfo.uiRoomNo);

		if(pChatRoom)
		{
			if(0 >= pChatRoom->GetChatRoomInfo()->uiRoomNo || 0 >= pChatRoom->GetChatRoomInfo()->uiID || 0 >= pChatRoom->GetChatRoomInfo()->iMasterCharID)
				bResult = false;
			else
				bResult = true;
			//if(!pChatRoom->AddMember(pRoomMember->uiCharID, pRoomMember))
			//{
			//	SAFE_DELETE(pRoomMember);		// 이미 추가된 경우 이므로 메모리에서 삭제한다.
			//}
			//iNowNum = (UINT32)pChatRoom->GetMemberCount();
			//pChatRoom->GetChatRoomInfo()->iCurrentNum = (UINT8)iNowNum;
			stChatRoomInfo.iCurrentNum = pChatRoom->GetChatRoomInfo()->iCurrentNum;
			
			memcpy(&stChatRoomInfo, pChatRoom->GetChatRoomInfo(), sizeof(CHATROOM_INFO));
			//stChatRoomInfo.iCurrentNum = (UINT8)iNowNum;
			//stChatRoomInfo.uiRoomNo = pChatRoom->GetChatRoomInfo()->uiRoomNo;
			//pChatRoom->ModifyChatRoomInfo(&stChatRoomInfo);

			//if(1 != byIsCreate)			// 방 생성시엔 오브젝트도 생성되기 전이므로 보낼수 없음.
			//{
			//	// 대화방 오브젝트 수정.
			//	CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
			//	if(pObj)
			//	{
			//		CPacketComposer packet(CHATROOM_RG_OBJECT_MODIFY);
			//		packet << pObj->uiObjectID;
			//		if(1 == stChatRoomInfo.iCurrentNum)
			//			packet << (UINT32)stChatRoomInfo.iCurrentNum;
			//		else
			//			packet << (UINT32)stChatRoomInfo.iCurrentNum + 1;
			//		packet.PushBack(pChatRoom->GetChatRoomInfo(), sizeof(CHATROOM_INFO));
			//		pThis->SendPacket2Server(pObj->ServerID, packet);
			//	}
			//}
		}
	}

	// response
	if(bResult)
	{
		CPacketComposer packet(CHATROOM_RG_RESULT);
		packet << ActPCIID;
		packet << (GLOBAL_STRING_ID)0;
		packet << byIsCreate;
		packet.PushBack(&stIndunIn, sizeof(INDUNIN));
//		if(0 < _tcslen(stChatRoomInfo.szPassword))
//			_tcscpy(stChatRoomInfo.szPassword, "pw");
		packet.PushBack(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		packet << (UINT32)stChatRoomInfo.iCurrentNum;
		packet << iAdvert;
		if(1 == iAdvert)
		{
			packet.PushBack(&stConsumeItem, sizeof(TRASH_ITEM));
			packet.PushBack(iAdvertLen);
			packet.PushBack(szAdvert, iAdvertLen);
		}
		SENDPACKET_PLAINTEXT(packet);
	}
	else
	{
		if(ErrorID == 0) ErrorID = DEFAULT_ERROR_ID;
		// response
		CPacketComposer packet(CHATROOM_RG_RESULT);
		packet << ActPCIID;
		packet << ErrorID;
		packet << byIsCreate;
		SENDPACKET_PLAINTEXT(packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_ROOM_REGISTER)
{
	SERVER_ID			serverID = 0;
	int					iCnt = 0;
	CHATROOM_INFO		stChatRoomInfo = {0, };
	CHATROOM_OBJECT		stObject = {0, };

	GETVALUE(serverID);
	GETVALUE(iCnt);
	if(iCnt > USER_MAX_PERPACKET) return; // 안전장치

	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
		GETDATA(&stObject, sizeof(CHATROOM_OBJECT));

		// 등록
		CChatRoom *pChatRoom = new CChatRoom(&stChatRoomInfo);
		if(!pChatRoom) return;
		pChatRoom->SetServerID(serverID);
		CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
		if(pObj)
		{
			pObj->uiIndunID = stObject.uiIndunID;
			pObj->iCategory = stObject.iCategory;
			pObj->ServerID = stObject.ServerID;
			pObj->IndunServerID = stObject.IndunServerID;
			pObj->uiObjectID = stObject.uiObjectID;
		}

		if(!GetChatRoomListMgr()->AddRoom(stChatRoomInfo.uiID, pChatRoom, stChatRoomInfo.iCategory))
			SAFE_DELETE(pChatRoom);
	}
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(CHATROOM_GR_CHANGEMASTER)
//{
//	UINT32 uiID = 0;
//	UINT32 uiCharID = 0;
//	CHATROOM_INFO stChatRoomInfo = {0, };
//
//	GETVALUE(uiID);
//	GETVALUE(uiCharID);
//	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));
//
//	bool bResult = false;
//
//	CChatRoom *pChatRoom = GetChatRoomListMgr()->FindRoom(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
//	if(pChatRoom)
//	{
//		CHATROOM_INFO *pCRInfo = pChatRoom->GetChatRoomInfo();
//		if(pCRInfo)
//		{
//			//if(pCRInfo->iMasterCharID == uiCharID)					// 변경전 방장확인...(할 필요가 있을까??)
//			{
//				stChatRoomInfo.uiRoomNo = pCRInfo->uiRoomNo;
//				pCRInfo->iMasterCharID = uiCharID;
//				_tcscpy(pCRInfo->szMasterName, stChatRoomInfo.szMasterName);
//				//bResult = GetChatRoomListMgr()->ModifyRoom(uiCharID, &stChatRoomInfo, stChatRoomInfo.iCategory);
//				// stChatRoomInfo.szPassword 변조해서 보내야 하나?
//				// stChatRoomInfo.szPassword 변조해서 보내야 하나?
//				int nPasswordLen = min(_tcslen(stChatRoomInfo.szPassword), MAX_CHATROOM_PASSWORD_LEN);
//				if(0 < nPasswordLen)
//				{
//					for (int i = 0; i < nPasswordLen; i++)
//					{
//						stChatRoomInfo.szPassword[i] = '*';			// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
//					}
//				}
//				//if(0 < _tcslen(stChatRoomInfo.szPassword))
//				//	_tcscpy(stChatRoomInfo.szPassword, "pw");				// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
//
//				// 대화방 오브젝트 수정.
//				CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
//				if(pObj)
//				{
//					CPacketComposer packet(CHATROOM_RG_OBJECT_MODIFY);
//					packet << pObj->uiObjectID;
//					packet << (UINT32)pChatRoom->GetMemberCount();
//					packet.PushBack(pChatRoom->GetChatRoomInfo(), sizeof(CHATROOM_INFO));
//					pThis->SendPacket2Server(pObj->ServerID, packet);
//				}
//			}
//		}
//	}
//}
//DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(CHATROOM_GR_FORCEOUT)
//{
//	UINT32 uiID = 0;
//	UINT8 iCategory = 0;
//	UINT32 uiCharID = 0, uiTagetID = 0;
//	//BAN_MEMBER *pBanMember = NULL;
//
//	GETVALUE(uiID);
//	GETVALUE(iCategory);
//	GETVALUE(uiCharID);
//	GETVALUE(uiTagetID);
//
//	CChatRoom *pChatRoom = GetChatRoomListMgr()->FindRoom(uiID, iCategory);
//	if(pChatRoom)
//	{
//		CHATROOM_INFO *pCRInfo = pChatRoom->GetChatRoomInfo();
//		if(pCRInfo)
//		{
//			//if(pCRInfo->iMasterCharID == uiCharID)					// 방장확인...(할 필요가 있을까??)
//			//if(pChatRoom->DeleteMember(uiTagetID))
//			{
//				//pChatRoom->DeleteMember(uiTagetID);
//
//				/*pBanMember = pChatRoom->FindBanMember(uiTagetID);
//				if(pBanMember)
//				{
//					pBanMember->uiCount += 1;
//				}
//				else
//				{
//					pBanMember = new BAN_MEMBER;
//					pBanMember->uiCharID = uiTagetID;
//					pBanMember->uiCount = 1;
//					pChatRoom->AddBanMember(uiTagetID, pBanMember);
//				}*/
//
//				// 대화방 오브젝트 수정.
//				CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
//				if(pObj)
//				{
//					CPacketComposer packet(CHATROOM_RG_OBJECT_MODIFY);
//					packet << pObj->uiObjectID;
//					packet << (UINT32)pChatRoom->GetMemberCount();
//					packet.PushBack(pChatRoom->GetChatRoomInfo(), sizeof(CHATROOM_INFO));
//					pThis->SendPacket2Server(pObj->ServerID, packet);
//				}
//			}
//		}
//	}
//}
//DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_ROOMLIST)			// 최대 40개씩만 보내자. 패킷 최대 사이즈 4096 이므로
{
	UINT32 uiID;
	UINT8 iType;

	GETVALUE(uiID);
	GETVALUE(iType);

	STL_ChatRoomList* pChatRoomList = GetChatRoomListMgr()->GetChatRoomList(iType);
	if(!pChatRoomList || 0 > pChatRoomList->size())
	{
		// response
		CPacketComposer packet(CHATROOM_RG_ROOMLIST);
		packet << uiID;
		packet << DEFAULT_ERROR_ID;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	int iSetCount = (int) pChatRoomList->size() / CHATROOM_MAX_PERPACKET ;	// 40개짜리가 몇세트인지 체크
	UINT32 iRemainCount = (UINT32) pChatRoomList->size() % CHATROOM_MAX_PERPACKET;	// 나머지

	if(0 == pChatRoomList->size())
	{
		// response
		CPacketComposer packet(CHATROOM_RG_ROOMLIST);
		packet << uiID;
		packet.PushBack((GLOBAL_STRING_ID)0);
		packet.PushBack((UINT8)3);
		packet.PushBack(iType);
		packet.PushBack(iRemainCount);
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	STL_ChatRoomList_i itrCurr = pChatRoomList->begin();
	for(int i=0; i<iSetCount;++i)
	{
		int iCount = 0;
		CPacketComposer packet(CHATROOM_RG_ROOMLIST);
		packet.PushBack(uiID);
		packet.PushBack((GLOBAL_STRING_ID)0);
		if(0 == i)
			packet.PushBack((UINT8)1);								// iResetFlag == 1 (클라이언트에 리스트 전송시 초기화 여부 플래그)
		else
			packet.PushBack((UINT8)0);								// iResetFlag == 1 (클라이언트에 리스트 전송시 초기화 여부 플래그)
		packet.PushBack(iType);
		//packet.PushBack((UINT32)CHATROOM_MAX_PERPACKET);

		CHATROOM_INFO stChatRoomInfo[CHATROOM_MAX_PERPACKET];
		while(itrCurr != pChatRoomList->end() && iCount < CHATROOM_MAX_PERPACKET)
		{
			CChatRoom* pChatRoom = (*itrCurr).second;
			if(pChatRoom)
			{
				CHATROOM_INFO* pCRInfo = pChatRoom->GetChatRoomInfo();
				if(pCRInfo)
				{
					memcpy(&stChatRoomInfo[iCount], pCRInfo, sizeof(CHATROOM_INFO));
					/*if(704 == pCRInfo->uiID)
					{
						int a = 1;
					}*/
					// stChatRoomInfo.szPassword 변조해서 보내야 하나?
					int nPasswordLen = (int)min(_tcslen(stChatRoomInfo[iCount].szPassword), MAX_CHATROOM_PASSWORD_LEN);
					if(0 < nPasswordLen)
					{
						//for (int i = 0; i < nPasswordLen; i++)
						//{
						//	stChatRoomInfo[iCount].szPassword[i] = '*';			// 보안을 위한 대화방 패스워드 임의 변경..-_-;;
						//}
						_tcscpy(stChatRoomInfo[iCount].szPassword, "****");
					}
					
					iCount++;
				}
				else
				{
					assert(1);
				}
			}
			else
			{
				assert(1);
			}
			itrCurr++;
		}

		packet.PushBack((UINT32)iCount);
		for (int i = 0; i < iCount; i++)
		{
			packet.PushBack(&stChatRoomInfo[i], sizeof(CHATROOM_INFO));
		}
		SENDPACKET_PLAINTEXT(packet);
	}

	// 남은량처리
	if(iRemainCount > 0)
	{
		CPacketComposer packet(CHATROOM_RG_ROOMLIST);
		packet.PushBack(uiID);
		packet.PushBack((GLOBAL_STRING_ID)0);
		if(0 == iSetCount)
			packet.PushBack((UINT8)3);					// iResetFlag == 3 (클라이언트에 리스트 전송시 초기화 및 마지막 플래그)
		else
			packet.PushBack((UINT8)2);					// iResetFlag == 2 (클라이언트에 리스트 전송시 마지막 플래그)
		packet.PushBack(iType);
		packet.PushBack(iRemainCount);
		while(itrCurr != pChatRoomList->end())
		{
			CChatRoom* pChatRoom = (*itrCurr).second;
			if(pChatRoom)
			{
				CHATROOM_INFO* pCRInfo = pChatRoom->GetChatRoomInfo();
				if(pCRInfo)
				{
					packet.PushBack(pCRInfo, sizeof(CHATROOM_INFO));
				}
				else
				{
					assert(1);
				}
			}
			else
			{
				assert(1);
			}
			itrCurr++;
		}
		SENDPACKET_PLAINTEXT(packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_OBJECT)
{
	UINT32 uiID = 0;
	UINT8 iCategory = 0;
	SERVER_ID iServerID = 0, iIndunServerID = 0;
	GU_ID uiObjectID = 0;

	GETVALUE(uiID);
	GETVALUE(iCategory);
	GETVALUE(iServerID);
	GETVALUE(iIndunServerID);
	GETVALUE(uiObjectID);

	CChatRoom *pChatRoom = GetChatRoomListMgr()->FindRoom(uiID, iCategory);
	if(pChatRoom)
	{
		CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
		if(pObj)
		{
			pObj->uiIndunID = uiID;
			pObj->iCategory = iCategory;
			pObj->ServerID = iServerID;
			pObj->IndunServerID = iIndunServerID;
			pObj->uiObjectID = uiObjectID;

			// 인던 서버에 setObject() 하도록 요청.
			CPacketComposer packet(CHATROOM_RG_OBJECT);
			packet << uiID;
			packet << iCategory;
			packet << iServerID;
			packet << iIndunServerID;
			packet << uiObjectID;
			pThis->SendPacket2Server(iIndunServerID, packet);

			// 대화방 오브젝트 수정.
			CPacketComposer packet2(CHATROOM_RG_OBJECT_MODIFY);
			packet2 << pObj->uiObjectID;
			packet2 << (UINT32)pChatRoom->GetMemberCount();
			packet2.PushBack(pChatRoom->GetChatRoomInfo(), sizeof(CHATROOM_INFO));
			pThis->SendPacket2Server(pObj->ServerID, packet2);
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_DESTROY)
{
	UINT32 uiID = 0;
	UINT8 iCategory = 0;

	GETVALUE(uiID);
	GETVALUE(iCategory);

	CChatRoom *pChatRoom = GetChatRoomListMgr()->FindRoom(uiID, iCategory);
	if(pChatRoom)
	{
		//if(pChatRoom->GetMemberCount() != 0) // Error??
		CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
		if(pObj)
		{
			CPacketComposer packet(CHATROOM_RG_OBJECT_DESTROY);
			packet << pObj->uiObjectID;
			//packet << (UINT32)pChatRoom->GetMemberCount();
			//packet.PushBack(pChatRoom->GetChatRoomInfo(), sizeof(CHATROOM_INFO));
			pThis->SendPacket2Server(pObj->ServerID, packet);
		}
	}
	GetChatRoomListMgr()->DeleteRoom(uiID, iCategory);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_ROOMINFO_UPDATE)
{
	CHATROOM_INFO stChatRoomInfo;

	GETDATA(&stChatRoomInfo, sizeof(CHATROOM_INFO));

	CChatRoom *pChatRoom = GetChatRoomListMgr()->FindRoom(stChatRoomInfo.uiID, stChatRoomInfo.iCategory);
#ifdef _DEBUG
	assert(pChatRoom);
#endif
	if(pChatRoom)
	{
		CHATROOM_INFO *pCRInfo = pChatRoom->GetChatRoomInfo();
		if(pCRInfo)
		{
			memcpy(pCRInfo, &stChatRoomInfo, sizeof(CHATROOM_INFO));

			// 대화방 오브젝트 수정.
			CHATROOM_OBJECT* pObj = pChatRoom->GetObject();
			if(pObj)
			{
				CPacketComposer packet(CHATROOM_RG_OBJECT_MODIFY);
				packet << pObj->uiObjectID;
				packet << (UINT32)pChatRoom->GetMemberCount();
				packet.PushBack(pChatRoom->GetChatRoomInfo(), sizeof(CHATROOM_INFO));
				pThis->SendPacket2Server(pObj->ServerID, packet);
			}
		}
	}
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(CHATROOM_GR_ROOMLIST)
//{
//	UINT32 uiCharID;
//	UINT8 uiCategory;
//
//	GETVALUE(uiCharID);
//	GETVALUE(uiCategory);
//
//	STL_ChatRoomList	*pChatRoomList = GetChatRoomListMgr()->GetChatRoomList(uiCategory);
//	if(!pChatRoomList)
//	{
//		// Default Error
//	}
//
//	CPacketComposer packet(CHATROOM_RG_ROOMLIST);
//	packet << uiCharID;
//	packet << (UINT32)pChatRoomList->size();
//
//	STL_ChatRoomList_i it = pChatRoomList->begin();
//	while (it != pChatRoomList->end())
//	{
//		CChatRoom* pChatRoom = (*it).second;
//		if(pChatRoom)
//		{
//			CHATROOM_INFO* pChatRoomInfo = pChatRoom->GetChatRoomInfo();
//			if(pChatRoomInfo)
//			{
//				packet.PushBack(pChatRoom, sizeof(CHATROOM_INFO));
//			}
//		}
//		it++;
//	}
//
//	// 결과 보내기.
//	SENDPACKET_PLAINTEXT(packet);
//}
//DEFINE_PACKET_END()