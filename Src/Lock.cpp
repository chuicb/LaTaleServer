// Lock.cpp: implementation of the CLock class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#ifdef _LATALE_SERVER

#else
	#include <windows.h>
	#include <tchar.h>
#endif

#include "Lock.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLock::CLock(LPCRITICAL_SECTION pCS) : m_pCS(pCS)
{
	::InitializeCriticalSectionAndSpinCount(m_pCS,4000);
}

CLock::~CLock()
{
	::DeleteCriticalSection(m_pCS);
}

void CLock::Lock()
{
	::EnterCriticalSection(m_pCS);
}

void CLock::Unlock()
{
	::LeaveCriticalSection(m_pCS);
}
