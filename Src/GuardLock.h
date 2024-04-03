#pragma once

class CLockObject;

class CGuardLock
{
public:
	CGuardLock(CLockObject* pLockObj);
	virtual ~CGuardLock(void);
private:
	CLockObject* m_pLockObj;
};

/*
 
using:

	// global
	CLockObject g_Lock;

	// ...

	// Local
	{
		CGuardLock guard(&g_Lock);
		//...
	}

 */