#pragma once
#pragma warning(disable:4996)

#define LOOT_MAX_MOBLVFACTOR	26	// 255까지의 레벨을 10개씩 구분지었습니다.
#define LOOT_BASE_MOBLVFACTOR	255	// ID의 기준값. 255 + MobLv - Lv

typedef struct _tagMOBLVFACTOR
{
	int iID;
	int arrFactor[LOOT_MAX_MOBLVFACTOR];

	_tagMOBLVFACTOR() { memset(this, 0, sizeof(MOBLVFACTOR)); }

} MOBLVFACTOR, *PMOBLVFACTOR;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<int, MOBLVFACTOR*>				STL_MobLvFactorList;
typedef hash_map<int, MOBLVFACTOR*>::iterator	STL_MobLvFactorList_i;
typedef hash_map<int, MOBLVFACTOR*>::value_type	STL_MobLvFactorList_vt;
typedef pair<STL_MobLvFactorList_i, bool>		STL_MobLvFactorList_pr;

class CMobLvFactorList
{
private:
	STL_MobLvFactorList	m_stlMobLvFactorList;

public:
	CMobLvFactorList(void);
	~CMobLvFactorList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(int iID, MOBLVFACTOR* pMobLvFactor);
	bool Delete(int iID);
	MOBLVFACTOR* Find(int iID);
	void ViewData(MOBLVFACTOR* pMobLvFactor);
	void Dump();
	void Dump(MOBLVFACTOR* pMobLvFactor);

// 클래스별 함수들
public:
	bool Init();
	int GetFactor(int iMobLv, int iLv);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CMobLvFactorList*	m_pInstance;

public:
	static CMobLvFactorList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CMobLvFactorList;
		}
		return m_pInstance;
	}
};

#define GetMobLvFactorList()	(CMobLvFactorList::GetInstance())