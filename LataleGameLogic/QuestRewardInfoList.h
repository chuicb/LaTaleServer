#pragma once
#pragma warning(disable:4996)

#include "EffectManager.h"

typedef struct _tagQUESTREWARD_ITEM
{
	ITEMID	ItemID;
	UINT8	uiCount;
	UINT8	uiRare;

} QUESTREWARD_ITEM, *PQUESTREWARD_ITEM;

typedef struct _tagQUESTREWARDINFO
{
	UINT32					uiQuestRewardID;
	int						iExp;
	int						iEly;
	int						iFame;
	int						iGPoint;
	int						iTotalCnt_EffectID;
	int						arrEffectID[QUESTREWARD_MAX_EFFECTID];
	int						iTotalCnt_Item;
	QUESTREWARD_ITEM		arrItem[QUESTREWARD_MAX_ITEM];

	_tagQUESTREWARDINFO() { memset(this, 0, sizeof(QUESTREWARDINFO)); }

} QUESTREWARDINFO, *PQUESTREWARDINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, QUESTREWARDINFO*>				STL_QuestRewardInfoList;
typedef hash_map<UINT32, QUESTREWARDINFO*>::iterator	STL_QuestRewardInfoList_i;
typedef hash_map<UINT32, QUESTREWARDINFO*>::value_type	STL_QuestRewardInfoList_vt;
typedef pair<STL_QuestRewardInfoList_i, bool>			STL_QuestRewardInfoList_pr;

class CQuestRewardInfoList
{
private:
	STL_QuestRewardInfoList	m_stlQuestRewardInfoList;

public:
	CQuestRewardInfoList(void);
	virtual ~CQuestRewardInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiQuestRewardID, QUESTREWARDINFO* pQuestRewardInfo);
	bool Delete(UINT32 uiQuestRewardID);
	QUESTREWARDINFO* Find(UINT32 uiQuestRewardID);
	void ViewData(QUESTREWARDINFO* pQuestRewardInfo);
	void Dump();
	void Dump(QUESTREWARDINFO* pQuestRewardInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CQuestRewardInfoList*	m_pInstance;

public:
	static CQuestRewardInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CQuestRewardInfoList;
		}
		return m_pInstance;
	}
};

#define GetQuestRewardInfoList()	(CQuestRewardInfoList::GetInstance())