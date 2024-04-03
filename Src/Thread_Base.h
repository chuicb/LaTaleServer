// Thread_Base.h: interface for the CThread_Base class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "PacketMsg.h"

typedef DWORD (WINAPI *THREADPROC)(LPVOID lpData);

class CThread_Base  
{
public:

	void PrintPriorityInfo();

	DWORD GetThreadID() const;
	bool WaitForStop(DWORD dwTimeout) const;
	void Pause() const;
	void Run() const;

	virtual void Stop();

	virtual bool OnStartup() = 0;
	virtual bool OnCleanup() = 0;

	virtual bool Input(float fCurTime);
	virtual bool Update(float fCurTime);

	//virtual LPVOID GetThis(){return this;}
	//bool ProcessMsg(CPacketMsg* pMsg);

	static DWORD WINAPI ThreadProc(LPVOID lpData);

	HANDLE GetThreadHandle() const;

	void SetPriorityClass(DWORD dwPriorityClass);
	void SetThreadPriority(DWORD dwThreadPriority);

	bool Create(LPVOID lpData);

	void CheckFPS(float fCurTime);
	float GetFPS(){return m_fFPS;}

	CThread_Base();
	virtual ~CThread_Base();

protected:
	HANDLE m_hStopEvent;

private:
	DWORD m_dwThreadID;
	HANDLE m_hThread;

	// for FPS
	float m_fLastTime;
	float m_fFPS;
	DWORD m_dwFrames;
};
