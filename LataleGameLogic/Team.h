///////////////////////////////////////////////////////////////////////////////
// Update	: 2007.06.21 dhpark
// Note		: 팀의 월드화를 위해서 키를 CharID로 변경합니다.
///////////////////////////////////////////////////////////////////////////////
#pragma once

typedef struct _tagTEAM_MEMBER_FORSERVER
{
	UINT32	uiInstanceID;
	UINT8	byGrade;		// 등급(0:팀원, 1:팀장)
	UINT32	uiLootingOrder;
	INT32	iUserID;		// 유저DB키(2007.06.21 dhpark 팀월드화중 MS에서 OnlineUserInfo를 빠르게 검색하기위해서 추가)
	INT32	iCharID;		// 캐릭터DB키(2007.06.21 dhpark 팀월드화를 위해서 CharID를 키로 사용합니다.)
	UINT16	wServerID;		// 서버아이디
	short	sLv;
	UINT8	byClass;
	char	szCharName[LEN_NAME+1];
	UINT16	usStageID;
	UINT16	usMapGroupID;
	
} TEAM_MEMBER_FORSERVER, *PTEAM_MEMBER_FORSERVER;

typedef struct _tagVALID_MEMBER
{
	int iCnt;
	int iTeamLv;
	INT32 arrCharID[TEAM_MAX_MEMBER];
	int iMaxLv;				// 2008.04.08 dhpark 국가별 경험치 계산공식분리를 위해서 추가합니다.

} VALID_MEMBER, *PVALID_MEMBER;

class CTeam
{
private:
	static UINT32			s_uiNextID;
	UINT32					m_uiID;
	int						m_iMemberCnt;
	UINT8					m_byLootingRule;	// 0:차례대로, 1:랜덤, 2:자유
	UINT32					m_uiMaxLootingOrder;
	TEAM_MEMBER_FORSERVER	m_arrMember[TEAM_MAX_MEMBER];

private:
	UINT32 GetNextID() { if(0 == ++s_uiNextID) s_uiNextID = 1; return s_uiNextID; }

public:
	INT32 GetCaptainID();
	UINT32 GetID() { return m_uiID; }
	void SetID(UINT32 uiID) { m_uiID = uiID; s_uiNextID = uiID;}
	int FindIndex(INT32 iCharID);
	int GetMemberCnt() { return m_iMemberCnt; }
	int IncreaseMemberCnt() { return ++m_iMemberCnt; }
	int DecreaseMemberCnt() { return --m_iMemberCnt; }
	UINT8 GetLootingRule() { return m_byLootingRule; }
	TEAM_MEMBER_FORSERVER* GetMember() { return m_arrMember; }
	UINT32 GetMaxLootingOrder() { return m_uiMaxLootingOrder; }
	UINT32 GetNextLootingOrder() { return ++m_uiMaxLootingOrder; }
	void SetLootingRule(UINT8 byLootingRule) { m_byLootingRule = byLootingRule; }
	TEAM_MEMBER_FORSERVER* GetMember(int iIndex) { if(0 > iIndex || TEAM_MAX_MEMBER <= iIndex) return NULL; return &m_arrMember[iIndex]; }

	bool SetCaptain(INT32 iCharID);
	bool DeleteMember(INT32 iCharID);
	bool SetNextLootingOrder(INT32 iCharID);
	TEAM_MEMBER_FORSERVER* FindMember(INT32 iCharID);
	TEAM_MEMBER_FORSERVER* FindMemberByUserID(INT32 iUserID);
	bool AddMember(UINT32 uiInstanceID, INT32 iUserID, INT32 iCharID, UINT16 wServerID, UINT8 byGrade = TEAM_GRADE_NONE);
	bool AddMember(TEAM_MEMBER_FORSERVER* pMember);
	int GetMemberCntInServer(UINT16 wServerID);
	bool SetMember(INT32 iCharID, TEAM_MEMBER_FORSERVER* pMember);
	bool CheckValid(int iCnt, UINT8 byLootingRule, TEAM_MEMBER_FORSERVER* pMember);
	void SetTeam(int iCnt, UINT8 byLootingRule, TEAM_MEMBER_FORSERVER* pMember);

public:
	CTeam(void);
	virtual ~CTeam(void);
};
