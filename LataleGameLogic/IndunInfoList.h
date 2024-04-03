#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"
#include "CommandManager.h"

typedef struct _tagINDUN_POS
{
	int						iStageID;
	int						iMapGroupID;
	float					fPosX;
	float					fPosY;

} INDUN_POS, *PINDUN_POS;

typedef struct _tagINDUNINFO
{
	UINT32					uiIndunID;
	UINT8					byType;
	int						iStageID;
	INDUN_POS				stInPos;
	INDUN_POS				stOutPos;
	INT32					iTotalCnt_Require_In;
	REQUIRE_CMD				arrRequire_In[INDUN_MAX_REQUIRE_IN];
	INT32					iDestroyTime;

	_tagINDUNINFO() { memset(this, 0, sizeof(INDUNINFO)); }

} INDUNINFO, *PINDUNINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, INDUNINFO*>				STL_IndunInfoList;
typedef hash_map<UINT32, INDUNINFO*>::iterator		STL_IndunInfoList_i;
typedef hash_map<UINT32, INDUNINFO*>::value_type	STL_IndunInfoList_vt;
typedef pair<STL_IndunInfoList_i, bool>				STL_IndunInfoList_pr;

class CIndunInfoList
{
private:
	STL_IndunInfoList	m_stlIndunInfoList;

public:
	CIndunInfoList(void);
	virtual ~CIndunInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiIndunID, INDUNINFO* pIndunInfo);
	bool Delete(UINT32 uiIndunID);
	INDUNINFO* Find(UINT32 uiIndunID);
	void ViewData(INDUNINFO* pIndunInfo);
	void Dump();
	void Dump(INDUNINFO* pIndunInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CIndunInfoList*	m_pInstance;

public:
	static CIndunInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CIndunInfoList;
		}
		return m_pInstance;
	}
};

#define GetIndunInfoList()	(CIndunInfoList::GetInstance())