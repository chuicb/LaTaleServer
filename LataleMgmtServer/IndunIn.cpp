#include "StdAfx.h"
#include ".\indunin.h"

UINT32 CIndunIn::s_uiNextID = 0;

CIndunIn::CIndunIn(void)
{
	memset(&m_stIndunIn, 0, sizeof(INDUNIN));
	m_stIndunIn.uiID = GetNextID();
	m_byStatus = INDUNIN_STATUS_RESERVE;	// 인던상태(0:인던생성예약중, 1:인던생성완료, ...)

	time_t tmCurrentTime;
	time(&tmCurrentTime);
	SetReserveTime(tmCurrentTime);
}

CIndunIn::~CIndunIn(void)
{
}
