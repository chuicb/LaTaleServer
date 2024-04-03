// OnlineUserManager.h

#pragma once

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif

#include <hash_map>

using namespace std;
using namespace stdext;

#include "LockObject.h"
#include "GuardLock.h"
#include "../Common/OnlineUserInfo.h"

typedef list<ONLINE_USER_INFO>				STL_UserList;
typedef list<ONLINE_USER_INFO>::iterator	STL_UserList_i;

class CUserManager
{
public:
	CUserManager(void);
	virtual ~CUserManager(void);

	bool Init(int nDefaultQueueSize = 1000);

	ONLINE_USER_INFO* New();
	ONLINE_USER_INFO* Find(UINT32 uiSessionID);
	ONLINE_USER_INFO* FindByUserID(UINT32 uiUserID);
	bool Register(UINT32 uiSessionID,ONLINE_USER_INFO* pInfo);
	bool Unregister(UINT32 uiSessionID);

	// 2006.03.08 dhpark 유저정보를 리스트로 복사하여 반환합니다.
	void GetUserList(STL_UserList &stlUserList);

private:
	CLockObject	m_LockObject;

	typedef queue<ONLINE_USER_INFO*>	qDirtyList_OnlineUser;
	qDirtyList_OnlineUser m_qDirtyList_OnlineUser;

	typedef hash_map<UINT32,ONLINE_USER_INFO*> hmOnlineUserList;
	hmOnlineUserList m_hmOnlineUserList;

	static CUserManager* m_pInstance;

	CUserManager(const CUserManager&);					// 복사본 생성 방지
	CUserManager& operator=(const CUserManager&);		// 대입에 의한 생성 방지

public:
	static CUserManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CUserManager;
		}
		return m_pInstance;
	}
};

#define GetUserManager() (CUserManager::GetInstance())
