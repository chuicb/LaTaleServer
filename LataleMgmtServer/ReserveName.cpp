#include "StdAfx.h"
#include ".\reservename.h"

CReserveName::CReserveName(void)
{
	time_t tmCurrentTime;
	time(&tmCurrentTime);

	SetReserveTime(tmCurrentTime);
	SetName("");
}

CReserveName::~CReserveName(void)
{

}
