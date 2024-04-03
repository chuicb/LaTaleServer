#pragma  once
#include "ItemInfo.h"
#include "Item.h"

class CGiftInfo
{
public:
	TCHAR	m_strName[50+1];
	int		m_iGiftID ; // 이벤트 아이디
	ITEM	m_GiftItem; // 이벤트 아이템
	int		m_iGiftEly;	// 이벤트 돈

	bool IsValid();

	CGiftInfo();
	~CGiftInfo();
private:

};


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace stdext;

class CGiftManager
{
public:
	typedef hash_map<int, CGiftInfo*> GIFT_INFOS;

	CGiftInfo*	GetGiftInfo(int);
	bool SetGiftInfo(CGiftInfo *pGiftInfo);

	bool Init();
	

	CGiftManager();
	virtual ~CGiftManager();
private:
	GIFT_INFOS m_GiftList;

	//------------------------------------------------------------------------
	//
	//	Singleton 
	//
	//------------------------------------------------------------------------

public:
	static CGiftManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CGiftManager;
		}
		return m_pInstance;
	}

private:
	static CGiftManager* m_pInstance;

	CGiftManager(const CGiftManager&);					// 복사본 생성 방지
	CGiftManager& operator=(const CGiftManager&);		// 대입에 의한 생성 방지

};

#define GetGiftInfoManager()	(CGiftManager::GetInstance())