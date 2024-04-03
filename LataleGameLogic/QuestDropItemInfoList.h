#pragma once
#pragma warning(disable:4996)

#define QUEST_MAX_DROP_ITEM					8
#define QUEST_DROP_ITEM_MAX_PROBABILITY		1000000

typedef struct _tagQUEST_DROP_ITEM
{
	ITEMID	uiItemID;
	UINT32	uiProbability;

} QUEST_DROP_ITEM, *PQUEST_DROP_ITEM;

typedef struct _tagQUESTDROPITEMINFO
{
	UINT32					uiMonsterID;
	int						iTotalCnt_Drop_Item;
	QUEST_DROP_ITEM			arrDrop_Item[QUEST_MAX_DROP_ITEM];

	_tagQUESTDROPITEMINFO() { memset(this, 0, sizeof(QUESTDROPITEMINFO)); }

} QUESTDROPITEMINFO, *PQUESTDROPITEMINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, QUESTDROPITEMINFO*>				STL_QuestDropItemInfoList;
typedef hash_map<UINT32, QUESTDROPITEMINFO*>::iterator		STL_QuestDropItemInfoList_i;
typedef hash_map<UINT32, QUESTDROPITEMINFO*>::value_type	STL_QuestDropItemInfoList_vt;
typedef pair<STL_QuestDropItemInfoList_i, bool>				STL_QuestDropItemInfoList_pr;

class CQuestDropItemInfoList
{
private:
	STL_QuestDropItemInfoList	m_stlQuestDropItemInfoList;

public:
	CQuestDropItemInfoList(void);
	virtual ~CQuestDropItemInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiMonsterID, QUESTDROPITEMINFO* pQuestDropItemInfo);
	bool Delete(UINT32 uiMonsterID);
	QUESTDROPITEMINFO* Find(UINT32 uiMonsterID);
	void ViewData(QUESTDROPITEMINFO* pQuestDropItemInfo);
	void Dump();
	void Dump(QUESTDROPITEMINFO* pQuestDropItemInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CQuestDropItemInfoList*	m_pInstance;

public:
	static CQuestDropItemInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CQuestDropItemInfoList;
		}
		return m_pInstance;
	}
};

#define GetQuestDropItemInfoList()	(CQuestDropItemInfoList::GetInstance())