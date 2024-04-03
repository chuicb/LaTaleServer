///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.05.10 dhpark
// Note		: 인던리스트 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "IndunIn.h"

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, CIndunIn*>				STL_IndunInList;
typedef map<INT32, CIndunIn*>::iterator	STL_IndunInList_i;
typedef map<INT32, CIndunIn*>::value_type	STL_IndunInList_vt;
typedef pair<STL_IndunInList_i, bool>		STL_IndunInList_pr;

class CIndunInManager
{
private:
	STL_IndunInList	m_stlIndunInList;

public:
	CIndunInManager(void);
	virtual ~CIndunInManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiID, CIndunIn* pIndunIn);
	bool Delete(UINT32 uiID);
	CIndunIn* Find(UINT32 uiID);
	CIndunIn* Find(UINT8 byType, UINT32 uiLDTID, INT32 iGNum, UINT32 uiTeamID, INT32 iCharID);
	CIndunIn* Find(UINT8 byType, INT32 iGNum);
	void ViewData(CIndunIn* pIndunIn);
	void Dump();
	void Dump(CIndunIn* pIndunIn);
	STL_IndunInList* GetIndunInList() { return &m_stlIndunInList; } // 외부에서 사용하도록 만듬.
	void DisconnectServer(UINT16 wServerID);
	void CheckTimeout();
	CIndunIn* New();
	bool Add(INDUNIN* pIndunInInfo);
	INT32 GetCount(UINT16 wServerID, UINT8 byType);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CIndunInManager*	m_pInstance;

public:
	static CIndunInManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CIndunInManager;
		}
		return m_pInstance;
	}
};

#define GetIndunInMgr()	(CIndunInManager::GetInstance())