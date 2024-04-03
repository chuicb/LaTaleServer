#pragma once 

#include "CashShopInfo.h"
#include <hash_map>

class CCashShopInfo;

class CCashShopInfoManager
{
public:
	CCashShopInfoManager();
	~CCashShopInfoManager();

	bool Init();
	bool SetData(CCashShopInfo& tCashShopInfo);
	bool SetMinorData(CASHSHOP_INFO& tCashShopInfo);
	void ClearMinorData();
	void Clear();
	CCashShopInfo *GetPackageInfo(int iPackageID);

	bool LoadLDT(TCHAR* pszDescriptor, bool bSleep = false);
	bool LoadMinorLDT(TCHAR* pszDescriptor, bool bSleep = false);
	bool LoadHotLDT(TCHAR* pszDescriptor, bool bSleep = false);

	void SetStatus(UINT8 iStatus) { m_iStatus = iStatus;}
	UINT8 GetStatus() { return m_iStatus; }

	//20080415 mijin 추천상품 리로딩 추가
	void SetHotStatus(UINT8 iHotStatus) { m_iHotStatus = iHotStatus;}
	UINT8 GetHotStatus() { return m_iHotStatus; }

	void ClearHotData();
	void SetHotData(CASHSHOP_HOT_INFO& tCashShopHotInfo);

public:
	static CCashShopInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CCashShopInfoManager;
		}
		return m_pInstance;
	}

	typedef hash_map<int, CASHSHOP_INFO* > hmCashShopMinorList;
	hmCashShopMinorList m_hmCashShopMinorList;

	typedef map<int, CASHSHOP_HOT_INFO*> mCashShopHotList;
	mCashShopHotList m_mCashShopHotList;

private:
	typedef hash_map<int, CCashShopInfo* > hmCashShopList;
	hmCashShopList m_hmCashShopList;

	UINT8			m_iStatus;			// 0: 대기 1: 정상 (리로딩중 : 0)

	//20080415 mijin 추천상품 리로딩 추가
	UINT8			m_iHotStatus;		// 0: 추천상품 리로딩중 1:추천상품 리로딩 아님

private:
	
	static CCashShopInfoManager* m_pInstance;

	CCashShopInfoManager(const CCashShopInfoManager&);					// 복사본 생성 방지
	CCashShopInfoManager& operator=(const CCashShopInfoManager&);		// 대입에 의한 생성 방지

};

#define GetCashShopInfoManager()	(CCashShopInfoManager::GetInstance())
