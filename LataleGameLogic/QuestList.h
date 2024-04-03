#pragma once
#pragma warning(disable:4996)

#define QUEST_MAX_PERPACKET	64

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, QUEST*>				STL_QuestList;
typedef hash_map<UINT32, QUEST*>::iterator		STL_QuestList_i;
typedef hash_map<UINT32, QUEST*>::value_type	STL_QuestList_vt;
typedef pair<STL_QuestList_i, bool>				STL_QuestList_pr;

class CQuestList
{
private:
	STL_QuestList	m_stlQuestList;

public:
	CQuestList(void);
	~CQuestList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiQuestID, QUEST* pQuest);
	bool Delete(UINT32 uiQuestID);
	QUEST* Find(UINT32 uiQuestID);
	void ViewData(QUEST* pQuest);
	void Dump();
	void Dump(QUEST* pQuest);
	STL_QuestList* GetSTL() { return &m_stlQuestList; }

public:
	int GetActiveCount();

};
