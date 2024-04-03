#pragma once
#pragma warning(disable:4996)

#include "CommandManager.h"
#include "EffectManager.h"

typedef struct _tagQUEST_ITEM
{
	ITEMID	ItemID;
	UINT8	uiCount;
	UINT8	uiRare;

} QUEST_ITEM, *PQUEST_ITEM;

typedef struct _tagQUEST_MISSION
{
	UINT8	uiType;
	UINT32	uiID;
	int		iCount;

} QUEST_MISSION, *PQUEST_MISSION;

typedef struct _tagQUEST_ITEM_CONSUMPTION
{
	ITEMID	ItemID;
	UINT8	uiCount;

} QUEST_ITEM_CONSUMPTION, *PQUEST_ITEM_CONSUMPTION;

typedef struct _tagQUEST_REWARD
{
	int		iRewardID;
	int		iProbability;

} QUEST_REWARD, *PQUEST_REWARD;

typedef struct _tagQUEST_RANK
{
	int				iTotalCnt_Require;
	REQUIRE_CMD		arrRequire[QUEST_MAX_RANK_REQUIRE];
	UINT8			byRewardType;
	QUEST_REWARD	arrReward[QUEST_MAX_REWARD];

} QUEST_RANK, *PQUEST_RANK;

typedef struct _tagQUESTINFO
{
	UINT32					uiQuestID;
	char					szName[QUEST_MAX_NAME+1];
	int						iTotalCnt_Require;
	REQUIRE_CMD				arrRequire[QUEST_MAX_REQUIRE];
	int						iTotalCnt_Acquisition_EffectID;
	int						arrAcquisition_EffectID[QUEST_MAX_ACQUISITION_EFFECTID];
	int						iTotalCnt_Acquisition_Item;
	QUEST_ITEM				arrAcquisition_Item[QUEST_MAX_ACQUISITION_ITEM];
	int						iTotalCnt_Mission;
	QUEST_MISSION			arrMission[QUEST_MAX_MISSION];
	int						iComplete_NPCID;
	int						iTotalCnt_Consumption_Item;
	QUEST_ITEM_CONSUMPTION	arrConsumption_Item[QUEST_MAX_CONSUMPTION_ITEM];
	QUEST_RANK				arrRank[QUEST_MAX_RANK];
	UINT8					byAcceptType;

	_tagQUESTINFO() { memset(this, 0, sizeof(QUESTINFO)); }

} QUESTINFO, *PQUESTINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, QUESTINFO*>				STL_QuestInfoList;
typedef hash_map<UINT32, QUESTINFO*>::iterator		STL_QuestInfoList_i;
typedef hash_map<UINT32, QUESTINFO*>::value_type	STL_QuestInfoList_vt;
typedef pair<STL_QuestInfoList_i, bool>				STL_QuestInfoList_pr;

class CQuestInfoList
{
private:
	STL_QuestInfoList	m_stlQuestInfoList;

public:
	CQuestInfoList(void);
	virtual ~CQuestInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiQuestID, QUESTINFO* pQuestInfo);
	bool Delete(UINT32 uiQuestID);
	QUESTINFO* Find(UINT32 uiQuestID);
	void ViewData(QUESTINFO* pQuestInfo);
	void Dump();
	void Dump(QUESTINFO* pQuestInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CQuestInfoList*	m_pInstance;

public:
	static CQuestInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CQuestInfoList;
		}
		return m_pInstance;
	}
};

#define GetQuestInfoList()	(CQuestInfoList::GetInstance())