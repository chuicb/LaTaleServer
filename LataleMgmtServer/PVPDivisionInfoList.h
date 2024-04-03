#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagPVPDIVISIONINFO
{
	UINT8					byPVPType;
	INT32					iTotalCnt_PVPIndunLDTID;
	UINT32					arrPVPIndunLDTID[PVPDIVISION_MAX_PVPINDUN];

	_tagPVPDIVISIONINFO() { memset(this, 0, sizeof(PVPDIVISIONINFO)); }

} PVPDIVISIONINFO, *PPVPDIVISIONINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT8, PVPDIVISIONINFO*>				STL_PVPDivisionInfoList;
typedef map<UINT8, PVPDIVISIONINFO*>::iterator		STL_PVPDivisionInfoList_i;
typedef map<UINT8, PVPDIVISIONINFO*>::value_type	STL_PVPDivisionInfoList_vt;
typedef pair<STL_PVPDivisionInfoList_i, bool>		STL_PVPDivisionInfoList_pr;

class CPVPDivisionInfoList
{
private:
	STL_PVPDivisionInfoList	m_stlPVPDivisionInfoList;

public:
	CPVPDivisionInfoList(void);
	virtual ~CPVPDivisionInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT8 byPVPType, PVPDIVISIONINFO* pPVPDivisionInfo);
	bool Delete(UINT8 byPVPType);
	PVPDIVISIONINFO* Find(UINT8 byPVPType);

public:
	bool Init();
	bool LoadPVPDivisionInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_PVPDIVISIONINFO
	UINT32 GetRandomPVPIndunLDTID(UINT8 byPVPType);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CPVPDivisionInfoList*	m_pInstance;

public:
	static CPVPDivisionInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CPVPDivisionInfoList;
		}
		return m_pInstance;
	}
};

#define GetPVPDivisionInfoList()	(CPVPDivisionInfoList::GetInstance())