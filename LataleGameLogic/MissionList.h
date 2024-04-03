#pragma once
#pragma warning(disable:4996)

#define MISSION_MAX_PERPACKET	64

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, MISSION*>				STL_MissionList;
typedef hash_map<UINT32, MISSION*>::iterator	STL_MissionList_i;
typedef hash_map<UINT32, MISSION*>::value_type	STL_MissionList_vt;
typedef pair<STL_MissionList_i, bool>			STL_MissionList_pr;

class CMissionList
{
private:
	STL_MissionList	m_stlMonsterMissionList;
	STL_MissionList	m_stlEventMissionList;
	STL_MissionList	m_stlItemMissionList;
	STL_MissionList	m_stlActionMissionList;

public:
	CMissionList(void);
	~CMissionList(void);

// STL을 사용하는 클래스의 기본함수들(여러개의 List를 내부적으로 관리하는 구조)
public:
	void Clear();
	bool Add(UINT8 uiMissionType, UINT32 uiValueID, MISSION* pMission);
	bool Delete(UINT8 uiMissionType, UINT32 uiValueID);
	MISSION* Find(UINT8 uiMissionType, UINT32 uiValueID);
	void ViewData(MISSION* pMission);
	void Dump();
	void Dump(UINT8 uiMissionType);
	void Dump(MISSION* pMission);
	STL_MissionList* GetSTL(UINT8 uiMissionType) { if(MISSION_TYPE_MONSTER == uiMissionType) return &m_stlMonsterMissionList; else if(MISSION_TYPE_EVENT == uiMissionType) return &m_stlEventMissionList; else if(MISSION_TYPE_ITEM == uiMissionType) return &m_stlItemMissionList; else if(MISSION_TYPE_ACTION == uiMissionType) return &m_stlActionMissionList; else return NULL; }

	bool CheckComplete(UINT8 uiMissionType, UINT32 uiValueID);

};
