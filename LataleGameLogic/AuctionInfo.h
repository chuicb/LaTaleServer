#pragma once

#include "AuctionTypes.h"
extern int g_iAuctionStatus;

// 경매타입 관리
// AUCTION_TYPE.LDT
typedef struct _AUCTION_INFO
{
	UINT8	iType;			// 거래타입 : AUCTION_TYPE
	bool	HasEnrolFee;	// 등록비 _Auction_Enrol
	ITEMID	iUseItemID;	//_Auction_Useitem
	UINT8   iEnrolFee[PERIOD_EXTREME+1];	//_Auction_Time1_Enrol,_Auction_Time2_Enrol,_Auction_Time3_Enrol : 0~ 100 범위
} AUCTION_INFO, *PAUCTION_INFO;

// 
class CAuctionInfoManager
{

public :
	CAuctionInfoManager();
	~CAuctionInfoManager();

	bool Init();
	bool LoadLDT(TCHAR* pszDescriptor);
	AUCTION_INFO* GetData(UINT8 iType);
	bool SetData(AUCTION_INFO*	 pAuctionInfo);

private:
	AUCTION_INFO	m_aryAuctionType[AUCTION_TYPE_MAX];

public:
	static CAuctionInfoManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CAuctionInfoManager;
		}
		return m_pInstance;
	}

private:
	
	static CAuctionInfoManager* m_pInstance;

	CAuctionInfoManager(const CAuctionInfoManager&);					// 복사본 생성 방지
	CAuctionInfoManager& operator=(const CAuctionInfoManager&);		// 대입에 의한 생성 방지

};

#define GetAuctionInfoManager()	(CAuctionInfoManager::GetInstance())



