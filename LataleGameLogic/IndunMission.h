#pragma once

#include "GlobalDefines_Share.h"

class CIndunMission
{
protected:
	UINT32						m_uiID;
	INT32						m_iMapGroupID;
	INT32						m_iMissionCnt;
	INDUNMISSION				m_arrMission[INDUNMISSION_MAX_MISSION];

public:
	CIndunMission(void);
	virtual ~CIndunMission(void);

public:
	UINT32 GetID() { return m_uiID; }
	void SetID(UINT32 uiID) { m_uiID = uiID; }
	INT32 GetMapGroupID() { return m_iMapGroupID; }
	void SetMapGroupID(INT32 iMapGroupID) { m_iMapGroupID = iMapGroupID; }
	INT32 GetMissionCnt() { return m_iMissionCnt; }
	void SetMissionCnt(INT32 iMissionCnt) { m_iMissionCnt = iMissionCnt; }
	INDUNMISSION* GetMission(int iIndex) { return &m_arrMission[iIndex]; }

	INDUNMISSION* FindDoingMission(UINT8 byIndunMissionType, UINT32 uiIndunMissionID);
	bool CheckFinish();
};
