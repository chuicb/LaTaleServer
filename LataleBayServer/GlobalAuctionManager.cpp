#include "stdafx.h"
#include "GlobalAuctionManager.h"
#include "../LataleGameServer/Connector2OSP.h"
#include "AuctionMain.h"
#include "DBJobQueueEx.h"
#include "DBJobQueueThread.h"
#include "DBJobMsg.h"

extern CConnector2OSP g_Connector2OSP;

CAuctionManager* CAuctionManager::m_pInstance = NULL;

CAuctionManager::CAuctionManager()
{
	m_iLastFinishTime = GetTickCount();
	
	m_vTempPointerCache.reserve(100);
}

CAuctionManager::~CAuctionManager()
{
	// 카테고리별 옥션 정보 정리
	int i = AUCTION_CATEGORY_ITEM;

	for(;i < MAX_AUCTION_CATEGORY ; ++i)
	{
		SAFE_DELETE(m_pAuctionArchive[i]);
	}

	// 캐릭터별 캐싱데이타 정리
	hmCharAuctionList::iterator pos = m_hmCharAuctionList.begin();
	while(pos != m_hmCharAuctionList.end())
	{
		SAFE_DELETE((*pos).second);
		pos ++;
	}
	m_hmCharAuctionList.clear();	

	// 경매검색용 임시벡터
	m_vTempPointerCache.clear();
}

bool CAuctionManager::Init()
{
	int i = AUCTION_CATEGORY_ITEM;

	for( ;i < AUCTION_CATEGORY_ELY ; ++i)
	{
		CItemAuctionArchive* pAuctionManager = new CItemAuctionArchive;
		if(pAuctionManager)
		{
			m_pAuctionArchive[i] = pAuctionManager;
		}
	}

	for(;i < MAX_AUCTION_CATEGORY ; ++i)
	{
		CPointAuctionArchive* pAuctionManager = new CPointAuctionArchive;
		if(pAuctionManager)
		{
			m_pAuctionArchive[i] = pAuctionManager;
		}
	}

	m_bStarted = false;
	return true;
}

CAuctionArchive* CAuctionManager::GetArchive(short iCategory)
{
	// 카테고리범위검사
	if(iCategory < CATEGORY_UNIT || iCategory >= MAX_AUCTION_CATEGORY*CATEGORY_UNIT) return NULL;

	// 카테고리 = 배열 첨자
	int iPos = iCategory / CATEGORY_UNIT;

	CAuctionArchive* pAuctionArchive = m_pAuctionArchive[iPos];

	return pAuctionArchive;
}

bool CAuctionManager::Add(AUCTION_SS* pstAuction)
{
	CAuctionArchive* pAuctionArchive = GetArchive(pstAuction->iCategory);
	if(pAuctionArchive)
	{
		CAuction *pAuction = new CAuction;
		if(pAuction)
		{
			pAuction->Set(pstAuction);
			pAuctionArchive->Add(pAuction);
		}
	}
	return false;
}

// 블럭해제기능만 하고 싶을때 이용
void CAuctionManager::UnsetBlock(short iCategory, __int64 iAuctionID)
{
	CAuctionArchive* pAuctionArchive = GetArchive(iCategory);
	if(pAuctionArchive)
	{
		pAuctionArchive->UnsetBlock(iAuctionID);
	}
}

// 실패설정
void CAuctionManager::SetFail(short iCategory, __int64 iAuctionID)
{
	CAuctionArchive* pAuctionArchive = GetArchive(iCategory);
	if(pAuctionArchive)
	{
		pAuctionArchive->SetFail(iAuctionID);
	}
}

void CAuctionManager::SendPacketBidList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	for(int i = AUCTION_CATEGORY_ITEM ;i < MAX_AUCTION_CATEGORY ; ++i)
	{
		CAuctionArchive* pAuctionArchive = m_pAuctionArchive[i];
		if(pAuctionArchive)
		{
			pAuctionArchive->SendPacketBidList(pSessionContext, iInstanceID, iCharID);
		}
	}
}

void CAuctionManager::SendPacketSellList(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	for(int i = AUCTION_CATEGORY_ITEM ;i < MAX_AUCTION_CATEGORY ; ++i)
	{
		CAuctionArchive* pAuctionArchive = m_pAuctionArchive[i];
		if(pAuctionArchive)
		{
			pAuctionArchive->SendPacketSellList(pSessionContext, iInstanceID, iCharID);
		}
	}
}


CCharAuction* CAuctionManager::GetCharAuction(CHARID iCharID)
{
	CCharAuction *pCharAuction = NULL;
	hmCharAuctionList::iterator	 pos = m_hmCharAuctionList.find(iCharID);

	if(pos != m_hmCharAuctionList.end())
	{
		pCharAuction = (*pos).second;
	}
	return pCharAuction;
}

CCharAuction* CAuctionManager::NewCharAuction(CHARID iCharID)
{
	CCharAuction *pCharAuction = new CCharAuction;
	if(pCharAuction)
	{
		pCharAuction->m_iCharID = iCharID;
		m_hmCharAuctionList.insert(hmCharAuctionList::value_type(iCharID, pCharAuction));
	}
	return pCharAuction;
}

// 검색소트가 이루어진 상태에서만 가능
GLOBAL_STRING_ID CAuctionManager::GetNext(AUCTION_KEY& stAuctionKey, CHARID iCharID, CPacketComposer& packet)
{
	if(!IsStarted()) return  AUCTION_ERROR_NOT_OPENED;

	CAuctionArchive* pAuctionArchive = GetArchive(stAuctionKey.iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	CCharAuction *pCharAuction = GetCharAuction(iCharID);
	if(!pCharAuction)
	{
		pCharAuction = NewCharAuction(iCharID); 
	
		if(!pCharAuction)  return DEFAULT_ERROR_ID;

		m_vTempPointerCache.clear();
		pAuctionArchive->Search(stAuctionKey, m_vTempPointerCache);
		pCharAuction->m_stAuctionKey = stAuctionKey;
		return DEFAULT_ERROR_ID;
	}

	packet << (GLOBAL_STRING_ID)0;
	if(pCharAuction->m_vSearchCache.empty())
	{
		packet << (int) 0;	
	}
	else
	{
		pAuctionArchive->SendPacketSearchInfo(pCharAuction->m_vSearchCache, packet, stAuctionKey.iStartNumber);
	}

	return 0;
}

// 정렬
GLOBAL_STRING_ID CAuctionManager::Sorting(AUCTION_KEY& stAuctionKey, CHARID iCharID, CPacketComposer& packet)
{
	if(!IsStarted()) return  AUCTION_ERROR_NOT_OPENED;

	CAuctionArchive* pAuctionArchive = GetArchive(stAuctionKey.iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	CCharAuction *pCharAuction = GetCharAuction(iCharID);
	if(!pCharAuction) return DEFAULT_ERROR_ID;

	packet << (GLOBAL_STRING_ID)0;
	if(pCharAuction->m_vSearchCache.empty()) 
	{
		packet << (int)0;
	}
	else 
	{
		m_vTempPointerCache.clear();
		pAuctionArchive->GetPointerCache(pCharAuction->m_vSearchCache, m_vTempPointerCache);
		if(!m_vTempPointerCache.empty())
		{
			switch(stAuctionKey.iSortKey)
			{
				case AUCTION_SORT_QUALITY:		// 품질
					//pAuctionArchive->SortByItemLv(m_vTempPointerCache, SORT_DESC );
					pAuctionArchive->SortByQuality(m_vTempPointerCache, stAuctionKey.IsAsc );
					break ;
				case AUCTION_SORT_ITEM_LV:			// 레벨
					//pAuctionArchive->SortByQuality(m_vTempPointerCache, SORT_DESC );
					pAuctionArchive->SortByItemLv(m_vTempPointerCache, stAuctionKey.IsAsc );
					break ;
				case AUCTION_SORT_ITEM_OPTPOINT:	// 내구도
					//pAuctionArchive->SortByQuality(m_vTempPointerCache, SORT_DESC );
					pAuctionArchive->SortByItemOptPoint(m_vTempPointerCache, stAuctionKey.IsAsc );
					break ;
				case AUCTION_SORT_DURATION:	// 마감시간
					//pAuctionArchive->SortByQuality(m_vTempPointerCache, SORT_DESC );
					pAuctionArchive->SortByRemainTime(m_vTempPointerCache, stAuctionKey.IsAsc );
					break ;
				case AUCTION_SORT_PRICE:			// 입찰가(ely,cash,mile)
					//pAuctionArchive->SortByQuality(m_vTempPointerCache, SORT_DESC );
					pAuctionArchive->SortByBidPrice(m_vTempPointerCache, stAuctionKey.IsAsc );
					break ;
				default:
					SC_ERROR(" CAuctionManager::Sorting %d, %d \n", stAuctionKey.iSortKey, iCharID);
					break ;
			}
			pAuctionArchive->SendPacketSearchInfo(m_vTempPointerCache, packet);
			pCharAuction->SetCache(m_vTempPointerCache);
		}
	}
	return 0;
}

GLOBAL_STRING_ID CAuctionManager::Search(AUCTION_KEY& stAuctionKey, CHARID iCharID, CPacketComposer& packet)
{
	if(!IsStarted()) return  AUCTION_ERROR_NOT_OPENED;

	CAuctionArchive* pAuctionArchive = GetArchive(stAuctionKey.iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	CCharAuction *pCharAuction = GetCharAuction(iCharID);
	if(!pCharAuction)
	{
		pCharAuction = NewCharAuction(iCharID); 
	}

	if(!pCharAuction)  return DEFAULT_ERROR_ID;
	
	m_vTempPointerCache.clear();
	pAuctionArchive->Search(stAuctionKey, m_vTempPointerCache);
	pCharAuction->m_stAuctionKey = stAuctionKey;

	packet << (GLOBAL_STRING_ID)0; // Error = 0
	if(m_vTempPointerCache.empty())
	{
		packet << (int)0;
	}
	else
	{
		pAuctionArchive->SendPacketSearchInfo(m_vTempPointerCache, packet, stAuctionKey.iStartNumber);
		pCharAuction->SetCache(m_vTempPointerCache);
	}
	return 0 ;
}

// 블럭이 아닌 데이타중 종료데이타가져오며 블럭킹
// 
int CAuctionManager::GetFinishAuctionWithBlock(const int iMaxOfAuction, AUCTION_SS stAuction[])
{
	int iNumOfResult = 0;

	for(int i = AUCTION_CATEGORY_ITEM;i < AUCTION_CATEGORY_ELY ; ++i)
	{
		CAuctionArchive* pAuctionArchive = m_pAuctionArchive[i];
		if(pAuctionArchive)
		{
			iNumOfResult += pAuctionArchive->GetFinishAuctionWithBlock(iMaxOfAuction - iNumOfResult, &stAuction[iNumOfResult]);

			if(iNumOfResult == iMaxOfAuction) break;
		}
	}

	if(g_Connector2OSP.IsConnected() && g_Connector2OSP.IsAuthenticated())
	{
		for(int i = AUCTION_CATEGORY_ELY;i < MAX_AUCTION_CATEGORY ; ++i)
		{
			CAuctionArchive* pAuctionArchive = m_pAuctionArchive[i];
			if(pAuctionArchive)
			{
				iNumOfResult += pAuctionArchive->GetFinishAuctionWithBlock(iMaxOfAuction - iNumOfResult, &stAuction[iNumOfResult]);

				if(iNumOfResult == iMaxOfAuction) break;
			}
		}
	}

	return iNumOfResult ;
}

bool CAuctionManager::CheckFinishProc()
{
#if 0
	if(GetTickCount() > m_iLastFinishTime + 60*60*1000)
#else
	if(GetTickCount() > m_iLastFinishTime + 60*1000)
#endif
	{
		m_iLastFinishTime = GetTickCount();
		return true;
	}
	return false;
}

// 1분에 1회
// 1회에 20개씩 처리
void CAuctionManager::ProcessFinish()
{
	if(CheckFinishProc())
	{	
		CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
		if(!pGameDB || !pGameDB->IsConnected()) 
		{
			SC_ERROR("Error : DB Disconnected!!\n");
			return;
		}

		const int iMaxOfResultAuction = 40;
		AUCTION_SS stResultAuction[iMaxOfResultAuction] = {0,};
		
		int iNumOfResultAuction = GetFinishAuctionWithBlock(iMaxOfResultAuction, stResultAuction);

		int iPos = 0;
		bool bResult = false;
		while(iPos < iNumOfResultAuction)
		{
			// 입찰자가 있는경우 : 낙찰
			if(stResultAuction[iPos].stBidder1st.iUserID)
			{
				bResult = CAuctionMain::ProcFinishSell(stResultAuction[iPos]);
			}
			else // 입찰자가 없는경우: 유찰
			{
				bResult = CAuctionMain::ProcFinishCancel(stResultAuction[iPos]);
			}

			if(!bResult)
			{
				// 블럭해제
				UnsetBlock(stResultAuction[iPos].iCategory, stResultAuction[iPos].iAuctionID);
				SC_ERROR("CAuctionManager::ProcessFinish() if(!bResult) \n");
				CAuctionMain::WriteAuctionError(stResultAuction[iPos]);
			}
			iPos ++;
		}
	}
}

// 캐싱데이타 초기화
void CAuctionManager::ClearCache(CHARID iCharID)
{
	CCharAuction *pCharAuction = NULL;
	hmCharAuctionList::iterator	 pos = m_hmCharAuctionList.find(iCharID);

	if(pos != m_hmCharAuctionList.end())
	{
		pCharAuction = (*pos).second;
		SAFE_DELETE(pCharAuction);
		m_hmCharAuctionList.erase(pos);
	}
}