#pragma once
#pragma warning(disable:4996)

#include "CommandManager.h"
#include "EffectManager.h"

#define FM_MAX_REQUIRE		4

typedef struct _tagFMINFO
{
	UINT8					byFMType;
	int						iTotalCnt_Require;
	REQUIRE_CMD				arrRequire[FM_MAX_REQUIRE];
	int						iArea_Left;
	int						iArea_Top;
	int						iArea_Right;
	int						iArea_Bottom;
	UINT8					byPageCnt;
	UINT8					byMotion;

	_tagFMINFO() { memset(this, 0, sizeof(FMINFO)); }

} FMINFO, *PFMINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT8, FMINFO*>				STL_FreeMarketInfoList;
typedef hash_map<UINT8, FMINFO*>::iterator		STL_FreeMarketInfoList_i;
typedef hash_map<UINT8, FMINFO*>::value_type	STL_FreeMarketInfoList_vt;
typedef pair<STL_FreeMarketInfoList_i, bool>	STL_FreeMarketInfoList_pr;

class CFreeMarketInfoList
{
private:
	STL_FreeMarketInfoList	m_stlFreeMarketInfoList;

public:
	CFreeMarketInfoList(void);
	virtual ~CFreeMarketInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT8 byFMType, FMINFO* pFreeMarketInfo);
	bool Delete(UINT8 byFMType);
	FMINFO* Find(UINT8 byFMType);
	void ViewData(FMINFO* pFreeMarketInfo);
	void Dump();
	void Dump(FMINFO* pFreeMarketInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CFreeMarketInfoList*	m_pInstance;

public:
	static CFreeMarketInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CFreeMarketInfoList;
		}
		return m_pInstance;
	}
};

#define GetFreeMarketInfoList()	(CFreeMarketInfoList::GetInstance())