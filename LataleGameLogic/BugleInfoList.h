#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <hash_map>
using namespace stdext;

typedef struct _tagBugleInfo
{
	ITEMID					uiItemID;
	UINT8					byType;
	UINT32					uiPrice;

	_tagBugleInfo() { memset(this, 0, sizeof(BUGLEINFO)); }

} BUGLEINFO, *PBUGLEINFO;

typedef hash_map<UINT32, BUGLEINFO*>				STL_BugleInfoList;
typedef hash_map<UINT32, BUGLEINFO*>::iterator		STL_BugleInfoList_i;
typedef hash_map<UINT32, BUGLEINFO*>::value_type	STL_BugleInfoList_vt;
typedef pair<STL_BugleInfoList_i, bool>				STL_BugleInfoList_pr;

class CBugleInfoList
{
public:
	CBugleInfoList(void);
	virtual ~CBugleInfoList(void);
public:
	void Clear();
	bool Add(ITEMID uiItemID, BUGLEINFO* pBugleInfo);
	bool Delete(ITEMID uiItemID);
	BUGLEINFO* Find(ITEMID uiItemID);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CBugleInfoList*	m_pInstance;

public:
	static CBugleInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CBugleInfoList;
		}
		return m_pInstance;
	}
private:
	STL_BugleInfoList		m_stlBugleInfoList;
};

#define GetBugleInfoList()	(CBugleInfoList::GetInstance())
