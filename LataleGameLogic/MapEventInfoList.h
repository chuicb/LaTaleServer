#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, MAPEVENT_INFO*>				STL_MapEventInfoList;
typedef hash_map<UINT32, MAPEVENT_INFO*>::iterator		STL_MapEventInfoList_i;
typedef hash_map<UINT32, MAPEVENT_INFO*>::value_type	STL_MapEventInfoList_vt;
typedef pair<STL_MapEventInfoList_i, bool>				STL_MapEventInfoList_pr;

class CMapEventInfoList //: public CBaseInfoManager
{
private:
	STL_MapEventInfoList	m_stlMapEventInfoList;

public:
	CMapEventInfoList(void);
	virtual ~CMapEventInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiMapEventID, MAPEVENT_INFO* pMapEventInfo);
	bool Delete(UINT32 uiMapEventID);
	MAPEVENT_INFO* Find(UINT32 uiMapEventID);
	STL_MapEventInfoList* GetSTL() { return &m_stlMapEventInfoList; }

	//CEventCheck* GetValidEventCheck(int iTypeID);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CMapEventInfoList*	m_pInstance;

public:
	static CMapEventInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CMapEventInfoList;
		}
		return m_pInstance;
	}
};

#define GetMapEventInfoList()	(CMapEventInfoList::GetInstance())