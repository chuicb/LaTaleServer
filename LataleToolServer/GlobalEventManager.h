///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.20 dhpark
// Note		: 전역이벤트 관리자
//			: 툴서버용으로 적용된 이벤트와 적용할 이벤트를 모두 관리합니다.
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, GLOBALEVENT>				STL_GlobalEventList;
typedef map<UINT32, GLOBALEVENT>::iterator		STL_GlobalEventList_i;
typedef map<UINT32, GLOBALEVENT>::value_type	STL_GlobalEventList_vt;
typedef pair<STL_GlobalEventList_i, bool>		STL_GlobalEventList_pr;

class CGlobalEventManager
{
private:
	UINT32 m_uiNextID; // 싱글톤이기때문에 static형으로 선언하지 않습니다.

private:
	STL_GlobalEventList	m_stlApplyEventList;
	STL_GlobalEventList	m_stlReserveEventList;

public:
	CGlobalEventManager(void);
	virtual ~CGlobalEventManager(void);

private:
	void Clear();

public:
	UINT32 GetNextID() { if(0 == ++m_uiNextID) m_uiNextID = 1; return m_uiNextID; }
	bool AddApplyEvent(UINT32 uiGlobalEventID, GLOBALEVENT* pGlobalEvent);
	bool DeleteApplyEvent(UINT32 uiGlobalEventID);
	bool AddReserveEvent(UINT32 uiGlobalEventID, GLOBALEVENT* pGlobalEvent);
	bool DeleteReserveEvent(UINT32 uiGlobalEventID);
	bool Init();
	STL_GlobalEventList* GetSTL_ReserveEventList() { return &m_stlReserveEventList; }
	STL_GlobalEventList* GetSTL_ApplyEventList() { return &m_stlApplyEventList; }

public:
	void Process();


// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CGlobalEventManager*	m_pInstance;

public:
	static CGlobalEventManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CGlobalEventManager;
		}
		return m_pInstance;
	}
};

#define GetGlobalEventMgr()	(CGlobalEventManager::GetInstance())