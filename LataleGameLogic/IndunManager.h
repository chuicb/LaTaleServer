///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.05.10 dhpark
// Note		: 인던 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "Indun.h"
#include "ChatRoomIndun.h"

#include <list>
#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, CIndun*>				STL_IndunList;
typedef hash_map<UINT32, CIndun*>::iterator		STL_IndunList_i;
typedef hash_map<UINT32, CIndun*>::value_type	STL_IndunList_vt;
typedef pair<STL_IndunList_i, bool>				STL_IndunList_pr;

typedef list<INDUNIN>							STL_IndunInRegisterList;
typedef list<INDUNIN>::iterator					STL_IndunInRegisterList_i;

class CIndunManager
{
private:
	STL_IndunList	m_stlIndunList;

public:
	CIndunManager(void);
	virtual ~CIndunManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiIndunID, CIndun* pIndun);
	bool Delete(UINT32 uiIndunID);
	CIndun* Find(UINT32 uiIndunID);
	void ViewData(CIndun* pIndun);
	void Dump();
	void Dump(CIndun* pIndun);
	void Process();
	bool Destroy(UINT32 uiIndunID);
	void GetIndunInRegisterList(STL_IndunInRegisterList &stlIndunInRegisterList);
	INT32 GetCount() { return (INT32)m_stlIndunList.size(); }

#ifdef __ADD_CHATROOM
	STL_IndunList* GetIndunList() {return &m_stlIndunList;};
#endif

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CIndunManager*	m_pInstance;

public:
	static CIndunManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CIndunManager;
		}
		return m_pInstance;
	}
};

#define GetIndunMgr()	(CIndunManager::GetInstance())