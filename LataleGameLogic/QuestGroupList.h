#pragma once
#pragma warning(disable:4996)

#define QUEST_MAX_GROUP_NAME			64	// LDT에 설정된 txt의 크기기준임
#define QUEST_MAX_GROUP_QUESTID			30

typedef struct _tagQUESTGROUP
{
	UINT32	uiQuestGroupID;
	char	szName[QUEST_MAX_GROUP_NAME+1];
	UINT32	arrQuestID[QUEST_MAX_GROUP_QUESTID];

	_tagQUESTGROUP() { memset(this, 0, sizeof(QUESTGROUP)); }

} QUESTGROUP, *PQUESTGROUP;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, QUESTGROUP*>				STL_QuestGroupList;
typedef hash_map<UINT32, QUESTGROUP*>::iterator		STL_QuestGroupList_i;
typedef hash_map<UINT32, QUESTGROUP*>::value_type	STL_QuestGroupList_vt;
typedef pair<STL_QuestGroupList_i, bool>			STL_QuestGroupList_pr;

class CQuestGroupList
{
private:
	STL_QuestGroupList	m_stlQuestGroupList;

public:
	CQuestGroupList(void);
	~CQuestGroupList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiQuestGroupID, QUESTGROUP* pQuestGroup);
	bool Delete(UINT32 uiQuestGroupID);
	QUESTGROUP* Find(UINT32 uiQuestGroupID);
	void ViewData(QUESTGROUP* pQuestGroup);
	void Dump();
	void Dump(QUESTGROUP* pQuestGroup);

// 클래스별 함수들
public:
	bool Init();
	bool CheckQuest(UINT32 uiQuestGroupID, UINT32 uiQuestID);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CQuestGroupList*	m_pInstance;

public:
	static CQuestGroupList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CQuestGroupList;
		}
		return m_pInstance;
	}
};

#define GetQuestGroupList()	(CQuestGroupList::GetInstance())