// Lock.h: interface for the CLock class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

class CLock  
{
public:
	void Unlock();
	void Lock();
	CLock(LPCRITICAL_SECTION pCS);
	virtual ~CLock();

private:
	LPCRITICAL_SECTION m_pCS;
};

