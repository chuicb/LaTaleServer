#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagPVPPOINTINFO
{
	UINT32					uiPVPPointID;
	UINT8					byType;
	INT32					iMemberCnt;
	INT32					arrPoint[PVP_MAX_RANK];

	_tagPVPPOINTINFO() { memset(this, 0, sizeof(PVPPOINTINFO)); }

} PVPPOINTINFO, *PPVPPOINTINFO;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, PVPPOINTINFO*>				STL_PVPPointInfoList;
typedef hash_map<UINT32, PVPPOINTINFO*>::iterator	STL_PVPPointInfoList_i;
typedef hash_map<UINT32, PVPPOINTINFO*>::value_type	STL_PVPPointInfoList_vt;
typedef pair<STL_PVPPointInfoList_i, bool>			STL_PVPPointInfoList_pr;

class CPVPPointInfoList
{
private:
	STL_PVPPointInfoList	m_stlPVPPointInfoList;

public:
	CPVPPointInfoList(void);
	virtual ~CPVPPointInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiPVPPointID, PVPPOINTINFO* pPVPPointInfo);
	bool Delete(UINT32 uiPVPPointID);
	PVPPOINTINFO* Find(UINT8 byPVPType, INT32 iMemberCnt);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CPVPPointInfoList*	m_pInstance;

public:
	static CPVPPointInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CPVPPointInfoList;
		}
		return m_pInstance;
	}
};

#define GetPVPPointInfoList()	(CPVPPointInfoList::GetInstance())