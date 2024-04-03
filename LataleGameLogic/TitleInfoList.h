#pragma once
#pragma warning(disable:4996)

#include "CommandManager.h"

typedef struct _tagTITLEINFO
{
	UINT32					uiTitleID;
	char					szName[TITLE_MAX_NAME+1];
	int						iTotalCnt_Status;
	STATUS_CMD				arrStatus[TITLE_MAX_STATUS];
	int						iTotalCnt_EffectID;
	int						arrEffectID[TITLE_MAX_EFFECTID];

	_tagTITLEINFO() { memset(this, 0, sizeof(TITLEINFO)); }

} TITLEINFO, *PTITLEINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, TITLEINFO*>				STL_TitleInfoList;
typedef hash_map<UINT32, TITLEINFO*>::iterator		STL_TitleInfoList_i;
typedef hash_map<UINT32, TITLEINFO*>::value_type	STL_TitleInfoList_vt;
typedef pair<STL_TitleInfoList_i, bool>				STL_TitleInfoList_pr;

class CTitleInfoList
{
private:
	STL_TitleInfoList	m_stlTitleInfoList;

public:
	CTitleInfoList(void);
	virtual ~CTitleInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiTitleID, TITLEINFO* pTitleInfo);
	bool Delete(UINT32 uiTitleID);
	TITLEINFO* Find(UINT32 uiTitleID);
	void ViewData(TITLEINFO* pTitleInfo);
	void Dump();
	void Dump(TITLEINFO* pTitleInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CTitleInfoList*	m_pInstance;

public:
	static CTitleInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CTitleInfoList;
		}
		return m_pInstance;
	}
};

#define GetTitleInfoList()	(CTitleInfoList::GetInstance())