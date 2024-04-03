#pragma once
#include "BaseInfoManager.h"

//0	null
//1	Item
//2	Portal
//3	Effect

enum EVENT_CHECK_TYPE
{
	EVENT_CHECK_NULL,
	EVENT_CHECK_ITEM,
	EVENT_CHECK_PORTAL,
	EVENT_CHECK_EFFECT,
};

#define IS_ITEM_EVENT(x) (x==EVENT_CHECK_ITEM)
#define IS_EFFECT_EVENT(x) (x==EVENT_CHECK_EFFECT)
#define IS_PORTAL_EVENT(x) (x==EVENT_CHECK_PORTAL)

class CEventLogManager
{
public:
	CEventLogManager();
	~CEventLogManager();

public:	
	void Clear();
	bool Init();
	bool LoadEventCheck(TCHAR* pszDescriptor);
	bool CheckDateTime(INT32 iYear, INT32 iMonth, INT32 iDay, INT32 iHour);
	bool CheckDate(int iYear, int iMonth, int iDay);


private:
	static CEventLogManager* m_pInstance;

	CEventLogManager(const CEventLogManager&);					// 복사본 생성 방지
	CEventLogManager& operator=(const CEventLogManager&);			// 대입에 의한 생성 방지

public:
	static CEventLogManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CEventLogManager;
		}
		return m_pInstance;
	}
};

#define GetEventLogManager()	(CEventLogManager::GetInstance())