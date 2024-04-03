#pragma once

class CSystemManager
{
public:
	CSystemManager(void);
	virtual ~CSystemManager(void);

private:
	UINT m_uiNextID;

	static CSystemManager* m_pInstance;

	CSystemManager(const CSystemManager&);				// 복사본 생성 방지
	CSystemManager& operator=(const CSystemManager&);		// 대입에 의한 생성 방지

public:
	static CSystemManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CSystemManager;
		}
		return m_pInstance;
	}

	bool Init();
	UINT GetNextID(){return ::InterlockedIncrement((LPLONG)&m_uiNextID);}

};

#define GetSystemManager() (CSystemManager::GetInstance())
