#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagPVPMATCHINFO
{
	UINT32					uiID;
	UINT8					byPVPType;
	UINT8					byPVPScaleType;
	INT32					iMemberCnt;
	INT32					iTime;

	_tagPVPMATCHINFO() { memset(this, 0, sizeof(PVPMATCHINFO)); }

} PVPMATCHINFO, *PPVPMATCHINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, PVPMATCHINFO*>				STL_PVPMatchInfoList;
typedef map<UINT32, PVPMATCHINFO*>::iterator	STL_PVPMatchInfoList_i;
typedef map<UINT32, PVPMATCHINFO*>::value_type	STL_PVPMatchInfoList_vt;
typedef pair<STL_PVPMatchInfoList_i, bool>		STL_PVPMatchInfoList_pr;

class CPVPMatchInfoList
{
private:
	STL_PVPMatchInfoList	m_stlPVPMatchInfoList;

public:
	CPVPMatchInfoList(void);
	virtual ~CPVPMatchInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiID, PVPMATCHINFO* pPVPMatchInfo);
	bool Delete(UINT32 uiID);
	PVPMATCHINFO* Find(UINT8 byPVPType, UINT8 byPVPScaleType);

public:
	bool Init();
	bool LoadPVPMatchInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_PVPMATCHINFO
	INT32 GetMemberCnt(UINT8 byPVPType, UINT8 byPVPScaleType);
	INT32 GetTime(UINT8 byPVPType, UINT8 byPVPScaleType);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CPVPMatchInfoList*	m_pInstance;

public:
	static CPVPMatchInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CPVPMatchInfoList;
		}
		return m_pInstance;
	}
};

#define GetPVPMatchInfoList()	(CPVPMatchInfoList::GetInstance())