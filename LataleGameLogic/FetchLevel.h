#ifndef _FETCH_LEVEL_
#define _FETCH_LEVEL_

#include <hash_map>

class CPC;

typedef struct STFETCHLVL_INFO
{
	INT32	nLevel;
	ITEMID	MaleItemID[4];
	ITEMID	FeMaleItemID[4];
	INT32	nMaleItemNo[4];
	INT32	nFeMaleItemNo[4];
	INT32	nGoldMoney;
}STFetchLvl_Info;

typedef stdext::hash_map<INT32, STFetchLvl_Info> FetchLvlInfoMap;

class CFetchLevelMgr
{
public:
	CFetchLevelMgr();
	virtual ~CFetchLevelMgr();

public:
	static CFetchLevelMgr* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CFetchLevelMgr;
		}
		return m_pInstance;
	}

	bool Init(TCHAR* pszDescriptor, bool bSleep=false);
	GLOBAL_STRING_ID FetchLevelForPC(CPC * pTarget, INT32 nLevel);

private:
	static CFetchLevelMgr* m_pInstance;

	CFetchLevelMgr(const CFetchLevelMgr&);					// 복사본 생성 방지
	CFetchLevelMgr& operator=(const CFetchLevelMgr&);		// 대입에 의한 생성 방지

	FetchLvlInfoMap m_mapFetchLvlInfo;
};

#define GetFetchLvlMgr()	(CFetchLevelMgr::GetInstance())

#endif