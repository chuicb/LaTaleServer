#pragma once

#include "GlobalDefines_Share.h"

class CIndunIn
{
private:
	static UINT32	s_uiNextID;			// 임시로 증가형으로 만듭니다. 스택이냐 큐형으로 만들거나 증가하면서 사용중 검사를 하도록 해야합니다. ^^;
	INDUNIN			m_stIndunIn;		// 인던용 구조체
	UINT8			m_byStatus;			// 인던상태(0:인던생성예약중, 1:인던생성완료, ...)
	time_t			m_tmReserveTime;	// 인던 생성을 예약한 시각

private:
	UINT32 GetNextID() { if(0xFFFF+1 == ++s_uiNextID) s_uiNextID = 1; return s_uiNextID; } // 2Byte로 제한

public:
	UINT32 GetID() { return m_stIndunIn.uiID; }
	void SetID(UINT32 uiID) { m_stIndunIn.uiID = uiID; s_uiNextID = uiID;}
	INDUNIN* GetData() { return &m_stIndunIn; }
	void SetData(INDUNIN* pIndunIn) { memcpy(&m_stIndunIn, pIndunIn, sizeof(INDUNIN)); }
	UINT8 GetStatus() { return m_byStatus; }
	void SetStatus(UINT8 byStatus) { m_byStatus = byStatus; }
	time_t GetReserveTime() { return m_tmReserveTime; }
	void SetReserveTime(time_t tmReserveTime) { m_tmReserveTime = tmReserveTime; }

public:
	CIndunIn(void);
	~CIndunIn(void);

};
