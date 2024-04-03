// OnlineUserListManager.cpp

#include "StdAfx.h"
#include <time.h>

//#include "OnlineUserInfo.h"
#include "OnlineUserListManager.h"
#ifdef _LATALE_MS
#include "GuildManager.h"
#include "PCMain.h"
#endif

#ifdef _LATALE_AS
#include "../LataleFDSLib/LataleFDSLib.h"
extern int AS_FDS(COnlineUserInfo* pUserInfo,LPVOID pData);
#endif


COnlineUserListManager* COnlineUserListManager::m_pInstance = NULL;

COnlineUserListManager::COnlineUserListManager(void) : m_iTimeoutForCheckLogout(TIMEOUT_CHECK_LOGOUT)
{
}

COnlineUserListManager::~COnlineUserListManager(void)
{
	COnlineUserInfo* pInfo = NULL;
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


bool COnlineUserListManager::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);
	COnlineUserInfo* pInfo = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pInfo = new COnlineUserInfo;
		m_qDirtyList_OnlineUser.push(pInfo);
	}

	assert(nDefaultQueueSize == (int)m_qDirtyList_OnlineUser.size());

	return true;
}


COnlineUserInfo* COnlineUserListManager::New()
{
	CGuardLock lock(&m_LockObject);
	COnlineUserInfo* pInfo = NULL;
	if(m_qDirtyList_OnlineUser.size() > 0)
	{
		pInfo = m_qDirtyList_OnlineUser.front();
		m_qDirtyList_OnlineUser.pop();

		if(!pInfo)
		{
			assert(false && "COnlineUserListManager::New() : FAILED");
			return NULL;
		}
	}
	else
	{
		pInfo = new COnlineUserInfo;
		if(!pInfo)
		{
			assert(false && "COnlineUserListManager::New() : pInfo == NULL");
			return NULL;
		}
	}

	pInfo->Init();

	return pInfo;
}

void COnlineUserListManager::Free(COnlineUserInfo* pInfo)
{
	m_qDirtyList_OnlineUser.push(pInfo);
}

COnlineUserInfo* COnlineUserListManager::Find(UINT32 userID)
{
	if(m_hmOnlineUserList.empty())
		return NULL;

	CGuardLock guard(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
#if 1
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.find(userID);
	if(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		return pInfo;
	}
#else
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && userID == pInfo->GetUserID())
		{
			return pInfo;
		}
		++pos;
	}
#endif
	return NULL;
}

// account ID에 의한 유저 검색
COnlineUserInfo* COnlineUserListManager::FindByID(TCHAR* pszID)
{
	if(m_hmOnlineUserList.empty())
		return NULL;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && _tcscmp(pInfo->GetID(),pszID) == 0)
		{
			return pInfo;
		}
		++pos;
	}
	return NULL;
}

// CharID로 검색
COnlineUserInfo* COnlineUserListManager::FindByCharID(UINT32 uiCharID)
{
	if(0 == uiCharID) return NULL;

	if(m_hmOnlineUserList.empty())
		return NULL;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && (pInfo->GetCharID() == uiCharID))
		{
			return pInfo;
		}
		++pos;
	}
	return NULL;
}

// CharName으로 검색
COnlineUserInfo* COnlineUserListManager::FindByCharName(TCHAR* pszCharName)
{
	if(!pszCharName) return NULL;

	if(m_hmOnlineUserList.empty())
		return NULL;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && (_tcsicmp(pInfo->GetCharName(),pszCharName) == 0))
		{
			return pInfo;
		}
		++pos;
	}
	return NULL;
}


bool COnlineUserListManager::Register(UINT32 userID,COnlineUserInfo* pInfo)
{
	CGuardLock guard(&m_LockObject);
	if(!pInfo)
	{
		return false;
	}
	m_hmOnlineUserList.insert(hmOnlineUserList::value_type(userID,pInfo));

	return true;
}

// 서버 실행중에 Unregister하는 경우는 지양
bool COnlineUserListManager::Unregister(UINT16 /*worldID*/,UINT16 /*serverID*/,UINT32 userID)
{
	CGuardLock guard(&m_LockObject);

	hmOnlineUserList::iterator pos = m_hmOnlineUserList.find(userID);
	if(pos != m_hmOnlineUserList.end())
	{
		COnlineUserInfo* pInfo = (*pos).second;

		// 해당 월드의 채널상의 userID가 일치하는 경우 목록에서 삭제
		if(pInfo /*&& pInfo->GetWorldID() == worldID && pInfo->GetServerID() == serverID*/)
		{
			m_hmOnlineUserList.erase(pos);
			Free(pInfo);
		}
	}
	return true;
}

// LoginID를 사용하여 MGMT상에서 Online으로 설정된 유저를 삭제하여 재로긴 가능하게 함
void COnlineUserListManager::UnregisterByID(TCHAR* pszLoginID)
{
	if(m_hmOnlineUserList.empty())
		return ;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && _tcscmp(pInfo->GetID(),pszLoginID) == 0)
		{
			m_hmOnlineUserList.erase(pos);
			Free(pInfo);
			return;
		}
		++pos;
	}
}

void COnlineUserListManager::Process()
{
	if(m_hmOnlineUserList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{

		}
		++pos;
	}
}

void COnlineUserListManager::Dump()
{
#ifdef _DEBUG
	if(m_hmOnlineUserList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{

			DebugPrint(">>>WID=[%d] SID=[%d] CharID=[%s] %s\n",pInfo->GetWorldID(),pInfo->GetServerID(),pInfo->GetID(),pInfo->GetCharName());
		}
		++pos;
	}
#endif
}

// MainThread : 각 목록의 uiStatus == *_LOGOUT 와 timeout값을 확인(즉, 서버간 이동중 시간 초과인지 체크)
//							하여 목록에서 삭제 ==> 재로긴 가능하게 함.
//
//* 목록상의 유저가 삭제되는 경우
//1. 서버간 이동중 timeout
//2. 해당 서버가 down되는 시점에 MServer상에서 해당 서버 유저 모두 삭제
//3. zombie가 되는 경우, CheatKey나 차후 유저 허용 방식(정책)에 의한 기존 유저 삭제
//

void COnlineUserListManager::CheckTimeoutConnection()
{
	if(m_hmOnlineUserList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	time_t tms;
	time(&tms);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && pInfo->GetStatus() == USERIN_STATUS_OUT)
		{
			if(tms > pInfo->GetLatestLogoutTime() + m_iTimeoutForCheckLogout) 
			{
#ifdef _LATALE_MS
#ifdef __ADD_WORLDTEAM
				if(0 != pInfo->GetTeamID())
				{
					CPCMain::Proc_TEAM_GM_SECEDE(NULL, pInfo->GetTeamID(), pInfo->GetCharID());
				}
#endif
#endif
#ifdef _LATALE_AS
				// 피로도 로그아웃
				AS_FDS(pInfo,(LPVOID)0);
				// For Test
				char szTest[512] = {0,};
				sprintf(szTest, "CheckTimeoutConnection() -- FDS LOGOUT -- AccountID = %s \n", pInfo->GetID());
				SC_ERROR(szTest);
#endif

				m_hmOnlineUserList.erase(pos);
				Free(pInfo);
//#ifdef _DEBUG
#if 0
				_tprintf("UNREGISTERED: serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pInfo->GetServerID(),pInfo->GetUserID(),pInfo->GetID(),pInfo->GetCharName());
				_flushall();
#else
				DebugPrint("UNREGISTERED: serverID=[%d] userID=[%d] szID=[%s] charName=[%s]\n",pInfo->GetServerID(),pInfo->GetUserID(),pInfo->GetID(),pInfo->GetCharName());
#endif
//#endif	
				return;
			}
		}
		++pos;
	}
}

void COnlineUserListManager::DeleteAllUsers(UINT16 serverID)
{
	if(m_hmOnlineUserList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && pInfo->GetServerID() == serverID)
		{
#ifdef _LATALE_MS
#ifdef __ADD_WORLDTEAM
			if(0 != pInfo->GetTeamID())
			{
				CPCMain::Proc_TEAM_GM_SECEDE(NULL, pInfo->GetTeamID(), pInfo->GetCharID());
			}
#endif
#endif
			{
				pos = m_hmOnlineUserList.erase(pos);
				Free(pInfo);
				continue;
			}
		}
		++pos;
	}
}

void COnlineUserListManager::foreach(UINT16 serverID,FN_CALLBACK_ONLINE_USER_MGR pfn,LPVOID pData)
{
	if(m_hmOnlineUserList.empty() || !pfn)
		return;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			if(serverID == 0 || pInfo->GetServerID() == serverID)
			{
				pfn(pInfo,pData);
			}
		}
		++pos;
	}
}

void COnlineUserListManager::ProcessWithFuncion(CConnector* pConnector,bool (*FN)(CConnector*,COnlineUserInfo*))
{
	if(m_hmOnlineUserList.empty())
		return;

	CGuardLock guardLock(&m_LockObject);

	COnlineUserInfo* pInfo = NULL;
	hmOnlineUserList::iterator pos = m_hmOnlineUserList.begin();
	while(pos != m_hmOnlineUserList.end())
	{
		pInfo = (*pos).second;
		if(!FN(pConnector,pInfo))
			return;
		++pos;
	}
}
