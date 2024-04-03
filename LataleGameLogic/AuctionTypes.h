#pragma once

#include "ItemStruct.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/Localize.h"

//----------------------------------------
enum AUCTION_STATUS 
{
	AUCTION_CLOSED, // 옥션서버 닫힘
	AUCTION_OPEN,	// 옥션 열림
};

#define AUCTION_OUTBID_MIN		1 // 상회입찰 최소가

#define AUCTION_OPENED() (g_iAuctionStatus == AUCTION_OPEN)
#define SET_AUCTION_STATUS(x) (g_iAuctionStatus = x)

#define AUCTION_ITEM(x) (x == AUCTION_TYPE_ITEM_BY_ELY)
#define AUCTION_CASH(x) (x == AUCTION_TYPE_CASH_BY_ELY || x == AUCTION_TYPE_MILEAGE_BY_ELY)
#define AUCTION_CASH_MILE(x) (x == AUCTION_TYPE_MILEAGE_BY_ELY)
#define AUCTION_CASH_OZ(x) (x == AUCTION_TYPE_CASH_BY_ELY )
#define AUCTION_ELY(x) (x == AUCTION_TYPE_ELY_BY_CASH || x == AUCTION_TYPE_ELY_BY_MILEAGE)
#define AUCTION_ELY_OZ(x) (x == AUCTION_TYPE_ELY_BY_CASH)
#define AUCTION_ELY_MILE(x) (x == AUCTION_TYPE_ELY_BY_MILEAGE)

#define GET_ADD_BIDPRICE(start) (start * GetLocalizationManager()->GetFlag(LOCAL_DEFINE_AUCTION_OUTBID)*0.01f + 0.5)
#define GET_NEXT_BIDPRICE(curr, add) ( curr + (add<AUCTION_OUTBID_MIN? AUCTION_OUTBID_MIN:add) )

#define SORT_ASC      1
#define SORT_DESC     (!SORT_ASC)


typedef struct _AUCTION_CHAR
{
	USERID	iUserID;
	TCHAR	szAccountName[MAX_LEN_ID+1]; 	// 계정키

	CHARID  iCharID;			// 캐릭키
	TCHAR	szCharName[LEN_NAME+1];	//캐릭터명

	TCHAR szBillingKey[LEN_BILLING_KEY+1];

}AUCTION_CHAR, *PAUCTION_CHAR;

typedef struct _AUCTION_SS 
{
	__int64 	iAuctionID		;		// 경매키
	UINT8		iType			;		// AUCTION_TYPE (경매타입)
	UINT8		iDuration		;		// AUCTION_DURATION (판매자가 세팅한)
	__int64		iStartPrice		;		// 시작가
	__int64 	iOutBidPrice	;		// 상회입찰가(최초입찰가)  : 입찰시 보여주는값
	__int64 	iBuyOutPrice	;		// 즉구가

	int			iRemainTime		;		// 경매종료시간

	AUCTION_CHAR stSeller		;		// 판매자
	AUCTION_CHAR stBidder1st	;		// 1등입찰자
	__int64 	 iBidPrice1		;		// 1등입찰가
	__int64		 iBidFee		;		// 입찰수수료 : cash 인경우면 값이 채워짐
	AUCTION_CHAR stBidder2nd	;		// 2등입찰자
	__int64 	 iBidPrice2		;		// 2등입찰가

	short	iCategory;

	//-----------------------------------------
	DBPCItem			stUpItem;
	UINT8				iUpItemQuality;
	short				iUpItemLv;
	TCHAR				szUpItemName[MAX_ITEM_NAME+1];

	AUCTION_GOODS_POINT stPoint;
}AUCTION_SS, *PAUCTION_SS;

typedef struct _AUCTION_KEY
{
	int		iStartNumber;
	short	iCategory;
	UINT8	iSortKey;
	UINT8	IsAsc;	// 1: Asc 0:Desc
	TCHAR	szItemName[MAX_ITEM_NAME+1];
	short	iItemLvMin;
	short	iItemLvMax;
	UINT8	iItemQuality;
	int		iMinPoint;
	int		iMaxPoint;
} AUCTION_KEY, *PAUCTION_KEY;

#define GET_AUCTION_LIMITED_TIME(x) (x + (7*24*60*60)) //7일정도 추가기간을 둠


// 경매기본정보(패킷용)
// 경매거래타입별추가데이타
typedef struct _ITEM_AUCTION : public AUCTION_HEADER, public AUCTION_GOODS_ITEM
{
} ITEM_AUCTION, *PITEM_AUCTION;

typedef struct _POINT_AUCTION : public AUCTION_HEADER, public AUCTION_GOODS_POINT
{
} POINT_AUCTION, *PPOINT_AUCTION;

const int MAX_AUCTION_SS			= (2000/sizeof(AUCTION_SS));//((MAX_PACKET_SIZE-1000)/sizeof(AUCTION_SS));
const int MAX_POINT_AUCTION_LIST	= (2000/sizeof(POINT_AUCTION));//((MAX_PACKET_SIZE-1000)/sizeof(POINT_AUCTION));
const int MAX_AUCTION_LIST			= (2000/sizeof(ITEM_AUCTION)); //((MAX_PACKET_SIZE-1000)/sizeof(ITEM_AUCTION)); // ITEM 옥션 

//const int MAX_AUCTION_SS			= ((MAX_PACKET_SIZE-1000)/sizeof(AUCTION_SS));
//const int MAX_POINT_AUCTION_LIST	= ((MAX_PACKET_SIZE-1000)/sizeof(POINT_AUCTION));
//const int MAX_AUCTION_LIST			= ((MAX_PACKET_SIZE-1000)/sizeof(ITEM_AUCTION)); // ITEM 옥션 

// 입찰서버 내부패킷용

typedef struct _AUCTION_BID
{
	INSTANCE_ID		iInstanceID;
	USERID			iUserID;
	__int64			iAuctionID;							// 경매키
	short			iCategory;							// Item.ldt::AuctionCategory or 8000 이상
	__int64			iBidPrice;							// 입찰가
	UINT8			iRefresh;							// 
} AUCTION_BID, *PAUCTION_BID;

typedef struct _AUCTION_FINISH
{
	INSTANCE_ID		iInstanceID;
	USERID			iUserID;
	__int64			iAuctionID;							// 경매키
	short			iCategory;							// Item.ldt::AuctionCategory or 8000 이상

} AUCTION_FINISH, *PAUCTION_FINISH;
