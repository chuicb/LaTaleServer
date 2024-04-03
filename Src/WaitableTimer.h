#pragma once


class CWaitableTimer
{
public:
	CWaitableTimer(void);
	virtual ~CWaitableTimer(void);

	bool Create(TCHAR* pszTimerName = NULL);
	bool Start(LARGE_INTEGER liDueTime);
	void Destroy();
	void Pause();
	void Wait();		// signal되면 handle은 system이 자동으로 닫는다.

private:
	HANDLE m_hTimer;
	LARGE_INTEGER m_liDueTime;
};
