#pragma once
#pragma warning(disable:4996)

typedef struct _tagTEAMFACTOR
{
	int iID;
	int iFactor;

	_tagTEAMFACTOR() { memset(this, 0, sizeof(TEAMFACTOR)); }

} TEAMFACTOR, *PTEAMFACTOR;

#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<int, TEAMFACTOR*>				STL_TeamFactorList;
typedef hash_map<int, TEAMFACTOR*>::iterator	STL_TeamFactorList_i;
typedef hash_map<int, TEAMFACTOR*>::value_type	STL_TeamFactorList_vt;
typedef pair<STL_TeamFactorList_i, bool>		STL_TeamFactorList_pr;

class CTeamFactorList
{
private:
	STL_TeamFactorList	m_stlTeamFactorList;

public:
	CTeamFactorList(void);
	~CTeamFactorList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(int iID, TEAMFACTOR* pTeamFactor);
	bool Delete(int iID);
	TEAMFACTOR* Find(int iID);
	void ViewData(TEAMFACTOR* pTeamFactor);
	void Dump();
	void Dump(TEAMFACTOR* pTeamFactor);

// 클래스별 함수들
public:
	bool Init();
	int GetFactor(int iID);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CTeamFactorList*	m_pInstance;

public:
	static CTeamFactorList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CTeamFactorList;
		}
		return m_pInstance;
	}
};

#define GetTeamFactorList()	(CTeamFactorList::GetInstance())