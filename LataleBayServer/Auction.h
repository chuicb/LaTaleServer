#pragma once

#include "../LataleGameLogic/AuctionTypes.h"


// 옥션정보
class CAuction 
{
public :

	CAuction();
	~CAuction();

	void	Reset();
	bool	IsBlock()			{ return (m_iBlock>0)? true:false;}
	bool	IsFailed()			{ return (m_iFailCount>3)? true:false;} // 3회 시도
	void	SetFail()			{ m_iFailCount++;}
	void	UnsetBlock()		{ m_iBlock--;}
	void	SetBlock()			{ m_iBlock++;}
	int		GetRemainTime()		{ __time64_t tRemain = m_iFinishTime - _time64(NULL); if(tRemain<0) tRemain = 0; return tRemain;}

	void	Set(AUCTION_SS* pszAuction);
	void	SetBidder(AUCTION_CHAR* pstBidder, __int64 iNextBidPrice);
	void	GetHeader(AUCTION_HEADER* pAuction); // ITEM_AUCTION;
	void	Get(AUCTION_SS* pszAuction);
	void	Get(ITEM_AUCTION* pItemAuction);
	void	Get(POINT_AUCTION* pPointAuction);
	bool	CheckItemSearch(AUCTION_KEY& stAuctionKey);
	bool	CheckPointSearch(AUCTION_KEY& stAuctionKey);
	bool	Expired();
	void	SetLastCheckTime();
	bool	IsCheckingTime();

public:
	__int64 	m_iAuctionID		;		// 경매키
	UINT8		m_iType				;		// AUCTION_TYPE (경매타입)
	UINT8		m_iDuration			;		// AUCTION_DURATION (판매자가 세팅한)
	__int64		m_iStartPrice		;		// 시작가
	__int64 	m_iOutBidPrice		;		// 상회입찰가(최초입찰가)  : 입찰시 보여주는값
	__int64 	m_iBuyOutPrice		;		// 즉구가
	short		m_iCategory			;

	__time64_t	m_iFinishTime		;		// 경매종료시간
	int			m_iBlock			;

	AUCTION_CHAR m_stSeller			;		// 판매자
	AUCTION_CHAR m_stBidder1st		;		// 1등입찰자
	__int64 	 m_iBidPrice1		;		// 1등입찰가
	AUCTION_CHAR m_stBidder2nd		;		// 2등입찰자

	DBPCItem	m_stItem			;
	UINT8		m_iItemQuality		;
	short		m_iItemLv			;
	TCHAR		m_szItemName[MAX_ITEM_NAME+1];

	int			m_iFailCount		;		// 낙찰/유찰 처리시 실패

	// 마지막 체크시간
	UINT m_iLastCheckTime ;
	AUCTION_GOODS_POINT	m_stPoint;
};

//// 아이템경매정보 
//class CItemAuction : public CAuction
//{
//public:
//	CItemAuction();
//	~CItemAuction();
//
//	void Set(AUCTION_SS* pszAuction);
//	void Get(AUCTION_SS* pAuction);
//	void Get(ITEM_AUCTION* pItemAuction);
//	
//
//private:
//	DBPCItem			m_szItem;
//	UINT8				m_iItemQuality;
//	short				m_iItemLv;
//	TCHAR				m_szItemName[MAX_ITEM_NAME+1];
//};


//------------------------------------------------------------------------------------

