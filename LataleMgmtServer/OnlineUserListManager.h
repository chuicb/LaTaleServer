// OnlineUserListManager.h

#pragma once


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace std;
using namespace stdext;

#include "../Common/OnlineUserInfo.h"

typedef int (*FN_CALLBACK_ONLINE_USER_MGR)(COnlineUserInfo* pUserInfo,LPVOID pData);

class CConnector;

#define TIMEOUT_CHECK_LOGOUT 30				// second unit

class COnlineUserListManager
{
public:
	COnlineUserListManager(void);
	virtual ~COnlineUserListManager(void);

	bool Init(int nDefaultQueueSize = 1000);
	void SetTimeoutForCheckLogout(int iTimeout = TIMEOUT_CHECK_LOGOUT)
	{	m_iTimeoutForCheckLogout = iTimeout;}

	COnlineUserInfo* New();
	void Free(COnlineUserInfo* pInfo);

	COnlineUserInfo* Find(UINT32 userID);
	COnlineUserInfo* FindByID(TCHAR* pszID);		// account ID에 의한 검색
	COnlineUserInfo* FindByCharID(UINT32 uiCharID);
	COnlineUserInfo* FindByCharName(TCHAR* pszCharName);

	bool Register(UINT32 userID,COnlineUserInfo* pInfo);
	bool Unregister(UINT16 worldID,UINT16 serverID,UINT32 userID);
	void UnregisterByID(TCHAR* pszLoginID);

	void Process();
	void CheckTimeoutConnection();

	void DeleteAllUsers(UINT16 serverID);

	void Dump();

	void ProcessWithFuncion(CConnector* pConnector,bool (*FN)(CConnector*,COnlineUserInfo*));

	// serverID : 0(all),>0(a server's users)
	void foreach(UINT16 serverID,FN_CALLBACK_ONLINE_USER_MGR,LPVOID pData);

private:
	CLockObject	m_LockObject;

	int m_iTimeoutForCheckLogout;

	typedef queue<COnlineUserInfo*>	qDirtyList_OnlineUser;
	qDirtyList_OnlineUser m_qDirtyList_OnlineUser;


	typedef hash_map<UINT32,COnlineUserInfo*> hmOnlineUserList;
	hmOnlineUserList m_hmOnlineUserList;

	static COnlineUserListManager* m_pInstance;

	COnlineUserListManager(const COnlineUserListManager&);					// 복사본 생성 방지
	COnlineUserListManager& operator=(const COnlineUserListManager&);		// 대입에 의한 생성 방지

public:
	static COnlineUserListManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new COnlineUserListManager;
		}
		return m_pInstance;
	}

};

#define GetOnlineUserListManager() (COnlineUserListManager::GetInstance())
