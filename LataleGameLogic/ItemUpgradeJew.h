#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <hash_map>
using namespace stdext;

typedef struct _tagUpgradeJewInfo
{
	ITEMID					uiItemID;
	char					strItemName[MAX_ITEM_NAME+1];
	UINT32					uiSort;
	UINT32					uiSet;
	UINT32					uiLevel;
	UINT32					uiProb1;
	UINT32					uiProb2;

	_tagUpgradeJewInfo() { memset(this, 0, sizeof(UpgradeJewInfo)); }

} UpgradeJewInfo, *PUpgradeJewInfo;

typedef hash_map<UINT32, UpgradeJewInfo*>				STL_UpgradeJewInfoList;
typedef hash_map<UINT32, UpgradeJewInfo*>::iterator		STL_UpgradeJewInfoList_i;
typedef hash_map<UINT32, UpgradeJewInfo*>::value_type	STL_UpgradeJewInfoList_vt;
typedef pair<STL_UpgradeJewInfoList_i, bool>				STL_UpgradeJewInfoList_pr;

class CUpgradeJewInfoList
{
public:
	CUpgradeJewInfoList(void);
	virtual ~CUpgradeJewInfoList(void);
public:
	void Clear();
	bool Add(ITEMID uiItemID, UpgradeJewInfo* pUpgradeJewInfo);
	bool Delete(ITEMID uiItemID);
	UpgradeJewInfo* Find(ITEMID uiItemID);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CUpgradeJewInfoList*	m_pInstance;

public:
	static CUpgradeJewInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CUpgradeJewInfoList;
		}
		return m_pInstance;
	}
private:
	STL_UpgradeJewInfoList		m_stlUpgradeJewInfoList;
};

#define GetUpgradeJewInfoList()	(CUpgradeJewInfoList::GetInstance())
