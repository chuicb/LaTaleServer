// CAutoLock.cpp: implementation of the CAutoLock class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CAutoLock.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CAutoLock::CAutoLock()
{
	::InitializeCriticalSectionAndSpinCount(&m_cs,4000);
	::EnterCriticalSection(&m_cs);

}

CAutoLock::~CAutoLock()
{
	::LeaveCriticalSection(&m_cs);
	::DeleteCriticalSection(&m_cs);
}
