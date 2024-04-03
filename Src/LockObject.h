#pragma once

class CLockObject
{
public:
	friend class CGuardLock;

	CLockObject();
	virtual ~CLockObject(void);

	void Lock();
	void Unlock();

private:
	CRITICAL_SECTION m_CS;
};
