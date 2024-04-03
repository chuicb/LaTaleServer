///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.18 dhpark
// Note		: 전역이벤트적용 관리자
//			: 게임서버용으로 적용된 이벤트만 관리합니다.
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

class CGlobalEventApplyManager
{
private:
	UINT32 m_uiExpRate;
	UINT32 m_uiItemDropRate;
	UINT32 m_uiElyRate;
	UINT32 m_uiItemRareRate;

	STL_GlobalEventList	m_stlGlobalEventApplyList;

public:
	CGlobalEventApplyManager(void);
	virtual ~CGlobalEventApplyManager(void);

private:
	void Clear();
	bool Add(UINT32 uiGlobalEventID, GLOBALEVENT* pGlobalEvent);
	bool Delete(UINT32 uiGlobalEventID);

public:
	bool ApplyEvent(UINT32 uiGlobalEventID, GLOBALEVENT* pGlobalEvent);
	bool ApplyEvent(INT32 iCnt, GLOBALEVENT* pGlobalEvent);
	bool DeleteEvent(UINT32 uiGlobalEventID);
	void ClearEvent();
	STL_GlobalEventList* GetSTL() { return &m_stlGlobalEventApplyList; }

private:
	bool CheckAddExpRate(UINT32 uiExpRate) { if(GLOBALEVENT_MAX_RATE < m_uiExpRate + uiExpRate) return false; return true; }
	bool CheckAddItemDropRate(UINT32 uiItemDropRate) { if(GLOBALEVENT_MAX_RATE < m_uiItemDropRate + uiItemDropRate) return false; return true; }
	bool CheckAddElyRate(UINT32 uiElyRate) { if(GLOBALEVENT_MAX_RATE < m_uiElyRate + uiElyRate) return false; return true; }
	bool CheckAddItemRareRate(UINT32 uiItemRareRate) { if(GLOBALEVENT_MAX_RATE < m_uiItemRareRate + uiItemRareRate) return false; return true; }
	bool AddExpRate(UINT32 uiExpRate) { m_uiExpRate = m_uiExpRate + uiExpRate; if(GLOBALEVENT_MAX_RATE < m_uiExpRate) { m_uiExpRate = 0; return false; } return true; }
	bool AddItemDropRate(UINT32 uiItemDropRate) { m_uiItemDropRate = m_uiItemDropRate + uiItemDropRate; if(GLOBALEVENT_MAX_RATE < m_uiItemDropRate) { m_uiItemDropRate = 0; return false; } return true; }
	bool AddElyRate(UINT32 uiElyRate) { m_uiElyRate = m_uiElyRate + uiElyRate; if(GLOBALEVENT_MAX_RATE < m_uiElyRate) { m_uiElyRate = 0; return false; } return true; }
	bool AddItemRareRate(UINT32 uiItemRareRate) { m_uiItemRareRate = m_uiItemRareRate + uiItemRareRate; if(GLOBALEVENT_MAX_RATE < m_uiItemRareRate) { m_uiItemRareRate = 0; return false; } return true; }
	bool SubtractExpRate(UINT32 uiExpRate) { m_uiExpRate = m_uiExpRate - uiExpRate; if(GLOBALEVENT_MAX_RATE < m_uiExpRate) { m_uiExpRate = 0; return false; } return true; }
	bool SubtractItemDropRate(UINT32 uiItemDropRate) { m_uiItemDropRate = m_uiItemDropRate - uiItemDropRate; if(GLOBALEVENT_MAX_RATE < uiItemDropRate) { uiItemDropRate = 0; return false; } return true; }
	bool SubtractElyRate(UINT32 uiElyRate) { m_uiElyRate = m_uiElyRate - uiElyRate; if(GLOBALEVENT_MAX_RATE < m_uiElyRate) { m_uiElyRate = 0; return false; } return true; }
	bool SubtractItemRareRate(UINT32 uiItemRareRate) { m_uiItemRareRate = m_uiItemRareRate - uiItemRareRate; if(GLOBALEVENT_MAX_RATE < m_uiItemRareRate) { m_uiItemRareRate = 0; return false; } return true; }

public:
	UINT32 GetExpRate() { return m_uiExpRate; }
	UINT32 GetItemDropRate() { return m_uiItemDropRate; }
	UINT32 GetElyRate() { return m_uiElyRate; }
	UINT32 GetItemRareRate() { return m_uiItemRareRate; }

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CGlobalEventApplyManager*	m_pInstance;

public:
	static CGlobalEventApplyManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CGlobalEventApplyManager;
		}
		return m_pInstance;
	}
};

#define GetGlobalEventApplyMgr()	(CGlobalEventApplyManager::GetInstance())