///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.20 dhpark
// Note		: PVP인던 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "PVPIndun.h"

#include <list>
#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, CPVPIndun*>				STL_PVPIndunList;
typedef hash_map<UINT32, CPVPIndun*>::iterator		STL_PVPIndunList_i;
typedef hash_map<UINT32, CPVPIndun*>::value_type	STL_PVPIndunList_vt;
typedef pair<STL_PVPIndunList_i, bool>				STL_PVPIndunList_pr;

typedef list<PVPIN>									STL_PVPInRegisterList;
typedef list<PVPIN>::iterator						STL_PVPInRegisterList_i;

class CPVPIndunManager
{
private:
	STL_PVPIndunList	m_stlPVPIndunList;

public:
	CPVPIndunManager(void);
	virtual ~CPVPIndunManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiPVPIndunID, CPVPIndun* pPVPIndun);
	bool Delete(UINT32 uiPVPIndunID);
	CPVPIndun* Find(UINT32 uiPVPIndunID);
	void ViewData(CPVPIndun* pPVPIndun);
	void Dump();
	void Dump(CPVPIndun* pPVPIndun);
	void Process();
	bool Destroy(UINT32 uiPVPIndunID);
	void GetPVPInRegisterList(STL_PVPInRegisterList &stlPVPInRegisterList);
	INT32 GetCount() { return (INT32)m_stlPVPIndunList.size(); }

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CPVPIndunManager*	m_pInstance;

public:
	static CPVPIndunManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CPVPIndunManager;
		}
		return m_pInstance;
	}
};

#define GetPVPIndunMgr()	(CPVPIndunManager::GetInstance())