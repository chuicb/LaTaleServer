#pragma once

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>
#include <queue>

using namespace std;
using namespace stdext;

typedef list<ONLINE_USER_INFO>				STL_UserList;
typedef list<ONLINE_USER_INFO>::iterator	STL_UserList_i;

typedef list<CHARACTER_BASICINFO>			STL_PCBasicInfoList;
typedef list<CHARACTER_BASICINFO>::iterator	STL_PCBasicInfoList_i;

class CPC;
class CPacketComposer;

typedef bool (*CALLBACK_PCMANAGER_FOREACH)(CPC* pPC,LPVOID pData);

class CPCManager
{
public:
	CPCManager(void);
	virtual ~CPCManager(void);

	bool Init(int nDefaultQueueSize = MAX_CLIENT_SESSION);

	int GetCount(){return (int)m_hmPCList.size();}
	int GetCount(INT32 iProviderNo);

	CPC* New();

	CPC* Find(UINT32 instanceID);
	CPC* Find(TCHAR* pszCharName);
	CPC* FindByCharID(UINT32 charID);
	CPC* FindByUserID(USERID userID);
	CPC* FindBySessionID(UINT32 uiSessionID);

	int GetSessionList(SESSION_INFO sessionInfos[],const int& nMaxSessions);

	void Logout(UINT uiInstanceID);

	void LogoutPCs();
#if 0
	void SaveDBAll(CODBC4GameDB* pGameDB);
#else
	void SaveDBAll();
#endif
	void Process(const float& fElapsedTime);

	void GoOutCashShop();
	void BroadcastPacket(CPacketComposer& packet);
	void ForceChannelChange(TCHAR* pszIP,USHORT usPort,TCHAR* pszExceptCharName = NULL);

	void CheckZombie();

	// 2006.03.08 dhpark
	void GetUserList(STL_UserList &stlUserList);

	void MakePCBasicInfo(CPC *_pPC, CHARACTER_BASICINFO &stPCBasicInfo);
	void GetPCBasicInfoList(STL_PCBasicInfoList &stlPCBasicInfoList);	// 2008.04.04 hoony
	// 2008.06.02 dhpark 종료시켜야할 PC를 Kickout합니다.
	void CheckWillBeDisconnect();

#ifdef _DEBUG
	void Dump();
#endif

	int Foreach(CALLBACK_PCMANAGER_FOREACH pfnForeach,LPVOID pData = NULL);

private:

	DWORD		m_dwKeepAliveTimeout;

	typedef queue<CPC*>	queueDirtyList;
	queueDirtyList m_queueDirtyList;

	typedef hash_map<UINT32,CPC*> hmPCList;
	hmPCList m_hmPCList;
	hmPCList m_hmLogoutPCs;
	CLockObject m_LockObject;
};

extern CPCManager g_PCManager;

#define GetPCMgr()	(&g_PCManager)