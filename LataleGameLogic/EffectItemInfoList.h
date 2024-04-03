#pragma once
#pragma warning(disable:4996)

#include "GlobalDefines_Share.h"

#include <hash_map>
using namespace stdext;

#define		EFFECT_RESULT_SIZE			4

typedef struct _tagEffectItemResult
{
	int						iChance;
	int						iProperID;
	int						iNum;
} EFFECTITEMRESULT, *PEFFECTITEMRESULT;

typedef struct _tagEffectItemInfo
{
	UINT32					uiUpgradeID;
	ITEMID					uiItemID;
	ITEMID					uiMaterialID;
	int						iChance;
	EFFECTITEMRESULT		result[EFFECT_RESULT_SIZE];

	_tagEffectItemInfo() { memset(this, 0, sizeof(EFFECTITEMINFO)); }

} EFFECTITEMINFO, *PEFFECTITEMINFO;

typedef hash_map<UINT32, EFFECTITEMINFO*>				STL_EffectItemInfoList;
typedef hash_map<UINT32, EFFECTITEMINFO*>::iterator		STL_EffectItemInfoList_i;
typedef hash_map<UINT32, EFFECTITEMINFO*>::value_type	STL_EffectItemInfoList_vt;
typedef pair<STL_EffectItemInfoList_i, bool>			STL_EffectItemInfoList_pr;

class CEffectItemInfoList
{
public:
	CEffectItemInfoList(void);
	virtual ~CEffectItemInfoList(void);
public:
	void Clear();
	bool Add(ITEMID uiItemID, EFFECTITEMINFO* pEffectItemInfo);
	bool Delete(ITEMID uiItemID);
	EFFECTITEMINFO* Find(ITEMID uiItemID);

public:
	bool Init();

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CEffectItemInfoList*	m_pInstance;

public:
	static CEffectItemInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CEffectItemInfoList;
		}
		return m_pInstance;
	}
private:
	STL_EffectItemInfoList		m_stlEffectItemInfoList;
};

#define GetEffectItemInfoList()	(CEffectItemInfoList::GetInstance())

