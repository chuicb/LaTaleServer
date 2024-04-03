#pragma once
#pragma warning(disable:4996)

#include <algorithm>
#include <vector>
#include <map>
using namespace stdext;
#include "GlobalDefines_Share.h"

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif

typedef map<INT32, UINT32>							STL_PVPIndunMemberList;
typedef map<INT32, UINT32>::iterator				STL_PVPIndunMemberList_i;
typedef map<INT32, UINT32>::value_type				STL_PVPIndunMemberList_vt;
typedef pair<STL_PVPIndunMemberList_i, bool>		STL_PVPIndunMemberList_pr;

typedef map<INT32, time_t>							STL_PVPIndunReserveMemberList;
typedef map<INT32, time_t>::iterator				STL_PVPIndunReserveMemberList_i;
typedef map<INT32, time_t>::value_type				STL_PVPIndunReserveMemberList_vt;
typedef pair<STL_PVPIndunReserveMemberList_i, bool>	STL_PVPIndunReserveMemberList_pr;

typedef map<INT32, PVPSTATUS>						STL_PVPStatusList;
typedef map<INT32, PVPSTATUS>::iterator				STL_PVPStatusList_i;
typedef map<INT32, PVPSTATUS>::value_type			STL_PVPStatusList_vt;
typedef pair<STL_PVPStatusList_i, bool>				STL_PVPStatusList_pr;

typedef vector<INT32>								STL_PVPPosIndexList;
typedef vector<INT32>::iterator						STL_PVPPosIndexList_i;

typedef multimap<INT32, PVPRANK*>					STL_PVPRankList;
typedef multimap<INT32, PVPRANK*>::iterator			STL_PVPRankList_i;
typedef multimap<INT32, PVPRANK*>::reverse_iterator	STL_PVPRankList_ri;
typedef multimap<INT32, PVPRANK*>::value_type		STL_PVPRankList_vt;
typedef pair<STL_PVPRankList_i, bool>				STL_PVPRankList_pr;

class CPVPIndun
{
protected:
	PVPIN							m_stPVPIn;
	UINT							m_uiStageID;
	STL_PVPIndunMemberList			m_stlPVPIndunMemberList;
	STL_PVPIndunReserveMemberList	m_stlPVPIndunReserveMemberList;
	UINT8							m_byActionBlock;
	time_t							m_tmWithoutPCTime;
	INT32							m_iWithoutPCDestroyTime;
	STL_PVPStatusList				m_stlPVPStatusList;
	UINT8							m_byStatus;
	time_t							m_tmStartTime;		// 시작시간
	INT32							m_iPlayTime;		// 게임시간(LDT에서 읽어와서 설정함)
	INT32							m_iAlarmTime;		// 중간결과를 보내는 시간간격(LDT에서 읽어와서 설정함)
	time_t							m_tmPrevAlarmTime;	// 이전알람시간

public:
	CPVPIndun(void);
	virtual ~CPVPIndun(void);

protected:
	void SetWithoutPCDestroyTime(INT32 iWithoutPCDestroyTime) { m_iWithoutPCDestroyTime = iWithoutPCDestroyTime; }

public:
	PVPIN* GetPVPIn() { return &m_stPVPIn; }
	void SetPVPIn(PVPIN* pPVPIn) { memcpy(&m_stPVPIn, pPVPIn, sizeof(PVPIN)); }

	UINT32 GetID() { return m_stPVPIn.uiID; }
	void SetID(UINT32 uiID) { m_stPVPIn.uiID = uiID; }
	UINT32 GetLDTID() { return m_stPVPIn.uiLDTID; }
	void SetLDTID(UINT32 uiLDTID) { m_stPVPIn.uiLDTID = uiLDTID; }
	UINT8 GetType() { return m_stPVPIn.byType; }
	void SetType(UINT8 byType) { m_stPVPIn.byType = byType; }
	UINT32 GetScale() { return m_stPVPIn.uiScale; }
	void SetScale(UINT32 uiScale) { m_stPVPIn.uiScale = uiScale; }
	UINT16 GetServerID() { return m_stPVPIn.wServerID; }
	void SetServerID(UINT16 wServerID) { m_stPVPIn.wServerID = wServerID; }
	UINT8 GetStatus() { return m_byStatus; }
	void SetStatus(UINT8 byStatus) { m_byStatus = byStatus; }

	UINT GetStageID() { return m_uiStageID; }
	void SetStageID(UINT uiStageID) { m_uiStageID = uiStageID; }
	UINT8 GetActionBlock() { return m_byActionBlock; }
	void SetActionBlock() { m_byActionBlock = 1; }
	void UnsetActionBlock() { m_byActionBlock = 0; }
	INT32 GetPlayTime() { return m_iPlayTime; }
	void SetPlayTime(INT32 iPlayTime) { m_iPlayTime = iPlayTime; }
	time_t GetStartTime() { return m_tmStartTime; }
	void SetStartTime(time_t tmStartTime) { m_tmStartTime = tmStartTime; }
	INT32 GetAlarmTime() { return m_iAlarmTime; }
	void SetAlarmTime(INT32 iAlarmTime) { m_iAlarmTime = iAlarmTime; }
	time_t GetPrevAlarmTime() { return m_tmPrevAlarmTime; }
	void SetPrevAlarmTime(time_t tmPrevAlarmTime) { m_tmPrevAlarmTime = tmPrevAlarmTime; }
	
	void ClearMember();
	UINT32 FindMember(INT32 iCharID);
	bool AddMember(INT32 iCharID, UINT32 uiPCIID);
	bool DelMember(INT32 iCharID);
	INT32 GetMemberCnt() { return (INT32)m_stlPVPIndunMemberList.size(); }
	STL_PVPIndunMemberList* GetPVPIndunMemberList() { return &m_stlPVPIndunMemberList; }

	void ClearReserveMember();
	time_t FindReserveMember(INT32 iCharID);
	bool AddReserveMember(INT32 iCharID);
	bool AddReserveMember(INT32 iMemberCnt, PVPWAIT* pPVPWait);
	bool DelReserveMember(INT32 iCharID);
	INT32 GetReserveMemberCnt() { return (INT32)m_stlPVPIndunReserveMemberList.size(); }

	void ClearStatus();
	bool FindStatus(INT32 iCharID);
	bool AddStatus(INT32 iCharID, PVPSTATUS stPVPStatus);
	bool AddStatus(INT32 iMemberCnt, PVPWAIT* pPVPWait);
	bool DelStatus(INT32 iCharID);
	INT32 GetStatusCnt() { return (INT32)m_stlPVPStatusList.size(); }
	STL_PVPStatusList* GetPVPStatusList() { return &m_stlPVPStatusList; }

	bool Init(PVPIN* pPVPIn, UINT16 wStageID, INT32 iWithoutPCDestroyTime = PVP_DESTROYTIME_WIHTOUTPC);
	INT32 GetPosIndex(INT32 iCharID);
	INT32 GetRandomPosIndex();
	void SetLoadStatus(INT32 iCharID, UINT8 byLoadStatus);
	void GetLoadStatusList(INT32* pMemberCnt, PVPLOADSTATUS* pPVPLoadStatus);
	void AddDamage(INT32 iCharID, INT32 iDamage);
	void AddKillCnt(INT32 iCharID);
	void AddDeathCnt(INT32 iCharID);

	virtual void Process() = 0;
	void CheckReserveMemberTimeout();
	bool CheckWithoutPCTimeout();
	void CheckPVPStart();
	void CheckAlarm();
	void GetRankList(INT32* pMemberCnt, PVPRANK* pPVPRank);
	INT32 CalcScore(INT32 iDamage, INT32 iKillCnt, INT32 iDeathCnt);
	void WriteRank(INT32 iMemberCnt, PVPRANK* pPVPRank);
	void WritePoint(INT32 iMemberCnt, PVPRANK* pPVPRank);
	void CheckFinish();

};
