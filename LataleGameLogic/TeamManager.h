///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.14 dhpark
// Note		: Team 매니져입니다. *** 주의 : 락에 대한 처리가 안되어있습니다. 
//			: 멀티쓰레드로 갈려면 꼭 락처리를 넣어야합니다.
//			: 락처리에 대한 생각은 매니져락(전체락)만 추가할계획입니다.
///////////////////////////////////////////////////////////////////////////////
#pragma once
#pragma warning(disable:4996)

#include "Team.h"

// MgmtServer에 접속시 팀정보등록을 위해서 보내는 패킷당 팀정보의 최대수
#define TEAM_MAX_PERPACKET	20

typedef struct _tagTEAM_REGISTER
{
	UINT32					uiID;			// 팀아이디
	UINT8					byLootingRule;	// 0:차례대로, 1:랜덤, 2:자유
	INT32					iMemberCnt;		// 멤버수
	TEAM_MEMBER_FORSERVER	arrMember[TEAM_MAX_MEMBER];
	
} TEAM_REGISTER, *PTEAM_REGISTER;

#include <list>
#include <hash_map>
using namespace stdext;

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef hash_map<UINT32, CTeam*>				STL_TeamList;
typedef hash_map<UINT32, CTeam*>::iterator		STL_TeamList_i;
typedef hash_map<UINT32, CTeam*>::value_type	STL_TeamList_vt;
typedef pair<STL_TeamList_i, bool>				STL_TeamList_pr;

typedef list<TEAM_REGISTER>						STL_TeamRegisterList;
typedef list<TEAM_REGISTER>::iterator			STL_TeamRegisterList_i;

class CTeamManager
{
private:
	STL_TeamList	m_stlTeamList;

public:
	CTeamManager(void);
	virtual ~CTeamManager(void);

// STL을 사용하는 클래스의 기본함수들
public:
	void Clear();
	bool Add(UINT32 uiTeamID, CTeam* pTeam);
	bool Delete(UINT32 uiTeamID);
	CTeam* Find(UINT32 uiTeamID);
	void ViewData(CTeam* pTeam);
	void Dump();
	void Dump(CTeam* pTeam);
	CTeam* New();
	void GetTeamRegisterList(STL_TeamRegisterList &stlTeamRegisterList);
	bool Add(TEAM_REGISTER* pTeamRegister);

// 하단은 싱글톤패턴 구현을 위한 코드
private:
	static CTeamManager*	m_pInstance;

public:
	static CTeamManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CTeamManager;
		}
		return m_pInstance;
	}
};

#define GetTeamMgr()	(CTeamManager::GetInstance())