#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagDIVISIONINFO
{
	UINT32					uiCropID;
	INT32					iTotalCnt_EventID;
	INT32					arrEventID[DIVISION_MAX_EVENTID];

	_tagDIVISIONINFO() { memset(this, 0, sizeof(DIVISIONINFO)); }

} DIVISIONINFO, *PDIVISIONINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, DIVISIONINFO*>				STL_DivisionInfoList;
typedef map<UINT32, DIVISIONINFO*>::iterator	STL_DivisionInfoList_i;
typedef map<UINT32, DIVISIONINFO*>::value_type	STL_DivisionInfoList_vt;
typedef pair<STL_DivisionInfoList_i, bool>		STL_DivisionInfoList_pr;

class CDivisionInfoList
{
private:
	STL_DivisionInfoList	m_stlDivisionInfoList;

public:
	CDivisionInfoList(void);
	virtual ~CDivisionInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiCropID, DIVISIONINFO* pDivisionInfo);
	bool Delete(UINT32 uiCropID);
	DIVISIONINFO* Find(UINT32 uiCropID);
	void ViewData(DIVISIONINFO* pDivisionInfo);
	void Dump();
	void Dump(DIVISIONINFO* pDivisionInfo);

public:
	bool Init();
	bool LoadDivisionInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_DIVISIONINFO
	INT32 GetRandomEventID(UINT32 uiCropID);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CDivisionInfoList*	m_pInstance;

public:
	static CDivisionInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CDivisionInfoList;
		}
		return m_pInstance;
	}
};

#define GetDivisionInfoList()	(CDivisionInfoList::GetInstance())