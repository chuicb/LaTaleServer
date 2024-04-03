// LockPoolManager.h

#pragma once

class CLockPoolManager
{
public:
	CLockPoolManager(void);
	virtual ~CLockPoolManager(void);

	bool Init();

	inline bool Lock(TCHAR* pszLockName);
	inline bool Unlock(TCHAR* pszLockName);

private:

	static CLockPoolManager* m_pInstance;

	CLockPoolManager(const CLockPoolManager&);					// 복사본 생성 방지
	CLockPoolManager& operator=(const CLockPoolManager&);		// 대입에 의한 생성 방지

public:
	static CLockPoolManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CLockPoolManager;
		}
		return m_pInstance;
	}

};

#define GetLockPoolManager() (CLockPoolManager::GetInstance())
