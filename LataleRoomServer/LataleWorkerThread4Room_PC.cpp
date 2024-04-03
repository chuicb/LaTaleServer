// // LataleWorkerThread4MGMT_proc.cpp
#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "../LataleMGMTServer/ServerInfo.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "CPacketComposer.h"
#include "SessionManager2.h"

#include "GlobalDefines_Share.h"
#include "UserListManager.h"
//#include "ChatRoomListManager.h"

#include "../LataleMapLoader/SPOptionDef.h"

//inline bool IsAllowed(int eGameOption)
//{
//	return m_iGameOptions & eGameOption;
//}

DEFINE_PACKET_PROC(CHATROOM_GR_PCINOUT)
{
	UINT32 uiCharID;
	UINT8 uiInOut;
	CHARACTER_BASICINFO stCharacter_BasicInfo = {0, };

	GETVALUE(uiCharID);
	GETVALUE(uiInOut);

	bool bResult = false;

	if(1 == uiInOut)
	{
		GETDATA(&stCharacter_BasicInfo, sizeof(CHARACTER_BASICINFO));

		bResult = GetUserListMgr()->AddorModifyUserList(uiCharID, &stCharacter_BasicInfo);
	}
	else
	{
		bResult = GetUserListMgr()->DeleteUserList(uiCharID);
	}

	//// response
	//CPacketComposer packet(CHATROOM_RG_PCINFO/* OUT*/);
	//packet << resultCode;
	//SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_PCINFO_MODIFY)
{
	UINT32 uiCharID;
	CHARACTER_BASICINFO stCharacter_BasicInfo = {0, };

	GETVALUE(uiCharID);
	GETDATA(&stCharacter_BasicInfo, sizeof(CHARACTER_BASICINFO));

	GetUserListMgr()->AddorModifyUserList(uiCharID, &stCharacter_BasicInfo);

	//// response
	//CPacketComposer packet(CHATROOM_RG_PCSTYLE_MODIFY);
	//packet << resultCode;
	//SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(CHATROOM_GR_INVITE)
//{
//	//GetUserListMgr()->FindUserList()
//	//GetServerManager()-
//}
//DEFINE_PACKET_END()

//DEFINE_PACKET_PROC(CHATROOM_GR_OTHERPC_INFO)
//{
//	UINT32 uiCharID;
//	GETVALUE(uiCharID);
//
//	CHARACTER_BASICINFO *pBasicInfo = GetUserListMgr()->FindUserList(uiCharID);
//	if(!pBasicInfo) return;
//
//	CServerInfo *pServerInfo = GetServerManager()->GetServerInfo(pBasicInfo->wServerID);
//	if(!pServerInfo)
//	{
//		char szError[512] = {0,};
//		sprintf(szError, "CHATROOM_GR_OTHERPC_INFO -- if(!pServerInfo) \n");
//		SC_ERROR(szError);
//		sprintf(szError, "    uiCharID = %u, wServerID = %d \n", uiCharID, pBasicInfo->wServerID);
//		SC_ERROR(szError);
//
//		CPacketComposer packet(CHATROOM_RG_OTHERPC_INFO);
//		packet << uiCharID;
//		packet << DEFAULT_ERROR_ID;
//		SENDPACKET_PLAINTEXT(packet);
//		return;
//	}
//
//	// response
//	CPacketComposer packet(CHATROOM_GR_OTHERPC_INFO_REQ);
//	packet << uiCharID;
//	pThis->SendPacket2Server(pBasicInfo->wServerID, packet);
//}
//DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_USER_REGISTER)
{
	int					iCnt = 0;
	CHARACTER_BASICINFO	stUser = {0,};

	GETVALUE(iCnt);
	if(iCnt > USER_MAX_PERPACKET) return; // 안전장치

	for(int i=0; i<iCnt; i++)
	{
		GETDATA(&stUser, sizeof(CHARACTER_BASICINFO));

		// 등록
		GetUserListMgr()->AddorModifyUserList(stUser.uiCharID, &stUser);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHATROOM_GR_USERLIST)						// 최대 50개씩만 보내자. 패킷 최대 사이즈 4096 이므로
{
	UINT32 uiID, uiCharID;
	UINT8 uiSex;
	UINT16 uiMinLv, uiMaxLv;
	PCSTATUS_STYLE stStyle;

	GETVALUE(uiID);
	GETVALUE(uiCharID);
	GETVALUE(uiSex);
	GETVALUE(uiMinLv);
	GETVALUE(uiMaxLv);
	GETDATA(&stStyle, sizeof(PCSTATUS_STYLE));

	UINT16 uiLvTemp;
	if(uiMinLv > uiMaxLv)
	{
		uiLvTemp = uiMaxLv;
		uiMaxLv = uiMinLv;
		uiMinLv = uiLvTemp;
	}

	STL_MemberList	MapResultList;
	STL_MemberList	*pMapUserList;
	pMapUserList = GetUserListMgr()->GetMemberList();
	if(!pMapUserList || 0 >= pMapUserList->size())
	{
		// response
		CPacketComposer packet(CHATROOM_RG_USERLIST);
		packet << uiID;
		packet << (GLOBAL_STRING_ID)0;
		packet << (UINT32)0;
		SENDPACKET_PLAINTEXT(packet);
		return;
	}

	STL_MemberList_i it = pMapUserList->begin();
	while (it != pMapUserList->end())
	{
		CHARACTER_BASICINFO* pBasicInfo = (*it).second;
		if(pBasicInfo)
		{
			//if(pBasicInfo->iGameOptions & SSO_REQ_CHATROOM_UNUSED)	// 검색 허용. (검색 불허 대상자는 목록 자체에 없음.)
			if(uiCharID != pBasicInfo->uiCharID)						// 검색 요청자는 제외
			{
				if(0 == uiSex || uiSex == pBasicInfo->uiSex)
				{
					if(uiMinLv <= pBasicInfo->uiLevel && uiMaxLv >= pBasicInfo->uiLevel)
					{
						if((0 == stStyle.uiHair || stStyle.uiHair == pBasicInfo->stStyle.uiHair) &&
						(0 == stStyle.uiFashion || stStyle.uiFashion == pBasicInfo->stStyle.uiFashion) &&
						(0 == stStyle.uiPersonality || stStyle.uiPersonality == pBasicInfo->stStyle.uiPersonality) &&
						(0 == stStyle.uiCondition || stStyle.uiCondition == pBasicInfo->stStyle.uiCondition))
						{
							MapResultList.insert(STL_MemberList_vt((*it).first, (*it).second));
						}
					}
				}
			}
		}

		if( GetUserListMgr()->GetDefinedMaxUserCount() <= MapResultList.size() )
			break;
		else
			it++;
	}

	CPacketComposer packet(CHATROOM_RG_USERLIST);
	packet.PushBack(uiID);
	packet.PushBack((GLOBAL_STRING_ID)0);
	packet.PushBack((UINT32)MapResultList.size());

	STL_MemberList_i itrCurr = MapResultList.begin();
	while(itrCurr != MapResultList.end())
	{
		CHARACTER_BASICINFO* pCharInfo = (*itrCurr).second;
		if(pCharInfo)
		{
			packet.PushBack(pCharInfo, sizeof(CHARACTER_BASICINFO));
		}
		itrCurr++;
	}
	SENDPACKET_PLAINTEXT(packet);

	//int iSetCount = MapResultList.size() / 80 ;	// 40개짜리가 몇세트인지 체크
	//int iRemainCount = MapResultList.size() % 80;	// 나머지

	//STL_MemberList_i itrCurr = MapResultList.begin();
	//for(int i=0; i<iSetCount;++i)
	//{
	//	int iCount = 0;
	//	CPacketComposer packet(CHATROOM_RG_USERLIST);
	//	packet.PushBack(uiID);
	//	packet.PushBack((GLOBAL_STRING_ID)0);
	//	packet.PushBack((UINT32)80);
	//	while(itrCurr != MapResultList.end() && iCount < 80)
	//	{
	//		CHARACTER_BASICINFO* pCharInfo = (*itrCurr).second;
	//		if(pCharInfo)
	//		{
	//			packet.PushBack(pCharInfo, sizeof(CHARACTER_BASICINFO));
	//		}
	//		itrCurr++;
	//		iCount++;
	//	}
	//	SENDPACKET_PLAINTEXT(packet);
	//}

	//// 남은량처리
	//if(iRemainCount > 0)
	//{
	//	CPacketComposer packet(CHATROOM_RG_USERLIST);
	//	packet.PushBack(uiID);
	//	packet.PushBack((GLOBAL_STRING_ID)0);
	//	packet.PushBack(iRemainCount);
	//	while(itrCurr != MapResultList.end())
	//	{
	//		CHARACTER_BASICINFO* pCharInfo = (*itrCurr).second;
	//		if(pCharInfo)
	//		{
	//			packet.PushBack(pCharInfo, sizeof(CHARACTER_BASICINFO));
	//		}
	//		itrCurr++;
	//	}
	//	SENDPACKET_PLAINTEXT(packet);
	//}

	// 결과 보내기.
	//FindAndSendPCLIST(&MapResultList);

}
DEFINE_PACKET_END()