// OnlineFriendManager.h

#pragma once


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0		// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>
#include <set>

using namespace std;
using namespace stdext;


class COnlineFriendManager
{
public:

	typedef set<UINT32> setCharIDList;
	typedef hash_map<UINT32,setCharIDList*> hmOnlineFriendList;


	COnlineFriendManager(void);
	virtual ~COnlineFriendManager(void);

	bool Init();
	bool Exit();

	int Register(UINT32 uiCharID,UINT32 ids[],int nCount);
	int Unregister(UINT32 uiCharID);
	int Add(UINT32 uiCharID,UINT32 uiFriendCharID);
	int Delete(UINT32 uiCharID,UINT32 uiFriendCharID);

	setCharIDList* GetFriendCharIDs(UINT32 uiCharID);
	setCharIDList* GetCharIDs(UINT32 uiFriendCharID);

	bool IsFriend(UINT32 uiCharID_Target,UINT32 uiCharID);

	void Dump();

private:

	// Find and New
	setCharIDList* _FindFrom(hmOnlineFriendList& hmList,UINT32 uiCharID);


private:

	CLockObject	m_LockObject;

	hmOnlineFriendList m_hmList_CharID;				// <charID,friendCharIDs>
	hmOnlineFriendList m_hmList_FriendCharID;		// <friendCharID,setCharIDs>

	static COnlineFriendManager* m_pInstance;

	COnlineFriendManager(const COnlineFriendManager&);					// 복사본 생성 방지
	COnlineFriendManager& operator=(const COnlineFriendManager&);		// 대입에 의한 생성 방지

public:
	static COnlineFriendManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new COnlineFriendManager;
		}
		return m_pInstance;
	}

};

#define GetOnlineFriendManager() (COnlineFriendManager::GetInstance())
