// MonsterThread.h

#pragma once

#include "Thread_Base.h"
class CUDPSocket4Monster;

class CMonsterThread : public CThread_Base
{
public:
	CMonsterThread(void);
	virtual ~CMonsterThread(void);

	bool OnStartup();
	bool OnCleanup();

	LPVOID GetThis(){return this;}
	bool Input(float fCurTime);
	bool Update(float fCurTime);

	int ProcessMonsterCommand(int iMonsterCommand);

private:

	CUDPSocket4Monster* m_pMonsterSocket;

	static CMonsterThread* m_pInstance;

	CMonsterThread(const CMonsterThread&);					// 복사본 생성 방지
	CMonsterThread& operator=(const CMonsterThread&);		// 대입에 의한 생성 방지

public:

	static CMonsterThread* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CMonsterThread;
		}
		return m_pInstance;
	}

};

#define GetMonsterThread() (CMonsterThread::GetInstance())


extern DWORD WINAPI MonsterThreadProc_(LPVOID lpData);
