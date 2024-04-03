#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"
#include "../LataleGameLogic/SystemManager.h"
#include "../LataleGameLogic/CashJobManager.h"

#include "OSPConnectorThread.h"
#include "Connector2OSP.h"
#include "../ospapi/OSPAPI.h"
#include "../ospapi/OSPPacket.h"

#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/Localize.h"

#include "../LataleGameLogic/AuctionInfo.h"
#include "ConnectorGS2BS.h"
#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iOSPCashShopMode;
extern int g_iOSPMode;

extern CConnector2OSP g_Connector2OSP;
extern WORLD_ID g_WorldID;
extern CConnectorGS2BS	g_Connector2BS;
extern CConnectorGS2MS	g_Connector2MS;


////////////////////////////////////////////////////////////////////////////////
//경매
//추후에 수정을 해야함 일단 캐쉬샵에 넣어놈
////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.19 mijin
// Note		: 경매등록, 캐시로 즉시구매, 아이템으로 즉시구매, 경매입찰, 경매낙찰, 경매취소
//
// pszUseAccountID	: 캐쉬 사용자 accountID
// iUseCharID		: 캐쉬 사용자 charID
// pszBuyAccountID	: 캐쉬 구매자 accountID
// iBuyCharID		: 캐쉬 사용자 charID
// iFee				: 캐쉬의 수수료
// szBillingKey		: 경매등록으로 생기는 contextID -> char [32 + 1]
////////////////////////////////////////////////////////////////////////////////

int CPCMain::Proc_AUCTION_CS_CASH(int iSeqID, OSP_TRADE eOSPTrade, TCHAR* pszUseAccountID, char* szBillingKey, int iOz, int iMile, int iFee, int iPeriod,  TCHAR* pszBuyAccountID)
{
	if((iOz > 0 && iMile > 0 ) || (iOz <=0 && iMile <= 0))
		return ErrFatalError;

	TCHAR szReservedFields[1024] = {0,};

	g_Connector2OSP.ReservedFields_Add(szReservedFields,"SID=", g_WorldID);
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":GID=", g_ServerID);

	if(szBillingKey == NULL)
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":BillingKey=", "-");
	else
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":BillingKey=", szBillingKey);

	if(pszBuyAccountID == NULL)
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvID=", "-");
	else
		g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvID=", pszBuyAccountID);

	g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvFee=", iFee);		
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":UIP=", "0.0.0.0");
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":Desc=", "-");
	g_Connector2OSP.ReservedFields_Add(szReservedFields,":ICNT=", 1);

	_tcscat(szReservedFields,":IList=");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 1);


	g_Connector2OSP.ReservedFields_Add(szReservedFields,":RecvICNT=", "1");
	
	_tcscat(szReservedFields,":RecvIList=");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 0);		_tcscat(szReservedFields,";");
	g_Connector2OSP.ReservedFields_Add_ValueOnly(szReservedFields, 1);

	if(!g_Connector2OSP.CMD_G2O_USE_TRADE(iSeqID, eOSPTrade, pszUseAccountID, iOz, iMile, 0, iPeriod, szReservedFields))
	{
		return ErrFailSendOSP;
	}
	return ErrNoError;
}

void CPCMain::MakeAUCTION_HEADER(AUCTION_HEADER* pHeader, const AUCTION_SS* pAuction)
{
	pHeader->iAuctionID			= pAuction->iAuctionID;		
	pHeader->iType				= pAuction->iType;					
	pHeader->iDuration			= pAuction->iDuration;				
	pHeader->iSellerID			= pAuction->stSeller.iUserID;				
	strncpy(pHeader->szSeller, pAuction->stSeller.szCharName, LEN_NAME);	
	pHeader->iRemainTime		= pAuction->iRemainTime;				

	pHeader->iBidPrice			= pAuction->iOutBidPrice;				
	pHeader->iBuyOutPrice		= pAuction->iBuyOutPrice;			
	pHeader->iCurrPrice			= pAuction->iBidPrice1;				
	pHeader->iCurrUserID		= pAuction->stBidder1st.iUserID;			
	strncpy(pHeader->szBidder, pAuction->stBidder1st.szCharName, LEN_NAME);	
}

void CPCMain::MakeAUCTION_GOODS_ITEM(AUCTION_GOODS_ITEM* pGoods, const AUCTION_SS* pAuction)
{
	ConvertItemDataToItem(&pAuction->stUpItem.ItemData, &pGoods->stAuctionItem);
	/** 경매미결 */
}

void CPCMain::MakeAUCTION_GOODS_POINT(AUCTION_GOODS_POINT* pGoods, const AUCTION_SS* pAuction)
{
	*pGoods = pAuction->stPoint;
}

void CPCMain::MakeITEM_AUCTION(ITEM_AUCTION* pstItemAuction, const AUCTION_SS* pAuction)
{
	MakeAUCTION_HEADER(pstItemAuction, pAuction);
	ConvertItemDataToItem(&pAuction->stUpItem.ItemData, &pstItemAuction->stAuctionItem);
}
void CPCMain::MakePOINT_AUCTION(POINT_AUCTION* pstPointAuction, const AUCTION_SS* pAuction)
{
	MakeAUCTION_HEADER(pstPointAuction, pAuction);
	pstPointAuction->SellPoint	= pAuction->stPoint.SellPoint; // Ely, Cash, Mileage
	pstPointAuction->FeePoint	= pAuction->stPoint.FeePoint;  // 수수료
}

// 
GLOBAL_STRING_ID CPCMain::CreateAuction(CPC* pPC, AUCTION_INFO* pAuctionInfo, AUCTION_SS* pAuction, TRASH_ITEM* pConsumeItem, DBPCItem& tConsumeDBItem)
{
	//--------------------------------------------------------------------------
	// 상태체킹
	// 옥션서버 닫힘
	if(!g_Connector2BS.IsConnected() || !AUCTION_OPENED()) return AUCTION_ERROR_NOT_OPENED;
	if(pPC->IsBlock()) return DEFAULT_ERROR_ID;

	//--------------------------------------------------------------------------
	// 옥션정보 체크

	if(pAuction->iDuration > PERIOD_EXTREME) return DEFAULT_ERROR_ID;
	if(pAuction->iStartPrice < AUCTION_PRICE_MIN ) return DEFAULT_ERROR_ID;
	if(pAuction->iBuyOutPrice)
	{
		if(pAuction->iBuyOutPrice < pAuction->iStartPrice ) return DEFAULT_ERROR_ID;
	}

	// life time 의 의미임
	int iDurationNo = LOCAL_DEFINE_AUCTION_SHORT;
	if(pAuction->iDuration == PERIOD_LONG) iDurationNo = LOCAL_DEFINE_AUCTION_LONG;
	if(pAuction->iDuration == PERIOD_EXTREME) iDurationNo = LOCAL_DEFINE_AUCTION_EXTREME;

	pAuction->iRemainTime					= GetLocalizationManager()->GetFlag((LOCAL_DEFINE)iDurationNo);
	
	// 현재가격
	pAuction->iBidPrice1   = pAuction->iStartPrice;

	// 상회입찰가 : 최초시에는 경매시작가로 요청
	pAuction->iOutBidPrice = pAuction->iStartPrice; //GET_NEXT_BIDPRICE(pAuction->iBidPrice1, GET_ADD_BIDPRICE(pAuction->iStartPrice));

	//--------------------------------------------------------------------------
	// 소비아이템 체크
	if(pAuctionInfo->iUseItemID)
	{
		// 아이템 삭제
		ITEM tItem = {0,};
		if(pPC->MakeItem(pConsumeItem->iContainerSlot.ContainerType, pConsumeItem->iContainerSlot.SlotIndex, tItem))
		{
			if(tItem.iItemID != pAuctionInfo->iUseItemID) return DEFAULT_ERROR_ID;
			if(!tItem.iItemNo) return DEFAULT_ERROR_ID;

			CItemInfo* pInfo = GetItemInfoManager()->GetInfo(tItem.iItemID);
			if(!pInfo) return DEFAULT_ERROR_ID;

			if(!pPC->MakeContainerSlotItemForTrash(1, pConsumeItem, &tConsumeDBItem))			return DEFAULT_ERROR_ID;

		}
		else // 서버에 없는데 클라이언트에 있는 경우이므로 패스
		{
			return DEFAULT_ERROR_ID;
			// 로그
		}
	}

	// 판매자 
	pAuction->stSeller.iUserID = pPC->GetUserID();
	strncpy(pAuction->stSeller.szAccountName, pPC->GetLoginID(), MAX_LEN_ID_DB);
	pAuction->stSeller.iCharID = pPC->GetCharID();
	strncpy(pAuction->stSeller.szCharName, pPC->GetName(), LEN_NAME);
	
	return 0;
}

//---------------------------------------------------------------------------------------------------------
//// 등록
GLOBAL_STRING_ID CPCMain::Proc_AUCTION_CS_CREATE(CPC* pPC, AUCTION_SS* pAuction, __int64 iEnrolPrice, TRASH_ITEM* pConsumeItem)
{
	DECLARE_STRUCT(DBPCItem, tConsumeDBItem);

	AUCTION_INFO* pAuctionInfo = GetAuctionInfoManager()->GetData(pAuction->iType);
	if(!pAuctionInfo) return DEFAULT_ERROR_ID;

	GLOBAL_STRING_ID iErrorID = CreateAuction(pPC, pAuctionInfo, pAuction, pConsumeItem, tConsumeDBItem);
	if(iErrorID) return iErrorID;

	if(pAuction->iStartPrice > AUCTION_ELY_MAX  ) return DEFAULT_ERROR_ID;
	if(pAuction->iBuyOutPrice > AUCTION_ELY_MAX ) return DEFAULT_ERROR_ID;

	//--------------------------------------------------------------------------
	//  올릴품목


	CItemInfo* pUpItemInfo = NULL;
	DBPCItem& tUpDBItem = pAuction->stUpItem;
	TRASH_ITEM	tUpTrash = {(CONTAINER_TYPE)pAuction->stUpItem.ContainerInfo.ContainerType, pAuction->stUpItem.ContainerInfo.SlotIndex, 0}; /// 클라이언트 패킷용
	if(!pPC->MakeContainerDBItem((CONTAINER_TYPE)pAuction->stUpItem.ContainerInfo.ContainerType, pAuction->stUpItem.ContainerInfo.SlotIndex, &tUpDBItem))
	{
		// 로그
		return DEFAULT_ERROR_ID;
	}

	// 올릴품목과 제한소모아이템이 같면 에러
	if(tConsumeDBItem.ItemData.iItemID && tConsumeDBItem.ItemData.iItemID == pAuction->stUpItem.ItemData.iItemID) return DEFAULT_ERROR_ID;

	if(!tUpDBItem.ItemData.iItemNo) return DEFAULT_ERROR_ID;

	pUpItemInfo = GetItemInfoManager()->GetInfo(tUpDBItem.ItemData.iItemID);
	if(!pUpItemInfo) return DEFAULT_ERROR_ID;

	// 시간제/ 거래불가 아이템 경매불가(기획의도)
	//if(pUpItemInfo->m_iTimeType || !pUpItemInfo->CheckAvailable(ITEM_AVAILABLE_TRADE)) 
	//{
	//	SC_ERROR("Proc_AUCTION_CS_CREATE TimeType CheckTrade \n");
	//	return DEFAULT_ERROR_ID;
	//}

	// 카테고리/시간제/거래불가 아이템을 경매등록불가 
	if(!pUpItemInfo->CheckAuction()) 
	{
		TCHAR szError[512] = {0,};
		sprintf(szError, "Proc_AUCTION_CS_CREATE ItemID(%d) TimeType(%d) CheckTrade(%d) AuctionCategory(%d) \n", pUpItemInfo->m_iItemID, pUpItemInfo->m_iTimeType, pUpItemInfo->CheckAvailable(ITEM_AVAILABLE_TRADE), pUpItemInfo->m_iAuctionCategory);
		SC_ERROR(szError);
		return 52000022;
	}
	// 이동
	tUpDBItem.ContainerInfo.ContainerType = CONTAINER_AUCTION;
	tUpDBItem.ContainerInfo.SlotIndex = 0;
	
	tUpTrash.iCount	= tUpDBItem.ItemData.iStackCount;

	if(pUpItemInfo->m_iQuality)
		pAuction->iUpItemQuality = pUpItemInfo->m_iQuality;
	else
		pAuction->iUpItemQuality = tUpDBItem.ItemData.iRare;

	pAuction->iUpItemLv		= pUpItemInfo->m_iItemLv;
    strncpy(pAuction->szUpItemName, pUpItemInfo->m_strItemName,MAX_ITEM_NAME);
	pAuction->iCategory		= pUpItemInfo->m_iAuctionCategory;			

	if(pAuctionInfo->HasEnrolFee)
	{
		//__int64 iEnrolFee = GET_AUCTION_ENROLFEE_ITEM (pAuction->iStartPrice, pUpItemInfo->m_iItemLv, pUpItemInfo->m_iQuality, tUpDBItem.ItemData.iOptPoint );
		//SET_AUCTION_ENROLFEE_ITEM(ResultEnrol, StartPrice, StartPriceFactor, GamePrice, GamePriceFactor, ItemLv, StandardFactor ) 
		int iStartPriceFactor = GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STARTPRICE_FACTOR);
		int iStandardFactor = GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STANDARD_FACTOR);
		int iGamePriceFactor = GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_GAMEPRICE_FACTOR);

		__int64 iEnrolFee = GET_AUCTION_ENROLFEE_ITEM(pAuction->iStartPrice, iStartPriceFactor, pUpItemInfo->m_iPrice,iGamePriceFactor, tUpDBItem.ItemData.iStackCount);
		__int64 iStandardPrice = GET_AUCTION_ENROLFEE_ITEM_STANDARD(pUpItemInfo->m_iItemLv, iStandardFactor);
		if(iEnrolFee < iStandardPrice) iEnrolFee = iStandardPrice;
	
		iEnrolFee = GET_AUCTION_ENROLFEE(iEnrolFee, pAuctionInfo->iEnrolFee[pAuction->iDuration]);

		// 클라이언트와 서버의 보증금이 다른지 체크
		if(iEnrolPrice !=  iEnrolFee)
		{
			TCHAR szError[512] = {0,};
			sprintf(szError, "Proc_AUCTION_CS_CREATE iEnrolPrice(%I64d) !=  iEnrolFee(%I64d)\n", iEnrolPrice, iEnrolFee);
			SC_ERROR(szError);
			return DEFAULT_ERROR_ID;
		}
		if(pPC->GetMoney() < iEnrolFee) return DEFAULT_ERROR_ID;
		if(iEnrolFee && !pPC->AddMoney(-iEnrolFee)) return DEFAULT_ERROR_ID;
	}
	
	if(!SendPacket_AUCTION_SD_CREATE(pPC, pAuction, &tConsumeDBItem, pConsumeItem, &tUpTrash)) return DEFAULT_ERROR_ID;

	pPC->SetBlock();

	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_AUCTION_CS_CREATE_ELY(CPC* pPC, AUCTION_SS* pAuction, __int64 iEnrolPrice, TRASH_ITEM* pConsumeItem)
{
	DECLARE_STRUCT(DBPCItem, tConsumeDBItem);
	DECLARE_STRUCT(TRASH_ITEM,tUpTrash);  

	AUCTION_INFO* pAuctionInfo = GetAuctionInfoManager()->GetData(pAuction->iType);
	if(!pAuctionInfo) return DEFAULT_ERROR_ID;

	GLOBAL_STRING_ID iErrorID = CreateAuction(pPC, pAuctionInfo, pAuction, pConsumeItem, tConsumeDBItem);
	if(iErrorID) return iErrorID;

	if(pAuction->iStartPrice > AUCTION_CASH_MAX  ) return DEFAULT_ERROR_ID;
	if(pAuction->iBuyOutPrice > AUCTION_CASH_MAX ) return DEFAULT_ERROR_ID;

	// 등록물품?
	if(pAuction->stPoint.SellPoint < AUCTION_UPPOINT_MIN) return DEFAULT_ERROR_ID;
	if(pAuction->stPoint.SellPoint > AUCTION_ELY_MAX) return DEFAULT_ERROR_ID;

	pAuction->iCategory		= GET_CATEGORY(AUCTION_CATEGORY_ELY);			

	__int64 iEnrolFee  = 0;
	//--------------------------------------------------------------------------
	//  등록비
	if(pAuctionInfo->HasEnrolFee)
	{
		iEnrolFee = GET_AUCTION_ENROLFEE_ELY(pAuction->iStartPrice, pAuction->stPoint.SellPoint);
		iEnrolFee = GET_AUCTION_ENROLFEE(iEnrolFee, pAuctionInfo->iEnrolFee[pAuction->iDuration]);
		if(iEnrolPrice !=  iEnrolFee)
		{
			TCHAR szError[512] = {0,};
			sprintf(szError, "Proc_AUCTION_CS_CREATE iEnrolPrice(%I64d) !=  iEnrolFee(%I64d)\n", iEnrolPrice, iEnrolFee);
			SC_ERROR(szError);
			return DEFAULT_ERROR_ID;
		}
	}

	__int64 iUseMoney = pAuction->stPoint.SellPoint + iEnrolFee;	

	if(pPC->GetMoney() < iUseMoney) return DEFAULT_ERROR_ID;
	if(iUseMoney && !pPC->AddMoney(-iUseMoney)) return DEFAULT_ERROR_ID;

	if(!SendPacket_AUCTION_SD_CREATE(pPC, pAuction, &tConsumeDBItem, pConsumeItem, &tUpTrash)) return DEFAULT_ERROR_ID;

	pPC->SetBlock();

	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_AUCTION_CS_CREATE_CASH(CPC* pPC, AUCTION_SS* pAuction, __int64 iEnrolPrice, TRASH_ITEM* pConsumeItem)
{
	DECLARE_STRUCT(DBPCItem, tConsumeDBItem);
	DECLARE_STRUCT(TRASH_ITEM,tUpTrash);  

	AUCTION_INFO* pAuctionInfo = GetAuctionInfoManager()->GetData(pAuction->iType);
	if(!pAuctionInfo) return DEFAULT_ERROR_ID;

	GLOBAL_STRING_ID iErrorID = CreateAuction(pPC, pAuctionInfo, pAuction, pConsumeItem, tConsumeDBItem);
	if(iErrorID) return iErrorID;

	if(!g_iOSPCashShopMode) return DEFAULT_ERROR_ID;
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_CASHSHOP)) return DEFAULT_ERROR_ID;

	if(pAuction->iStartPrice > AUCTION_ELY_MAX  ) return DEFAULT_ERROR_ID;
	if(pAuction->iBuyOutPrice > AUCTION_ELY_MAX ) return DEFAULT_ERROR_ID;

	// 등록물품?
	if(pAuction->stPoint.SellPoint < AUCTION_UPPOINT_MIN) return DEFAULT_ERROR_ID;
	if(pAuction->stPoint.SellPoint > AUCTION_CASH_MAX) return DEFAULT_ERROR_ID;

	__int64 iEnrolFee  = 0 ;
	int iOz = 0;
	int iMile = 0;
	if(pAuction->iType == AUCTION_TYPE_CASH_BY_ELY)
	{	
		// 카테고리
		pAuction->iCategory		= GET_CATEGORY(AUCTION_CATEGORY_CASH);	
		//	등록 비용 계산식
		iEnrolFee = GET_AUCTION_ENROLFEE_CASH(pAuction->iStartPrice, pAuction->stPoint.SellPoint);
		iOz = pAuction->stPoint.SellPoint;
	}
	else
	{
		// 카테고리
		pAuction->iCategory		= GET_CATEGORY(AUCTION_CATEGORY_MILEAGE);			
		// 등록비
		iEnrolFee = GET_AUCTION_ENROLFEE_MILE(pAuction->iStartPrice, pAuction->stPoint.SellPoint);
		iMile = pAuction->stPoint.SellPoint;
	}

	SET_AUCTION_FEE(pAuction->stPoint.SellPoint, GetLocalizationManager()->GetFlag(LOCAL_DEFINE_AUCTION_FEE), pAuction->stPoint.FeePoint);

	if(pAuctionInfo->HasEnrolFee)
	{
		iEnrolFee = GET_AUCTION_ENROLFEE(iEnrolFee, pAuctionInfo->iEnrolFee[pAuction->iDuration]);
		if(iEnrolPrice !=  iEnrolFee) 
		{
			TCHAR szError[512] = {0,};
			sprintf(szError, "Proc_AUCTION_CS_CREATE iEnrolPrice(%I64d) !=  iEnrolFee(%I64d)\n", iEnrolPrice, iEnrolFee);
			SC_ERROR(szError);
			return DEFAULT_ERROR_ID;
		}
		if(pPC->GetMoney() < iEnrolFee) return DEFAULT_ERROR_ID;
	}

	// 캐쉬잡 등록
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
	pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_REGISTER), pPC->GetLoginID(), pPC->GetCharID());
	*pMsg << iEnrolFee;
	*pMsg << iOz;
	*pMsg << iMile;
	pMsg->PushBack(pAuction,			sizeof(AUCTION_SS));
	pMsg->PushBack(&tConsumeDBItem,		sizeof(DBPCItem));
	pMsg->PushBack(pConsumeItem,		sizeof(TRASH_ITEM));
	pMsg->PushBack(&tUpTrash,		sizeof(TRASH_ITEM));

	if(!GetCashJobManager()->AddCashJob(pMsg))
	{
		GetCashJobManager()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}

	if(ErrNoError != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_REGISTER, pPC->GetLoginID(),  NULL, iOz, iMile, 0, GET_AUCTION_LIMITED_TIME(pAuction->iRemainTime), NULL))
	{
		// 에러인 경우
		CCashJobMsg tCashJob;
		GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
		return DEFAULT_ERROR_ID;
	}

	pPC->SetBlock();
	return 0;
}
bool CPCMain::SendPacket_AUCTION_SD_CREATE(CPC* pPC, AUCTION_SS* pAuction, DBPCItem* pConsumeItem,TRASH_ITEM* pTrashItem, TRASH_ITEM* pUpTrashItem)
{
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(AUCTION_SD_CREATE);
	*pMsg << pPC->GetID();
	*pMsg << pPC->GetMoney();
	pMsg->PushBack(pAuction,			sizeof(AUCTION_SS));
	pMsg->PushBack(pConsumeItem,		sizeof(DBPCItem));
	pMsg->PushBack(pTrashItem,			sizeof(TRASH_ITEM));
	pMsg->PushBack(pUpTrashItem,		sizeof(TRASH_ITEM));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}

	return true;
}


//// ITEM 등록
bool CPCMain::Proc_AUCTION_DS_CREATE(CPC* pPC, AUCTION_SS* pAuction, DBPCItem* pConsumeItem, TRASH_ITEM* pTrashItem,  TRASH_ITEM* pUpTrashItem)
{
	CItemInfo *pUseItemInfo = GetItemInfoManager()->GetInfo(pConsumeItem->ItemData.iItemID);
	if(pUseItemInfo) 
	{
		// 소모아이템제거
		if(pPC->TrashItem(pTrashItem->iContainerSlot.ContainerType,pTrashItem->iContainerSlot.SlotIndex,pTrashItem->iCount))
		{
			if(pUseItemInfo->m_bCash) 
			{
				Logging_CashItem(pPC, &pConsumeItem->ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, pTrashItem->iCount, 0,0, NULL,NULL);	
			}
			else if(pUseItemInfo->m_bLog) // 일반아이템인 경우는 로그를 기록 해야 하는 경우만 true 로 넘어옴
			{
				Logging_Item(pPC, &pConsumeItem->ItemData, COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, pTrashItem->iCount, NULL,NULL);
			}
		}
	}

	// 등록아이템제거
	if(AUCTION_ITEM(pAuction->iType))
	{
		if(pPC->TrashItem(pUpTrashItem->iContainerSlot.ContainerType,pUpTrashItem->iContainerSlot.SlotIndex,pUpTrashItem->iCount))
		{
		}
	}

	// GS->C
	SendPacket_AUCTION_SC_CREATE(pPC, 0, pAuction, pTrashItem, pUpTrashItem);

	return true;
}

void CPCMain::SendPacket_AUCTION_GB_CREATE(AUCTION_SS* pAuction)
{
	CPacketComposer packet(AUCTION_GB_CREATE);
	packet.PushBack(pAuction, sizeof(AUCTION_SS));
	if(!g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		SC_ERROR("CPCMain::SendPacket_AUCTION_GB_CREATE(AUCTION_SS& stAuction)\n");
		WriteAuctionError(*pAuction);
	}
}

// GU_ID			iObjectGUID;						// 게임오브젝트아이디
// GLOBAL_STRING_ID	iErrorID;							// 에러아이디
// AUCTION_HEADER	stAuctionHeader;					// 기본정보
// AUCTION_GOODS_XX stAuctionGoods;						// 올린 물건 정보( AUCTION_GOODS_ITEM or AUCTION_GOODS_POINT)
// __int64			iCurrEly;							// 현재남은돈 (등록수수료 or 올리 돈을 제하고 현재 가지고있는돈)
// TRASH_ITEM		stUseItem;							// 필요아이템
//-------------------------------------------------
//	stAuctionHeader.iType == AUCTION_TYPE_ITEM_BY_ELY
//		TRASH_ITEM			stUpItem;					// 올린아이템삭제정보
//	else
//		CHARACTER_CASH_INFO stCash;						// 현재캐쉬정보

void CPCMain::SendPacket_AUCTION_SC_CREATE(CPC* pPC, GLOBAL_STRING_ID iErrorID, AUCTION_SS* pAuction, TRASH_ITEM* pTrashItem, TRASH_ITEM *pUpTrashItem)
{
	CPacketComposer Packet(AUCTION_SC_CREATE);
	Packet << pPC->GetGUID();
	Packet << iErrorID;
	if(!iErrorID)
	{
		if(AUCTION_ITEM(pAuction->iType))
		{
			DECLARE_STRUCT(ITEM_AUCTION, stGoodsItem);
			MakeITEM_AUCTION(&stGoodsItem, pAuction);
			Packet.PushBack(&stGoodsItem, sizeof(ITEM_AUCTION));
		}
		else
		{
			DECLARE_STRUCT(POINT_AUCTION, stGoodsPoint);
			MakePOINT_AUCTION(&stGoodsPoint, pAuction);
			Packet.PushBack(&stGoodsPoint, sizeof(POINT_AUCTION));
		}

		Packet << pPC->GetMoney();
		Packet.PushBack(pTrashItem,			sizeof(TRASH_ITEM));

		if(AUCTION_ITEM(pAuction->iType))
		{
			Packet.PushBack(pUpTrashItem,		sizeof(TRASH_ITEM));
		}
		else
		{
			Packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO));
		}
	}
	else
	{
		Packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO));
	}

	SENDPACKET2(pPC, Packet);
}

void CPCMain::SendPacket_AUCTION_GB_BLOCK_RELEASE(short iCategory, __int64 iAuctionID)
{
	CPacketComposer packet(AUCTION_GB_BLOCK_RELEASE);
	packet << iCategory;
	packet << iAuctionID;
	if(!g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		TCHAR szError[100] = {0,};
		sprintf(szError, "CPCMain::SendPacket_AUCTION_GB_BLOCK_RELEASE %I64d\n", iAuctionID );
		SC_ERROR(szError);

	}
}

// 입찰
bool CPCMain::SendPacket_AUCTION_G2O_BID(CPC* pPC, AUCTION_SS* pstAuction, AUCTION_CHAR* pstBidder3, MAIL_INFO_SS* pstMail)
{
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return false;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
	pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_BID), pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.iCharID);
	pMsg->PushBack(pstAuction,			sizeof(AUCTION_SS));
	pMsg->PushBack(pstMail,			sizeof(MAIL_INFO_SS));
	pMsg->PushBack(pstBidder3,		sizeof(AUCTION_CHAR));

	if(!GetCashJobManager()->AddCashJob(pMsg)) 
	{
		GetCashJobManager()->Free(pMsg);
		return false;
	}

	int iOz = 0;
	int iMile = 0;

	if(	pstAuction->iType == AUCTION_TYPE_ELY_BY_CASH)
		iOz = pstAuction->iBidPrice1;
	else 
		iMile = pstAuction->iBidPrice1;

	// 구매자에게 캐쉬건내기
	if(ErrNoError != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_TENDER, pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szBillingKey,  iOz, iMile, 0, GET_AUCTION_LIMITED_TIME(pstAuction->iRemainTime), NULL))
	{
		// 에러인 경우
		CCashJobMsg tCashJob;
		GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
		return false;
	}
	return true;
}

// 입찰
bool CPCMain::SendPacket_AUCTION_SD_BID(CPC* pPC, AUCTION_SS* pszAuction, AUCTION_CHAR* pstBidder3, MAIL_INFO_SS* pstMail)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;
	pMsg->Init(AUCTION_SD_BID);
	*pMsg << pPC->GetID();
	*pMsg << pPC->GetMoney();
	pMsg->PushBack(pszAuction,sizeof(AUCTION_SS));
	pMsg->PushBack(pstBidder3,sizeof(AUCTION_CHAR));
	pMsg->PushBack(pstMail,sizeof(MAIL_INFO_SS));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}
	return true;
}

// GU_ID			iObjectGUID;						// 게임오브젝트아이디
// GLOBAL_STRING_ID	iErrorID;							// 에러아이디
// AUCTION_HEADER	stAuctionHeader;					// 기본정보
// AUCTION_GOODS_XX stAuctionGoods;						// 올린 물건 정보( AUCTION_GOODS_ITEM or AUCTION_GOODS_POINT)
// __int64			iCurrEly;							// 현재남은돈 (등록수수료 or 올리 돈을 제하고 현재 가지고있는돈)
// CHARACTER_CASH_INFO stCash;							// 현재캐쉬정보							
void CPCMain::SendPacket_AUCTION_SC_BID(CPC* pPC, GLOBAL_STRING_ID iErrorID, AUCTION_SS* pAuction)
{

	CPacketComposer Packet(AUCTION_SC_BID);
	Packet << pPC->GetGUID();
	Packet << iErrorID;

	if(!iErrorID)
	{
		if(AUCTION_ITEM(pAuction->iType))
		{
			DECLARE_STRUCT(ITEM_AUCTION, stGoodsItem);
			MakeITEM_AUCTION(&stGoodsItem, pAuction);
			Packet.PushBack(&stGoodsItem, sizeof(ITEM_AUCTION));
		}
		else
		{
			DECLARE_STRUCT(POINT_AUCTION, stGoodsPoint);
			MakePOINT_AUCTION(&stGoodsPoint, pAuction);
			Packet.PushBack(&stGoodsPoint, sizeof(POINT_AUCTION));
		}

		Packet << pPC->GetMoney();
	}

	Packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO));

	SENDPACKET2(pPC, Packet);
}

// 경매종료됨을 알림
// GU_ID			iObjectGUID;						// 게임오브젝트아이디
// GLOBAL_STRING_ID	iErrorID;							// 에러아이디
// __int64			iAuctionID;							// 경매키
// CHARACTER_CASH_INFO stCash;							// 
void CPCMain::SendPacket_AUCTION_SC_FINISH(CPC* pPC, GLOBAL_STRING_ID iErrorID, __int64 iAuctionID)
{
	CPacketComposer Packet(AUCTION_SC_FINISH);
	Packet << pPC->GetGUID();
	Packet << iErrorID;

	if(!iErrorID)
	{
		Packet << iAuctionID;
	}
	Packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO));

	SENDPACKET2(pPC, Packet);
}


// 경매낙찰됨을 알림
		// GU_ID			iObjectID;
		// __int64			iAuctionID;							// 경매키
		// USERID			iBuyerID;							// 구매자
		// CHARACTER_CASH_INFO stCash;							// 						// 
void CPCMain::SendPacket_AUCTION_SC_FINISH_SELL(CPC* pPC, __int64 iAuctionID, USERID	iBuyerID)
{
	CPacketComposer Packet(AUCTION_SC_FINISH_SELL);
	Packet << pPC->GetGUID();
	Packet << iAuctionID;
	Packet << iBuyerID;
	Packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO));
	SENDPACKET2(pPC, Packet);
}
// 경매취소결과
// GU_ID			iObjectGUID;						// 게임오브젝트아이디
// GLOBAL_STRING_ID	iErrorID;							// 에러아이디
// __int64			iAuctionID;							// 경매키
// CHARACTER_CASH_INFO stCash;							// 
void CPCMain::SendPacket_AUCTION_SC_CANCEL(CPC* pPC, GLOBAL_STRING_ID iErrorID, __int64 iAuctionID)
{
	CPacketComposer Packet(AUCTION_SC_CANCEL);
	Packet << pPC->GetGUID();
	Packet << iErrorID;

	if(!iErrorID)
	{
		Packet << iAuctionID;
	}
	Packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO));

	SENDPACKET2(pPC, Packet);
}

// 경매종료됨을 알림
// GU_ID			iObjectGUID;						// 게임오브젝트아이디
// GLOBAL_STRING_ID	iErrorID;							// 에러아이디
// __int64			iAuctionID;							// 경매키
// CHARACTER_CASH_INFO stCash;							// 
void CPCMain::SendPacket_AUCTION_SC_BUYOUT(CPC* pPC, GLOBAL_STRING_ID iErrorID, __int64 iAuctionID)
{
	CPacketComposer Packet(AUCTION_SC_BUYOUT);
	Packet << pPC->GetGUID();
	Packet << iErrorID;

	if(!iErrorID)
	{
		Packet << iAuctionID;
		Packet << pPC->GetMoney();
	}
	Packet.PushBack(&pPC->GetCashInfo(), sizeof(CHARACTER_CASH_INFO));

	SENDPACKET2(pPC, Packet);
}

//--------------------------------------------------------------------------------------------------
// 메일
	//UINT64				uiMailID;				// Mail index
	//TIMESTAMP_STRUCT	tmSendTime;				// 전송 시각
	//TCHAR				szSender[LEN_NAME+1];	// 송신자
	//UINT8				iType;					// MAIL_TYPE 
	//--------------------------------------------------------------------------- 첨부
	//UINT64	uiEly;					// 첨부할 ely amount
	//UINT32	uiItemID;				// 첨부된 Item Type (tbluItem2::TypeID)
	//UINT64	uiItemNo;				// 첨부된 Item NO (tbluItem2::ItemNo)
	//UINT8	uiItemCount;			// 첨부된 Item 갯수 (tbluItem2::cnt)
	//UINT8	uiContainerType;		// 첨부된 Item의 인벤토리 타입
	//UINT8	uiContainerSlot;		// 첨부된 Item의 인벤토리내의 위치
	//UINT8	uiReadFlag;				// IsNewMail?  읽지 않은 새로운 메일인지를 표현함 (tbluMailBox::ReadFlag)
	//------------------------------------------------------------------------------
	//TCHAR	szSubject[MAILBOX_MAX_SUBJECT_LEN+1];	
	//TCHAR	szReceiver[LEN_NAME+1];
	//TCHAR	szMemo[MAILBOX_MAX_MEMO_LEN+1];						
	//CONTAINER_SLOT StampItemPos;	// 추가
	//ITEMNO		 iStampItemNo;	// 추가

// 경매완료(판매자)
// 보낸이 : 구매자
// 받는이 : 판매자
void CPCMain::MakeMAIL_INFO_SS4AuctionSell(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	_tcsncpy(tMail.szSender, pstAuction->stBidder1st.szCharName, LEN_NAME);
	tMail.iSenderUserID = pstAuction->stBidder1st.iUserID;
	tMail.iSenderCharID = pstAuction->stBidder1st.iCharID;

	_tcsncpy(tMail.szReceiver, pstAuction->stSeller.szCharName, LEN_NAME);
	tMail.iReceiverUserID = pstAuction->stSeller.iUserID;
	tMail.iReceiverCharID = pstAuction->stSeller.iCharID;	

	if(AUCTION_ITEM(pstAuction->iType) || AUCTION_CASH(pstAuction->iType)) // 입찰금 종류가 ely인경우만
	{
		tMail.uiEly = pstAuction->iBidPrice1; // 이전 입찰자의 입찰금액
	}

#ifdef _USE_AUCTION
	tMail.iType = MAIL_TYPE_AUCTION_SELL;
#endif

	sprintf(tMail.szMemo, "%d_%I64d_%I64d_%I64d_%d_%d", 
		pstAuction->iType, 
		pstAuction->iBidPrice1, 
		pstAuction->iBidFee, 
		(pstAuction->iBidPrice1 - pstAuction->iBidFee), 
		pstAuction->stUpItem.ItemData.iItemID, 
		pstAuction->stPoint.SellPoint );
}

// 경매낙찰(구매자용)
// 보낸이 : 판매자
// 받는이 : 구매자
void CPCMain::MakeMAIL_INFO_SS4AuctionBuy(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	_tcsncpy(tMail.szSender, pstAuction->stSeller.szCharName, LEN_NAME);		// 보낸이
	tMail.iSenderUserID = pstAuction->stSeller.iUserID;
	tMail.iSenderCharID = pstAuction->stSeller.iCharID;

	_tcsncpy(tMail.szReceiver, pstAuction->stBidder1st.szCharName, LEN_NAME);	// 받는이
	tMail.iReceiverUserID = pstAuction->stBidder1st.iUserID;
	tMail.iReceiverCharID = pstAuction->stBidder1st.iCharID;


	if(AUCTION_ITEM(pstAuction->iType) ) // 등록품이 아이템인 경우
	{
		// 아이템 첨부
		
		tMail.uiItemID			= pstAuction->stUpItem.ItemData.iItemID;				// 첨부된 Item Type (tbluItem2::TypeID)
		tMail.uiItemNo			= pstAuction->stUpItem.ItemData.iItemNo;				// 첨부된 Item NO (tbluItem2::ItemNo)
		tMail.uiItemCount		= pstAuction->stUpItem.ItemData.iStackCount;			// 첨부된 Item 갯수 (tbluItem2::cnt)
		tMail.uiContainerType	= (UINT8)pstAuction->stUpItem.ContainerInfo.ContainerType;		// 첨부된 Item의 인벤토리 타입
		tMail.uiContainerSlot	= (UINT8)pstAuction->stUpItem.ContainerInfo.SlotIndex;		// 첨부된 Item의 인벤토리내의 위치
	}
	else if(AUCTION_ELY(pstAuction->iType))
	{
		// 엘리첨부
		tMail.uiEly = pstAuction->stPoint.SellPoint; // 등록물품이 엘리인경우
	}
                                                                                                                                                                                                             

#ifdef _USE_AUCTION
	tMail.iType = MAIL_TYPE_AUCTION_BUY;
#endif

	sprintf(tMail.szMemo, "%d_%d_%d_%d_%d_%d", 
		pstAuction->iType, pstAuction->stPoint.SellPoint, pstAuction->stPoint.FeePoint, pstAuction->stPoint.SellPoint-pstAuction->stPoint.FeePoint, pstAuction->stUpItem.ItemData.iItemID,pstAuction->stPoint.SellPoint);
}


// 입찰취소메일 (입찰자)
// 보낸이 : 판매자
// 받는이 : 이전입찰자
void CPCMain::MakeMAIL_INFO_SS4AuctionCancel4Bidder(MAIL_TYPE eMailType, AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	_tcsncpy(tMail.szSender, pstAuction->stSeller.szCharName, LEN_NAME);
	tMail.iSenderUserID = pstAuction->stSeller.iUserID;
	tMail.iSenderCharID = pstAuction->stSeller.iCharID;

	_tcsncpy(tMail.szReceiver, pstAuction->stBidder1st.szCharName, LEN_NAME);
	tMail.iReceiverUserID = pstAuction->stBidder1st.iUserID;
	tMail.iReceiverCharID = pstAuction->stBidder1st.iCharID;

	if(AUCTION_ITEM(pstAuction->iType) || AUCTION_CASH(pstAuction->iType)) // 입찰금 종류가 ely인경우만
	{
		tMail.uiEly = pstAuction->iBidPrice1; // 이전 입찰자의 입찰금액
	}

	tMail.iType = (UINT8) eMailType;

	sprintf(tMail.szMemo, "%d_0_0_%I64d_0_0", pstAuction->iType, pstAuction->iBidPrice1);
}


// 상회입찰에 의한 이전 입찰자 관련 처리
// 메일전송 
// 이전입찰자에게 입찰내역 관리 전송
void CPCMain::ProcAuctionOutBid(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	if(pstAuction)
	{
		if(!pstAuction->stBidder2nd.iUserID) return;

		// Mail 전송
		DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
		SendPacket_MAILBOX_SC_NEWMAIL(LT_NO_ERROR, pstAuction->stBidder2nd.iUserID, pstAuction->stBidder2nd.iCharID, tMail, containerItem) ;
	
		if(AUCTION_ELY(pstAuction->iType))
		{
			int iOz = 0;
			int iMile = 0;
			if(	pstAuction->iType == AUCTION_TYPE_ELY_BY_CASH)
				iOz = pstAuction->iBidPrice2;
			else 
				iMile = pstAuction->iBidPrice2;

			CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
			if(pMsg)
			{
				unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
				pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_BID_CANCEL), pstAuction->stBidder2nd.szAccountName, pstAuction->stBidder2nd.iCharID);
				pMsg->PushBack(pstAuction,				sizeof(AUCTION_SS));
				pMsg->PushBack(&tMail,			sizeof(MAIL_INFO_SS));

				if(GetCashJobManager()->AddCashJob(pMsg))
				{
					// 입찰자에게 돌려주기// OSP전송
					// 이전입찰자의 돈을 돌려줄때 해당 행위가 실패를 해도 무관
					// 실패시 Limited Time 이후에 락된 캐쉬가 해제됨. 
					if(ErrNoError != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_CANCEL, pstAuction->stBidder2nd.szAccountName, pstAuction->stBidder2nd.szBillingKey, iOz, iMile, 0, GET_AUCTION_LIMITED_TIME(pstAuction->iRemainTime), NULL))
					{
						SC_ERROR("CPCMain::ProcAuctionOutBid \n");
						WriteAuctionError(*pstAuction);
						
						CCashJobMsg tCashJob;
						GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
					}
				}
				else
				{
					GetCashJobManager()->Free(pMsg);
				}
			}
			else
			{
				SC_ERROR("CPCMain::ProcAuctionOutBid \n");
				WriteAuctionError(*pstAuction);
			}
		}

		// Client 패킷
		CPC *pPC = GetPCMgr()->Find(pstAuction->stBidder2nd.szCharName);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// 입찰내역 관리를 위해서 보내야함
			SendPacket_AUCTION_SC_BID(pPC, 0, pstAuction);
		}
		else // 해당 채널에 존재하지 않으므로 MS에 전송
		{
			SendPacket_AUCTION_GM_BID(pstAuction->stBidder2nd, *pstAuction);		
		}
	}
}

// 즉구시 이전입찰자처리
// 메일전송 
void CPCMain::ProcAuctionFinish4Bidder(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	if(pstAuction)
	{
		if(!pstAuction->stBidder2nd.iUserID) return;

		// Mail 전송
		DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
		SendPacket_MAILBOX_SC_NEWMAIL(LT_NO_ERROR, pstAuction->stBidder2nd.iUserID, pstAuction->stBidder2nd.iCharID, tMail, containerItem) ;

		// 캐쉬구매 물건인경우
		if(AUCTION_ELY(pstAuction->iType))
		{
			int iOz = 0;
			int iMile = 0;
			if(	pstAuction->iType == AUCTION_TYPE_ELY_BY_CASH)
				iOz = pstAuction->iBidPrice2;
			else 
				iMile = pstAuction->iBidPrice2;

			CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
			if(pMsg)
			{
				unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
				pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_BID_CANCEL), pstAuction->stBidder2nd.szAccountName, pstAuction->stBidder2nd.iCharID);
				if(GetCashJobManager()->AddCashJob(pMsg))
				{
					// 입찰자에게 돌려주기// OSP전송
					if(ErrNoError != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_CANCEL, pstAuction->stBidder2nd.szAccountName, pstAuction->stBidder2nd.szBillingKey, iOz, iMile, 0, GET_AUCTION_LIMITED_TIME(pstAuction->iRemainTime), NULL))
					{
						//* 경매미결 : 에러로그 */
						// 에러인 경우
						CCashJobMsg tCashJob;
						GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
					}
				}
				else
				{
					GetCashJobManager()->Free(pMsg);
				}
			}
			else
			{
				//* 경매미결 : 에러로그 */
			}
		}

		CPC *pPC = GetPCMgr()->Find(pstAuction->stBidder2nd.szCharName);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// 패킷 전송 
			// 입찰내역 관리를 위해서 보내야함
			SendPacket_AUCTION_SC_FINISH(pPC, 0, pstAuction->iAuctionID);
		}
		else // 해당 채널에 존재하지 않으므로 MS에 전송
		{
			CPCMain::SendPacket_AUCTION_GM_FINISH(&pstAuction->stBidder2nd, 0, pstAuction->iAuctionID);
		}
	}
}

// 즉구시 구매자처리
// 메일전송 
void CPCMain::ProcAuctionFinish4Buyer(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	if(pstAuction)
	{
		// Mail 전송
		DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
		containerItem.SlotInfo.ContainerType = (CONTAINER_TYPE)pstAuction->stUpItem.ContainerInfo.ContainerType;
		containerItem.SlotInfo.SlotIndex = (UINT8)pstAuction->stUpItem.ContainerInfo.SlotIndex;
		ConvertItemDataToItem(&pstAuction->stUpItem.ItemData, &containerItem.Item);

		SendPacket_MAILBOX_SC_NEWMAIL(LT_NO_ERROR, pstAuction->stBidder1st.iUserID, pstAuction->stBidder1st.iCharID, tMail, containerItem) ;
	}
}


// 경매낙찰시판매자처리
// 메일전송 
void CPCMain::ProcAuctionFinish4Seller(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	if(pstAuction)
	{
		// Mail 전송
		DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
		SendPacket_MAILBOX_SC_NEWMAIL(LT_NO_ERROR, pstAuction->stSeller.iUserID, pstAuction->stSeller.iCharID, tMail, containerItem) ;
	
		CPC *pPC = GetPCMgr()->Find(pstAuction->stSeller.szCharName);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			// 패킷 전송 
			SendPacket_AUCTION_SC_FINISH_SELL(pPC, pstAuction->iAuctionID, pstAuction->stBidder1st.iUserID);
		}
		else // 해당 채널에 존재하지 않으므로 MS에 전송
		{
			UINT8 iRefreshCash = 0;
			if(AUCTION_ELY(pstAuction->iType)) iRefreshCash = 1;
			CPCMain::SendPacket_AUCTION_GM_FINISH_SELL(&pstAuction->stSeller, &pstAuction->stBidder1st, pstAuction->iAuctionID, iRefreshCash);
		}
	}
}

bool CPCMain::SendPacket_AUCTION_SD_BUYOUT(CPC* pPC, UINT8 iRefresh, AUCTION_KEY* pstKey, AUCTION_SS* pszAuction, AUCTION_CHAR* pstBidder3, MAIL_INFO_SS* pstMail, MAIL_INFO_SS* pstMail2, MAIL_INFO_SS* pstMail3)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;
	pMsg->Init(AUCTION_SD_BUYOUT);
	*pMsg << pPC->GetID();
	*pMsg << pPC->GetMoney();
	*pMsg << iRefresh;
	pMsg->PushBack(pstKey, sizeof(AUCTION_KEY));
	pMsg->PushBack(pszAuction,sizeof(AUCTION_SS));
	pMsg->PushBack(pstBidder3,sizeof(AUCTION_CHAR));
	pMsg->PushBack(pstMail,sizeof(MAIL_INFO_SS)); // 구매자
	pMsg->PushBack(pstMail2,sizeof(MAIL_INFO_SS)); // 입찰취소자
	pMsg->PushBack(pstMail3,sizeof(MAIL_INFO_SS)); // 판매자
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}
	return true;
}

//	상회입찰시 이전입찰자에게 입찰정보삭제
//AUCTION_SC_BIDDEL,
// GU_ID			iObjectGUID;						// 게임오브젝트아이디
// GLOBAL_STRING_ID	iErrorID;							// 에러아이디
// __int64			iAuctionID;							// 경매키

void CPCMain::SendPacket_AUCTION_SC_BIDDEL(AUCTION_CHAR* pUserInfo, __int64 iAuctionID)
{
	if(pUserInfo)
	{
		if( !pUserInfo->iUserID) return ;

		CPC *pPC = GetPCMgr()->Find(pUserInfo->szCharName);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			CPacketComposer packet(AUCTION_SC_BIDDEL);
			packet << pPC->GetGUID();
			packet << (GLOBAL_STRING_ID) 0;
			packet << iAuctionID;
			SENDPACKET2(pPC, packet);
			
		}
		else // MS에 전송
		{
			CPCMain::SendPacket_AUCTION_GM_BIDDEL(pUserInfo, iAuctionID);
		}
	}
}

void CPCMain::SendPacket_AUCTION_GM_BIDDEL(AUCTION_CHAR* pUserInfo, __int64 iAuctionID)
{
	if(pUserInfo)
	{
		if( !pUserInfo->iUserID) return ;

		CPacketComposer packet(AUCTION_GM_BIDDEL);		
		packet.PushBack(pUserInfo, sizeof(AUCTION_CHAR));
		packet << iAuctionID;
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}

void CPCMain::SendPacket_AUCTION_GM_FINISH(AUCTION_CHAR* pUserInfo, GLOBAL_STRING_ID iErrorID,  __int64 iAuctionID, UINT8 iRefreshCash /*= 0*/)
{
	CPacketComposer packet(AUCTION_GM_FINISH);		
	packet.PushBack(pUserInfo, sizeof(AUCTION_CHAR));
	packet << iErrorID ;
	packet << iAuctionID;
	packet << iRefreshCash;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CPCMain::SendPacket_AUCTION_GM_FINISH_SELL(AUCTION_CHAR* pUserInfo,  AUCTION_CHAR* pBuyerInfo, __int64 iAuctionID, UINT8 iRefreshCash /*= 0*/)
{
	CPacketComposer packet(AUCTION_GM_FINISH_SELL);		
	packet.PushBack(pUserInfo, sizeof(AUCTION_CHAR));
	packet << iAuctionID;
	packet << iRefreshCash;
	packet.PushBack(pBuyerInfo, sizeof(AUCTION_CHAR));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

	//*pMsg << iEnrolFee;
	//pMsg->PushBack(pAuction,			sizeof(AUCTION_SS));
	//pMsg->PushBack(&tConsumeDBItem,		sizeof(DBPCItem));
	//pMsg->PushBack(pConsumeItem,		sizeof(TRASH_ITEM));
	//pMsg->PushBack(pUpTrashItem,		sizeof(TRASH_ITEM));
GLOBAL_STRING_ID CPCMain::Proc_AUCTION_JOB_REGISTER( CPC *pPC, TCHAR* szBillingKey,int iCurrCash, int iCurrMile, int iError, const TCHAR *pBuffer)
{
	__int64		iEnrolFee	= 0;
	int			iOz			= 0;
	int			iMile		= 0;
	DECLARE_STRUCT(AUCTION_SS,	stAuction);
	DECLARE_STRUCT(DBPCItem,	stConsumeDBItem);
	DECLARE_STRUCT(TRASH_ITEM,	stConsumeItem);
	DECLARE_STRUCT(TRASH_ITEM,	stUpTrashItem);

	GETVALUE2(iEnrolFee);
	GETVALUE2(iOz);
	GETVALUE2(iMile);
	GETDATA2(&stAuction,			sizeof(AUCTION_SS));
	GETDATA2(&stConsumeDBItem,		sizeof(DBPCItem));
	GETDATA2(&stConsumeItem,		sizeof(TRASH_ITEM));
	GETDATA2(&stUpTrashItem,		sizeof(TRASH_ITEM));

	pPC->SetCash(iCurrCash, iCurrMile);
	memcpy(stAuction.stSeller.szBillingKey,szBillingKey, LEN_BILLING_KEY) ;

	if(iError) 	return DEFAULT_ERROR_ID;

	if(pPC->GetMoney() < iEnrolFee)  return DEFAULT_ERROR_ID;

	if(iEnrolFee && !pPC->AddMoney(-iEnrolFee)) return DEFAULT_ERROR_ID;

	if(!SendPacket_AUCTION_SD_CREATE(pPC, &stAuction, &stConsumeDBItem, &stConsumeItem, &stUpTrashItem)) return DEFAULT_ERROR_ID;

	return 0;
}

//*pMsg << iEnrolFee;
//pMsg->PushBack(pAuction,			sizeof(AUCTION_SS));
//pMsg->PushBack(&tConsumeDBItem,	sizeof(DBPCItem));
//pMsg->PushBack(pConsumeItem,		sizeof(TRASH_ITEM));
//pMsg->PushBack(pUpTrashItem,		sizeof(TRASH_ITEM));
GLOBAL_STRING_ID CPCMain::Proc_AUCTION_JOB_BID( CPC *pPC, TCHAR* szBillingKey,int iCurrCash, int iCurrMile, int iError, const TCHAR *pBuffer)
{
	int			iOz			= 0;
	int			iMile		= 0;

	DECLARE_STRUCT(AUCTION_SS,	stAuction);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail);
	DECLARE_STRUCT(AUCTION_CHAR, stBidder3);

	GETDATA2(&stAuction,		sizeof(AUCTION_SS));
	GETDATA2(&stMail,			sizeof(MAIL_INFO_SS));
	GETDATA2(&stBidder3,			sizeof(AUCTION_CHAR));

	pPC->SetCash(iCurrCash, iCurrMile);

	if(iError)
	{
		CPCMain::SendPacket_AUCTION_GB_BLOCK_RELEASE(stAuction.iCategory, stAuction.iAuctionID);
		return DEFAULT_ERROR_ID;
	}
	memcpy(stAuction.stBidder1st.szBillingKey, szBillingKey, LEN_BILLING_KEY) ;
 
	// 다음 상회입찰가 설정 
	stAuction.iOutBidPrice = GET_NEXT_BIDPRICE(stAuction.iBidPrice1, GET_ADD_BIDPRICE(stAuction.iStartPrice) );

	// GS->DB
	if(!CPCMain::SendPacket_AUCTION_SD_BID(pPC, &stAuction, &stBidder3, &stMail))
	{
		CPCMain::SendPacket_AUCTION_GB_BLOCK_RELEASE(stAuction.iCategory, stAuction.iAuctionID);
		return DEFAULT_ERROR_ID;
	}

	return 0;
}

//캐쉬로로 즉구하는 경우
	//pMsg->PushBack(&stKey, sizeof(AUCTION_KEY));
	//pMsg->PushBack(&stAuction,sizeof(AUCTION_SS));
	//pMsg->PushBack(&stBidder3,sizeof(AUCTION_CHAR));
	//pMsg->PushBack(&stMail,sizeof(MAIL_INFO_SS)); // 구매자
	//pMsg->PushBack(&stMail2,sizeof(MAIL_INFO_SS)); // 입찰취소자
	//pMsg->PushBack(&stMail3,sizeof(MAIL_INFO_SS)); // 입찰취소자

GLOBAL_STRING_ID CPCMain::Proc_AUCTION_JOB_BUYOUT( CPC *pBidder, int iBidderOz, int iBidderMile, TCHAR* szBillingKey, int iSellerOz, int iSellerMile ,int iError, const TCHAR *pBuffer)
{

	int			iOz			= 0;
	int			iMile		= 0;
	UINT8		iRefresh	= 0;
	DECLARE_STRUCT(AUCTION_KEY,	stKey);
	DECLARE_STRUCT(AUCTION_SS,	stAuction);
	DECLARE_STRUCT(AUCTION_CHAR, stBidder3);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail2);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail3);

	GETVALUE2(iRefresh);
	GETDATA2(&stKey,			sizeof(AUCTION_KEY));
	GETDATA2(&stAuction,		sizeof(AUCTION_SS));
	GETDATA2(&stBidder3,		sizeof(AUCTION_CHAR));
	GETDATA2(&stMail,			sizeof(MAIL_INFO_SS));
	GETDATA2(&stMail2,			sizeof(MAIL_INFO_SS));
	GETDATA2(&stMail3,			sizeof(MAIL_INFO_SS));

	// 구매자(입찰자) 캐쉬동기화
	pBidder->SetCash(iBidderOz, iBidderMile);

	if(iError) 
	{
		// Cash 이전 실패
		if(AUCTION_CASH(stAuction.iType))
		{
			pBidder->AddMoney(stAuction.iBuyOutPrice); // 실패이므로 돈을 돌려준다
		}
		pBidder->UnsetBlock();
		SendPacket_AUCTION_GB_BLOCK_RELEASE(stAuction.iCategory, stAuction.iAuctionID);
		SendPacket_AUCTION_SC_BUYOUT(pBidder, iError, 0);
		pBidder->UnsetLogoutBlock();
		return DEFAULT_ERROR_ID;
	}
	else 
	{
		// Cash의 이전이 성공

		// 판매자가 같은 서버에 존재할경우 판매자의 캐쉬동기화
		CPC *pSeller = GetPCMgr()->FindByCharID(stAuction.stSeller.iCharID); // 1stBidder
		CLTAutoPtr <CPC> apPC(pSeller);
		if(pSeller)
		{
			pSeller->SetCash(iSellerOz, iSellerMile);
		}

		// GS->DB
		if(!SendPacket_AUCTION_SD_BUYOUT(pBidder, iRefresh, &stKey, &stAuction, &stBidder3, &stMail, &stMail2, &stMail3))
		{
			SC_ERROR("CPCMain::Proc_AUCTION_JOB_BUYOUT() - SendPacket_AUCTION_SD_BUYOUT \n");
			WriteAuctionError(stAuction);

			// 이미 실패가 떨어졌으므로 나가기 허용.
			pBidder->UnsetLogoutBlock();
			return DEFAULT_ERROR_ID;
		}
		return 0;
	}
}

//// 엘리로 즉구하는 경우(판매자 -> 입찰자)
bool CPCMain::Proc_AUCTION_BG_BUYOUT_ELY(  CPC *pPC, UINT8 iRefresh, AUCTION_KEY& stKey,  AUCTION_SS& stAuction, AUCTION_CHAR& stBidder3 , MAIL_INFO_SS& stMail, MAIL_INFO_SS& stMail2, MAIL_INFO_SS& stMail3)
{
	// 돈체크
	if(stAuction.iBuyOutPrice > pPC->GetMoney()) return false;
	pPC->AddMoney(-stAuction.iBuyOutPrice);	

	// GS->OSP
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return false;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
	pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_ELY_BUY), stAuction.stBidder1st.szAccountName, stAuction.stBidder1st.iCharID);
	*pMsg << iRefresh;
	pMsg->PushBack(&stKey, sizeof(AUCTION_KEY));
	pMsg->PushBack(&stAuction,sizeof(AUCTION_SS));
	pMsg->PushBack(&stBidder3,sizeof(AUCTION_CHAR));
	pMsg->PushBack(&stMail,sizeof(MAIL_INFO_SS)); // 구매자
	pMsg->PushBack(&stMail2,sizeof(MAIL_INFO_SS)); // 입찰취소자
	pMsg->PushBack(&stMail3,sizeof(MAIL_INFO_SS)); // 입찰취소자

	if(!GetCashJobManager()->AddCashJob(pMsg)) 
	{
		GetCashJobManager()->Free(pMsg);
		return false;
	}

	int iOz = 0;
	int iMile = 0;

	if(	stAuction.iType == AUCTION_TYPE_CASH_BY_ELY)
		iOz = stAuction.stPoint.SellPoint;
	else 
		iMile = stAuction.stPoint.SellPoint;

	// 판매자 -> 입찰자
	if(ErrNoError != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_ELY_BUY, stAuction.stSeller.szAccountName, stAuction.stSeller.szBillingKey,  iOz, iMile, stAuction.stPoint.FeePoint, GET_AUCTION_LIMITED_TIME(stAuction.iRemainTime), stAuction.stBidder1st.szAccountName))
	{
		// 에러인 경우
		CCashJobMsg tCashJob;
		GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
		return false;
	}

	return true;
}

// 캐쉬로 즉구를 하는 경우(입찰자 -> 판매자)
bool CPCMain::Proc_AUCTION_BG_BUYOUT_CASH( CPC *pPC, UINT8 iRefresh, AUCTION_KEY& stKey,  AUCTION_SS& stAuction, AUCTION_CHAR& stBidder3 , MAIL_INFO_SS& stMail, MAIL_INFO_SS& stMail2, MAIL_INFO_SS& stMail3 )
{
	// GS->OSP
	CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
	if(!pMsg) return false;

	unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
	pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_CASH_BUY), stAuction.stBidder1st.szAccountName, stAuction.stBidder1st.iCharID);
	*pMsg << iRefresh;
	pMsg->PushBack(&stKey, sizeof(AUCTION_KEY));
	pMsg->PushBack(&stAuction,sizeof(AUCTION_SS));
	pMsg->PushBack(&stBidder3,sizeof(AUCTION_CHAR));
	pMsg->PushBack(&stMail,sizeof(MAIL_INFO_SS)); // 구매자
	pMsg->PushBack(&stMail2,sizeof(MAIL_INFO_SS)); // 입찰취소자
	pMsg->PushBack(&stMail3,sizeof(MAIL_INFO_SS)); // 입찰취소자

	if(!GetCashJobManager()->AddCashJob(pMsg)) 
	{
		GetCashJobManager()->Free(pMsg);
		return false;
	}

	int iOz = 0;
	int iMile = 0;

	if(	stAuction.iType == AUCTION_TYPE_ELY_BY_CASH)
		iOz = stAuction.iBidPrice1;
	else 
		iMile = stAuction.iBidPrice1;

	// 입찰자 -> 판매자
	if(ErrNoError != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_CASH_BUY, stAuction.stBidder1st.szAccountName, stAuction.stBidder1st.szBillingKey,  iOz, iMile, stAuction.iBidFee, GET_AUCTION_LIMITED_TIME(stAuction.iRemainTime), stAuction.stSeller.szAccountName))
	{
		// 에러인 경우
		CCashJobMsg tCashJob;
		GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
		return false;
	}

	return true;
}

// 경매서버 동기화
void CPCMain::SendPacket_AUCTION_GB_BID(AUCTION_SS& stAuction)
{
	CPacketComposer packet(AUCTION_GB_BID);
	packet.PushBack(&stAuction, sizeof(AUCTION_SS));
	if(!g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		SC_ERROR("CPCMain::SendPacket_AUCTION_GB_BID(AUCTION_SS& stAuction)\n");
		WriteAuctionError(stAuction);
	}
}

void CPCMain::WriteAuctionError(AUCTION_SS& stAuction)
{

	//__int64 	iAuctionID		;		// 경매키
	//UINT8		iType			;		// AUCTION_TYPE (경매타입)
	//UINT8		iDuration		;		// AUCTION_DURATION (판매자가 세팅한)
	//__int64		iStartPrice		;		// 시작가
	//__int64 	iOutBidPrice	;		// 상회입찰가(최초입찰가)  : 입찰시 보여주는값
	//__int64 	iBuyOutPrice	;		// 즉구가

	//int			iRemainTime		;		// 경매종료시간

	//AUCTION_CHAR stSeller		;		// 판매자
	//AUCTION_CHAR stBidder1st	;		// 1등입찰자
	//__int64 	 iBidPrice1		;		// 1등입찰가
	//__int64		 iBidFee		;		// 입찰수수료 : cash 인경우면 값이 채워짐
	//AUCTION_CHAR stBidder2nd	;		// 2등입찰자
	//__int64 	 iBidPrice2		;		// 2등입찰가

	//short	iCategory;

	////-----------------------------------------
	//DBPCItem			stUpItem;
	//UINT8				iUpItemQuality;
	//short				iUpItemLv;
	//TCHAR				szUpItemName[MAX_ITEM_NAME+1];


	TCHAR szError[512] = {0,};
	sprintf(szError, "	Cate[%d], AuctionID[%I64d], Type[%d], Dur[%d], Remain[%d], Start[%I64d], OutB[%I64d], BuyOut[%I64d] \n", 
		stAuction.iCategory, stAuction.iAuctionID, stAuction.iType, stAuction.iDuration, stAuction.iRemainTime, stAuction.iStartPrice, stAuction.iOutBidPrice, stAuction.iBuyOutPrice);
	SC_ERROR(szError);
	sprintf(szError, "	Seller[%s %d %s %d %s] Bid1[%s %d %s %d %s (%I64d)] Bid2[%d %s %d %s (%I64d)]\n", 
		stAuction.stSeller.szBillingKey, stAuction.stSeller.iUserID, stAuction.stSeller.szAccountName, stAuction.stSeller.iCharID, stAuction.stSeller.szCharName, 
		stAuction.stBidder1st.szBillingKey, stAuction.stBidder1st.iUserID, stAuction.stBidder1st.szAccountName, stAuction.stBidder1st.iCharID, stAuction.stBidder1st.szCharName, stAuction.iBidPrice1, 
		stAuction.stBidder2nd.iUserID, stAuction.stBidder2nd.szAccountName, stAuction.stBidder2nd.iCharID, stAuction.stBidder2nd.szCharName, stAuction.iBidPrice2);
	SC_ERROR(szError);
	sprintf(szError, "	Item[%I64d %d %s ] Point[%d %d] \n", stAuction.stUpItem.ItemData.iItemNo, stAuction.stUpItem.ItemData.iItemID, stAuction.szUpItemName, stAuction.stPoint.SellPoint, stAuction.stPoint.FeePoint);
	SC_ERROR(szError);
	return ;
}

void CPCMain::SendPacket_AUCTION_GM_BID(AUCTION_CHAR& User, AUCTION_SS& stAuction)
{
	CPacketComposer packet2(AUCTION_GM_BID);				
	packet2.PushBack(&User, sizeof(AUCTION_CHAR));
	packet2.PushBack(&stAuction, sizeof(AUCTION_SS));
	g_Connector2MS.SendBufferEx(packet2.GetBuffer(),packet2.GetLength());
}

void CPCMain::SendPacket_AUCTION_GB_BUYOUT(UINT8 iRefresh, INSTANCE_ID InstanceID, CHARID iCharID, AUCTION_SS& stAuction, AUCTION_KEY& stKey)
{
	CPacketComposer packet(AUCTION_GB_BUYOUT);
	packet.PushBack(&stAuction, sizeof(AUCTION_SS));
	packet << iRefresh;
	packet << InstanceID;
	packet << iCharID;
	packet.PushBack(&stKey, sizeof(AUCTION_KEY));

	if(!g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		SC_ERROR("CPCMain::SendPacket_AUCTION_GB_BID(AUCTION_SS& stAuction)\n");
		WriteAuctionError(stAuction);
	}
}

void CPCMain::Log_Item_Base(TCHAR* pszAccount, TCHAR* pszCharName, TCHAR* pszIP, int iStageID, int iMapGroupID, int iPosX, int iPosY, 
							int iLogType, UINT uiItemID, UINT64 uiSerialNO, int eItemLogType, COSPPacket4Log& log)
{
	log.SetCommand((OSPCommandID4Log)iLogType);
	log.PushBack((UINT)g_WorldID);
	log.PushBack((UINT)g_ServerID);
	log.PushBack(uiItemID);
	log.PushBack(uiSerialNO);
	log.PushBack((UINT)eItemLogType);

	TCHAR szBuf[MAX_PATH] = {0,};

	if(!pszAccount)
	{
		log.PushBack("-");					// with_account_id
		log.PushBack("-");					// with_char_name
	}
	else
	{
		log.PushBack(pszAccount);
		log.PushBack(pszCharName);
		
	}

	if(!pszIP)
		log.PushBack("-");					// with_ip_addr
	else	
		log.PushBack(pszIP);

	_stprintf(szBuf,"%02d-%02d", iStageID, iMapGroupID);				// "99-99" (StageID-MapGroupID)
	log.PushBack(szBuf);				
	_stprintf(szBuf,"000-%06d-%06d",iPosX, iPosY);		// "999-999999-999999" (MapID-X-Y)
	log.PushBack(szBuf);
}

void CPCMain::Log_Item_Ex(COSPPacket4Log& log, TCHAR* pszAccount, TCHAR* pszCharName, TCHAR* pszIP, UINT64 nCount, UINT64 iCurrMoney)
{
	if(!pszAccount)
	{
		log.PushBack("-");					// with_account_id
		log.PushBack("-");					// with_char_name
	}
	else
	{
		log.PushBack(pszAccount);
		log.PushBack(pszCharName);
		
	}

	if(!pszIP)
		log.PushBack("-");					// with_ip_addr
	else	
		log.PushBack(pszIP);


	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Count=[%I64d] Ely=[%I64u]",nCount,iCurrMoney);

	log.PushBack(szBuf);
}

void CPCMain::Log_Item_Cash(COSPPacket4Log& log, TCHAR* pszCharName, UINT iOz, UINT iMile, UINT64 nCount, UINT64 iCurrMoney)
{
	if(!pszCharName)
	{
		log.PushBack("-");					// with_account_id
	}
	else
	{
		log.PushBack(pszCharName);
	}

	log.PushBack(iOz);
	log.PushBack(iMile);

	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Count=[%I64d] Ely=[%I64u]",nCount,iCurrMoney);

	log.PushBack(szBuf);
}
void CPCMain::Log_Auction_Create(AUCTION_SS *pstAuction, TCHAR* pszIP,  int iStageID, int iMapGroupID, int iPosX, int iPosY,  UINT64 iCurrMoney)
{
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::REG_AUCTION;
	int iItemID = OSP_ITEMID_ELY;
	UINT64 iCount = pstAuction->stPoint.SellPoint;

	bool bCash = false;
	int iOz = 0;
	int iMile = 0;
	if(AUCTION_ITEM(pstAuction->iType))
	{
		CItemInfo* pInfo = GetItemInfoManager()->GetInfo(pstAuction->stUpItem.ItemData.iItemID);
		if(pInfo && pInfo->m_bCash) bCash = true;
		iItemID = pstAuction->stUpItem.ItemData.iItemID;
		iCount = pstAuction->stUpItem.ItemData.iStackCount;
	} 
	else if(AUCTION_CASH_OZ(pstAuction->iType))
	{
		bCash = true;
		iOz = iCount;
		iItemID = OSP_ITEMID_CASH;
	}
	else if(AUCTION_CASH_MILE(pstAuction->iType))
	{	
		bCash = true;
		iMile = iCount;
		iItemID = OSP_ITEMID_MILE;
	}

	COSPPacket4Log log;	
	if(bCash) 
	{
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_REG_AUCTION;
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName, pszIP, iStageID, iMapGroupID, iPosX, iPosY, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, NULL, NULL, NULL,  iCount, iCurrMoney);
	}
	else
	{
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName, pszIP, iStageID, iMapGroupID, iPosX, iPosY, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log,  NULL, iOz, iMile,  iCount, iCurrMoney);
	}
	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

void CPCMain::Log_Auction_Bid(AUCTION_SS *pstAuction, TCHAR* pszIP,  int iStageID, int iMapGroupID, int iPosX, int iPosY,  UINT64 iCurrMoney)
{
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::REG_BID;
	int iItemID = OSP_ITEMID_ELY;
	UINT64 iCount = pstAuction->iBidPrice1;

	bool bCash = false;
	int iOz = 0;
	int iMile = 0;

	if(AUCTION_ELY_OZ(pstAuction->iType))
	{
		bCash = true;
		iOz = iCount;
		iItemID = OSP_ITEMID_CASH;
	}
	else if(AUCTION_ELY_MILE(pstAuction->iType))
	{
		bCash = true;
		iMile = iCount;
		iItemID = OSP_ITEMID_MILE;
	}
	
	COSPPacket4Log log;	
	if(bCash)
	{
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_REG_BID;
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, pszIP, iStageID, iMapGroupID, iPosX, iPosY, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, NULL, iOz, iMile, iCount, iCurrMoney);
	}
	else
	{
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, pszIP, iStageID, iMapGroupID, iPosX, iPosY, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, NULL, NULL, NULL, iCount, iCurrMoney);
	}
	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

// 입찰시도자/즉구시도자 : stBidder1st
// 최고입찰자: stBidder2nd
void CPCMain::Log_Auction_Cancel_Bid(AUCTION_SS *pstAuction)
{
	if(!pstAuction->stBidder2nd.iUserID) return ;

	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::CANCEL_BID;
	int iItemID = OSP_ITEMID_ELY;
	UINT64 iCount = pstAuction->iBidPrice2;

	bool bCash = false;
	int iOz = 0;
	int iMile = 0;

	if(AUCTION_ELY_OZ(pstAuction->iType))
	{
		bCash = true;
		iOz = iCount;
		iItemID = OSP_ITEMID_CASH;
	}
	else if(AUCTION_ELY_MILE(pstAuction->iType))
	{
		bCash = true;
		iMile = iCount;
		iItemID = OSP_ITEMID_MILE;
	}
	
	COSPPacket4Log log;	

	if(bCash)
	{
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_CANCEL_BID;
		Log_Item_Base(pstAuction->stBidder2nd.szAccountName, pstAuction->stBidder2nd.szCharName, NULL, 0, 0, 0, 0, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, NULL, iOz, iMile, iCount, 0);
	}
	else
	{
		Log_Item_Base(pstAuction->stBidder2nd.szAccountName, pstAuction->stBidder2nd.szCharName, NULL, 0, 0, 0, 0, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, NULL, NULL, NULL, iCount, 0);
	}

	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

// 즉구
void CPCMain::Log_Auction_BuyOut_Seller(AUCTION_SS *pstAuction)
{
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::BUY_DIRECT_AUCTION;
	int iItemID = OSP_ITEMID_ELY;
	UINT64 iCount = pstAuction->stPoint.SellPoint;
	bool bCash = false;
	int iOz = 0;
	int iMile = 0;

	if(AUCTION_ITEM(pstAuction->iType))
	{
		CItemInfo* pInfo = GetItemInfoManager()->GetInfo(pstAuction->stUpItem.ItemData.iItemID);
		if(pInfo && pInfo->m_bCash) bCash = true;
		iItemID = pstAuction->stUpItem.ItemData.iItemID;
		iCount = pstAuction->stUpItem.ItemData.iStackCount;
	} 
	else if(AUCTION_CASH_OZ(pstAuction->iType))
	{
		bCash = true;
		iOz = iCount;
		iItemID = OSP_ITEMID_CASH;
	}
	else if(AUCTION_CASH_MILE(pstAuction->iType))
	{
		bCash = true;
		iMile = iCount;
		iItemID = OSP_ITEMID_MILE;
	}
	
	COSPPacket4Log log;	
	if(bCash)
	{
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_BUY_DIRECT_AUCTION;
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName,  NULL, 0, 0, 0, 0, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, pstAuction->stBidder1st.szCharName, iOz, iMile, iCount, 0);
	}
	else
	{
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName,  NULL, 0, 0, 0, 0, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, NULL, iCount, 0);
	}

	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

void CPCMain::Log_Auction_BuyOut_Buyer(AUCTION_SS *pstAuction, TCHAR* pszIP,  int iStageID, int iMapGroupID, int iPosX, int iPosY,  UINT64 iCurrMoney)
{
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::BUY_DIRECT_AUCTION;
	int iItemID = OSP_ITEMID_ELY;
	UINT64 iCount = pstAuction->iBidPrice1;
	bool bCash = false;
	int iOz = 0;
	int iMile = 0;

	if(AUCTION_ELY_OZ(pstAuction->iType))
	{
		iItemID = OSP_ITEMID_CASH;
		bCash = true;
		iOz = iCount;
	}
	else if(AUCTION_ELY_MILE(pstAuction->iType))
	{
		iItemID = OSP_ITEMID_MILE;
		bCash = true;
		iMile = iCount;
	}
	
	COSPPacket4Log log;	
	if(bCash)
	{
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_BUY_DIRECT_AUCTION;
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, pszIP, iStageID, iMapGroupID, iPosX, iPosY, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, pstAuction->stSeller.szCharName,  iOz, iMile, iCount, iCurrMoney);
	}
	else
	{
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, pszIP, iStageID, iMapGroupID, iPosX, iPosY, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, pstAuction->stSeller.szAccountName,  pstAuction->stSeller.szCharName, NULL, iCount, iCurrMoney);
	}
	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}
