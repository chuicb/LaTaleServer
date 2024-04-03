#include "StdAfx.h"
#include ".\lockobject.h"

CLockObject::CLockObject()
{
	::InitializeCriticalSectionAndSpinCount(&m_CS,4000);
}

CLockObject::~CLockObject(void)
{
	::DeleteCriticalSection(&m_CS);
}

void CLockObject::Lock()
{
	::EnterCriticalSection(&m_CS);
}

void CLockObject::Unlock()
{
	::LeaveCriticalSection(&m_CS);
}
