///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: PVP인던리스트 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "PVPIn.h"

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, CPVPIn*>				STL_PVPInList;
typedef map<INT32, CPVPIn*>::iterator	STL_PVPInList_i;
typedef map<INT32, CPVPIn*>::value_type	STL_PVPInList_vt;
typedef pair<STL_PVPInList_i, bool>		STL_PVPInList_pr;

class CPVPInManager
{
private:
	STL_PVPInList	m_stlPVPInList;

public:
	CPVPInManager(void);
	virtual ~CPVPInManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiID, CPVPIn* pPVPIn);
	bool Delete(UINT32 uiID);
	CPVPIn* Find(UINT32 uiID);
	STL_PVPInList* GetPVPInList() { return &m_stlPVPInList; } // 외부에서 사용하도록 만듬.
	void DisconnectServer(UINT16 wServerID);
	void CheckTimeout();
	CPVPIn* New();
	bool Add(PVPIN* pPVPInInfo);
	INT32 GetCount(UINT16 wServerID);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CPVPInManager*	m_pInstance;

public:
	static CPVPInManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CPVPInManager;
		}
		return m_pInstance;
	}
};

#define GetPVPInMgr()	(CPVPInManager::GetInstance())