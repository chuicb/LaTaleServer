#pragma once

#include "GlobalDefines_Share.h"

class CPVPIn
{
private:
	static UINT32	s_uiNextID;			// 임시로 증가형으로 만듭니다. 스택이냐 큐형으로 만들거나 증가하면서 사용중 검사를 하도록 해야합니다. ^^;
	PVPIN			m_stPVPIn;			// PVP인던용 구조체
	UINT8			m_byStatus;			// PVP인던상태(0:인던생성예약중, 1:인던생성완료, ...)
	time_t			m_tmReserveTime;	// PVP인던 생성을 예약한 시각

private:
	UINT32 GetNextID() { if(0xFFFF+1 == ++s_uiNextID) s_uiNextID = 1; return s_uiNextID; } // 2Byte로 제한

public:
	UINT32 GetID() { return m_stPVPIn.uiID; }
	void SetID(UINT32 uiID) { m_stPVPIn.uiID = uiID; s_uiNextID = uiID;}
	PVPIN* GetData() { return &m_stPVPIn; }
	void SetData(PVPIN* pPVPIn) { memcpy(&m_stPVPIn, pPVPIn, sizeof(PVPIN)); }
	UINT8 GetStatus() { return m_byStatus; }
	void SetStatus(UINT8 byStatus) { m_byStatus = byStatus; }
	time_t GetReserveTime() { return m_tmReserveTime; }
	void SetReserveTime(time_t tmReserveTime) { m_tmReserveTime = tmReserveTime; }

public:
	CPVPIn(void);
	~CPVPIn(void);

};
