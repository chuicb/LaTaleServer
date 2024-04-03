// // LataleWorkerThread4MGMT_proc.cpp
#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "../LataleMGMTServer/ServerInfo.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "../LataleGameLogic/CashJobManager.h"
#include "../LataleGameServer/Connector2OSP.h"
#include "ItemInfo.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"
#include "GlobalAuctionManager.h"
#include "GlobalDefines_Share.h"
#include "AuctionMain.h"

#include "DBJobQueueEx.h"
#include "DBJobQueueThread.h"
#include "DBJobMsg.h"
#include "ConnectorBS2MS.h"


extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;

extern CConnectorBS2MS	g_Connector2MS;
extern CConnector2OSP g_Connector2OSP;

GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_GB_BID_REQ(CSessionContext* pSessionContext, AUCTION_BID* pstBid)
{
	DECLARE_STRUCT(AUCTION_SS, szAuction) ;
	
	if(!GetAuctionManager()->IsStarted()) return AUCTION_ERROR_NOT_OPENED;
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(pstBid->iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	CAuction *pAuction = pAuctionArchive->Get(pstBid->iAuctionID) ;

	// 이미 팔렸거나 취소되서 사라진 경우
	if(!pAuction) return AUCTION_ERROR_NOT_EXIST;

	// 마감된 물건
	if(pAuction->Expired()) return AUCTION_ERROR_EXPIRED;

	// 블럭중인지 체크
	if(pAuction->IsBlock())  return AUCTION_ERROR_BLOCKED;

	// 상회입찰가가 맞지 않는지 체크
	if(pstBid->iBidPrice != pAuction->m_iOutBidPrice) return AUCTION_ERROR_BIDPRICE;

	// 판매자 입찰 불가
	if(pAuction->m_stSeller.iUserID == pstBid->iUserID ) return DEFAULT_ERROR_ID;
	
	// 최상위 입찰자가 재입찰 불가
	if(pAuction->m_stBidder1st.iUserID == pstBid->iUserID ) return DEFAULT_ERROR_ID;

	// 정보 얻어오기
	pAuction->Get(&szAuction);

	// 블럭세팅
	pAuction->SetBlock();

	SendPacket_AUCTION_BG_BID_REQ(pSessionContext, 0, pstBid,  &szAuction);

	return 0;
}


// 게임 서버쪽으로 정보를 보낸다
void CAuctionMain::SendPacket_AUCTION_BG_BID_REQ(CSessionContext* pSessionContext, GLOBAL_STRING_ID iErrorID, AUCTION_BID* pstBid, AUCTION_SS* pstAuction)
{
	CPacketComposer packet(AUCTION_BG_BID_REQ); 
	packet << iErrorID; 
	packet.PushBack(pstBid,sizeof(AUCTION_BID));
	if(!iErrorID)
	{
		packet.PushBack(pstAuction,sizeof(AUCTION_SS));
	}
	SENDPACKET_PLAINTEXT(packet);
}

GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_GB_BUYOUT_REQ(CSessionContext* pSessionContext, AUCTION_BID* pstBid, AUCTION_KEY* pstKey)
{
	DECLARE_STRUCT(AUCTION_SS, szAuction) ;
	
	if(!GetAuctionManager()->IsStarted()) return AUCTION_ERROR_NOT_OPENED;

	// 해당 카테고리 찾기
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(pstBid->iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	// 해당물건 찾기
	CAuction *pAuction = pAuctionArchive->Get(pstBid->iAuctionID) ;

	// 이미 팔렸거나 취소되서 사라진 경우
	if(!pAuction) return AUCTION_ERROR_NOT_EXIST;

	// 마감된 물건
	if(pAuction->Expired()) return AUCTION_ERROR_EXPIRED;

	// 블럭중인지 체크
	if(pAuction->IsBlock())  return AUCTION_ERROR_BLOCKED;

	// 즉구 불가 물품 체크
	if(!pAuction->m_iBuyOutPrice) return DEFAULT_ERROR_ID;

	// 즉구가가 맞지 않는지 체크
	if(pstBid->iBidPrice != pAuction->m_iBuyOutPrice) return DEFAULT_ERROR_ID;

	// 판매자 입찰 불가
	if(pAuction->m_stSeller.iUserID == pstBid->iUserID ) return DEFAULT_ERROR_ID;
	
	// 최상위 입찰자가즉구 가능하도록 수정
	//if(pAuction->m_stBidder1st.iUserID == pstBid->iUserID ) return DEFAULT_ERROR_ID;

	// 정보 얻어오기
	pAuction->Get(&szAuction);

	// 블럭세팅
	pAuction->SetBlock();

	SendPacket_AUCTION_BG_BUYOUT_REQ(pSessionContext, 0, pstBid, pstKey, &szAuction);

	return 0;
}

// 게임 서버쪽으로 정보를 보낸다
void CAuctionMain::SendPacket_AUCTION_BG_BUYOUT_REQ(CSessionContext* pSessionContext, GLOBAL_STRING_ID iErrorID, AUCTION_BID* pstBid, AUCTION_KEY* pstKey, AUCTION_SS* pstAuction)
{
	CPacketComposer packet(AUCTION_BG_BUYOUT_REQ); 
	packet << iErrorID; 
	packet.PushBack(pstBid,sizeof(AUCTION_BID));
	packet.PushBack(pstKey,sizeof(AUCTION_KEY));
	if(!iErrorID)
	{
		packet.PushBack(pstAuction,sizeof(AUCTION_SS));
	}
	SENDPACKET_PLAINTEXT(packet);
}

//----------------------------------------------------------
// 등록자에 의한 취소처리
// 판매자에게 등록물품 돌려줌
// 입찰자에게 입찰금 돌려줌
// 입찰2순위자에게 BIDDEL
GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_GB_CANCEL(CSessionContext* pSessionContext, AUCTION_FINISH* pstFinish)
{
	DECLARE_STRUCT(AUCTION_SS, stAuction) ;
	
	if(!GetAuctionManager()->IsStarted()) return AUCTION_ERROR_NOT_OPENED;

	// 해당 카테고리 찾기
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(pstFinish->iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	// 해당물건 찾기
	CAuction *pAuction = pAuctionArchive->Get(pstFinish->iAuctionID) ;

	// 이미 팔렸거나 취소되서 사라진 경우
	if(!pAuction) return AUCTION_ERROR_NOT_EXIST;

	// 마감된 물건 
	if(pAuction->Expired()) return AUCTION_ERROR_EXPIRED;

	// 블럭중인지 체크
	if(pAuction->IsBlock())  return AUCTION_ERROR_BLOCKED;

	// 판매자 와 요청자가 동일인이지 체크
	if(pAuction->m_stSeller.iUserID != pstFinish->iUserID ) return DEFAULT_ERROR_ID;
	
	// 정보 얻어오기
	pAuction->Get(&stAuction);

	////취소 Mail만들기(입찰자)
	DECLARE_STRUCT(MAIL_INFO_SS, tMail4Bidder);
	if(stAuction.stBidder1st.iUserID) 
		MakeMAIL_INFO_SS4AuctionCancel4Bidder(MAIL_TYPE_AUCTION_CANCEL_BIDDER, &stAuction, tMail4Bidder);

	////취소 Mail 만들기(판매자)
	DECLARE_STRUCT(MAIL_INFO_SS, tMail4Seller);
	MakeMAIL_INFO_SS4AuctionCancel4Seller(&stAuction, tMail4Seller, MAIL_TYPE_AUCTION_CANCEL_SELLER);

	// 아이템 위치변경
	if(AUCTION_ITEM(stAuction.iType))
	{
		stAuction.stUpItem.ContainerInfo.ContainerType = CONTAINER_MAILBOX;
		if(!SendPacket_AUCTION_SD_CANCEL(pSessionContext->GetSessionID(), pstFinish, &stAuction, &tMail4Bidder, &tMail4Seller)) return DEFAULT_ERROR_ID;
	}
	else if(AUCTION_CASH(stAuction.iType))
	{
		// 캐쉬잡 등록
		CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
		if(!pMsg) return DEFAULT_ERROR_ID;

		unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
		pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_CANCEL), stAuction.stSeller.szAccountName, stAuction.stSeller.iCharID);
		pMsg->PushBack(&stAuction,			sizeof(AUCTION_SS));
		pMsg->PushBack(&tMail4Seller,			sizeof(MAIL_INFO_SS));
		pMsg->PushBack(&tMail4Bidder,			sizeof(MAIL_INFO_SS));
		pMsg->PushBack(pstFinish,  sizeof(AUCTION_FINISH));
		*pMsg << pSessionContext->GetSessionID();

		if(!GetCashJobManager()->AddCashJob(pMsg))
		{
			GetCashJobManager()->Free(pMsg);
			return DEFAULT_ERROR_ID;
		}

		int iOz = 0;
		int iMile = 0;

		if(	stAuction.iType == AUCTION_TYPE_CASH_BY_ELY)
			iOz = stAuction.stPoint.SellPoint;
		else 
			iMile = stAuction.stPoint.SellPoint;

		// 등록자에게 캐쉬돌려주기
		if(0 != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_CANCEL, stAuction.stSeller.szAccountName, stAuction.stSeller.szBillingKey,  iOz, iMile, 0, GET_AUCTION_LIMITED_TIME(stAuction.iRemainTime), stAuction.stSeller.szAccountName))
		{
			// 에러인 경우
			CCashJobMsg tCashJob;
			GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
			return DEFAULT_ERROR_ID;
		}
	}
	else if(AUCTION_ELY(stAuction.iType))
	{
		if(stAuction.stBidder1st.iUserID)
		{
			// 캐쉬잡 등록
			CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
			if(!pMsg) return DEFAULT_ERROR_ID;

			unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
			pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_CANCEL), stAuction.stBidder1st.szAccountName, stAuction.stBidder1st.iCharID);
			pMsg->PushBack(&stAuction,				sizeof(AUCTION_SS));
			pMsg->PushBack(&tMail4Seller,			sizeof(MAIL_INFO_SS));
			pMsg->PushBack(&tMail4Bidder,			sizeof(MAIL_INFO_SS));
			pMsg->PushBack(pstFinish,  sizeof(AUCTION_FINISH));
			*pMsg << pSessionContext->GetSessionID();

			if(!GetCashJobManager()->AddCashJob(pMsg))
			{
				GetCashJobManager()->Free(pMsg);
				return DEFAULT_ERROR_ID;
			}
			int iOz = 0;
			int iMile = 0;

			if(	stAuction.iType == AUCTION_TYPE_ELY_BY_CASH)
				iOz = stAuction.iBidPrice1;
			else 
				iMile = stAuction.iBidPrice1;

			// 입찰자에게 돌려주기
			if(0 !=  Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_CANCEL, stAuction.stBidder1st.szAccountName, stAuction.stBidder1st.szBillingKey, iOz, iMile, 0, GET_AUCTION_LIMITED_TIME(stAuction.iRemainTime), stAuction.stBidder1st.szAccountName))
			{
				// 에러인 경우
				CCashJobMsg tCashJob;
				GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
				return DEFAULT_ERROR_ID;
			}
		}
		else
		{
			if(!SendPacket_AUCTION_SD_CANCEL(pSessionContext->GetSessionID(), pstFinish, &stAuction, &tMail4Bidder, &tMail4Seller)) 
			{
				return DEFAULT_ERROR_ID;
			}
		}
	}

	// 블럭세팅
	pAuction->SetBlock();

	return 0;
}

GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_DS_CANCEL(UINT8 iResult, CSessionContext* pSessionContext, AUCTION_FINISH* pstFinish, AUCTION_SS& stAuction, MAIL_INFO_SS& mailInfo, MAIL_INFO_SS& mailInfo2)
{
	// 갱신
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(stAuction.iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	if(!iResult)
	{

		CAuction *pAuction = pAuctionArchive->Get(pstFinish->iAuctionID) ;
		// 이미 팔렸거나 취소되서 사라진 경우

		if(!pAuction) return AUCTION_ERROR_NOT_EXIST;

		// 올린물건이 캐쉬와 연관이 없으면 이전상태로 돌려도 무관
		if(AUCTION_ITEM(pAuction->m_iType))
		{
			pAuction->UnsetBlock(); 
			return DEFAULT_ERROR_ID ;
		}

		SC_ERROR("Proc_AUCTION_DS_CANCEL !iResult \n");
		WriteAuctionError(stAuction);

	}
	
	// 입찰자에게 SC_FINISH 전송및 메일날림
	CAuctionMain::ProcAuctionFinish4Bidder(&stAuction, mailInfo);
	CAuctionMain::Log_Auction_Cancel_Bid(&stAuction);

	//// 입찰2순위자에게 관리리스트에서 제거 하라는 패킷전송. 
	CAuctionMain::SendPacket_AUCTION_GM_BIDDEL(&stAuction.stBidder2nd, stAuction.iAuctionID);

	// 로그
	CAuctionMain::Log_Auction_Cancel(&stAuction);

	// 삭제
	if(!pAuctionArchive->Del(stAuction.iAuctionID)) 
	{
		return DEFAULT_ERROR_ID;
	}

	SendPacket_AUCTION_BG_CANCEL(pSessionContext, 0, pstFinish, &mailInfo2, &stAuction.stUpItem);

	return 0;
}

// 게임 서버쪽으로 정보를 보낸다
void CAuctionMain::SendPacket_AUCTION_BG_CANCEL(CSessionContext* pSessionContext, GLOBAL_STRING_ID iErrorID, AUCTION_FINISH* pstFinish, MAIL_INFO_SS* pMail, DBPCItem* pItem)
{
	if(!pSessionContext)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_AUCTION_DS_CANCEL -- if(!pSessionContext)\n");
		SC_ERROR(szError);
		sprintf(szError, "   UserID(%u) Cate(%d) AuctionID(%I64d),  \n",  pstFinish->iUserID, pstFinish->iCategory, pstFinish->iAuctionID);
		SC_ERROR(szError);
		return ;
	}

	CPacketComposer packet(AUCTION_BG_CANCEL); 
	packet << iErrorID; 
	packet.PushBack(pstFinish,sizeof(AUCTION_FINISH));
	if(!iErrorID)
	{
		packet.PushBack(pMail,sizeof(MAIL_INFO_SS));
		packet.PushBack(pItem,sizeof(DBPCItem));
	}
	SENDPACKET_PLAINTEXT(packet);
}


// 입찰자의 입찰내역 보내기
GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_GB_INFO_4BIDDER(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	DECLARE_STRUCT(AUCTION_SS, szAuction) ;
	
	if(!GetAuctionManager()->IsStarted()) return AUCTION_ERROR_NOT_OPENED;

	// 각카테고리별로 메세지 보내기
	GetAuctionManager()->SendPacketBidList(pSessionContext,iInstanceID, iCharID);

	SendPacket_AUCTION_BG_INFO_4BIDDER(pSessionContext,iInstanceID,  0);
	
	return 0;
}

// 게임 서버쪽으로 정보를 보낸다
void CAuctionMain::SendPacket_AUCTION_BG_INFO_4BIDDER(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID,GLOBAL_STRING_ID iErrorID)
{
	CPacketComposer packet(AUCTION_BG_INFO_4BIDDER); 
	packet << iInstanceID;
	packet << iErrorID; 
	SENDPACKET_PLAINTEXT(packet);
}

// 본인등록내역
GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_GB_INFO_4SELLER(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID)
{
	DECLARE_STRUCT(AUCTION_SS, szAuction) ;
	
	if(!GetAuctionManager()->IsStarted()) return AUCTION_ERROR_NOT_OPENED;

	// 각카테고리별로 메세지 보내기
	GetAuctionManager()->SendPacketSellList(pSessionContext,iInstanceID, iCharID);

	SendPacket_AUCTION_BG_INFO_4SELLER(pSessionContext, iInstanceID, 0);
	
	return 0;
}

// 게임 서버쪽으로 정보를 보낸다
void CAuctionMain::SendPacket_AUCTION_BG_INFO_4SELLER(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, GLOBAL_STRING_ID iErrorID)
{
	CPacketComposer packet(AUCTION_BG_INFO_4SELLER); 
	packet << iInstanceID;
	packet << iErrorID; 
	SENDPACKET_PLAINTEXT(packet);
}

// 입찰취소메일 (입찰자)
// 보낸이 : 판매자
// 받는이 : 이전입찰자
void CAuctionMain::MakeMAIL_INFO_SS4AuctionCancel4Bidder(MAIL_TYPE eMailType, AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	_tcsncpy(tMail.szSender, pstAuction->stSeller.szCharName, LEN_NAME);
	tMail.iSenderUserID = pstAuction->stSeller.iUserID;
	tMail.iSenderCharID = pstAuction->stSeller.iCharID;

	_tcsncpy(tMail.szReceiver, pstAuction->stBidder1st.szCharName, LEN_NAME);
	tMail.iReceiverUserID = pstAuction->stBidder1st.iUserID;
	tMail.iReceiverCharID = pstAuction->stBidder1st.iCharID;

	if(AUCTION_ITEM( pstAuction->iType) || AUCTION_CASH( pstAuction->iType)) // 입찰금 종류가 ely인경우만
	{
		tMail.uiEly = pstAuction->iBidPrice1; // 이전 입찰자의 입찰금액
	}

	tMail.iType = (UINT8) eMailType;

	sprintf(tMail.szMemo, "%d_0_0_%I64d_0_0", pstAuction->iType, pstAuction->iBidPrice1);
}

// 경매완료(판매자)
// 보낸이 : 구매자
// 받는이 : 판매자
void CAuctionMain::MakeMAIL_INFO_SS4AuctionSell(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	_tcsncpy(tMail.szSender, pstAuction->stBidder1st.szCharName, LEN_NAME);
	tMail.iSenderUserID = pstAuction->stBidder1st.iUserID;
	tMail.iSenderCharID = pstAuction->stBidder1st.iCharID;

	_tcsncpy(tMail.szReceiver, pstAuction->stSeller.szCharName, LEN_NAME);
	tMail.iReceiverUserID = pstAuction->stSeller.iUserID;
	tMail.iReceiverCharID = pstAuction->stSeller.iCharID;

	if(AUCTION_ITEM(pstAuction->iType) || AUCTION_CASH(pstAuction->iType)) // 입찰금 종류가 ely인경우만
	{
		tMail.uiEly = pstAuction->iBidPrice1; // 입찰자의 입찰금액
	}

	tMail.iType = MAIL_TYPE_AUCTION_SELL;

	__int64 iPrice = pstAuction->iBidPrice1 - pstAuction->iBidFee;

	sprintf(tMail.szMemo, "%d_%I64d_%I64d_%I64d_%d_%d", 
		pstAuction->iType, pstAuction->iBidPrice1, pstAuction->iBidFee, iPrice, pstAuction->stUpItem.ItemData.iItemID, pstAuction->stPoint.SellPoint );
}


// 경매낙찰(구매자용)
// 보낸이 : 판매자
// 받는이 : 구매자
void CAuctionMain::MakeMAIL_INFO_SS4AuctionBuy(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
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
                                                                                                                                                                                                             
	tMail.iType = MAIL_TYPE_AUCTION_BUY;

	sprintf(tMail.szMemo, "%d_%d_%d_%d_%d_%d", pstAuction->iType, pstAuction->stPoint.SellPoint, pstAuction->stPoint.FeePoint, pstAuction->stPoint.SellPoint-pstAuction->stPoint.FeePoint, pstAuction->stUpItem.ItemData.iItemID, pstAuction->stPoint.SellPoint);
}
// 경매취소 (판매자)
// 보낸이 : 판매자
// 받는이 : 판매자
void CAuctionMain::MakeMAIL_INFO_SS4AuctionCancel4Seller(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail, MAIL_TYPE iMailType)
{
	_tcsncpy(tMail.szSender, pstAuction->stSeller.szCharName, LEN_NAME);	// 보낸이
	tMail.iSenderUserID = pstAuction->stSeller.iUserID;
	tMail.iSenderCharID = pstAuction->stSeller.iCharID;

	_tcsncpy(tMail.szReceiver, pstAuction->stSeller.szCharName, LEN_NAME);  // 받는이
	tMail.iReceiverUserID = pstAuction->stSeller.iUserID;
	tMail.iReceiverCharID = pstAuction->stSeller.iCharID;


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

	tMail.iType = (UINT8)iMailType; 

	sprintf(tMail.szMemo, "%d_%d_0_%d_0_0", pstAuction->iType, pstAuction->stPoint.SellPoint, pstAuction->stPoint.SellPoint);
}

bool CAuctionMain::SendPacket_AUCTION_SD_CANCEL(UINT32 uiSessionIDForGS, AUCTION_FINISH* pstFinish, AUCTION_SS* pszAuction, MAIL_INFO_SS* pstMail2, MAIL_INFO_SS* pstMail3)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB || !pGameDB->IsConnected()) 
	{
		SC_ERROR("Error : DB Disconnected!!\n");
		return false;
	}

	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(AUCTION_SD_CANCEL);
	*pMsg << uiSessionIDForGS;
	pMsg->PushBack(pstFinish,sizeof(AUCTION_FINISH));
	pMsg->PushBack(pszAuction,sizeof(AUCTION_SS));
	pMsg->PushBack(pstMail2,sizeof(MAIL_INFO_SS)); //입찰취소자
	pMsg->PushBack(pstMail3,sizeof(MAIL_INFO_SS)); //판매자
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}
}

//	종료시 이전입찰자에게 입찰정보삭제
//AUCTION_BM_BIDDEL,
// GU_ID			iObjectGUID;						// 게임오브젝트아이디
// GLOBAL_STRING_ID	iErrorID;							// 에러아이디
// __int64			iAuctionID;							// 경매키

void CAuctionMain::SendPacket_AUCTION_GM_BIDDEL(AUCTION_CHAR* pUserInfo, __int64 iAuctionID)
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


// 등록자가 경매취소시 입찰자 처리
// 메일전송 
void CAuctionMain::ProcAuctionFinish4Bidder(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	if(pstAuction)
	{
		if(!pstAuction->stBidder1st.iUserID) return;

		// Mail 전송
		DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
		SendPacket_MAILBOX_GM_NEWMAIL(pstAuction->stBidder1st.iUserID, pstAuction->stBidder1st.iCharID, tMail, containerItem) ;

		UINT8 iRefreshCash = 0;
		if(AUCTION_ELY(pstAuction->iType)) iRefreshCash = 1;

		SendPacket_AUCTION_GM_FINISH(&pstAuction->stBidder1st, 0, pstAuction->iAuctionID, iRefreshCash);
	}
}

// 낙찰시 구매자처리
// 메일전송 
void CAuctionMain::ProcAuctionFinish4Buyer(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	if(pstAuction)
	{
		// Mail 전송
		DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
		containerItem.SlotInfo.ContainerType = (CONTAINER_TYPE)pstAuction->stUpItem.ContainerInfo.ContainerType;
		containerItem.SlotInfo.SlotIndex = (UINT8)pstAuction->stUpItem.ContainerInfo.SlotIndex;
		ConvertItemDataToItem(&pstAuction->stUpItem.ItemData, &containerItem.Item);

		SendPacket_MAILBOX_GM_NEWMAIL(pstAuction->stBidder1st.iUserID ,pstAuction->stBidder1st.iCharID, tMail, containerItem) ;

		UINT8 iRefreshCash = 0;
		if(AUCTION_CASH(pstAuction->iType)) iRefreshCash = 1;

		SendPacket_AUCTION_GM_FINISH_SELL(&pstAuction->stBidder1st, &pstAuction->stBidder1st, pstAuction->iAuctionID, iRefreshCash);
	}
}

// 경매낙찰시 판매자 처리
// 메일전송 
// 경매종료
void CAuctionMain::ProcAuctionFinish4Seller(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail)
{
	if(pstAuction)
	{
		// Mail 전송
		DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
		SendPacket_MAILBOX_GM_NEWMAIL(pstAuction->stSeller.iUserID, pstAuction->stSeller.iCharID, tMail, containerItem) ;
	
		UINT8 iRefreshCash = 0;
		if(AUCTION_ELY(pstAuction->iType)) iRefreshCash = 1;

		SendPacket_AUCTION_GM_FINISH_SELL(&pstAuction->stSeller, &pstAuction->stBidder1st,  pstAuction->iAuctionID, iRefreshCash);
	}
}
void CAuctionMain::SendPacket_MAILBOX_GM_NEWMAIL(UINT32 uiReceiverUserID,UINT32 uiReceiverCharID,_MAIL_HEADER_ATTACHMENT_SS& mailHeaderInfo,CONTAINER_ITEM& containerItem)
{
	// GS ==> MS : NewMail_Alert
	CPacketComposer packet(GM_MAILBOX_NEWMAIL);
	packet << uiReceiverUserID;
	packet << uiReceiverCharID;
	packet.PushBack(&mailHeaderInfo,sizeof(MAIL_HEADER_ATTACHMENT_SS));
	packet.PushBack(&containerItem,sizeof(CONTAINER_ITEM));
	packet << g_WorldID;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CAuctionMain::SendPacket_AUCTION_GM_FINISH(AUCTION_CHAR* pUserInfo,GLOBAL_STRING_ID iErrorID,  __int64 iAuctionID, UINT8 iRefreshCash /*= 0*/)
{
	CPacketComposer packet(AUCTION_GM_FINISH);		
	packet.PushBack(pUserInfo, sizeof(AUCTION_CHAR));
	packet << iErrorID ;
	packet << iAuctionID;
	packet << iRefreshCash;
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}

void CAuctionMain::SendPacket_AUCTION_GM_FINISH_SELL(AUCTION_CHAR* pUserInfo,  AUCTION_CHAR* pBuyerInfo, __int64 iAuctionID, UINT8 iRefreshCash /*= 0*/)
{
	CPacketComposer packet(AUCTION_GM_FINISH_SELL);		
	packet.PushBack(pUserInfo, sizeof(AUCTION_CHAR));
	packet << iAuctionID;
	packet << iRefreshCash;
	packet.PushBack(pBuyerInfo, sizeof(AUCTION_CHAR));
	g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
//----------------------------------------------------------
// 낙찰처리
// 판매자에게 입찰금주고 
// 입찰자에게 등록물품줌
// 입찰2순위자에게 BIDDEL

bool CAuctionMain::ProcFinishSell(AUCTION_SS& stAuction)
{
	// 판매자 Mail 만들기
	DECLARE_STRUCT(MAIL_INFO_SS, stMail4Seller);
	CAuctionMain::MakeMAIL_INFO_SS4AuctionSell(&stAuction, stMail4Seller);

	// Mail 만들기 ( 구매자용)
	DECLARE_STRUCT(MAIL_INFO_SS, stMail4Buyer);
	CAuctionMain::MakeMAIL_INFO_SS4AuctionBuy(&stAuction, stMail4Buyer);


	// 아이템 위치변경
	if(AUCTION_ITEM(stAuction.iType))
	{
		stAuction.stUpItem.ContainerInfo.ContainerType = CONTAINER_MAILBOX;
		// GS->DB
		return SendPacket_AUCTION_SD_FINISH_SELL(stAuction, stMail4Seller, stMail4Buyer);
	}
	else
	{
		// 캐쉬잡 등록
		CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
		if(!pMsg) return false;

		unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
		pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_ACCEPT), stAuction.stSeller.szAccountName, stAuction.stSeller.iCharID); // 소유자는 의미가 없음
		pMsg->PushBack(&stAuction,			sizeof(AUCTION_SS));
		pMsg->PushBack(&stMail4Seller,			sizeof(MAIL_INFO_SS));
		pMsg->PushBack(&stMail4Buyer,			sizeof(MAIL_INFO_SS));

		if(!GetCashJobManager()->AddCashJob(pMsg))
		{
			GetCashJobManager()->Free(pMsg);
			return false;
		}

		
		int iOz = 0;
		int iMile = 0;

		DECLARE_VAR(TCHAR, szBillingKey, LEN_BILLING_KEY);
		int iFee = 0;

		TCHAR* pszUseAccount = NULL;
		TCHAR* pszRecvAccount = NULL;

		if(AUCTION_CASH(stAuction.iType))
		{
			// 판매자 -> 입찰자
			pszRecvAccount = stAuction.stBidder1st.szAccountName;
			pszUseAccount = stAuction.stSeller.szAccountName;

			if(	stAuction.iType == AUCTION_TYPE_CASH_BY_ELY)
				iOz = stAuction.stPoint.SellPoint ;
			else 
				iMile = stAuction.stPoint.SellPoint ;

			iFee = stAuction.stPoint.FeePoint;
			memcpy(szBillingKey, stAuction.stSeller.szBillingKey, LEN_BILLING_KEY);

		}
		else
		{

			//입찰자 -> 판매자
			pszRecvAccount = stAuction.stSeller.szAccountName;
			pszUseAccount = stAuction.stBidder1st.szAccountName;

			if(	stAuction.iType == AUCTION_TYPE_ELY_BY_CASH)
				iOz = stAuction.iBidPrice1 ;
			else 
				iMile = stAuction.iBidPrice1 ;

			iFee = stAuction.iBidFee;
			memcpy(szBillingKey, stAuction.stBidder1st.szBillingKey, LEN_BILLING_KEY);
		}

		// 구매자에게 캐쉬건내기
		if(0 != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_ACCEPT, pszUseAccount, szBillingKey,  iOz, iMile, iFee, GET_AUCTION_LIMITED_TIME(stAuction.iRemainTime), pszRecvAccount))
		{
			// 에러인 경우
			CCashJobMsg tCashJob;
			GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
			return false;
		}

	}

	return true;
}

bool CAuctionMain::SendPacket_AUCTION_SD_FINISH_SELL(AUCTION_SS& stAuction, MAIL_INFO_SS& stMail4Seller, MAIL_INFO_SS& stMail4Buyer)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB || !pGameDB->IsConnected()) 
	{
		SC_ERROR("Error : DB Disconnected!!\n");
		return false;
	}

	// GS->DB
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(AUCTION_SD_FINISH_SELL);
	pMsg->PushBack(&stAuction,sizeof(AUCTION_SS));
	pMsg->PushBack(&stMail4Seller,sizeof(MAIL_INFO_SS)); // 판매자
	pMsg->PushBack(&stMail4Buyer,sizeof(MAIL_INFO_SS)); // 입찰자
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}
	return true;
}

GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_DS_FINISH_SELL(UINT8 iResult, AUCTION_SS& stAuction, MAIL_INFO_SS& mailInfo, MAIL_INFO_SS& mailInfo2)
{
	// 갱신
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(stAuction.iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	if(!iResult)
	{
		CAuction *pAuction = pAuctionArchive->Get(stAuction.iAuctionID) ;

		// 이미 팔렸거나 취소되서 사라진 경우
		if(!pAuction) return AUCTION_ERROR_NOT_EXIST;

		// 올린물건이 캐쉬와 연관이 없으면 이전상태로 돌려도 무관
		if(AUCTION_ITEM(pAuction->m_iType))
		{
			pAuction->UnsetBlock(); 
			return 0 ;
		}
	}
	
	// 판매자 SC_FINISH 전송 및 메일날림
	CAuctionMain::ProcAuctionFinish4Seller(&stAuction, mailInfo);
	CAuctionMain::Log_Auction_Success_Seller(&stAuction);

	// 낙찰자 SC_FINISH 전송 및 메일
	CAuctionMain::ProcAuctionFinish4Buyer(&stAuction, mailInfo2);
	//if(AUCTION_ELY(stAuction.iType)) 
		CAuctionMain::Log_Auction_Success_Buyer(&stAuction);

	//// 입찰2순위자에게 관리리스트에서 제거 하라는 패킷전송. 
	CAuctionMain::SendPacket_AUCTION_GM_BIDDEL(&stAuction.stBidder2nd, stAuction.iAuctionID);

	// 삭제
	if(!pAuctionArchive->Del(stAuction.iAuctionID))
	{
		SC_ERROR("Proc_AUCTION_DS_FINISH_SELL !pAuctionArchive->Del \n");
		WriteAuctionError(stAuction);
	}
	return 0;
}

void CAuctionMain::ConvertItemDataToItem(const ITEM_DATA* pItemData, ITEM *pItem)
{
	pItem->iItemID		= pItemData->iItemID;			// 아이템 아이디
	pItem->iStackCount	= pItemData->iStackCount;		// 아이템 갯수
	pItem->iLifeTime	= pItemData->iLifeTime;
	pItem->iRare		= pItemData->iRare;				// 레어도
	pItem->iItemNo		= pItemData->iItemNo;
	pItem->iBackPrice	= pItemData->iBackPrice;	
	pItem->iOptPoint	= pItemData->iOptPoint;
	pItem->iItemExp		= pItemData->iItemExp;
	pItem->iItemSP		= pItemData->iItemSP;

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		pItem->Opt[i] = pItemData->Opt[i];	// 옵션
	}
}

//----------------------------------------------------------
// 유찰처리
// 판매자에게 등록취소 
// 입찰자없음

bool CAuctionMain::ProcFinishCancel(AUCTION_SS& stAuction)
{
	// 판매자 Mail 만들기
    DECLARE_STRUCT(MAIL_INFO_SS, stMail1);
	MakeMAIL_INFO_SS4AuctionCancel4Seller(&stAuction, stMail1, MAIL_TYPE_AUCTION_EXPIRED );

	if(AUCTION_ITEM(stAuction.iType))
	{
		// 아이템 위치변경
		stAuction.stUpItem.ContainerInfo.ContainerType = CONTAINER_MAILBOX;
	}
	else if(AUCTION_CASH(stAuction.iType)) // 등록자에게 돌려줌
	{
		// 캐쉬잡 등록
		CCashJobMsg *pMsg = GetCashJobManager()->AllocCashJobMsg();
		if(!pMsg) return false;

		unsigned int iSeqID = g_Connector2OSP.GetNextSequenceID();
		pMsg->Init(iSeqID, (CASHSHOP_JOB)(AUCTION_JOB_FINISH_CANCEL), stAuction.stSeller.szAccountName, stAuction.stSeller.iCharID);
		pMsg->PushBack(&stAuction,			sizeof(AUCTION_SS));
		pMsg->PushBack(&stMail1,			sizeof(MAIL_INFO_SS));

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

		// 구매자에게 캐쉬건내기
		if(0 != Proc_AUCTION_CS_CASH(iSeqID, TRADE_AUCTION_CANCEL, stAuction.stSeller.szAccountName, stAuction.stSeller.szBillingKey,  iOz, iMile, stAuction.stPoint.FeePoint, GET_AUCTION_LIMITED_TIME(stAuction.iRemainTime), stAuction.stSeller.szAccountName))
		{
			// 에러인 경우
			CCashJobMsg tCashJob;
			GetCashJobManager()->PopCashJob(iSeqID, &tCashJob);
			return false;
		}
		return true;
	}

	// GS->DB
	return SendPacket_AUCTION_SD_FINISH_CANCEL(stAuction, stMail1);
}

bool CAuctionMain::SendPacket_AUCTION_SD_FINISH_CANCEL(AUCTION_SS& stAuction, MAIL_INFO_SS& stMail1)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB || !pGameDB->IsConnected()) 
	{
		SC_ERROR("Error : DB Disconnected!!\n");
		return false;
	}

	// GS->DB
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(AUCTION_SD_FINISH_CANCEL);
	pMsg->PushBack(&stAuction,sizeof(AUCTION_SS));
	pMsg->PushBack(&stMail1,sizeof(MAIL_INFO_SS)); // 판매자
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}
	return true;
}

GLOBAL_STRING_ID CAuctionMain::Proc_AUCTION_DS_FINISH_CANCEL(UINT8 iResult, AUCTION_SS& stAuction, MAIL_INFO_SS& mailInfo)
{
	// 갱신
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(stAuction.iCategory);
	if(!pAuctionArchive) return DEFAULT_ERROR_ID;

	if(!iResult)
	{
		CAuction *pAuction = pAuctionArchive->Get(stAuction.iAuctionID) ;
		// 이미 팔렸거나 취소되서 사라진 경우
		if(!pAuction) return AUCTION_ERROR_NOT_EXIST;

		// 올린물건이 캐쉬와 연관이 없으면 이전상태로 돌려도 무관
		if(!AUCTION_CASH(pAuction->m_iType))
		{
			pAuction->UnsetBlock(); 
			return 0 ;
		}
	}
	
	// 판매자 SC_FINISH 전송 및 메일날림
	// Mail 전송
	DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
	ConvertItemDataToItem(&stAuction.stUpItem.ItemData, &containerItem.Item);
	SendPacket_MAILBOX_GM_NEWMAIL(stAuction.stSeller.iUserID, stAuction.stSeller.iCharID, mailInfo, containerItem) ;

	UINT8 iRefreshCash = 0;
	if(AUCTION_CASH(stAuction.iType)) iRefreshCash = 1;
	SendPacket_AUCTION_GM_FINISH(&stAuction.stSeller, 0, stAuction.iAuctionID, iRefreshCash);

	CAuctionMain::Log_Auction_Fail(&stAuction);

	// 삭제
	if(!pAuctionArchive->Del(stAuction.iAuctionID))
	{
		SC_ERROR("Proc_AUCTION_DS_FINISH_CANCEL !pAuctionArchive->Del \n");
		WriteAuctionError(stAuction);
	}
	
	return 0;
}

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
// szBillingKey		: 경매등록으로 생기는 contextID
////////////////////////////////////////////////////////////////////////////////

int CAuctionMain::Proc_AUCTION_CS_CASH(int iSeqID, OSP_TRADE eOSPTrade, TCHAR* pszUseAccountID, char* szBillingKey, int iOz, int iMile, int iFee, int iPeriod,
								  TCHAR* pszBuyAccountID)

{
	if((iOz > 0 && iMile > 0 ) || (iOz <=0 && iMile <= 0))
		return -1;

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
		return -1;
	}
	return 0;
}

void CAuctionMain::Proc_AUCTION_JOB_ACCEPT(TCHAR* szBillingKey, int iError, const TCHAR *pBuffer)
{
	DECLARE_STRUCT(AUCTION_SS,	stAuction);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail4Seller);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail4Buyer);

	GETDATA2(&stAuction,			sizeof(AUCTION_SS));
	GETDATA2(&stMail4Seller,		sizeof(MAIL_INFO_SS));
	GETDATA2(&stMail4Buyer,			sizeof(MAIL_INFO_SS));

	if(iError)
	{
		// 블럭해제해줌
		GetAuctionManager()->UnsetBlock(stAuction.iCategory, stAuction.iAuctionID);
		GetAuctionManager()->SetFail(stAuction.iCategory, stAuction.iAuctionID);

		SC_ERROR("Proc_AUCTION_JOB_ACCEPT iError \n");
		WriteAuctionError(stAuction);
		return ;
	}

	// 아이템 위치변경
	if(!SendPacket_AUCTION_SD_FINISH_SELL(stAuction, stMail4Seller, stMail4Buyer))
	{
		SC_ERROR("Proc_AUCTION_JOB_ACCEPT !SendPacket_AUCTION_SD_FINISH_SELL \n");
		WriteAuctionError(stAuction);
	}
	return ;
}

// Cash를 팔경우 : 판매자에게 돌려준 경우임
void CAuctionMain::Proc_AUCTION_JOB_FINISH_CANCEL(TCHAR* szBillingKey, int iError, const TCHAR *pBuffer)
{
	DECLARE_STRUCT(AUCTION_SS,	stAuction);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail4Seller);

	GETDATA2(&stAuction,			sizeof(AUCTION_SS));
	GETDATA2(&stMail4Seller,		sizeof(MAIL_INFO_SS));

	if(iError)
	{
		// 블럭해제해줌
		GetAuctionManager()->UnsetBlock(stAuction.iCategory, stAuction.iAuctionID);
		GetAuctionManager()->SetFail(stAuction.iCategory, stAuction.iAuctionID);

		SC_ERROR("Proc_AUCTION_JOB_FINISH_CANCEL iError \n");
		WriteAuctionError(stAuction);

		return ;
	}

	// 아이템 위치변경
	if(!SendPacket_AUCTION_SD_FINISH_CANCEL(stAuction, stMail4Seller))
	{
		SC_ERROR("Proc_AUCTION_JOB_FINISH_CANCEL !SendPacket_AUCTION_SD_FINISH_CANCEL\n");
		WriteAuctionError(stAuction);
	}
	return ;
}

// 등록취소를 요청한 경우
void CAuctionMain::Proc_AUCTION_JOB_CANCEL(TCHAR* szBillingKey, int iError, const TCHAR *pBuffer)
{
	DECLARE_STRUCT(AUCTION_SS,	stAuction);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail4Seller);
	DECLARE_STRUCT(MAIL_INFO_SS, stMail4Bidder);
	DECLARE_STRUCT(AUCTION_FINISH, stFinish);
	int iSessionID = 0;

	GETDATA2(&stAuction,			sizeof(AUCTION_SS));
	GETDATA2(&stMail4Seller,		sizeof(MAIL_INFO_SS));
	GETDATA2(&stMail4Bidder,		sizeof(MAIL_INFO_SS));
	GETDATA2(&stFinish,			sizeof(AUCTION_FINISH));
	GETVALUE2(iSessionID);

	if(iError)
	{
		// 블럭해제해줌
		GetAuctionManager()->UnsetBlock(stAuction.iCategory, stAuction.iAuctionID);
		CSessionContext* pSessionContext = GetSessionMgr2()->Find(iSessionID);
		if(pSessionContext) SendPacket_AUCTION_BG_CANCEL(pSessionContext, iError, &stFinish, NULL, NULL);
		return ;
	}

	// gs->db
	if(!SendPacket_AUCTION_SD_CANCEL(iSessionID, &stFinish, &stAuction, &stMail4Bidder, &stMail4Seller))
	{
		SC_ERROR("Proc_AUCTION_JOB_CANCEL !SendPacket_AUCTION_SD_CANCEL\n");
		WriteAuctionError(stAuction);
	}
	return ;
}

void CAuctionMain::WriteAuctionError(AUCTION_SS& stAuction)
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

void CAuctionMain::Log_Item_Base(TCHAR* pszAccount, TCHAR* pszCharName,	int iLogType, UINT uiItemID, UINT64 uiSerialNO, int eItemLogType, COSPPacket4Log& log)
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

	log.PushBack("-");					// with_ip_addr

	_stprintf(szBuf,"%02d-%02d", 0, 0);				// "99-99" (StageID-MapGroupID)
	log.PushBack(szBuf);				
	_stprintf(szBuf,"000-%06d-%06d",0, 0);		// "999-999999-999999" (MapID-X-Y)
	log.PushBack(szBuf);
}

void CAuctionMain::Log_Item_Ex(COSPPacket4Log& log, TCHAR* pszAccount, TCHAR* pszCharName, UINT64 nCount)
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

	log.PushBack("-");					// with_ip_addr

	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Count=[%I64d] ", nCount);

	log.PushBack(szBuf);
}
void CAuctionMain::Log_Item_Cash(COSPPacket4Log& log, TCHAR* pszAccount, UINT iOz, UINT iMile, UINT64 nCount)
{
	if(!pszAccount)
	{
		log.PushBack("-");					// with_account_id
	}
	else
	{
		log.PushBack(pszAccount);
	}

	log.PushBack(iOz);
	log.PushBack(iMile);

	// ETC
	TCHAR szBuf[MAX_PATH] = {0,};
	_stprintf(szBuf,"Count=[%I64d] ",nCount);

	log.PushBack(szBuf);
}

void CAuctionMain::Log_Auction_Cancel(AUCTION_SS *pstAuction )
{
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::CANCEL_AUCTION;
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
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_CANCEL_AUCTION;
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, NULL, iOz, iMile, iCount);
	}
	else
	{
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, NULL, NULL, iCount);
	}
	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

void CAuctionMain::Log_Auction_Fail(AUCTION_SS *pstAuction )
{
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::FAIL_AUCTION;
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
		iItemID = OSP_ITEMID_MILE;
		iMile = iCount;
	}
	
	COSPPacket4Log log;	
	if(bCash)
	{
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_FAIL_AUCTION;
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, NULL, iOz, iMile, iCount);
	}
	else
	{
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, NULL, NULL, iCount);
	}

	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

// 최고입찰자: stBidder1st
void CAuctionMain::Log_Auction_Cancel_Bid(AUCTION_SS *pstAuction)
{
	if(!pstAuction->stBidder1st.iUserID) return ;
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
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, NULL, iOz,iMile, iCount);
	}
	else
	{
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, NULL, NULL, iCount);
	}

	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

// 즉구
void CAuctionMain::Log_Auction_Success_Seller(AUCTION_SS *pstAuction)
{
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::SUCCESS_AUCTION;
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
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_SUCCESS_AUCTION;
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName,  LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, pstAuction->stBidder1st.szCharName, iOz, iMile, iCount);
	}
	else
	{
		Log_Item_Base(pstAuction->stSeller.szAccountName, pstAuction->stSeller.szCharName,  LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName, iCount);
	}
	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}

void CAuctionMain::Log_Auction_Success_Buyer(AUCTION_SS *pstAuction)
{
	if(!pstAuction->stBidder1st.iUserID) return ;
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::SUCCESS_AUCTION;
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
		iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_SUCCESS_AUCTION;
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName,LOG_ITEM_CASHSHOP, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Cash(log, pstAuction->stSeller.szCharName, iOz, iMile, iCount );
	}
	else
	{
		Log_Item_Base(pstAuction->stBidder1st.szAccountName, pstAuction->stBidder1st.szCharName,LOG_ITEM, iItemID, pstAuction->iAuctionID,iLogType,log);
		Log_Item_Ex(log, pstAuction->stSeller.szAccountName,  pstAuction->stSeller.szCharName, iCount );
	}

	log.Finalize();
	if(!GetOSPLogConnector()->SendBuffer(log.GetBuffer(),log.GetLength()))
	{
		return ;
	}
}