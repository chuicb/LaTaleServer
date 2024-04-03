#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagBOOSTERINFO
{
	UINT32					uiBoosterID;
	UINT32					uiItemID;
	UINT8					byType;
	INT32					iTime;

	_tagBOOSTERINFO() { memset(this, 0, sizeof(BOOSTERINFO)); }

} BOOSTERINFO, *PBOOSTERINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, BOOSTERINFO*>				STL_BoosterInfoList;
typedef map<UINT32, BOOSTERINFO*>::iterator		STL_BoosterInfoList_i;
typedef map<UINT32, BOOSTERINFO*>::value_type	STL_BoosterInfoList_vt;
typedef pair<STL_BoosterInfoList_i, bool>		STL_BoosterInfoList_pr;

class CBoosterInfoList
{
private:
	STL_BoosterInfoList	m_stlBoosterInfoList;

public:
	CBoosterInfoList(void);
	virtual ~CBoosterInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiBoosterID, BOOSTERINFO* pBoosterInfo);
	bool Delete(UINT32 uiBoosterID);
	BOOSTERINFO* Find(UINT32 uiBoosterID);
	void ViewData(BOOSTERINFO* pBoosterInfo);
	void Dump();
	void Dump(BOOSTERINFO* pBoosterInfo);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CBoosterInfoList*	m_pInstance;

public:
	static CBoosterInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CBoosterInfoList;
		}
		return m_pInstance;
	}
};

#define GetBoosterInfoList()	(CBoosterInfoList::GetInstance())