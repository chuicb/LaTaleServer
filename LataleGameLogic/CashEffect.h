#pragma once

#include <hash_map>
#include "EffectManager.h"

using namespace stdext;

class CPC;

typedef struct _CASH_EFFECT
{
	int nID;
	int nCashPoint;
	int nCount;
	int nEffectID[MAX_EFFECT];
} CASH_EFFECT, *PCASH_EFFECT;

typedef struct _FOBID_FOLLOW
{
	UINT32 uStagid;
	UINT32 uMapGroupID;
}FOBID_FOOLOW, *PFOBID_FOOLOW;


typedef hash_map<int, CASH_EFFECT> hmCashEffectLst;
typedef vector<FOBID_FOOLOW> hvFobidVec;

class CChashEffectMgr
{
public:
	CChashEffectMgr();
	virtual ~CChashEffectMgr();

	static CChashEffectMgr* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CChashEffectMgr;
		}
		return m_pInstance;
	}

	bool Init();
	CASH_EFFECT *GetCashEffectInfo(int iID);
	bool CheckFobid(UINT32 uStagid, UINT32 uMapGroup);

protected:
	bool _LoadCashEffectLDT(TCHAR* pszDescriptor, bool bSleep = false);

private:
	hmCashEffectLst m_hmCashEffectLst;
	hvFobidVec		m_vecFobid;

private:
	static CChashEffectMgr* m_pInstance;

	CChashEffectMgr(const CChashEffectMgr&);
	CChashEffectMgr& operator=(const CChashEffectMgr&);
};

#define GetCashEffectMgr()	(CChashEffectMgr::GetInstance())
