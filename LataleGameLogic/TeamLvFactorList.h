#pragma once
#pragma warning(disable:4996)

#define LOOT_MAX_TEAMLVFACTOR	26	// 255까지의 레벨을 10개씩 구분지었습니다.
#define LOOT_BASE_TEAMLVFACTOR	255	// ID의 기준값. 255 + TeamLv - Lv

typedef struct _tagTEAMLVFACTOR
{
	int iID;
	int arrFactor[LOOT_MAX_TEAMLVFACTOR];

	_tagTEAMLVFACTOR() { memset(this, 0, sizeof(TEAMLVFACTOR)); }

} TEAMLVFACTOR, *PTEAMLVFACTOR;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<int, TEAMLVFACTOR*>				STL_TeamLvFactorList;
typedef hash_map<int, TEAMLVFACTOR*>::iterator		STL_TeamLvFactorList_i;
typedef hash_map<int, TEAMLVFACTOR*>::value_type	STL_TeamLvFactorList_vt;
typedef pair<STL_TeamLvFactorList_i, bool>			STL_TeamLvFactorList_pr;

class CTeamLvFactorList
{
private:
	STL_TeamLvFactorList	m_stlTeamLvFactorList;

public:
	CTeamLvFactorList(void);
	~CTeamLvFactorList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(int iID, TEAMLVFACTOR* pTeamLvFactor);
	bool Delete(int iID);
	TEAMLVFACTOR* Find(int iID);
	void ViewData(TEAMLVFACTOR* pTeamLvFactor);
	void Dump();
	void Dump(TEAMLVFACTOR* pTeamLvFactor);

// 클래스별 함수들
public:
	bool Init();
	int GetFactor(int iTeamLv, int iLv);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CTeamLvFactorList*	m_pInstance;

public:
	static CTeamLvFactorList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CTeamLvFactorList;
		}
		return m_pInstance;
	}
};

#define GetTeamLvFactorList()	(CTeamLvFactorList::GetInstance())