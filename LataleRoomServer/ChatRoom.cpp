#include "StdAfx.h"
#include ".\chatroom.h"

CChatRoom::CChatRoom(CHATROOM_INFO* pChatRoomInfo)
{
	ClearAll();

	memset(&m_stObject, 0, sizeof(CHATROOM_OBJECT));

	if(pChatRoomInfo)
		memcpy(&m_stChatRoomInfo, pChatRoomInfo, sizeof(CHATROOM_INFO));
}

CChatRoom::~CChatRoom(void)
{
	ClearAll();
}

void CChatRoom::ClearAll()
{
	/*ClearBanMember();

	for(STL_RoomMemberList_i it = m_mapReservedMemberList.begin(); it != m_mapReservedMemberList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_mapReservedMemberList.clear();

	for(STL_RoomMemberList_i it = m_mapMemberList.begin(); it != m_mapMemberList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_mapMemberList.clear();*/
}

//bool CChatRoom::AddMember(UINT32 uiCharID, ROOM_MEMBER* pCharacter_BasicInfo)
//{
//	if(0 < m_mapMemberList.size() && m_mapMemberList.end() != m_mapMemberList.find(uiCharID)) return false;
//	STL_RoomMemberList_pr pr = m_mapMemberList.insert(STL_RoomMemberList_vt(uiCharID, pCharacter_BasicInfo));
//	if(!pr.second) return false;
//
//	m_stChatRoomInfo.iCurrentNum = GetMemberCount();
//	return true;
//}
//
//bool CChatRoom::DeleteMember(UINT32 uiCharID)
//{
//	STL_RoomMemberList_i it = m_mapMemberList.find(uiCharID);
//	if(it == m_mapMemberList.end()) return false;
//	if((*it).second) delete (*it).second;
//	m_mapMemberList.erase(uiCharID);
//
//	m_stChatRoomInfo.iCurrentNum = GetMemberCount();
//	return true;
//}
//
//ROOM_MEMBER* CChatRoom::FindMember(UINT32 uiCharID)
//{
//	STL_RoomMemberList_i it = m_mapMemberList.find(uiCharID);
//	if(it == m_mapMemberList.end()) return NULL;
//
//	return (*it).second;
//}

//////////////////////////////////////////////////////////////////////////
// m_mapReservedMemberList
//
//bool CChatRoom::AddReservedMember(UINT32 uiCharID, ROOM_MEMBER* pCharacter_BasicInfo)
//{
//	if(m_mapReservedMemberList.end() != m_mapReservedMemberList.find(uiCharID)) return false;
//	STL_RoomMemberList_pr pr = m_mapReservedMemberList.insert(STL_RoomMemberList_vt(uiCharID, pCharacter_BasicInfo));
//	if(!pr.second) return false;
//
//	return false;
//}
//
//bool CChatRoom::DeleteReservedMember(UINT32 uiCharID)
//{
//	STL_RoomMemberList_i it = m_mapReservedMemberList.find(uiCharID);
//	if(it == m_mapReservedMemberList.end()) return false;
//	if((*it).second) delete (*it).second;
//	m_mapReservedMemberList.erase(uiCharID);
//
//	return true;
//}
//
//ROOM_MEMBER* CChatRoom::FindReservedMember(UINT32 uiCharID)
//{
//	STL_RoomMemberList_i it = m_mapReservedMemberList.find(uiCharID);
//	if(it == m_mapReservedMemberList.end()) return NULL;
//
//	return (*it).second;
//}
//
// m_mapReservedMemberList
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
// m_mapBanMemberList
//
//void CChatRoom::ClearBanMember()
//{
//	for(STL_BanMemberList_i it = m_mapBanMemberList.begin(); it != m_mapBanMemberList.end(); ++it)
//	{
//		if((*it).second) delete (*it).second;
//	}
//	m_mapBanMemberList.clear();
//}
//
//bool CChatRoom::AddBanMember(UINT32 uiCharID, BAN_MEMBER* _pBanMember)
//{
//	if(!_pBanMember) return false;
//
//	STL_BanMemberList_i it = m_mapBanMemberList.find(uiCharID);
//	if(it != m_mapBanMemberList.end())
//	{
//		BAN_MEMBER* pBanMember = (*it).second;
//		if(pBanMember)
//		{
//			pBanMember->uiCount = 2; // 2번 부터는 무조건 입장불가이므로 2번 이상 기록할 필요 없음.
//			return true;
//		}
//	}
//
//	STL_BanMemberList_pr pr = m_mapBanMemberList.insert(STL_BanMemberList_vt(uiCharID, _pBanMember));
//	if(!pr.second) return false;
//
//	return true;
//}
//
//BAN_MEMBER* CChatRoom::FindBanMember(UINT32 uiCharID)
//{
//	STL_BanMemberList_i it = m_mapBanMemberList.find(uiCharID);
//	if(it == m_mapBanMemberList.end()) return NULL;
//
//	return (*it).second;
//}
//
// m_mapBanMemberList
//////////////////////////////////////////////////////////////////////////

size_t CChatRoom::GetMemberCount()
{
	/*size_t uiMemberCount = 0;
	uiMemberCount += m_mapMemberList.size();
	uiMemberCount += m_mapReservedMemberList.size();*/

	//return uiMemberCount;

	return m_stChatRoomInfo.iCurrentNum;
}

//UINT32 CChatRoom::ChangeMaster(UINT32 uiOldMaster)
//{
//	STL_RoomMemberList_i it = m_mapMemberList.begin();
//	while (it != m_mapMemberList.end())
//	{
//		if(uiOldMaster != (*it).first)
//		{
//			ROOM_MEMBER* pMember = (*it).second;
//			if(pMember)
//			{
//				m_stChatRoomInfo.iMasterCharID = pMember->uiCharID;
//				_tcscpy(m_stChatRoomInfo.szMasterName, pMember->szCharName);
//			}
//			break;
//		}
//	}
//
//	if(m_stChatRoomInfo.iMasterCharID == uiOldMaster)
//		return 0;
//
//	return m_stChatRoomInfo.iMasterCharID;
//}

bool CChatRoom::ModifyChatRoomInfo(CHATROOM_INFO* pChatRoomInfo)
{
	if(pChatRoomInfo)
	{
		if(pChatRoomInfo->uiID == m_stChatRoomInfo.uiID && pChatRoomInfo->uiRoomNo == m_stChatRoomInfo.uiRoomNo)
		{
			memcpy(&m_stChatRoomInfo, pChatRoomInfo, sizeof(CHATROOM_INFO));
			m_stChatRoomInfo.iCurrentNum = (UINT8)GetMemberCount();
			return true;
		}
	}

	return false;
}