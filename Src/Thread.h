// Thread.h: interface for the CThread class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

//#include "basetypes.h"

typedef DWORD (WINAPI *THREADPROC)(LPVOID lpData);

class CThread  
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

	DWORD WINAPI ThreadProc(LPVOID lpData);

	HANDLE GetThreadHandle() const;
	
	void SetPriorityClass(DWORD dwPriorityClass);
	void SetThreadPriority(DWORD dwThreadPriority);

	virtual bool Create(THREADPROC threadProc,LPVOID lpData);

	void CheckFPS(float fCurTime);
	float GetFPS(){return m_fFPS;}

	CThread();
	virtual ~CThread();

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

