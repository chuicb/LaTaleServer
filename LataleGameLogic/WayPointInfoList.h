#pragma once
#pragma warning(disable:4996)

#include "CommandManager.h"
#include "EffectManager.h"

typedef struct _tagWAYPOINT_ITEM_CONSUMPTION
{
	ITEMID	ItemID;
	UINT8	uiCount;

} WAYPOINT_ITEM_CONSUMPTION, *PWAYPOINT_ITEM_CONSUMPTION;

typedef struct _tagWAYPOINT_RANK
{
	int							iTotalCnt_Require;
	REQUIRE_CMD					arrRequire[WAYPOINT_MAX_RANK_REQUIRE];
	int							iTotalCnt_Consumption_Item;
	WAYPOINT_ITEM_CONSUMPTION	arrConsumption_Item[WAYPOINT_MAX_CONSUMPTION_ITEM];

} WAYPOINT_RANK, *PWAYPOINT_RANK;

typedef struct _tagWAYPOINTINFO
{
	int							iWayPointID;
	char						szName[WAYPOINT_MAX_NAME+1];
	int							iType;
	WAYPOINT_RANK				arrRank[WAYPOINT_MAX_RANK];
	int							iTotalCnt_Find_EffectID;
	int							arrFind_EffectID[WAYPOINT_MAX_FIND_EFFECTID];

	_tagWAYPOINTINFO() { memset(this, 0, sizeof(WAYPOINTINFO)); }

} WAYPOINTINFO, *PWAYPOINTINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, WAYPOINTINFO*>					STL_WayPointInfoList;
typedef hash_map<UINT32, WAYPOINTINFO*>::iterator		STL_WayPointInfoList_i;
typedef hash_map<UINT32, WAYPOINTINFO*>::value_type		STL_WayPointInfoList_vt;
typedef pair<STL_WayPointInfoList_i, bool>				STL_WayPointInfoList_pr;

class CWayPointInfoList
{
private:
	STL_WayPointInfoList	m_stlWayPointInfoList;

public:
	CWayPointInfoList(void);
	virtual ~CWayPointInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(int iWayPointID, WAYPOINTINFO* pWayPointInfo);
	bool Delete(int iWayPointID);
	WAYPOINTINFO* Find(int iWayPointID);
	void ViewData(WAYPOINTINFO* pWayPointInfo);
	void Dump();
	void Dump(WAYPOINTINFO* pWayPointInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CWayPointInfoList*	m_pInstance;

public:
	static CWayPointInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CWayPointInfoList;
		}
		return m_pInstance;
	}
};

#define GetWayPointInfoList()	(CWayPointInfoList::GetInstance())