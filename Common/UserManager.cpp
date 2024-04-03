#include "StdAfx.h"
#include ".\usermanager.h"

CUserManager* CUserManager::m_pInstance = NULL;


CUserManager::CUserManager(void)
{
}

CUserManager::~CUserManager(void)
{
	ONLINE_USER_INFO* pInfo = NULL;
	if(!m_qDirtyList_OnlineUser.empty())
	{
		pInfo = m_qDirtyList_OnlineUser.front();

		while(!m_qDirtyList_OnlineUser.empty())
		{
			SAFE_DELETE(pInfo);
			m_qDirtyList_OnlineUser.pop();
			pInfo = m_qDirtyList_OnlineUser.front();
		}
	}

	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		SAFE_DELETE(pInfo);
		++pos;
	}
	m_hmOnlineUserList.clear();
}

bool CUserManager::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);
	ONLINE_USER_INFO* pInfo = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pInfo = new ONLINE_USER_INFO;
		m_qDirtyList_OnlineUser.push(pInfo);
	}

	assert(nDefaultQueueSize == (int)m_qDirtyList_OnlineUser.size());

	return true;
}

ONLINE_USER_INFO* CUserManager::New()
{
	CGuardLock lock(&m_LockObject);
	ONLINE_USER_INFO* pInfo = NULL;
	if(m_qDirtyList_OnlineUser.size() > 0)
	{
		pInfo = m_qDirtyList_OnlineUser.front();
		m_qDirtyList_OnlineUser.pop();

		if(!pInfo)
		{
			assert(false && "CUserManager::New() : FAILED");
			return NULL;
		}
	}
	else
	{
		pInfo = new ONLINE_USER_INFO;
		if(!pInfo)
		{
			assert(false && "CUserManager::New() : pInfo == NULL");
			return NULL;
		}
	}

	return pInfo;
}


ONLINE_USER_INFO* CUserManager::Find(UINT32 uiSessionID)
{
	if(m_hmOnlineUserList.empty())
		return NULL;

	CGuardLock guard(&m_LockObject);

	ONLINE_USER_INFO* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.find(uiSessionID);
	if(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
	}
	return pInfo;
}

ONLINE_USER_INFO* CUserManager::FindByUserID(UINT32 uiUserID)
{
	if(m_hmOnlineUserList.empty())
		return NULL;

	CGuardLock guard(&m_LockObject);

	ONLINE_USER_INFO* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && pInfo->uiUserID == uiUserID)
		{
			return pInfo;
		}
		++pos;
	}
	return NULL;
}

bool CUserManager::Register(UINT32 uiSessionID,ONLINE_USER_INFO* pInfo)
{
	CGuardLock guard(&m_LockObject);
	if(!pInfo)
	{
		return false;
	}
	m_hmOnlineUserList.insert(hmOnlineUserList::value_type(uiSessionID,pInfo));

	return true;
}

bool CUserManager::Unregister(UINT32 uiSessionID)
{
	CGuardLock guard(&m_LockObject);

	hmOnlineUserList::iterator pos = m_hmOnlineUserList.find(uiSessionID);
	if(pos != m_hmOnlineUserList.end())
	{
		ONLINE_USER_INFO* pInfo = (*pos).second;
		if(pInfo)
		{
			m_hmOnlineUserList.erase(pos);
			m_qDirtyList_OnlineUser.push(pInfo);
		}
	}
	return true;
}

void CUserManager::GetUserList(STL_UserList &stlUserList)
{
	if(m_hmOnlineUserList.empty()) return;

	CGuardLock guard(&m_LockObject);

	ONLINE_USER_INFO* pUser = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pUser = (*pos).second;
		if(pUser)
		{
			stlUserList.push_back(*pUser);
		}
		++pos;
	}
}
