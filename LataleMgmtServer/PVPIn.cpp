#include "StdAfx.h"
#include ".\pvpin.h"

UINT32 CPVPIn::s_uiNextID = 0;

CPVPIn::CPVPIn(void)
{
	memset(&m_stPVPIn, 0, sizeof(PVPIN));
	m_stPVPIn.uiID = GetNextID();
	m_byStatus = PVPIN_STATUS_RESERVE;	// 인던상태(0:인던생성예약중, 1:인던생성완료, ...)

	time_t tmCurrentTime;
	time(&tmCurrentTime);
	SetReserveTime(tmCurrentTime);
}

CPVPIn::~CPVPIn(void)
{
}
