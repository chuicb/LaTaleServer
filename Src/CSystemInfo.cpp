// CSystemInfo.cpp: implementation of the CSystemInfo class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CSystemInfo.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSystemInfo::CSystemInfo()
{

}

CSystemInfo::~CSystemInfo()
{

}

int CSystemInfo::GetCPUCount()
{
	SYSTEM_INFO systemInfo;

	::GetSystemInfo(&systemInfo);
	return systemInfo.dwNumberOfProcessors;
}
