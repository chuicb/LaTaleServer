#pragma once

enum LOCAL_DEFINE
{
	LOCAL_DEFINE_NULL,
	LOCAL_DEFINE_NATION,
	LOCAL_DEFINE_PROLOG,
	LOCAL_DEFINE_CASHSHOP,
	LOCAL_DEFINE_BEAUTYSHOP,
	LOCAL_DEFINE_PET,
	LOCAL_DEFINE_WAYPOINT,
	LOCAL_DEFINE_SITE = 10,
	LOCAL_DEFINE_MILEAGE_RATIO = 11,
	LOCAL_DEFINE_MILEAGE_UNIT = 14,
	LOCAL_DEFINE_CASHSHOP_UNIT = 17,
	LOCAL_DEFINE_LOTTERY_DISABLE = 19,
	LOCAL_DEFINE_AUCTION_OUTBID	=			27,//	5 	상회입찰금액(%)
	LOCAL_DEFINE_AUCTION_SHORT	=			28,//	21600 	경매시간(단기)
	LOCAL_DEFINE_AUCTION_LONG	=			29,//	43200 	경매시간(중기)
	LOCAL_DEFINE_AUCTION_EXTREME=			30,//	86400 	경매시간(최장기)
	LOCAL_DEFINE_AUCTION_FEE	=			31,// 	1 	경매수수료(%)
#ifdef __USE_TRADE_CASH
	LOCAL_DEFINE_TRADE_CASH_UNIT = 34,	//20080311 mijin 캐쉬거래 단위
	LOCAL_DEFINE_TRADE_MILE_UNIT = 35,	//20080311 mijin 캐쉬마일리지 단위
	LOCAL_DEFINE_TRADE_CASH_COMM = 36,	//20080311 mijin 캐쉬거래 수수료 퍼센트
	LOCAL_DEFINE_TRADE_MILE_COMM = 37,	//20080311 mijin 마일리지거래 수수료 퍼센트
#endif
	LOCAL_DEFINE_MAX,
};

class CLocalizationManager
{
private:
	int	m_iLocal[LOCAL_DEFINE_MAX];

public:
	CLocalizationManager(void);
	virtual ~CLocalizationManager(void);

public:
	void Clear();
	bool Init();
	bool LoadLocalizeLDT(TCHAR* pszDescriptor);
	int	 GetFlag(LOCAL_DEFINE eLocalDefine) { return m_iLocal[eLocalDefine];}

private:
	static CLocalizationManager*	m_pInstance;

public:
	static CLocalizationManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance) m_pInstance = new CLocalizationManager;
		}
		return m_pInstance;
	}
};

#define GetLocalizationManager()	(CLocalizationManager::GetInstance())