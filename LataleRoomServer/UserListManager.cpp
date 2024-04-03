#include "StdAfx.h"
#include ".\userlistmanager.h"

CUserListManager* CUserListManager::m_pInstance = NULL;

CUserListManager::CUserListManager(void)
{
	Clear();
}

CUserListManager::~CUserListManager(void)
{
	Clear();
}

bool CUserListManager::Init()
{
	return true;
}

void CUserListManager::Clear()
{
	for(STL_MemberList_i it = m_mapUserList.begin(); it != m_mapUserList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_mapUserList.clear();
}

bool CUserListManager::AddorModifyUserList(UINT32 uiID, CHARACTER_BASICINFO* pCharacter_BasicInfo)
{
	if(!pCharacter_BasicInfo) return false;

	STL_MemberList_i it = m_mapUserList.find(uiID);
	if(m_mapUserList.end() != it)
	{
		CHARACTER_BASICINFO *pOldInfo = (*it).second;
		if(!pOldInfo) return false;
		memcpy(pOldInfo, pCharacter_BasicInfo, sizeof(CHARACTER_BASICINFO));
		return true;
	}
	else
	{
		CHARACTER_BASICINFO* pCharInfo = new CHARACTER_BASICINFO;
		memcpy(pCharInfo, pCharacter_BasicInfo, sizeof(CHARACTER_BASICINFO));
		STL_MemberList_pr pr = m_mapUserList.insert(STL_MemberList_vt(uiID, pCharInfo));
		if(!pr.second)
		{
			SAFE_DELETE(pCharInfo);
			return false;
		}
	}

	return true;
}

bool CUserListManager::DeleteUserList(UINT32 uiID)
{
	STL_MemberList_i it = m_mapUserList.find(uiID);
	if(it == m_mapUserList.end()) return false;
	CHARACTER_BASICINFO *pCharInfo = (*it).second;
	if(pCharInfo) SAFE_DELETE(pCharInfo);
	m_mapUserList.erase(uiID);

	return true;
}

CHARACTER_BASICINFO* CUserListManager::FindUserList(UINT32 uiID)
{
	STL_MemberList_i it = m_mapUserList.find(uiID);
	if(it == m_mapUserList.end()) return NULL;

	return (*it).second;
}

void CUserListManager::DeleteUserListInServer(SERVER_ID uiServerID)
{
	STL_MemberList_i it = m_mapUserList.begin();
	CHARACTER_BASICINFO* pCharInfo = NULL;
	INT32 uiID;
	while(it != m_mapUserList.end())
	{
		uiID = (*it).first;
		pCharInfo = (*it).second;
		if(pCharInfo)
		{
			if(uiServerID == pCharInfo->wServerID)
			{
				SAFE_DELETE((*it).second);
				it = m_mapUserList.erase(it);
				continue;
			}
		}
		++it;
	}
}

void CUserListManager::Test_MakeBot(UINT32 uiCount)
{
	for (UINT32 i = 0; i < uiCount; i++)
	{
		CHARACTER_BASICINFO* pCharInfo = new CHARACTER_BASICINFO;
		ZeroMemory(pCharInfo, sizeof(CHARACTER_BASICINFO));
		pCharInfo->uiCharID = 60000+i;
		pCharInfo->uiLevel = (UINT16)min(1+i, 200);
		pCharInfo->uiClassType = (UINT8)pCharInfo->uiCharID % 5 + 1;
		if(i % 2 == 1)
			pCharInfo->uiSex = 1;
		else
			pCharInfo->uiSex = 2;
		wsprintf(pCharInfo->szName, "Bot_%u", 60000+i);
		STL_MemberList_pr pr = m_mapUserList.insert(STL_MemberList_vt(60000+i, pCharInfo));
	}
}
//CHARACTER_BASICINFO* CUserListManager::FindUserList(TCHAR* pCharName)
//{
//	STL_MemberList_i it = m_mapUserList.find(uiID);
//	if(it == m_mapUserList.end()) return NULL;
//
//	return (*it).second;
//}