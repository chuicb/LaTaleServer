// 경매타입 관리
#pragma once

#include "ItemStruct.h"
extern int g_iAuctionStatus;
enum AUCTION_STATUS 
{
	AUCTION_CLOSED, // 옥션서버 닫힘
	AUCTION_OPEN,	// 옥션 열림
};
#define AUCTION_PRICE_MAX 999999999999 
#define AUCTION_PRICE_MIN 10  // 등록가/시작가/ 즉구가
#define AUCTION_OUTBID_MIN 1 // 상회입찰 최소가

#define AUCTION_OPENED() (g_iAuctionStatus == AUCTION_OPEN)
#define SET_AUCTION_STATUS(x) (g_iAuctionStatus = x)

#define AUCTION_ITEM(x) (x == AUCTION_TYPE_ITEM_BY_ELY)
#define AUCTION_CASH(x) (x == AUCTION_TYPE_CASH_BY_ELY && AUCTION_TYPE_MILEAGE_BY_ELY)
#define AUCTION_ELY(x) (x == AUCTION_TYPE_ELY_BY_CASH && AUCTION_TYPE_ELY_BY_MILEAGE)
#define AUCTION_ITEM_CATEGORY(x) (x == 8000)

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



