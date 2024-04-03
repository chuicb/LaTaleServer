#include "Stdafx.h"
#include "Auction.h"
#include "AuctionManager.h"
#include "SessionContext.h"
#include "IOCPThread2.h"

//////////////////////////////////////////////////////////////////////////
// Generic Sort Algorithm

//struct _AuctionSortByDefault_A : binary_function<CAuction*, CAuction*, bool> {
//	bool operator() (CAuction* lv, CAuction* rv) const
//	{
//		if(lv->m_stItem.m_iItemQuality < rv->m_stItem.m_iItemQuality ||) return false;
//		if(lv->m_stItem.ItemData.iOptPoint < rv->m_stItem.ItemData.iOptPoint ) return true;
//		if(lv->m_stItem.ItemData.iOptPoint < rv->m_stItem.ItemData.iOptPoint )
//		if(lv->m_stItem.ItemData.iOptPoint < rv->m_stItem.ItemData.iOptPoint )
//		if(lv->m_stItem.ItemData.iOptPoint < rv->m_stItem.ItemData.iOptPoint )
//			return true;
//		return false;
//	}
//} AuctionSortByDefault_A;
//
//struct AuctionSortByDefault_D : binary_function<CAuction*, CAuction*, bool> {
//	bool operator() (CAuction* lv, CAuction* rv) const
//	{
//		if(lv->m_stItem.ItemData.iOptPoint > rv->m_stItem.ItemData.iOptPoint)
//			return true;
//		return false;
//	}
//} AuctionSortByDefault_D;

// 내구도
struct _AuctionSortByOptPoint_A : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_stItem.ItemData.iOptPoint < rv->m_stItem.ItemData.iOptPoint )
			return true;
		return false;
	}
} AuctionSortByOptPoint_A;

struct _AuctionSortByOptPoint_D : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_stItem.ItemData.iOptPoint > rv->m_stItem.ItemData.iOptPoint)
			return true;
		return false;
	}
} AuctionSortByOptPoint_D;

// 올린포인트
struct _AuctionSortByPoint_A : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_stPoint.SellPoint < rv->m_stPoint.SellPoint)
			return true;
		return false;
	}
} AuctionSortByPoint_A;

struct _AuctionSortByPoint_D : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_stPoint.SellPoint > rv->m_stPoint.SellPoint)
			return true;
		return false;
	}
} AuctionSortByPoint_D;
// 품질
struct _AuctionSortByQual_A : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_iItemQuality < rv->m_iItemQuality)
			return true;
		return false;
	}
} AuctionSortByQual_A;
struct _AuctionSortByQual_D : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_iItemQuality > rv->m_iItemQuality)
			return true;
		return false;
	}
} AuctionSortByQual_D;

// 레벨
struct _AuctionSortByLevel_A : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_iItemLv < rv->m_iItemLv)
			return true;
		return false;
	}
} AuctionSortByLevel_A;
struct _AuctionSortByLevel_D : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_iItemLv > rv->m_iItemLv)
			return true;
		return false;
	}
} AuctionSortByLevel_D;

//-----------------------------------------------------------------------------
// 공통
//-----------------------------------------------------------------------------
// 마감 시간
struct _AuctionSortByFinish_A : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->GetRemainTime() < rv->GetRemainTime())
			return true;
		return false;
	}
} AuctionSortByFinish_A;
struct _AuctionSortByFinish_D : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->GetRemainTime() > rv->GetRemainTime())
			return true;
		return false;
	}
} AuctionSortByFinish_D;

// 입찰 가격
struct _AuctionSortByPrice_A : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_iBidPrice1 < rv->m_iBidPrice1)
			return true;
		return false;
	}
} AuctionSortByPrice_A;
struct _AuctionSortByPrice_D : binary_function<CAuction*, CAuction*, bool> {
	bool operator() (CAuction* lv, CAuction* rv) const
	{
		if(lv->m_iBidPrice1 > rv->m_iBidPrice1)
			return true;
		return false;
	}
} AuctionSortByPrice_D;

//-----------------------------------------------------------------------------
// CCharAuction
//-----------------------------------------------------------------------------

CCharAuction::CCharAuction()
{
	m_iCharID = 0;
	ZeroMemory(&m_stAuctionKey, sizeof(AUCTION_KEY));

	m_vSearchCache.reserve(500);
}

CCharAuction::~CCharAuction()
{
	m_vSearchCache.clear();
}

// 소트된데이타의 아이디를 동기화
void CCharAuction::SetCache(vAuctionPointerSearchCache& vSearchPointerCache)
{
	m_vSearchCache.clear();
	vAuctionPointerSearchCache::iterator pos = vSearchPointerCache.begin();
	while(pos != vSearchPointerCache.end())
	{
		m_vSearchCache.push_back(((CAuction*)(*pos))->m_iAuctionID);
		pos ++;
	}
}

//-----------------------------------------------------------------------------
// CAuctionArchive
//-----------------------------------------------------------------------------
CAuctionArchive::CAuctionArchive()
{
	m_hmAuctionList.clear();
}

CAuctionArchive::~CAuctionArchive()
{
	hmAuctionList::iterator pos = m_hmAuctionList.begin();

	while(pos != m_hmAuctionList.end())
	{
		SAFE_DELETE((*pos).second);
		pos++;
	}
	m_hmAuctionList.clear();
}

bool CAuctionArchive::Add(CAuction* pAuction)
{

	hmAuctionList::iterator pos = m_hmAuctionList.find(pAuction->m_iAuctionID);

	if(pos != m_hmAuctionList.end())
	{
		return false;
	}

	m_hmAuctionList.insert(hmAuctionList::value_type(pAuction->m_iAuctionID, pAuction));

	// 종료시간 관리
	m_hmAuctionFinishTimer.insert(mmapAuctionTimer::value_type(pAuction->m_iFinishTime, pAuction->m_iAuctionID));

	// 등록자별 관리
	m_hmCharAuction.insert(mmapCharAuction::value_type(pAuction->m_stSeller.iCharID, pAuction->m_iAuctionID));;

	// 입찰자별 관리
	// 입찰은 2순위까지 관리
	m_hmAuctionBid.insert(mmapCharAuction::value_type(pAuction->m_stBidder1st.iCharID, pAuction->m_iAuctionID));
	m_hmAuctionBid.insert(mmapCharAuction::value_type(pAuction->m_stBidder2nd.iCharID, pAuction->m_iAuctionID));

	return true;
}

bool CAuctionArchive::Del(__int64 iAuctionID)
{
	hmAuctionList::iterator pos = m_hmAuctionList.find(iAuctionID);
	if(pos == m_hmAuctionList.end()) return false;

	CAuction* pAuction = (*pos).second;

	// 종료시간 관리
	__time64_t iFinishTime = pAuction->m_iFinishTime;
	mmapAuctionTimer::iterator pos2 = m_hmAuctionFinishTimer.find(iFinishTime);
	while(pos2 != m_hmAuctionFinishTimer.end() && iFinishTime <= (*pos2).first)
	{
		if( pAuction->m_iAuctionID == (*pos2).second)
		{
			pos2 = m_hmAuctionFinishTimer.erase(pos2);
			continue;
		}
		pos2 ++;
	}
	

	// 등록자별 관리
	CHARID iCharID = pAuction->m_stSeller.iCharID;
	mmapCharAuction::iterator pos3 = m_hmCharAuction.find(iCharID);
	while(pos3 != m_hmCharAuction.end() && iCharID <= (*pos3).first)
	{
		if( pAuction->m_iAuctionID == (*pos3).second)
		{
			pos3 = m_hmCharAuction.erase(pos3);
			continue;
		}
		pos3 ++;
	}

	// 입찰자별 관리
	iCharID = pAuction->m_stBidder1st.iCharID;
	mmapCharAuction::iterator pos4 = m_hmAuctionBid.find(iCharID);
	while(pos4 != m_hmAuctionBid.end() && iCharID <= (*pos4).first)
	{
		if( pAuction->m_iAuctionID == (*pos4).second)
		{
			pos4 = m_hmAuctionBid.erase(pos4);
			break;
		}
		pos4 ++;
	}	

	// 입찰은 2순위까지 관리
	iCharID = pAuction->m_stBidder2nd.iCharID;
	pos4 = m_hmAuctionBid.find(iCharID);
	while(pos4 != m_hmAuctionBid.end() && iCharID <= (*pos4).first)
	{
		if( pAuction->m_iAuctionID == (*pos4).second)
		{
			pos4 = m_hmAuctionBid.erase(pos4);
			break;
		}
		pos4 ++;
	}	

	// 옥션에서 제거
	SAFE_DELETE(pAuction);
	m_hmAuctionList.erase(pos);
	return true;
}

void CAuctionArchive::GetPointerCache(vAuctionSearchCache& vSearchCache, vAuctionPointerSearchCache& vSearchPointerCache)
{
	vSearchPointerCache.clear();

	vAuctionSearchCache::iterator pos = vSearchCache.begin();
	while(pos != vSearchCache.end())
	{
		CAuction* pAuction = Get((*pos));
		if(pAuction)
		{
			vSearchPointerCache.push_back(pAuction);		
		}
		else
		{
			pos = vSearchCache.erase(pos);
			continue;
		}
		pos++;
	}
}

CAuction* CAuctionArchive::Get(__int64 iAuctionID)
{
	hmAuctionList::iterator pos = m_hmAuctionList.find(iAuctionID);

	if(pos != m_hmAuctionList.end())
	{
		return (*pos).second;
	}
	return NULL;
}
// 입찰자별 옥션 관리
// 현재입찰자 : 추가
// 이전입찰자 : 유지
// 전전입찰자 : 제거
bool CAuctionArchive::Bid(AUCTION_SS* pstAuction)
{
	CAuction *pAuction = Get(pstAuction->iAuctionID) ;
	if(pAuction)
	{
		// 3. 전전입찰자 : 제거
		CHARID iCharID = pAuction->m_stBidder2nd.iCharID;
		if(iCharID)
		{
			mmapCharAuction::iterator pos4 = m_hmAuctionBid.find(iCharID);
			while(pos4 != m_hmAuctionBid.end() && iCharID == (*pos4).first)
			{
				if( pAuction->m_iAuctionID == (*pos4).second)
				{
					pos4 = m_hmAuctionBid.erase(pos4);
					break;
				}
				pos4 ++;
			}
		}

		// 데이타 세팅
		pAuction->SetBidder(&pstAuction->stBidder1st, pstAuction->iOutBidPrice);

		// 1. 현재입찰자 : 추가
		m_hmAuctionBid.insert(mmapCharAuction::value_type(pAuction->m_stBidder1st.iCharID, pAuction->m_iAuctionID));
	
		// 블럭세팅 해제
		pAuction->UnsetBlock();

		return true;
	}
	return false;
}

// 종료데이타가져오기 & 블럭
int CAuctionArchive::GetFinishAuctionWithBlock(int iMaxOfAuction, AUCTION_SS stAuction[])
{
	int iNumOfResult = 0;
	mmapAuctionTimer::iterator pos = m_hmAuctionFinishTimer.begin();

	__time64_t tmCurrTime = _time64(NULL); 
	while(pos != m_hmAuctionFinishTimer.end() &&  (*pos).first < tmCurrTime &&  iNumOfResult < iMaxOfAuction)
	{
		CAuction* pAuction = Get((*pos).second);
		if(pAuction && !pAuction->IsBlock() && !pAuction->IsFailed() && pAuction->IsCheckingTime())
		{
			pAuction->Get(&stAuction[iNumOfResult]);
			iNumOfResult++;
			pAuction->SetBlock();
		}
		pos++;
	}
 	return iNumOfResult;
}

// 블럭기능만 하고 싶을때 이용
void CAuctionArchive::UnsetBlock(__int64 iAuctionID)
{
	CAuction *pAuction = Get(iAuctionID) ;
	if(pAuction)
	{
		// 블럭세팅 해제
		pAuction->UnsetBlock();
	}
}

// 실패
void CAuctionArchive::SetFail(__int64 iAuctionID)
{
	CAuction *pAuction = Get(iAuctionID) ;
	if(pAuction)
	{
		// 블럭세팅 해제
		pAuction->SetFail();
	}
}

void CAuctionArchive::SortByBidPrice(vAuctionPointerSearchCache& vSearchCache, int iAscend )
{
	if(iAscend)
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByPrice_A) ;
	else
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByPrice_D) ;
}
void CAuctionArchive::SortByRemainTime(vAuctionPointerSearchCache& vSearchCache, int iAscend )
{
	if(iAscend)
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByFinish_A) ;
	else
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByFinish_D) ;

}

////-----------------------------------------------------------------------------
//
//
CItemAuctionArchive::CItemAuctionArchive()
{
	CAuctionArchive::CAuctionArchive();
}

CItemAuctionArchive::~CItemAuctionArchive()
{
	CAuctionArchive::~CAuctionArchive();
}

bool CItemAuctionArchive::Add(CAuction* pAuction)
{
	if(CAuctionArchive::Add(pAuction)) // 성공
	{
		// 인덱스관리
			
	
	
	}
	else
	{
	
		// error 
	
	}
	return true;
}

void CItemAuctionArchive::SortByQuality(vAuctionPointerSearchCache& vSearchCache, int iAscend )
{
	if(iAscend)
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByQual_A) ;
	else
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByQual_D) ;
}

void CItemAuctionArchive::SortByItemLv(vAuctionPointerSearchCache& vSearchCache, int iAscend )
{
	if(iAscend)
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByLevel_A) ;
	else
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByLevel_D) ;
}

void CItemAuctionArchive::SortByItemOptPoint(vAuctionPointerSearchCache& vSearchCache, int iAscend )
{
	if(iAscend)
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByOptPoint_A) ;
	else
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByOptPoint_D) ;
}

void CItemAuctionArchive::SendPacketSearchInfo(vAuctionSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber /*= 0*/ )
{
	ITEM_AUCTION stAuction[MAX_AUCTION_LIST];
	ZeroMemory(stAuction, sizeof(ITEM_AUCTION)*MAX_AUCTION_LIST);

	int iNumOfTotalCount	= vSearchCache.size();
	if(iStartNumber >= iNumOfTotalCount )
	{
		int iLastNumber = iNumOfTotalCount-1;

		if(iLastNumber >= MAX_AUCTION_LIST)
			iStartNumber = iLastNumber - MAX_AUCTION_LIST;
		else
			iStartNumber = 0;
	}

	UINT8 iNumOfAuction = 0;

	vAuctionSearchCache::iterator pos = vSearchCache.begin() + iStartNumber;
	while(pos != vSearchCache.end() && iNumOfAuction < MAX_AUCTION_LIST )
	{
		CAuction* pAuction = Get(*pos);
		if(pAuction)
		{
			pAuction->Get(&stAuction[iNumOfAuction]);
			iNumOfAuction++;
		}
		else
		{
			iNumOfTotalCount --;
			pos = vSearchCache.erase(pos);
			continue;
		}
		pos ++;
	}

	packet << iNumOfTotalCount;
	packet << iStartNumber;
	packet << (UINT8) 1;
	packet << iNumOfAuction;
	packet.PushBack(stAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
}
void CItemAuctionArchive::SendPacketSearchInfo(vAuctionPointerSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber /*= 0*/ )
{
	ITEM_AUCTION stAuction[MAX_AUCTION_LIST];
	ZeroMemory(stAuction, sizeof(ITEM_AUCTION)*MAX_AUCTION_LIST);

	int iNumOfTotalCount	= vSearchCache.size();
	if(iStartNumber >= iNumOfTotalCount )
	{
		int iLastNumber = iNumOfTotalCount-1;

		if(iLastNumber >= MAX_AUCTION_LIST)
			iStartNumber = iLastNumber - MAX_AUCTION_LIST;
		else
			iStartNumber = 0;
	}

	UINT8 iNumOfAuction = 0;

	vAuctionPointerSearchCache::iterator pos = vSearchCache.begin() + iStartNumber;
	while(pos != vSearchCache.end() && iNumOfAuction < MAX_AUCTION_LIST )
	{
		CAuction* pAuction = *pos;
		if(pAuction)
		{
			pAuction->Get(&stAuction[iNumOfAuction]);
			iNumOfAuction++;
		}
		else
		{
			iNumOfTotalCount --;
			pos = vSearchCache.erase(pos);
			continue;
		}
		pos ++;
	}

	packet << iNumOfTotalCount;
	packet << iStartNumber;
	packet << (UINT8) 1;
	packet << iNumOfAuction;
	packet.PushBack(stAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
}


// 검색캐쉬에 넣기
// 	TCHAR	szItemName[MAX_ITEM_NAME+1];
//short	iItemLvMin;
//short	iItemLvMax;
//UINT8	iItemQuality;
void CItemAuctionArchive::Search(AUCTION_KEY& stAuctionKey, vAuctionSearchCache& vSearchCache ) 
{
	vSearchCache.clear();
	if(IsFullScan(stAuctionKey))
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			vSearchCache.push_back((*pos).first);
			pos ++;
		}
	}
	else
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			CAuction* pAuction = (CAuction*)(*pos).second;
			if(pAuction && pAuction->CheckItemSearch(stAuctionKey))
			{
				vSearchCache.push_back((*pos).first);
			}
			pos ++;
		}
	}
}

void CItemAuctionArchive::Search(AUCTION_KEY& stAuctionKey, vAuctionPointerSearchCache& vSearchPointerCache ) 
{
	vSearchPointerCache.clear();

	if(IsFullScan(stAuctionKey))
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			vSearchPointerCache.push_back((*pos).second);
			pos ++;
		}
	}
	else
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			CAuction* pAuction = (CAuction*)(*pos).second;
			if(pAuction && pAuction->CheckItemSearch(stAuctionKey))
			{
				vSearchPointerCache.push_back((*pos).second);
			}
			pos ++;
		}
	}

	// sorting
	//SortByItemOptPoint(vSearchPointerCache, SORT_DESC);
	SortByBidPrice(vSearchPointerCache, SORT_ASC);
	SortByItemLv(vSearchPointerCache, SORT_DESC);
	SortByQuality(vSearchPointerCache, SORT_DESC);
}

// 입찰자의 입찰리스트 데이타 보내기
void CItemAuctionArchive::SendPacketBidList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	UINT8		iNumOfAuction = 0;
	ITEM_AUCTION stItemAuction[MAX_AUCTION_LIST];
	ZeroMemory(stItemAuction, sizeof(ITEM_AUCTION)*MAX_AUCTION_LIST);

	mmapCharAuction::iterator pos4 = m_hmAuctionBid.find(iCharID);
	while( pos4 != m_hmAuctionBid.end() && iCharID == (*pos4).first )
	{
		CAuction* pAuction = Get((*pos4).second);		
		if(pAuction)
		{
			pAuction->Get(&stItemAuction[iNumOfAuction]);
			++ iNumOfAuction;
	
			if(iNumOfAuction == MAX_AUCTION_LIST)
			{
				CPacketComposer packet(AUCTION_BG_BIDLIST);
				packet << iInstanceID;
				packet << (UINT8) 1;
				packet << iNumOfAuction ;
				packet.PushBack(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
				SENDPACKET_PLAINTEXT(packet);

				ZeroMemory(stItemAuction, sizeof(ITEM_AUCTION)*MAX_AUCTION_LIST);
				iNumOfAuction = 0;
			}
		}
		pos4 ++;
	}
	
		// packet 
	if(iNumOfAuction > 0)
	{
		CPacketComposer packet(AUCTION_BG_BIDLIST);
		packet << iInstanceID;
		packet << (UINT8) 1;
		packet << iNumOfAuction ;
		packet.PushBack(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
		SENDPACKET_PLAINTEXT(packet);
	}
}

void CItemAuctionArchive::SendPacketSellList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	UINT8		iNumOfAuction = 0;
	ITEM_AUCTION stItemAuction[MAX_AUCTION_LIST];
	ZeroMemory(stItemAuction, sizeof(ITEM_AUCTION)*MAX_AUCTION_LIST);

	mmapCharAuction::iterator pos4 = m_hmCharAuction.find(iCharID);
	while( pos4 != m_hmCharAuction.end() && iCharID == (*pos4).first )
	{
		CAuction* pAuction = Get((*pos4).second);		
		if(pAuction)
		{
			pAuction->Get(&stItemAuction[iNumOfAuction]);
			++ iNumOfAuction;
	
			if(iNumOfAuction == MAX_AUCTION_LIST)
			{
				CPacketComposer packet(AUCTION_BG_SELLLIST);
				packet << iInstanceID;
				packet << (UINT8) 1;
				packet << iNumOfAuction ;
				packet.PushBack(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
				SENDPACKET_PLAINTEXT(packet);

				ZeroMemory(stItemAuction, sizeof(ITEM_AUCTION)*MAX_AUCTION_LIST);
				iNumOfAuction = 0;
			}
		}
		pos4 ++;
	}
	
	// packet 
	if(iNumOfAuction > 0)
	{
		CPacketComposer packet(AUCTION_BG_SELLLIST);
		packet << iInstanceID;
		packet << (UINT8) 1;
		packet << iNumOfAuction ;
		packet.PushBack(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
		SENDPACKET_PLAINTEXT(packet);
	}
}
bool CItemAuctionArchive::IsFullScan(AUCTION_KEY& stAuctionKey) 
{
	if(stAuctionKey.iCategory%CATEGORY_UNIT == 0  
		&& stAuctionKey.iItemLvMin == 1 
		&& stAuctionKey.iItemLvMax == 999 
		&& stAuctionKey.iItemQuality == 0 
		&& stAuctionKey.szItemName[0] == '\0') return true;
	return false;
}
////-----------------------------------------------------------------------------
//
//
CPointAuctionArchive::CPointAuctionArchive()
{
	CAuctionArchive::CAuctionArchive();
}

CPointAuctionArchive::~CPointAuctionArchive()
{
	CAuctionArchive::~CAuctionArchive();
}

bool CPointAuctionArchive::Add(CAuction* pAuction)
{
	if(CAuctionArchive::Add(pAuction)) // 성공
	{
		// 인덱스관리
			
	
	
	}
	else
	{
	
		// error 
	
	}
	return true;
}


//
void CPointAuctionArchive::SortByQuality(vAuctionPointerSearchCache& vSearchCache, int iAscend )
{
	if(iAscend)
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByPoint_A) ;
	else
		stable_sort(vSearchCache.begin(), vSearchCache.end(), AuctionSortByPoint_D) ;
}
//
// 검색캐쉬에 넣기
void CPointAuctionArchive::Search(AUCTION_KEY& stAuctionKey, vAuctionSearchCache& vSearchCache) 
{
	vSearchCache.clear();
	if(IsFullScan(stAuctionKey))
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			vSearchCache.push_back((*pos).first);
			pos ++;
		}
	}
	else
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			CAuction* pAuction = (CAuction*)(*pos).second;
			if(pAuction && pAuction->CheckPointSearch(stAuctionKey))
			{
				vSearchCache.push_back((*pos).first);
			}
			pos ++;
		}
	}
}

// 검색캐쉬에 넣기
void CPointAuctionArchive::Search(AUCTION_KEY& stAuctionKey, vAuctionPointerSearchCache& vSearchCache) 
{
	vSearchCache.clear();
	if(IsFullScan(stAuctionKey))
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			vSearchCache.push_back((*pos).second);
			pos ++;
		}
	}
	else
	{
		hmAuctionList::iterator pos = m_hmAuctionList.begin();
		while(pos != m_hmAuctionList.end())
		{
			CAuction* pAuction = (CAuction*)(*pos).second;
			if(pAuction && pAuction->CheckPointSearch(stAuctionKey))
			{
				vSearchCache.push_back((*pos).second);
			}
			pos ++;
		}
	}

	// sorting
	SortByBidPrice(vSearchCache, SORT_ASC);
	SortByQuality(vSearchCache, SORT_ASC);
}

void CPointAuctionArchive::SendPacketSearchInfo(vAuctionSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber /*= 0*/ )
{
	POINT_AUCTION stAuction[MAX_POINT_AUCTION_LIST];
	ZeroMemory(stAuction, sizeof(POINT_AUCTION)*MAX_POINT_AUCTION_LIST);

	int iNumOfTotalCount	= vSearchCache.size();
	if(iStartNumber >= iNumOfTotalCount )
	{
		int iLastNumber = iNumOfTotalCount-1;

		if(iLastNumber >= MAX_POINT_AUCTION_LIST)
			iStartNumber = iLastNumber - MAX_POINT_AUCTION_LIST;
		else
			iStartNumber = 0;
	}

	UINT8 iNumOfAuction = 0;

	vAuctionSearchCache::iterator pos = vSearchCache.begin() + iStartNumber;
	while(pos != vSearchCache.end() && iNumOfAuction < MAX_POINT_AUCTION_LIST )
	{
		CAuction* pAuction = Get(*pos);
		if(pAuction)
		{
			pAuction->Get(&stAuction[iNumOfAuction]);
			iNumOfAuction++;
		}
		else
		{
			iNumOfTotalCount --;
			pos = vSearchCache.erase(pos);
			continue;
		}
		pos ++;
	}

	packet << iNumOfTotalCount;
	packet << iStartNumber;
	packet << (UINT8) 0;
	packet << iNumOfAuction;
	packet.PushBack(stAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
}

void CPointAuctionArchive::SendPacketSearchInfo(vAuctionPointerSearchCache& vSearchCache, CPacketComposer& packet, int iStartNumber /*= 0*/ )
{
	POINT_AUCTION stAuction[MAX_POINT_AUCTION_LIST];
	ZeroMemory(stAuction, sizeof(POINT_AUCTION)*MAX_POINT_AUCTION_LIST);

	int iNumOfTotalCount	= vSearchCache.size();
	if(iStartNumber >= iNumOfTotalCount )
	{
		int iLastNumber = iNumOfTotalCount-1;

		if(iLastNumber >= MAX_POINT_AUCTION_LIST)
			iStartNumber = iLastNumber - MAX_POINT_AUCTION_LIST;
		else
			iStartNumber = 0;
	}

	UINT8 iNumOfAuction = 0;

	vAuctionPointerSearchCache::iterator pos = vSearchCache.begin() + iStartNumber;
	while(pos != vSearchCache.end() && iNumOfAuction < MAX_POINT_AUCTION_LIST )
	{
		CAuction* pAuction = *pos;
		if(pAuction)
		{
			pAuction->Get(&stAuction[iNumOfAuction]);
			iNumOfAuction++;
		}
		else
		{
			iNumOfTotalCount --;
			pos = vSearchCache.erase(pos);
			continue;
		}
		pos ++;
	}

	packet << iNumOfTotalCount;
	packet << iStartNumber;
	packet << (UINT8) 0;
	packet << iNumOfAuction;
	packet.PushBack(stAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
}


// 입찰자의 입찰리스트 데이타 보내기
void CPointAuctionArchive::SendPacketBidList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	UINT8		iNumOfAuction = 0;
	POINT_AUCTION stPointAuction[MAX_POINT_AUCTION_LIST];
	ZeroMemory(stPointAuction, sizeof(POINT_AUCTION)*MAX_POINT_AUCTION_LIST);

	mmapCharAuction::iterator pos4 = m_hmAuctionBid.find(iCharID);
	while( pos4 != m_hmAuctionBid.end() && iCharID == (*pos4).first )
	{
		CAuction* pAuction = Get((*pos4).second);		
		if(pAuction)
		{
			pAuction->Get(&stPointAuction[iNumOfAuction]);
			++ iNumOfAuction;
	
			if(iNumOfAuction == MAX_POINT_AUCTION_LIST)
			{
				CPacketComposer packet(AUCTION_BG_BIDLIST);
				packet << iInstanceID;
				packet << (UINT8) 0;
				packet << iNumOfAuction ;
				packet.PushBack(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
				SENDPACKET_PLAINTEXT(packet);

				ZeroMemory(stPointAuction, sizeof(POINT_AUCTION)*MAX_POINT_AUCTION_LIST);
				iNumOfAuction = 0;
			}
		}
		pos4 ++;
	}
	
		// packet 
	if(iNumOfAuction > 0)
	{
		CPacketComposer packet(AUCTION_BG_BIDLIST);
		packet << iInstanceID;
		packet << (UINT8) 0;
		packet << iNumOfAuction ;
		packet.PushBack(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
		SENDPACKET_PLAINTEXT(packet);
	}
}

void CPointAuctionArchive::SendPacketSellList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	UINT8		iNumOfAuction = 0;
	POINT_AUCTION stPointAuction[MAX_POINT_AUCTION_LIST];
	ZeroMemory(stPointAuction, sizeof(POINT_AUCTION)*MAX_POINT_AUCTION_LIST);

	mmapCharAuction::iterator pos4 = m_hmCharAuction.find(iCharID);
	while( pos4 != m_hmCharAuction.end() && iCharID == (*pos4).first )
	{
		CAuction* pAuction = Get((*pos4).second);		
		if(pAuction)
		{
			pAuction->Get(&stPointAuction[iNumOfAuction]);
			++ iNumOfAuction;
	
			if(iNumOfAuction == MAX_POINT_AUCTION_LIST)
			{
				CPacketComposer packet(AUCTION_BG_SELLLIST);
				packet << iInstanceID;
				packet << (UINT8) 0;
				packet << iNumOfAuction ;
				packet.PushBack(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
				SENDPACKET_PLAINTEXT(packet);

				ZeroMemory(stPointAuction, sizeof(POINT_AUCTION)*MAX_POINT_AUCTION_LIST);
				iNumOfAuction = 0;
			}
		}
		pos4 ++;
	}
	
	// packet 
	if(iNumOfAuction > 0)
	{
		CPacketComposer packet(AUCTION_BG_SELLLIST);
		packet << iInstanceID;
		packet << (UINT8) 0;
		packet << iNumOfAuction ;
		packet.PushBack(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
		SENDPACKET_PLAINTEXT(packet);
	}
}

bool CPointAuctionArchive::IsFullScan(AUCTION_KEY& stAuctionKey) 
{
	if(stAuctionKey.iMinPoint == 0 && stAuctionKey.iMaxPoint == 0) return true;
	return false;
}
