// CAutoLock.h: interface for the CAutoLock class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include <windows.h>

class CAutoLock  
{
public:
	CAutoLock();
	virtual ~CAutoLock();

private:
	static CRITICAL_SECTION m_cs;
};

