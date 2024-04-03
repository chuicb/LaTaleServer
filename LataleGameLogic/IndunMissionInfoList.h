#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"
#include "CommandManager.h"
#include "EffectManager.h"

typedef struct _tagINDUNMISSION_REWARD
{
	UINT8	byType;	// 0:NONE, 1:포탈, 2:이펙트
	UINT32	uiID;

} INDUNMISSION_REWARD, *PINDUNMISSION_REWARD;

typedef struct _tagINDUNMISSIONINFO
{
	UINT32					uiIndunMissionID;
	UINT32					uiIndunID;
	INT32					iMapGroupID;
	int						iTotalCnt_Require;
	REQUIRE_CMD				arrRequire[INDUNMISSION_MAX_REQUIRE];
	int						iTotalCnt_Mission;
	INDUNMISSION			arrMission[INDUNMISSION_MAX_MISSION];
	int						iTotalCnt_Reward;
	INDUNMISSION_REWARD		arrReward[INDUNMISSION_MAX_REWARD];

	_tagINDUNMISSIONINFO() { memset(this, 0, sizeof(INDUNMISSIONINFO)); }

} INDUNMISSIONINFO, *PINDUNMISSIONINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, INDUNMISSIONINFO*>				STL_IndunMissionInfoList;
typedef map<UINT32, INDUNMISSIONINFO*>::iterator	STL_IndunMissionInfoList_i;
typedef map<UINT32, INDUNMISSIONINFO*>::value_type	STL_IndunMissionInfoList_vt;
typedef pair<STL_IndunMissionInfoList_i, bool>		STL_IndunMissionInfoList_pr;

class CIndunMissionInfoList
{
private:
	STL_IndunMissionInfoList	m_stlIndunMissionInfoList;

public:
	CIndunMissionInfoList(void);
	virtual ~CIndunMissionInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiIndunMissionID, INDUNMISSIONINFO* pIndunMissionInfo);
	bool Delete(UINT32 uiIndunMissionID);
	INDUNMISSIONINFO* Find(UINT32 uiIndunMissionID);
	void ViewData(INDUNMISSIONINFO* pIndunMissionInfo);
	void Dump();
	void Dump(INDUNMISSIONINFO* pIndunMissionInfo);

	STL_IndunMissionInfoList* GetSTLIndunMissionInfoList() { return &m_stlIndunMissionInfoList; } // 외부에서 사용하기위해서 추가

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CIndunMissionInfoList*	m_pInstance;

public:
	static CIndunMissionInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CIndunMissionInfoList;
		}
		return m_pInstance;
	}
};

#define GetIndunMissionInfoList()	(CIndunMissionInfoList::GetInstance())