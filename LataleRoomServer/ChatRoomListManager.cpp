#include "StdAfx.h"
#include ".\chatroomlistmanager.h"
#include "CPacketComposer.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "SessionManager2.h"
#include "IOCPThread2.h"

CChatRoomListManager* CChatRoomListManager::m_pInstance = NULL;

CChatRoomListManager::CChatRoomListManager(void)
{
	m_uiNextRoomNumber = 0;
	ClearAll();
}

CChatRoomListManager::~CChatRoomListManager(void)
{
	ClearAll();
}

bool CChatRoomListManager::Init()
{
	return true;
}

void CChatRoomListManager::ClearAll()
{
	m_listChatRoom_ByNo.clear();

	for (int i = 0; i < MAX_CHATROOM_CATEGORY; i++)
	{
		for(STL_ChatRoomList_i it = m_listChatRoom[i].begin(); it != m_listChatRoom[i].end(); ++it)
		{
			if((*it).second) delete (*it).second;
		}
		m_listChatRoom[i].clear();
	}

	/*for(STL_ChatRoomList_i it = m_listChatRoom_Type1.begin(); it != m_listChatRoom_Type1.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_listChatRoom_Type1.clear();

	for(STL_ChatRoomList_i it = m_listChatRoom_Type2.begin(); it != m_listChatRoom_Type2.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_listChatRoom_Type2.clear();

	for(STL_ChatRoomList_i it = m_listChatRoom_Type3.begin(); it != m_listChatRoom_Type3.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_listChatRoom_Type3.clear();

	for(STL_ChatRoomList_i it = m_listChatRoom_Type4.begin(); it != m_listChatRoom_Type4.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_listChatRoom_Type4.clear();*/
}

bool CChatRoomListManager::AddRoom(UINT32 uiID, CChatRoom* pChatRoom, UINT8 iCategory)
{
	if(!pChatRoom || !pChatRoom->GetChatRoomInfo())
	{
		return false;
	}

	if(CHATROOM_CATEGORY_1 > iCategory || CHATROOM_CATEGORY_4 < iCategory)
	{
		if(CHATROOM_CATEGORY_1 > pChatRoom->GetChatRoomInfo()->iCategory || CHATROOM_CATEGORY_4 < pChatRoom->GetChatRoomInfo()->iCategory) return false;

		AddRoom(uiID, pChatRoom, pChatRoom->GetChatRoomInfo()->iCategory);
	}

	if(m_listChatRoom[iCategory].end() != m_listChatRoom[iCategory].find(uiID)) return false;
	STL_ChatRoomList_pr pr = m_listChatRoom[iCategory].insert(STL_ChatRoomList_vt(uiID, pChatRoom));
	if(!pr.second) return false;

	//switch(iCategory)
	//{
	//case CHATROOM_CATEGORY_1:
	//	{
	//		if(m_listChatRoom_Type1.end() != m_listChatRoom_Type1.find(uiID)) return false;
	//		STL_ChatRoomList_pr pr = m_listChatRoom_Type1.insert(STL_ChatRoomList_vt(uiID, pChatRoom));
	//		if(!pr.second) return false;
	//	}
	//	break;
	//case CHATROOM_CATEGORY_2:
	//	{
	//		if(m_listChatRoom_Type2.end() != m_listChatRoom_Type2.find(uiID)) return false;
	//		STL_ChatRoomList_pr pr = m_listChatRoom_Type2.insert(STL_ChatRoomList_vt(uiID, pChatRoom));
	//		if(!pr.second) return false;
	//	}
	//	break;
	//case CHATROOM_CATEGORY_3:
	//	{
	//		if(m_listChatRoom_Type3.end() != m_listChatRoom_Type3.find(uiID)) return false;
	//		STL_ChatRoomList_pr pr = m_listChatRoom_Type3.insert(STL_ChatRoomList_vt(uiID, pChatRoom));
	//		if(!pr.second) return false;
	//	}
	//    break;
	//case CHATROOM_CATEGORY_4:
	//	{
	//		if(m_listChatRoom_Type4.end() != m_listChatRoom_Type4.find(uiID)) return false;
	//		STL_ChatRoomList_pr pr = m_listChatRoom_Type4.insert(STL_ChatRoomList_vt(uiID, pChatRoom));
	//		if(!pr.second) return false;
	//	}
	//    break;
	//default:
	//	//AddRoom(uiID, pChatRoom, pChatRoom->GetChatRoomInfo()->iCategory);
	//    break;
	//}

	CHATROOM_INFO *pRoomInfo = pChatRoom->GetChatRoomInfo();
	if(pRoomInfo)
	{
		if(m_listChatRoom_ByNo.end() != m_listChatRoom_ByNo.find(pRoomInfo->uiRoomNo)) return false;
		STL_ChatRoomList_ByNo_pr pr = m_listChatRoom_ByNo.insert(STL_ChatRoomList_ByNo_vt(pRoomInfo->uiRoomNo, pRoomInfo->uiID));
		if(!pr.second) return false;
	}

	return true;
}

bool CChatRoomListManager::DeleteRoom(UINT32 uiID, UINT8 iCategory)
{
#ifdef _DEBUG
	assert(iCategory >= 0 && iCategory <= MAX_CHATROOM_CATEGORY-1);
#else
	if(iCategory < 0 || iCategory > MAX_CHATROOM_CATEGORY-1)
		return false;
#endif

	STL_ChatRoomList_i it = m_listChatRoom[iCategory].find(uiID);
	if(it != m_listChatRoom[iCategory].end())
	{
		CChatRoom *pRoom = (*it).second;
		if(pRoom)
		{
			CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
			if(pRoomInfo) m_listChatRoom_ByNo.erase(pRoomInfo->uiRoomNo);
		}

		if((*it).second) delete (*it).second;
		m_listChatRoom[iCategory].erase(uiID);
		return true;
	}
	
	/*switch(iCategory)
	{
	case CHATROOM_CATEGORY_1:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type1.find(uiID);
			if(it != m_listChatRoom_Type1.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type1.erase(uiID);
				return true;
			}
		}
		break;
	case CHATROOM_CATEGORY_2:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type2.find(uiID);
			if(it != m_listChatRoom_Type2.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type2.erase(uiID);
				return true;
			}
		}
		break;
	case CHATROOM_CATEGORY_3:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type3.find(uiID);
			if(it != m_listChatRoom_Type3.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type3.erase(uiID);
				return true;
			}
		}
		break;
	case CHATROOM_CATEGORY_4:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type4.find(uiID);
			if(it != m_listChatRoom_Type4.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type4.erase(uiID);
				return true;
			}
		}
		break;
	default:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type1.find(uiID);
			if(it != m_listChatRoom_Type1.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type1.erase(uiID);
				return true;
			}

			it = m_listChatRoom_Type2.find(uiID);
			if(it != m_listChatRoom_Type2.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type2.erase(uiID);
				return true;
			}

			it = m_listChatRoom_Type3.find(uiID);
			if(it != m_listChatRoom_Type3.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type3.erase(uiID);
				return true;
			}

			it = m_listChatRoom_Type4.find(uiID);
			if(it != m_listChatRoom_Type4.end())
			{
				CChatRoom *pRoom = (*it).second;
				if(pRoom)
				{
					CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
					if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
				}

				if((*it).second) delete (*it).second;
				m_listChatRoom_Type4.erase(uiID);
				return true;
			}
		}
		break;
	}*/

	return false;
}

//bool CChatRoomListManager::ModifyRoom(UINT32 uiID, CHATROOM_INFO* pChatRoomInfo, UINT8 iCategory)
//{
//	if(!pChatRoomInfo)
//	{
//		return false;
//	}
//
//	switch(iCategory)
//	{
//	case CHATROOM_CATEGORY_1:
//		{
//			STL_ChatRoomList_i it = m_listChatRoom_Type1.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type1.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//		}
//		break;
//	case CHATROOM_CATEGORY_2:
//		{
//			STL_ChatRoomList_i it = m_listChatRoom_Type2.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type2.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//		}
//		break;
//	case CHATROOM_CATEGORY_3:
//		{
//			STL_ChatRoomList_i it = m_listChatRoom_Type3.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type3.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//		}
//		break;
//	case CHATROOM_CATEGORY_4:
//		{
//			STL_ChatRoomList_i it = m_listChatRoom_Type4.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type4.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//		}
//		break;
//	default:
//		{
//			STL_ChatRoomList_i it = m_listChatRoom_Type1.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type1.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//
//			it = m_listChatRoom_Type2.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type2.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//
//			it = m_listChatRoom_Type3.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type3.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//
//			it = m_listChatRoom_Type4.find(pChatRoomInfo->uiID);
//			if(m_listChatRoom_Type4.end() != it)
//			{
//				CChatRoom* pRoom = (*it).second;
//				if(!pRoom) return false;
//				pRoom->ModifyChatRoomInfo(pChatRoomInfo);
//				return true;
//			}
//		}
//		break;
//	}
//
//	return false;
//}

CChatRoom* CChatRoomListManager::FindRoom(UINT32 uiID, int iCategory)
{
//#ifdef _DEBUG
//	assert(iCategory >= 0 && iCategory <= MAX_CHATROOM_CATEGORY-1);
//#else
//	if(iCategory < 0 || iCategory > MAX_CHATROOM_CATEGORY-1)
//		return false;
//#endif

	if(iCategory <= 0 || iCategory > MAX_CHATROOM_CATEGORY-1)
	{
		for (int i = 0; i < MAX_CHATROOM_CATEGORY; i++)
		{
			STL_ChatRoomList_i it = m_listChatRoom[i].find(uiID);
			if(it != m_listChatRoom[i].end()) return (*it).second;
		}
	}
	else
	{
		STL_ChatRoomList_i it = m_listChatRoom[iCategory].find(uiID);
		if(it == m_listChatRoom[iCategory].end()) return NULL;

		return (*it).second;
	}

	/*switch(iCategory)
	{
	case CHATROOM_CATEGORY_1:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type1.find(uiID);
			if(it == m_listChatRoom_Type1.end()) return NULL;

			return (*it).second;
		}
		break;
	case CHATROOM_CATEGORY_2:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type2.find(uiID);
			if(it == m_listChatRoom_Type2.end()) return NULL;

			return (*it).second;
		}
		break;
	case CHATROOM_CATEGORY_3:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type3.find(uiID);
			if(it == m_listChatRoom_Type3.end()) return NULL;

			return (*it).second;
		}
		break;
	case CHATROOM_CATEGORY_4:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type4.find(uiID);
			if(it == m_listChatRoom_Type4.end()) return NULL;

			return (*it).second;
		}
		break;
	default:
		{
			STL_ChatRoomList_i it = m_listChatRoom_Type1.find(uiID);
			if(it != m_listChatRoom_Type1.end()) return (*it).second;

			it = m_listChatRoom_Type2.find(uiID);
			if(it != m_listChatRoom_Type2.end()) return (*it).second;

			it = m_listChatRoom_Type3.find(uiID);
			if(it != m_listChatRoom_Type3.end()) return (*it).second;

			it = m_listChatRoom_Type4.find(uiID);
			if(it != m_listChatRoom_Type4.end()) return (*it).second;

			return NULL;
		}
		break;
	}*/

	return NULL;
}

CChatRoom* CChatRoomListManager::FindRoomByNumber(UINT32 uiRoomNO)
{
	if(0 >= uiRoomNO || MAX_ROOM_NUMBER < uiRoomNO)
		return NULL;

	STL_ChatRoomList_ByNo_i it = m_listChatRoom_ByNo.find(uiRoomNO);
	if(it != m_listChatRoom_ByNo.end())
	{
		INT32 uiID = (*it).second;
		for (int i = 0; i < MAX_CHATROOM_CATEGORY; i++)
		{
			STL_ChatRoomList_i it = m_listChatRoom[i].find(uiID);
			if(it != m_listChatRoom[i].end()) return (*it).second;
		}
	}

	/*STL_ChatRoomList_i it = m_listChatRoom_Type1.begin();
	CChatRoom* pRoom = NULL;
	while(it != m_listChatRoom_Type1.end())
	{
		pRoom = (*it).second;
		if(pRoom)
		{
			CHATROOM_INFO *pInfo = pRoom->GetChatRoomInfo();
			if(pInfo)
			{
				if(pInfo->uiRoomNo == uiRoomNO)
					return pRoom;
			}
		}
		++it;
	}
	it = m_listChatRoom_Type2.begin();
	while(it != m_listChatRoom_Type2.end())
	{
		pRoom = (*it).second;
		if(pRoom)
		{
			CHATROOM_INFO *pInfo = pRoom->GetChatRoomInfo();
			if(pInfo)
			{
				if(pInfo->uiRoomNo == uiRoomNO)
					return pRoom;
			}
		}
		++it;
	}
	it = m_listChatRoom_Type3.begin();
	while(it != m_listChatRoom_Type3.end())
	{
		pRoom = (*it).second;
		if(pRoom)
		{
			CHATROOM_INFO *pInfo = pRoom->GetChatRoomInfo();
			if(pInfo)
			{
				if(pInfo->uiRoomNo == uiRoomNO)
					return pRoom;
			}
		}
		++it;
	}
	it = m_listChatRoom_Type4.begin();
	while(it != m_listChatRoom_Type4.end())
	{
		pRoom = (*it).second;
		if(pRoom)
		{
			CHATROOM_INFO *pInfo = pRoom->GetChatRoomInfo();
			if(pInfo)
			{
				if(pInfo->uiRoomNo == uiRoomNO)
					return pRoom;
			}
		}
		++it;
	}*/
	return NULL;
}

UINT32 CChatRoomListManager::GetRoomCountAll()
{
	UINT32 uiCount = 0;

	uiCount = (UINT32)m_listChatRoom_ByNo.size();

	/*uiCount += m_listChatRoom_Type1.size();
	uiCount += m_listChatRoom_Type2.size();
	uiCount += m_listChatRoom_Type3.size();
	uiCount += m_listChatRoom_Type4.size();*/

	return uiCount;
}

UINT32 CChatRoomListManager::GetRoomCount(UINT8 iCategory)
{
#ifdef _DEBUG
	assert(iCategory >= 0 && iCategory <= MAX_CHATROOM_CATEGORY-1);
#else
	if(iCategory < 0 || iCategory > MAX_CHATROOM_CATEGORY-1)
		return 0;
#endif

	return (UINT32)m_listChatRoom[iCategory].size();

	/*switch(iCategory)
	{
	case CHATROOM_CATEGORY_1:
		{
			return m_listChatRoom_Type1.size();
		}
		break;
	case CHATROOM_CATEGORY_2:
		{
			return m_listChatRoom_Type2.size();
		}
		break;
	case CHATROOM_CATEGORY_3:
		{
			return m_listChatRoom_Type3.size();
		}
		break;
	case CHATROOM_CATEGORY_4:
		{
			return m_listChatRoom_Type4.size();
		}
		break;
	default:
		{
			return GetRoomCountAll();
		}
		break;
	}*/

	return 0;
}

//bool CChatRoomListManager::AllowedMakeRoom()
//{
////	if( m_uiDefined_MaxRoomCount > GetRoomCountAll() )
//	{
//		return true;
//	}
//	
//	return false;
//}

UINT32 CChatRoomListManager::GetAssignRoomNumber()
{
	bool bFind = false;

	//// 1 ~ 999 번까지 모두 사용되면 다시 1번부터 사용.
	//while (!bFind)
	//{
	//	if(MAX_ROOM_NUMBER <= m_uiNextRoomNumber)
	//		m_uiNextRoomNumber = 1;
	//	else
	//		m_uiNextRoomNumber++;

	//	if(NULL == FindRoomByNumber(m_uiNextRoomNumber))
	//		bFind = true;
	//}

	// 1 번부터 다시 사용되지 않는 넘버 찾기.
	UINT32 uiNextRoomNumber = 1;
	while (!bFind)
	{
		if(NULL == FindRoomByNumber(uiNextRoomNumber))
			bFind = true;
		else
		{
			if(MAX_ROOM_NUMBER <= uiNextRoomNumber)
				uiNextRoomNumber = 1;
			else
				uiNextRoomNumber++;
		}
	}

	return uiNextRoomNumber;
}

void CChatRoomListManager::DestroyAllRoomInServer(UINT16 uiServerID)
{
	CChatRoom* pRoom = NULL;
	for (int i = 0; i < MAX_CHATROOM_CATEGORY; i++)
	{
		STL_ChatRoomList_i it = m_listChatRoom[i].begin();
		while(it != m_listChatRoom[i].end())
		{
			pRoom = (*it).second;
			if(pRoom)
			{
				if(uiServerID == pRoom->GetServerID())
				{
					// 대화방 오브젝트 파괴.
					CHATROOM_OBJECT* pObj = pRoom->GetObject();
					if(pObj)
					{
						CPacketComposer packet(CHATROOM_RG_OBJECT_DESTROY);
						packet << pObj->uiObjectID;
						CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pObj->ServerID);
						if(pServerInfo)
						{
							CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
						}
					}
					CChatRoom *pRoom = (*it).second;
					if(pRoom)
					{
						CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
						if(pRoomInfo) m_listChatRoom_ByNo.erase(pRoomInfo->uiRoomNo);
					}

					SAFE_DELETE((*it).second);
					it = m_listChatRoom[i].erase(it);
					continue;
				}
			}
			++it;
		}
	}

	//STL_ChatRoomList_i it = m_listChatRoom_Type1.begin();
	//CChatRoom* pRoom = NULL;
	//while(it != m_listChatRoom_Type1.end())
	//{
	//	pRoom = (*it).second;
	//	if(pRoom)
	//	{
	//		if(uiServerID == pRoom->GetServerID())
	//		{
	//			// 대화방 오브젝트 파괴.
	//			CHATROOM_OBJECT* pObj = pRoom->GetObject();
	//			if(pObj)
	//			{
	//				CPacketComposer packet(CHATROOM_RG_OBJECT_DESTROY);
	//				packet << pObj->uiObjectID;
	//				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
	//				if(pServerInfo)
	//				{
	//					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	//				}
	//			}
	//			CChatRoom *pRoom = (*it).second;
	//			if(pRoom)
	//			{
	//				CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
	//				if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
	//			}

	//			SAFE_DELETE((*it).second);
	//			it = m_listChatRoom_Type1.erase(it);
	//			continue;
	//		}
	//	}
	//	++it;
	//}
	//it = m_listChatRoom_Type2.begin();
	//while(it != m_listChatRoom_Type2.end())
	//{
	//	pRoom = (*it).second;
	//	if(pRoom)
	//	{
	//		if(uiServerID == pRoom->GetServerID())
	//		{
	//			// 대화방 오브젝트 파괴.
	//			CHATROOM_OBJECT* pObj = pRoom->GetObject();
	//			if(pObj)
	//			{
	//				CPacketComposer packet(CHATROOM_RG_OBJECT_DESTROY);
	//				packet << pObj->uiObjectID;
	//				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
	//				if(pServerInfo)
	//				{
	//					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	//				}
	//			}
	//			CChatRoom *pRoom = (*it).second;
	//			if(pRoom)
	//			{
	//				CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
	//				if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
	//			}

	//			SAFE_DELETE((*it).second);
	//			it = m_listChatRoom_Type2.erase(it);
	//			continue;
	//		}
	//	}
	//	++it;
	//}
	//it = m_listChatRoom_Type3.begin();
	//while(it != m_listChatRoom_Type3.end())
	//{
	//	pRoom = (*it).second;
	//	if(pRoom)
	//	{
	//		if(uiServerID == pRoom->GetServerID())
	//		{
	//			// 대화방 오브젝트 파괴.
	//			CHATROOM_OBJECT* pObj = pRoom->GetObject();
	//			if(pObj)
	//			{
	//				CPacketComposer packet(CHATROOM_RG_OBJECT_DESTROY);
	//				packet << pObj->uiObjectID;
	//				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
	//				if(pServerInfo)
	//				{
	//					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	//				}
	//			}
	//			CChatRoom *pRoom = (*it).second;
	//			if(pRoom)
	//			{
	//				CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
	//				if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
	//			}

	//			SAFE_DELETE((*it).second);
	//			it = m_listChatRoom_Type3.erase(it);
	//			continue;
	//		}
	//	}
	//	++it;
	//}
	//it = m_listChatRoom_Type4.begin();
	//while(it != m_listChatRoom_Type4.end())
	//{
	//	pRoom = (*it).second;
	//	if(pRoom)
	//	{
	//		if(uiServerID == pRoom->GetServerID())
	//		{
	//			// 대화방 오브젝트 파괴.
	//			CHATROOM_OBJECT* pObj = pRoom->GetObject();
	//			if(pObj)
	//			{
	//				CPacketComposer packet(CHATROOM_RG_OBJECT_DESTROY);
	//				packet << pObj->uiObjectID;
	//				CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(uiServerID);
	//				if(pServerInfo)
	//				{
	//					CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	//				}
	//			}
	//			CChatRoom *pRoom = (*it).second;
	//			if(pRoom)
	//			{
	//				CHATROOM_INFO *pRoomInfo = pRoom->GetChatRoomInfo();
	//				if(pRoomInfo) m_listChatRoom.erase(pRoomInfo->uiRoomNo);
	//			}

	//			SAFE_DELETE((*it).second);
	//			it = m_listChatRoom_Type4.erase(it);
	//			continue;
	//		}
	//	}
	//	++it;
	//}
}

STL_ChatRoomList* CChatRoomListManager::GetChatRoomList(UINT8 iCategory)
{
#ifdef _DEBUG
	assert(iCategory >= 0 && iCategory <= MAX_CHATROOM_CATEGORY-1);
#else
	if(iCategory < 0 || iCategory > MAX_CHATROOM_CATEGORY-1)
		return 0;
#endif

	return &m_listChatRoom[iCategory];

//	switch(uiCategory)
//	{
//	case CHATROOM_CATEGORY_1:
//		return &m_listChatRoom_Type1;
////		break;
//	case CHATROOM_CATEGORY_2:
//		return &m_listChatRoom_Type2;
////		break;
//	case CHATROOM_CATEGORY_3:
//		return &m_listChatRoom_Type3;
////	    break;
//	case CHATROOM_CATEGORY_4:
//		return &m_listChatRoom_Type4;
////	    break;
//	default:
//		return NULL;
////	    break;
//	}
}

void CChatRoomListManager::Test_MakeBot(UINT32 uiCount)
{
	UINT32 i = 0;

	if(uiCount == 0)
	{
	}

	CChatRoom *pChatRoom = NULL;

	for (i = 5; i < 250; i++)
	{
		CHATROOM_INFO stInfo = {0, };
		stInfo.uiID = 600+i;
		stInfo.uiRoomNo = i;
		stInfo.iMasterCharID = 600+i;
		wsprintf(stInfo.szMasterName, "%d_Bot", stInfo.uiRoomNo);
		wsprintf(stInfo.szTitle, "Bot's Room_%d abcd fghr ieqe iqoa sdad", stInfo.uiRoomNo);
		pChatRoom = new CChatRoom(&stInfo);
		pChatRoom->SetServerID(851);
		STL_ChatRoomList_pr pr = m_listChatRoom[0].insert(STL_ChatRoomList_vt(pChatRoom->GetChatRoomInfo()->uiID, pChatRoom));
		m_listChatRoom_ByNo.insert(STL_ChatRoomList_ByNo_vt(pChatRoom->GetChatRoomInfo()->uiRoomNo, pChatRoom->GetChatRoomInfo()->uiID));
	}

	for (i = 250; i < 500; i++)
	{
		CHATROOM_INFO stInfo = {0, };
		stInfo.uiID = 600+i;
		stInfo.uiRoomNo = i;
		stInfo.iMasterCharID = 600+i;
		wsprintf(stInfo.szMasterName, "%d_Bot", stInfo.uiRoomNo);
		wsprintf(stInfo.szTitle, "Bot's Room_%d 344t rg55 reg4 4fgr 4f43", stInfo.uiRoomNo);
		pChatRoom = new CChatRoom(&stInfo);
		pChatRoom->SetServerID(851);
		STL_ChatRoomList_pr pr = m_listChatRoom[1].insert(STL_ChatRoomList_vt(pChatRoom->GetChatRoomInfo()->uiID, pChatRoom));
		m_listChatRoom_ByNo.insert(STL_ChatRoomList_ByNo_vt(pChatRoom->GetChatRoomInfo()->uiRoomNo, pChatRoom->GetChatRoomInfo()->uiID));
	}

	for (i = 500; i < 750; i++)
	{
		CHATROOM_INFO stInfo = {0, };
		stInfo.uiID = 600+i;
		stInfo.uiRoomNo = i;
		stInfo.iMasterCharID = 600+i;
		wsprintf(stInfo.szMasterName, "%d_Bot", stInfo.uiRoomNo);
		wsprintf(stInfo.szTitle, "Bot's Room_%d fdg5 4f43 erg5 rf34 45f4", stInfo.uiRoomNo);
		pChatRoom = new CChatRoom(&stInfo);
		pChatRoom->SetServerID(851);
		STL_ChatRoomList_pr pr = m_listChatRoom[2].insert(STL_ChatRoomList_vt(pChatRoom->GetChatRoomInfo()->uiID, pChatRoom));
		m_listChatRoom_ByNo.insert(STL_ChatRoomList_ByNo_vt(pChatRoom->GetChatRoomInfo()->uiRoomNo, pChatRoom->GetChatRoomInfo()->uiID));
	}

	for (i = 750; i < 999; i++)
	{
		CHATROOM_INFO stInfo = {0, };
		stInfo.uiID = 600+i;
		stInfo.uiRoomNo = i;
		stInfo.iMasterCharID = 600+i;
		wsprintf(stInfo.szMasterName, "%d_Bot", stInfo.uiRoomNo);
		wsprintf(stInfo.szTitle, "Bot's Room_%d 4t34 rg4t 4tff 45tg g543", stInfo.uiRoomNo);
		pChatRoom = new CChatRoom(&stInfo);
		pChatRoom->SetServerID(851);
		STL_ChatRoomList_pr pr = m_listChatRoom[3].insert(STL_ChatRoomList_vt(pChatRoom->GetChatRoomInfo()->uiID, pChatRoom));
		m_listChatRoom_ByNo.insert(STL_ChatRoomList_ByNo_vt(pChatRoom->GetChatRoomInfo()->uiRoomNo, pChatRoom->GetChatRoomInfo()->uiID));
	}
}
