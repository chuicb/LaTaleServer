#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

typedef struct _tagGLOBALEVENTINFO
{
	UINT32					uiGlobalEventID;
	INT32					iWorldID;
	INT32					iServerID;
	INT32					iStart_Year;
	INT32					iStart_Month;
	INT32					iStart_Day;
	INT32					iStart_Hour;
	INT32					iStart_Minute;
	INT32					iEnd_Year;
	INT32					iEnd_Month;
	INT32					iEnd_Day;
	INT32					iEnd_Hour;
	INT32					iEnd_Minute;
	INT32					iExpRate;
	INT32					iItemDropRate;
	INT32					iElyRate;
	INT32					iItemRareRate;
	INT32					iPortalID;		// 포탈타입의 MapEventID
	INT32					iMaxUseCnt;		// 포탈사용회수
	INT32					iNPCID;			// NPC타입의 MapEventID

	_tagGLOBALEVENTINFO() { memset(this, 0, sizeof(GLOBALEVENTINFO)); }

} GLOBALEVENTINFO, *PGLOBALEVENTINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, GLOBALEVENTINFO*>				STL_GlobalEventInfoList;
typedef map<UINT32, GLOBALEVENTINFO*>::iterator		STL_GlobalEventInfoList_i;
typedef map<UINT32, GLOBALEVENTINFO*>::value_type	STL_GlobalEventInfoList_vt;
typedef pair<STL_GlobalEventInfoList_i, bool>		STL_GlobalEventInfoList_pr;

class CGlobalEventInfoList
{
private:
	STL_GlobalEventInfoList	m_stlGlobalEventInfoList;

public:
	CGlobalEventInfoList(void);
	virtual ~CGlobalEventInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiGlobalEventID, GLOBALEVENTINFO* pGlobalEventInfo);
	bool Delete(UINT32 uiGlobalEventID);
	GLOBALEVENTINFO* Find(UINT32 uiGlobalEventID);
	STL_GlobalEventInfoList* GetSTL() { return &m_stlGlobalEventInfoList; }

public:
	bool Init();
	bool LoadGlobalEventInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_GLOBALEVENTINFO

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CGlobalEventInfoList*	m_pInstance;

public:
	static CGlobalEventInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CGlobalEventInfoList;
		}
		return m_pInstance;
	}
};

#define GetGlobalEventInfoList()	(CGlobalEventInfoList::GetInstance())