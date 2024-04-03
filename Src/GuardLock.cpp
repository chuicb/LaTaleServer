#include "StdAfx.h"
#include ".\guardlock.h"
#include ".\LockObject.h"

CGuardLock::CGuardLock(CLockObject* pLockObj) : m_pLockObj(pLockObj)
{
	if(m_pLockObj)
		m_pLockObj->Lock();
}

CGuardLock::~CGuardLock(void)
{
	if(m_pLockObj)
		m_pLockObj->Unlock();
}
