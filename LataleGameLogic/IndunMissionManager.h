///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.04 dhpark
// Note		: 인던미션 관리자
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "IndunMission.h"

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, CIndunMission*>				STL_IndunMissionList;
typedef hash_map<UINT32, CIndunMission*>::iterator		STL_IndunMissionList_i;
typedef hash_map<UINT32, CIndunMission*>::value_type	STL_IndunMissionList_vt;
typedef pair<STL_IndunMissionList_i, bool>				STL_IndunMissionList_pr;

class CIndunMissionManager
{
private:
	STL_IndunMissionList	m_stlIndunMissionList;

public:
	CIndunMissionManager(void);
	virtual ~CIndunMissionManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiIndunMissionID, CIndunMission* pIndunMission);
	bool Delete(UINT32 uiIndunMissionID);
	CIndunMission* Find(UINT32 uiIndunMissionID);

	STL_IndunMissionList* GetSTLIndunMissionList() { return &m_stlIndunMissionList; } // 외부에서 사용하도록 만듬.

};
