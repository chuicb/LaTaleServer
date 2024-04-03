#pragma once
#pragma warning(disable:4996)

#include <map>
using namespace stdext;
#include "GlobalDefines_Share.h"

#include "IndunMissionManager.h"

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, UINT32>							STL_IndunMemberList;
typedef map<INT32, UINT32>::iterator				STL_IndunMemberList_i;
typedef map<INT32, UINT32>::value_type				STL_IndunMemberList_vt;
typedef pair<STL_IndunMemberList_i, bool>			STL_IndunMemberList_pr;

typedef map<INT32, time_t>							STL_IndunReserveMemberList;
typedef map<INT32, time_t>::iterator				STL_IndunReserveMemberList_i;
typedef map<INT32, time_t>::value_type				STL_IndunReserveMemberList_vt;
typedef pair<STL_IndunReserveMemberList_i, bool>	STL_IndunReserveMemberList_pr;

class CIndun
{
protected:
	INDUNIN						m_stIndunIn;
	UINT						m_uiStageID;
	STL_IndunMemberList			m_stlIndunMemberList;
	STL_IndunReserveMemberList	m_stlIndunReserveMemberList;
	UINT8						m_byActionBlock;
	time_t						m_tmWithoutPCTime;
	INT32						m_iWithoutPCDestroyTime;
	CIndunMissionManager		m_objIndunMissionMgr;

public:
	CIndun(void);
	virtual ~CIndun(void);

protected:
	void SetWithoutPCDestroyTime(INT32 iWithoutPCDestroyTime) { m_iWithoutPCDestroyTime = iWithoutPCDestroyTime; }

public:
	INDUNIN* GetIndunIn() { return &m_stIndunIn; }
	void SetIndunIn(INDUNIN* pIndunIn) { memcpy(&m_stIndunIn, pIndunIn, sizeof(INDUNIN)); }

	UINT32 GetID() { return m_stIndunIn.uiID; }
	void SetID(UINT32 uiID) { m_stIndunIn.uiID = uiID; }
	UINT32 GetLDTID() { return m_stIndunIn.uiLDTID; }
	void SetLDTID(UINT32 uiLDTID) { m_stIndunIn.uiLDTID = uiLDTID; }
	UINT8 GetType() { return m_stIndunIn.byType; }
	void SetType(UINT8 byType) { m_stIndunIn.byType = byType; }
	INT32 GetGuildNum() { return m_stIndunIn.iGuildNum; }
	void SetGuildNum(INT32 iGuildNum) { m_stIndunIn.iGuildNum = iGuildNum; }
	UINT32 GetTeamID() { return m_stIndunIn.uiTeamID; }
	void SetTeamID(UINT32 uiTeamID) { m_stIndunIn.uiTeamID = uiTeamID; }
	INT32 GetCharID() { return m_stIndunIn.iCharID; }
	void SetCharID(INT32 iCharID) { m_stIndunIn.iCharID = iCharID; }
	UINT16 GetServerID() { return m_stIndunIn.wServerID; }
	void SetServerID(UINT16 wServerID) { m_stIndunIn.wServerID = wServerID; }

	UINT GetStageID() { return m_uiStageID; }
	void SetStageID(UINT uiStageID) { m_uiStageID = uiStageID; }
	UINT8 GetActionBlock() { return m_byActionBlock; }
	void SetActionBlock() { m_byActionBlock = 1; }
	void UnsetActionBlock() { m_byActionBlock = 0; }
	STL_IndunMissionList* GetSTLIndunMissionList() { return m_objIndunMissionMgr.GetSTLIndunMissionList(); }
	
	void ClearMember();
	UINT32 FindMember(INT32 iCharID);
	bool AddMember(INT32 iCharID, UINT32 uiPCIID);
	bool DelMember(INT32 iCharID);
	INT32 GetMemberCnt() { return (INT32)m_stlIndunMemberList.size(); }
	STL_IndunMemberList* GetIndunMemberList() { return &m_stlIndunMemberList; }

	void ClearReserveMember();
	time_t FindReserveMember(INT32 iCharID);
	bool AddReserveMember(INT32 iCharID);
	bool DelReserveMember(INT32 iCharID);
	INT32 GetReserveMemberCnt() { return (INT32)m_stlIndunReserveMemberList.size(); }

	void SetMission(UINT32 uiLDTID);

	bool Init(INDUNIN* pIndunIn, UINT16 wStageID, INT32 iWithoutPCDestroyTime = INDUN_DESTROYTIME_WIHTOUTPC);

	virtual void Process() = 0;
	void CheckReserveMemberTimeout();
	bool CheckWithoutPCTimeout();

};
