// DynamicObjectManager.h

// 게임중 동적으로 생성되는 객체 관리자 : LootingBag,Bullet,...

#pragma once

#include <queue>

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

#define MAX_DEFAULE_DYNAMIC_OBJECTS		0

using namespace std;
using namespace stdext;

class CBaseEntity;
class CLockObject;

class CDynamicObjectManager
{
public:
	CDynamicObjectManager(void);
	virtual ~CDynamicObjectManager(void);

	bool Init(int nDefaultQueueSize = MAX_DEFAULE_DYNAMIC_OBJECTS);

	CBaseEntity* New(int iEntityType);
	void Release(CBaseEntity* pObject);

	void Process(const float& fElapsedTime);

	CBaseEntity* Find(UINT32 uiInstanceID);

	int GetCount(){return (int)m_hmUsedList.size();}

private:

//	typedef queue<CBaseEntity*>	queueItem;
//#ifdef __ADD_CHATROOM
//	queueItem m_queueDirtyList[MAX_DIRTYLIST_COUNT];					// 루팅백, 대화방오브젝트 각각 관리..
//#else
//	queueItem m_queueDirtyList;
//#endif

	typedef hash_map<UINT32,CBaseEntity*> hmUsedList; 
	hmUsedList m_hmUsedList;
	hmUsedList::iterator m_Pos;
	bool m_bEntryDeleted;

	CLockObject m_LockObject;

	static CDynamicObjectManager* m_pInstance;

	CDynamicObjectManager(const CDynamicObjectManager&);					// 복사본 생성 방지
	CDynamicObjectManager& operator=(const CDynamicObjectManager&);			// 대입에 의한 생성 방지

public:
	static CDynamicObjectManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CDynamicObjectManager;
		}
		return m_pInstance;
	}

};

#define GetDynamicObjectManager() (CDynamicObjectManager::GetInstance())


