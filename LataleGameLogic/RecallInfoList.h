///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.09 dhpark
// Note		: 몹을 죽었을때 소환하는 몹에 대한 정보
//			: 1 : 전체확률 적용(1인 소환)이면 모든 확률을 더한값을 기준으로 랜덤값을 구합니다.(기획팀 유정현씨 요구사항)
//			: 2 : 각 타입별 소환 확률 적용이면 100을 기준으로 랜덤값을 구합니다.(기획팀 유정현씨 요구사항)
///////////////////////////////////////////////////////////////////////////////

#pragma once
#pragma warning(disable:4996)

#define RECALL_MAX_MOB				30
#define RECALL_PROBABILITY_BASE		100

// 확률적용타입
enum { RECALL_TYPE_ALL = 1, RECALL_TYPE_EACH, };

typedef struct _tagRECALL_MOB
{
	INT32	iProbability;	// 확률
	UINT32	uiMobID;
	INT32	iMobCnt;

} RECALL_MOB, *PRECALL_MOB;

typedef struct _tagRECALLINFO
{
	UINT32					uiRecallID;
	UINT8					byType;	// 1:전체확률 적용(1인 소환), 2:각 타입별 소환 확률 적용
	INT32					iTotalCnt_Mob;
	RECALL_MOB				arrMob[RECALL_MAX_MOB];

	_tagRECALLINFO() { memset(this, 0, sizeof(RECALLINFO)); }

} RECALLINFO, *PRECALLINFO;

#include <map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<UINT32, RECALLINFO*>				STL_RecallInfoList;
typedef map<UINT32, RECALLINFO*>::iterator		STL_RecallInfoList_i;
typedef map<UINT32, RECALLINFO*>::value_type	STL_RecallInfoList_vt;
typedef pair<STL_RecallInfoList_i, bool>		STL_RecallInfoList_pr;

class CRecallInfoList
{
private:
	STL_RecallInfoList	m_stlRecallInfoList;

public:
	CRecallInfoList(void);
	virtual ~CRecallInfoList(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiRecallID, RECALLINFO* pRecallInfo);
	bool Delete(UINT32 uiRecallID);
	RECALLINFO* Find(UINT32 uiRecallID);
	void ViewData(RECALLINFO* pRecallInfo);
	void Dump();
	void Dump(RECALLINFO* pRecallInfo);

public:
	bool Init();
	void GetRecallMob(UINT32 uiRecallID, RECALL_MOB arrRecallMob[], INT32 &iRecallMob);
	

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CRecallInfoList*	m_pInstance;

public:
	static CRecallInfoList* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CRecallInfoList;
		}
		return m_pInstance;
	}
};

#define GetRecallInfoList()	(CRecallInfoList::GetInstance())