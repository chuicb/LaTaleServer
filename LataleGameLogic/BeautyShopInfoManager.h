#pragma once 

#include "BeautyShopInfo.h"
#include <hash_map>

class CBeautyShopInfo;

class CBeautyShopInfoManager
{
public:
	CBeautyShopInfoManager();
	~CBeautyShopInfoManager();

	bool Init();
	bool SetData(CBeautyShopInfo *pBeautyShopInfo);
	CBeautyShopInfo *GetShopInfo(int iPackageID);

public:
	static CBeautyShopInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CBeautyShopInfoManager;
		}
		return m_pInstance;
	}
private:
	typedef hash_map<int, CBeautyShopInfo *> hmBeautyShopList;
	hmBeautyShopList m_hmBeautyShopList;

private:
	static CBeautyShopInfoManager* m_pInstance;

	CBeautyShopInfoManager(const CBeautyShopInfoManager&);					// 복사본 생성 방지
	CBeautyShopInfoManager& operator=(const CBeautyShopInfoManager&);		// 대입에 의한 생성 방지

};

#define GetBeautyShopInfoManager()	(CBeautyShopInfoManager::GetInstance())
