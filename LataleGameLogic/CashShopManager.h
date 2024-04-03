#pragma once

// 캐쉬샵관련 행위들을 OSP 갔다가 돌아올때까지 관리.
// PC에 Object로 두지 않고 Global로 두는 이유는 해당 PC가 나가서 CPC Object 가 이미 소멸 되기 때문에 해당 로그를 남겨야 하므로 글로벌로 관리한다.

class CCashShopManager
{
public:
	CCashShopManager();
	~CCashShopManager();

public:
	static CCashShopManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCashShopManager;
		}
		return m_pInstance;
	}

private:
	static CCashShopManager* m_pInstance;

	CCashShopManager(const CCashShopManager&);					// 복사본 생성 방지
	CCashShopManager& operator=(const CCashShopManager&);		// 대입에 의한 생성 방지

};

#define GetCashShopManager()	(CCashShopManager::GetInstance())