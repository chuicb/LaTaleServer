#include "StdAfx.h"
#include ".\pcmain.h"

CPCMain::CPCMain(void)
{
}

CPCMain::~CPCMain(void)
{
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.02.27 dhpark
// Note		: 존재하는 날짜인지 검사합니다.
//			: 사용자에게 입력받은 날짜를 검증하기 위한 용도
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckDate(int iYear, int iMonth, int iDay)
{
	// 기본검사
	if(0 >= iYear) return false;
	if(1 > iMonth || 12 < iMonth) return false;
	if(1 > iDay || 31 < iDay) return false;

	// 날짜검사
	int arrDay[] = {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if(iDay > arrDay[iMonth]) return false;

	// 윤달검사
	if(2 == iMonth && 29 == iDay)
	{
		// 윤달의 규칙 : 년도가 400으로 나누어 나머지가 0이되면 윤달, 4로 나누어 나머지가 0이되고 100으로 나누어 나머지가 0이되지 않으면 윤달
		if(!((0 == iYear % 400) || ((0 != iYear % 100) && (0 == iYear % 4)))) return false;
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.20 dhpark
// Note		: 시작일시와 종료일시의 차를 리턴합니다. 단위 : ms
///////////////////////////////////////////////////////////////////////////////
INT64 CPCMain::DiffDateTime(INT32 iStartYear, INT32 iStartMonth, INT32 iStartDay, INT32 iStartHour, INT32 iStartMinute, INT32 iEndYear, INT32 iEndMonth, INT32 iEndDay, INT32 iEndHour, INT32 iEndMinute)
{
	SYSTEMTIME stStartDate = {0,}, stEndDate = {0,};
	FILETIME stFTStartDate = {0,}, stFTEndDate = {0,};
	INT64 iStartDate = 0, iEndDate = 0;	

	stStartDate.wYear = (UINT16)iStartYear;
	stStartDate.wMonth = (UINT16)iStartMonth;
	stStartDate.wDay = (UINT16)iStartDay;
	stStartDate.wHour = (UINT16)iStartHour;
	stStartDate.wMinute = (UINT16)iStartMinute;

	SystemTimeToFileTime(&stStartDate, &stFTStartDate);
	iStartDate = (((INT64)stFTStartDate.dwHighDateTime) << 32) + stFTStartDate.dwLowDateTime;

	stEndDate.wYear = (UINT16)iEndYear;
	stEndDate.wMonth = (UINT16)iEndMonth;
	stEndDate.wDay = (UINT16)iEndDay;
	stEndDate.wHour = (UINT16)iEndHour;
	stEndDate.wMinute = (UINT16)iEndMinute;

	SystemTimeToFileTime(&stEndDate, &stFTEndDate);
	iEndDate = (((INT64)stFTEndDate.dwHighDateTime) << 32) + stFTEndDate.dwLowDateTime;

	return (INT64)((iEndDate - iStartDate) / 10000); // FILETIME의 단위는 100-nano second 입니다. ms로 변경하려면 10000으로 나눠야함.
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.21 dhpark
// Note		: 시작일시와 종료일시의 차를 리턴합니다. 단위 : ms
//			: SYSTEMTIME형
///////////////////////////////////////////////////////////////////////////////
INT64 CPCMain::DiffDateTime(SYSTEMTIME* pStartTime, SYSTEMTIME* pEndTime)
{
	if(!pStartTime || !pEndTime) return 0;

	return DiffDateTime(pStartTime->wYear, pStartTime->wMonth, pStartTime->wDay, pStartTime->wHour, pStartTime->wMinute, pEndTime->wYear, pEndTime->wMonth, pEndTime->wDay, pEndTime->wHour, pEndTime->wMinute);
}

