#include "stdafx.h"
#include "Auction.h"

CAuction::CAuction()
{
	Reset();
}

CAuction::~CAuction()
{
	
}

void CAuction::Reset()
{

	m_iAuctionID	= 0;	// 경매키
	m_iCategory		= 0;
	m_iType			= (UINT8)AUCTION_TYPE_NULL;		// AUCTION_TYPE (경매타입)
	m_iDuration		= (UINT8)PERIOD_SHORT;			// AUCTION_DURATION (판매자가 세팅한)
	m_iFinishTime	= 0;			// 현재남은시간

	m_iOutBidPrice	= 0;			// 최초입찰가 혹은 상회입찰가
	m_iBuyOutPrice	= 0;			// 즉구가
	m_iStartPrice	= 0;
	m_iBlock		= 0;
	m_iFailCount	= 0;
	m_iBidPrice1	= 0;		// 현재가

	ZeroMemory(&m_stSeller, sizeof(AUCTION_CHAR));		// 판매자
	ZeroMemory(&m_stBidder1st, sizeof(AUCTION_CHAR));		// 입찰자
	ZeroMemory(&m_stBidder2nd, sizeof(AUCTION_CHAR));		// 입찰취소자

	ZeroMemory(&m_stItem, sizeof(DBPCItem));
	ZeroMemory(&m_stPoint, sizeof(m_stPoint));

	SetLastCheckTime();
}

void CAuction::Set(AUCTION_SS* pstAuction)
{
	m_iAuctionID	= pstAuction->iAuctionID;							// 경매키
	m_iCategory		= pstAuction->iCategory;
	m_iType			= pstAuction->iType;
	m_iDuration		= pstAuction->iDuration;
	m_iFinishTime	= _time64(NULL) + pstAuction->iRemainTime;			// 현재남은시간

	m_iStartPrice   = pstAuction->iStartPrice;
	m_iOutBidPrice	= pstAuction->iOutBidPrice;			// 최초입찰가 혹은 상회입찰가
	m_iBuyOutPrice	= pstAuction->iBuyOutPrice;			// 즉구가
	

	m_iBidPrice1	= pstAuction->iBidPrice1;			// 현재가

	memcpy(&m_stSeller,		&pstAuction->stSeller,	 sizeof(AUCTION_CHAR));		// 판매자
	memcpy(&m_stBidder1st,	&pstAuction->stBidder1st, sizeof(AUCTION_CHAR));		// 입찰자
	memcpy(&m_stBidder2nd,	&pstAuction->stBidder2nd, sizeof(AUCTION_CHAR));		// 입찰취소자

	// 아이템 
	m_stItem		= pstAuction->stUpItem; 
	m_iItemQuality	= pstAuction->iUpItemQuality;
	m_iItemLv		= pstAuction->iUpItemLv;
	strncpy(m_szItemName, pstAuction->szUpItemName,MAX_ITEM_NAME);

	// 돈
	m_stPoint = pstAuction->stPoint;
	
}

void CAuction::SetBidder(AUCTION_CHAR* pstBidder, __int64 iNextBidPrice)
{
	m_iBidPrice1	= m_iOutBidPrice;			// 현재가
	m_iOutBidPrice	= iNextBidPrice;			// 최초입찰가 혹은 상회입찰가

	memcpy(&m_stBidder2nd,	&m_stBidder1st, sizeof(AUCTION_CHAR));		// 입찰취소자
	memcpy(&m_stBidder1st,	pstBidder, sizeof(AUCTION_CHAR));		// 입찰자
}

void CAuction::Get(AUCTION_SS* pAuction)
{
	pAuction->iAuctionID		= m_iAuctionID		;				
	pAuction->iCategory			= m_iCategory		;
	pAuction->iType				= m_iType			;					
	pAuction->iDuration			= m_iDuration		;				
	pAuction->iRemainTime		= GetRemainTime()	;				
	pAuction->iStartPrice		= m_iStartPrice		;
	pAuction->iOutBidPrice		= m_iOutBidPrice	;
	pAuction->iBuyOutPrice		= m_iBuyOutPrice	;
	pAuction->iBidPrice1		= m_iBidPrice1		;

	memcpy(&pAuction->stSeller,	 &m_stSeller,		sizeof(AUCTION_CHAR));		// 판매자
	memcpy(&pAuction->stBidder1st, &m_stBidder1st,	sizeof(AUCTION_CHAR));		// 입찰자
	memcpy(&pAuction->stBidder2nd, &m_stBidder2nd,	sizeof(AUCTION_CHAR));		// 입찰취소자

	pAuction->stUpItem = m_stItem;
	pAuction->stPoint = m_stPoint;
	
	pAuction->iUpItemQuality	= m_iItemQuality;
	pAuction->iUpItemLv		= m_iItemLv		; 
	strncpy(pAuction->szUpItemName, m_szItemName, MAX_ITEM_NAME);

	if(AUCTION_ELY(m_iType))
		SET_AUCTION_FEE(pAuction->iBidPrice1, GetLocalizationManager()->GetFlag(LOCAL_DEFINE_AUCTION_FEE), pAuction->iBidFee);
}

void CAuction::GetHeader(AUCTION_HEADER* pAuction)
{
	pAuction->iAuctionID		= m_iAuctionID;		
	pAuction->iType				= m_iType;					
	pAuction->iDuration			= m_iDuration;				
	pAuction->iSellerID			= m_stSeller.iUserID;				
	strncpy(pAuction->szSeller, m_stSeller.szCharName, LEN_NAME);	
	pAuction->iRemainTime		= GetRemainTime();				

	pAuction->iBidPrice			= m_iOutBidPrice;				
	pAuction->iBuyOutPrice		= m_iBuyOutPrice;			
	pAuction->iCurrPrice		= m_iBidPrice1;				
	pAuction->iCurrUserID		= m_stBidder1st.iUserID;			
	strncpy(pAuction->szBidder, m_stBidder1st.szCharName, LEN_NAME);	
}


void CAuction::Get(ITEM_AUCTION* pItemAuction)
{
	CAuction::GetHeader((AUCTION_HEADER*)pItemAuction);
	
	ITEM_DATA* pItemData = &m_stItem.ItemData;

	pItemAuction->stAuctionItem.iItemID		= pItemData->iItemID;			// 아이템 아이디
	pItemAuction->stAuctionItem.iStackCount	= pItemData->iStackCount;		// 아이템 갯수
	pItemAuction->stAuctionItem.iLifeTime	= pItemData->iLifeTime;
	pItemAuction->stAuctionItem.iRare		= pItemData->iRare;				// 레어도
	pItemAuction->stAuctionItem.iItemNo		= pItemData->iItemNo;
	pItemAuction->stAuctionItem.iBackPrice	= pItemData->iBackPrice;	
	pItemAuction->stAuctionItem.iOptPoint	= pItemData->iOptPoint;
	pItemAuction->stAuctionItem.iItemExp	= pItemData->iItemExp;
	pItemAuction->stAuctionItem.iItemSP		= pItemData->iItemSP;

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		pItemAuction->stAuctionItem.Opt[i] = pItemData->Opt[i];	// 옵션
	}
}

void CAuction::Get(POINT_AUCTION* pPointAuction)
{
	CAuction::GetHeader((AUCTION_HEADER*)pPointAuction);
	pPointAuction->SellPoint = m_stPoint.SellPoint; // Ely, Cash, Mileage
	pPointAuction->FeePoint = m_stPoint.FeePoint; // Ely, Cash, Mileage
}

bool CAuction::CheckItemSearch(AUCTION_KEY& stAuctionKey)
{
	if(stAuctionKey.iCategory%CATEGORY_UNIT==0 || stAuctionKey.iCategory == m_iCategory)
	{		
		// lv,name
		if(m_iItemLv >= stAuctionKey.iItemLvMin && m_iItemLv <= stAuctionKey.iItemLvMax && (stAuctionKey.iItemQuality == 0 || m_iItemQuality == stAuctionKey.iItemQuality) )
		{
			if(stAuctionKey.szItemName[0] == '\0' ||( _strnicmp( m_szItemName,stAuctionKey.szItemName, strlen(stAuctionKey.szItemName)) == 0) ) // 아이템 이름 검색이 없거나 있으면 같은경우
				return true;
		}
	}
	return false;
}

bool CAuction::CheckPointSearch(AUCTION_KEY& stAuctionKey)
{
	if(m_stPoint.SellPoint >= stAuctionKey.iMinPoint )
	{
		if( !stAuctionKey.iMaxPoint || m_stPoint.SellPoint <= stAuctionKey.iMaxPoint)
			return true;
	}
	return false;

}

bool CAuction::Expired()
{
	if(m_iFinishTime < _time64(NULL))
	{
		return true;
	}
	return false;
}

void CAuction::SetLastCheckTime()
{
	m_iLastCheckTime = GetTickCount();
}

bool CAuction::IsCheckingTime()
{
	UINT iOffSet = 0;
	if(IsFailed()) iOffSet = 1*60*60*1000; // 1시간 이후

	if(GetTickCount() - m_iLastCheckTime > iOffSet) 
	{
		SetLastCheckTime();
		return true;
	}
	return false;
}
