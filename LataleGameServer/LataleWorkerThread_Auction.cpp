#include "stdafx.h"

#include "LataleGameLogicThread.h"
#include "ConnectorGS2BS.h"
#include "ConnectorGS2MS.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"
#include "../LataleGameLogic/AuctionInfo.h"
#include "../LataleGameLogic/CashJobMsg.h"
#include "../LataleGameLogic/CashJobManager.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2BS	g_Connector2BS;
extern CConnectorGS2MS	g_Connector2MS;


DEFINE_PACKET_PROC2(AUCTION_CS_CREATE, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	DECLARE_STRUCT(AUCTION_SS, stAuction);
	__int64		iEnrolPrice		= 0;				
	DECLARE_STRUCT(TRASH_ITEM, stUseItem);			
	ITEMNO		iUseItemNo		= 0;				

	GETVALUE(stAuction.iType		);					//거래타입(AUCTION_TYPE)		
	GETVALUE(stAuction.iDuration	);					//기간타입(AUCTION_DURATION )
	GETVALUE(stAuction.iStartPrice	);					//시작가
	GETVALUE(stAuction.iBuyOutPrice	);					//즉구가
	GETVALUE(iEnrolPrice			);					//등록수수료(Ely)
	GETDATA(&stUseItem, sizeof(TRASH_ITEM));			//필요아이템위치및 갯수(1)
	GETVALUE(iUseItemNo				);					//필요아이템키

	GLOBAL_STRING_ID iErrorID = 0;
	if(AUCTION_ITEM(stAuction.iType	))
	{
		DECLARE_STRUCT(CONTAINER_SLOT, stUpItemPos);
		ITEMNO				iUpItemNo = 0;
		GETDATA(&stUpItemPos, sizeof(CONTAINER_SLOT));
		GETVALUE(iUpItemNo);

		stAuction.stUpItem.ContainerInfo.ContainerType	= stUpItemPos.ContainerType;
		stAuction.stUpItem.ContainerInfo.SlotIndex		= stUpItemPos.SlotIndex;

		iErrorID = CPCMain::Proc_AUCTION_CS_CREATE(pPC, &stAuction, iEnrolPrice, &stUseItem);
	}
    else if(AUCTION_ELY(stAuction.iType	))
	{	
		GETDATA(&stAuction.stPoint, sizeof(AUCTION_GOODS_POINT));
		iErrorID = CPCMain::Proc_AUCTION_CS_CREATE_ELY(pPC, &stAuction, iEnrolPrice, &stUseItem);
	}
    else if(AUCTION_CASH(stAuction.iType	))
	{	
		GETDATA(&stAuction.stPoint, sizeof(AUCTION_GOODS_POINT));
		iErrorID = CPCMain::Proc_AUCTION_CS_CREATE_CASH(pPC, &stAuction, iEnrolPrice, &stUseItem);
	}
	
	if(iErrorID)
	{
		CPCMain::SendPacket_AUCTION_SC_CREATE(pPC, iErrorID,NULL, NULL, NULL);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(AUCTION_DS_CREATE)
{
	UINT8			iResult = 0;
	INSTANCE_ID		InstanceID;
	__int64			iCurrEly = 0;

	DECLARE_STRUCT(AUCTION_SS,		stAuction);
	DECLARE_STRUCT(DBPCItem,		tConsumeItem);
	DECLARE_STRUCT(TRASH_ITEM,		tTrashItem);
	DECLARE_STRUCT(TRASH_ITEM,		tUpTrashItem);

	GETVALUE(iResult);
	GETVALUE(InstanceID);
	GETVALUE(iCurrEly);
	GETDATA(&stAuction, sizeof(stAuction));
	GETDATA(&tConsumeItem, sizeof(tConsumeItem));
	GETDATA(&tTrashItem, sizeof(tTrashItem));
	GETDATA(&tUpTrashItem, sizeof(tUpTrashItem));

	if(!iResult)
	{
		SC_ERROR("DEFINE_PACKET_PROC(AUCTION_DS_CREATE) if(!iResult) \n");
		CPCMain::WriteAuctionError(stAuction);
		return ;
	}

	// GS->BS
	CPCMain::SendPacket_AUCTION_GB_CREATE(&stAuction);

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		CPCMain::Log_Auction_Create(&stAuction, NULL, 0, 0, 0, 0, 0);
		return ;
	}
	else
	{
		// Log
		CPCMain::Log_Auction_Create(&stAuction, pPC->GetPeerIPAddress(), 
			pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetPosX(), pPC->GetPosY(), pPC->GetMoney());
		CPCMain::Proc_AUCTION_DS_CREATE(pPC, &stAuction, &tConsumeItem, &tTrashItem, &tUpTrashItem);
		pPC->UnsetBlock();
	}
}
DEFINE_PACKET_END()
//-----------------------------------------------------------------------------
// 입찰 ( 패킷순서)
// 1. GS : 클라이언트 요청처리
// 2. GB_REQ : 즉구가 및 경매 물건 상태 체크
// 3. BG_REQ : 돈등을 빼고 DB 데이타( 경매 및 우편) 만들기
// 4. SD : 디비처리
// 5. DS : 구매자(SC/MAIL) 이전입찰자(상회입찰Mail) 전전입찰자( BIDDEL) 
// 6. GB : 결과 동기화	
//-----------------------------------------------------------------------------
DEFINE_PACKET_PROC2(AUCTION_CS_BID, pPC)
{	
	CLTAutoPtr<CPC> apPC(pPC);

	DECLARE_STRUCT(AUCTION_BID,	stBid);

	GETVALUE(stBid.iAuctionID);
	GETVALUE((int&)stBid.iCategory);
	GETVALUE(stBid.iBidPrice);
	stBid.iInstanceID	= pPC->GetID();
	stBid.iUserID		= pPC->GetUserID();

	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_BID_REQ);
		packet.PushBack(&stBid, sizeof(AUCTION_BID));
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return ;
	}

	CPCMain::SendPacket_AUCTION_SC_BID(pPC, AUCTION_ERROR_NOT_OPENED, NULL);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(AUCTION_DS_BID)
{
	UINT8			iResult = 0;
	INSTANCE_ID		InstanceID;
	__int64			iCurrEly = 0;

	DECLARE_STRUCT(AUCTION_SS,	stAuction) ;
	DECLARE_STRUCT(AUCTION_CHAR, stBidder3);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail);

	GETVALUE(iResult);
	GETVALUE(InstanceID);
	GETVALUE(iCurrEly);
	GETDATA(&stAuction, sizeof(stAuction));
	GETDATA(&stBidder3, sizeof(AUCTION_CHAR));
	GETDATA(&tMail, sizeof(MAIL_INFO_SS));

	if(!iResult)
	{
		SC_ERROR("DEFINE_PACKET_PROC(AUCTION_DS_BID) if(!iResult) \n");
		CPCMain::WriteAuctionError(stAuction);
		return ;
	}

	// 옥션서버에 입찰자 동기화
	CPCMain::SendPacket_AUCTION_GB_BID(stAuction);

	// 이전입찰자에게 SC_BID 전송및 메일날림
	CPCMain::ProcAuctionOutBid(&stAuction, tMail);
	CPCMain::Log_Auction_Cancel_Bid(&stAuction);

	// 판매자에게 입찰정보 갱신
	CPC *pSeller = GetPCMgr()->FindByUserID(stAuction.stSeller.iUserID);
	CLTAutoPtr<CPC> apSeller(pSeller);
	if(pSeller)
	{
		CPCMain::SendPacket_AUCTION_SC_BID(pSeller, 0,  &stAuction);
	}
	else
	{
		CPCMain::SendPacket_AUCTION_GM_BID(stAuction.stSeller, stAuction);
	}

	CPC *pPC = GetPCMgr()->Find(InstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		// Log
		CPCMain::Log_Auction_Bid(&stAuction, pPC->GetPeerIPAddress(), 
		pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetPosX(), pPC->GetPosY(), pPC->GetMoney());

		// 입찰자에게 패킷 전송
		CPCMain::SendPacket_AUCTION_SC_BID(pPC, 0, &stAuction);
		pPC->UnsetBlock();
	}
	else
	{
		CPCMain::Log_Auction_Bid(&stAuction, NULL, 0, 0, 0, 0, 0);
	}

	// 입찰 3순위자에게 관리리스트에서 제거 하라는 패킷전송. 
	CPCMain::SendPacket_AUCTION_SC_BIDDEL(&stBidder3, stAuction.iAuctionID);
}
DEFINE_PACKET_END()


//packet << uiResult;
//packet << InstanceID;
//packet.PushBack(&stKey, sizeof(AUCTION_KEY));
//packet.PushBack(&stAuction, sizeof(stAuction));
//packet.PushBack(&stBidder3, sizeof(AUCTION_CHAR));
//packet.PushBack(&tMail,sizeof(MAIL_INFO_SS));
//packet.PushBack(&tMail2,sizeof(MAIL_INFO_SS));

// 판매자에게 메일 / 종료
// 구매자에게 메일 / 종료
// 이전입찰자에게 메일 / 종료
// 전전입찰자에게 삭제 

DEFINE_PACKET_PROC(AUCTION_DS_BUYOUT)
{
	UINT8			iResult = 0;
	INSTANCE_ID		InstanceID;
	UINT8			iRefresh = 0;

	DECLARE_STRUCT(AUCTION_KEY,	stKey) ;
	DECLARE_STRUCT(AUCTION_SS,	stAuction) ;
	DECLARE_STRUCT(AUCTION_CHAR, stBidder3);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail2);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail3);

	GETVALUE(iResult);
	GETVALUE(InstanceID);
	GETVALUE(iRefresh);
	GETDATA(&stKey, sizeof(stKey));
	GETDATA(&stAuction, sizeof(stAuction));
	GETDATA(&stBidder3, sizeof(AUCTION_CHAR));
	GETDATA(&tMail, sizeof(MAIL_INFO_SS));	// 구매자
	GETDATA(&tMail2, sizeof(MAIL_INFO_SS)); // 이전입찰자
	GETDATA(&tMail3, sizeof(MAIL_INFO_SS)); // 판매자

	if(!iResult)
	{
		// 모든게 완성된상태에서 DB Write 만 실패한 경우이므로 로그처리 필수
		SC_ERROR("DEFINE_PACKET_PROC(AUCTION_DS_BUYOUT) if(!iResult) \n");
		CPCMain::WriteAuctionError(stAuction);

		// 경매서버 동기화
		CPCMain::SendPacket_AUCTION_GB_BUYOUT(0, 0, 0, stAuction, stKey);
		return ;
	}
	else
	{
		// 판매자에게 SC_FINISH 전송 및 메일날림
		CPCMain::ProcAuctionFinish4Seller(&stAuction, tMail3);
		CPCMain::Log_Auction_BuyOut_Seller(&stAuction);

		// 이전입찰자에게 SC_FINISH 전송및 메일날림
		CPCMain::ProcAuctionFinish4Bidder(&stAuction, tMail2);
		CPCMain::Log_Auction_Cancel_Bid(&stAuction);

		CHARID		 iCharID = 0;
		CPC *pPC = GetPCMgr()->Find(InstanceID);
		CLTAutoPtr<CPC> apPC(pPC);
		if(pPC)
		{
			iCharID = pPC->GetCharID();
			CPCMain::ProcAuctionFinish4Buyer(&stAuction, tMail);

			//if(AUCTION_ELY(stAuction.iType)) 
			{
				CPCMain::Log_Auction_BuyOut_Buyer(&stAuction, pPC->GetPeerIPAddress(), 
				pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetPosX(), pPC->GetPosY(), pPC->GetMoney());
			}

			CPCMain::SendPacket_AUCTION_SC_BUYOUT(pPC, 0, stAuction.iAuctionID);
			pPC->UnsetBlock();
			pPC->UnsetLogoutBlock();
		}
		else
		{
			CPCMain::Log_Auction_BuyOut_Buyer(&stAuction, NULL,0,0,0,0, 0);	
		}

		// 경매서버 동기화
		CPCMain::SendPacket_AUCTION_GB_BUYOUT(iRefresh, InstanceID, iCharID, stAuction, stKey);

		// 입찰 3순위자에게 관리리스트에서 제거 하라는 패킷전송. 
		CPCMain::SendPacket_AUCTION_SC_BIDDEL(&stBidder3, stAuction.iAuctionID);
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(AUCTION_CS_CANCEL, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	__int64	iAuctionID;									// 경매키
	int		iCategory;									// Item.ldt::AuctionCategory or 8000 이상
	DECLARE_STRUCT(AUCTION_FINISH,	stFinish);

	GETVALUE(stFinish.iAuctionID);
	GETVALUE((int&)stFinish.iCategory);
	stFinish.iInstanceID	= pPC->GetID();
	stFinish.iUserID		= pPC->GetUserID();

	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_CANCEL);
		packet.PushBack(&stFinish, sizeof(stFinish));
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return;
	}

	CPCMain::SendPacket_AUCTION_SC_CANCEL(pPC, AUCTION_ERROR_NOT_OPENED, stFinish.iAuctionID);
}
DEFINE_PACKET_END()


//-----------------------------------------------------------------------------
// 즉시 구매( 패킷순서)
// 1. GS : 클라이언트 요청처리
// 2. GB_REQ : 즉구가 및 경매 물건 상태 체크
// 3. BG_REQ : 돈등을 빼고 DB 데이타( 경매 및 우편) 만들기
// 4. SD : 디비처리
// 5. DS : 구매자(SC/MAIL) 이전입찰자(경매취소Mail) 전전입찰자( BIDDEL) 
// 6. GB : 결과 동기화	
//-----------------------------------------------------------------------------
// // __int64			iAuctionID;							// 경매키
// int				iCategory;							// Item.ldt::AuctionCategory or 8000 이상
// __int64			iBidPrice;							// 즉구가
// UINT8			iRefresh;							// 1: 갱신 0: 갱신안함
// int				iStartNumber;						// 몇번째것부터 더 받고 싶은지
// int				iCategory;							// 
// UINT8			iSortKey;							// AUCTION_SORT_ITEMKEY(유저가 지정하지 않은경우이면 기획서에 정한값)
// UINT8			IsAsc;								// 1: 오름차순 0: 내림차순
// iCategory < 8000
	// TCHAR			szItemName[MAX_ITEM_NAME+1];		// 아이템명
	// short			iItemLvMin;							// 아이템레벨이상: 기본 1
	// short			iItemLvMax;							// 아이템레벨이하: 기본 999 (검색가능 범위가 체크시 본인레벨까지)
	// UINT8			iItemQuility;						// 아이템품질
// iCategory >= 8000
	// int				iMinPoint;							// 전체검색일경우 iMinPoint iMaxPoint 0
	// int				iMaxPoint;

DEFINE_PACKET_PROC2(AUCTION_CS_BUYOUT, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	DECLARE_STRUCT(AUCTION_KEY,	stSearchKey);
	DECLARE_STRUCT(AUCTION_BID,	stBid);

	stBid.iInstanceID	= pPC->GetID();
	stBid.iUserID		= pPC->GetUserID();

	GETVALUE(stBid.iAuctionID);
	GETVALUE((int&)stBid.iCategory);
	GETVALUE(stBid.iBidPrice);
	GETVALUE(stBid.iRefresh);

	GETVALUE(stSearchKey.iStartNumber);
	GETVALUE(stSearchKey.iCategory);
	GETVALUE(stSearchKey.iSortKey);
	GETVALUE(stSearchKey.IsAsc);

	if(CHECK_AUCTION_ITEM_CATEGORY(stSearchKey.iCategory))
	{
		GETDATA(stSearchKey.szItemName, MAX_ITEM_NAME);
		GETVALUE(stSearchKey.iItemLvMin);
		GETVALUE(stSearchKey.iItemLvMax);
		GETVALUE(stSearchKey.iItemQuality);
	}
	else 
	{
		GETVALUE(stSearchKey.iMinPoint);
		GETVALUE(stSearchKey.iMaxPoint);
	}

	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_BUYOUT_REQ);
		packet.PushBack(&stBid, sizeof(AUCTION_BID));
		packet.PushBack(&stSearchKey, sizeof(AUCTION_KEY));
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return;
	}

	CPCMain::SendPacket_AUCTION_SC_BUYOUT(pPC, AUCTION_ERROR_NOT_OPENED, 0);
}
DEFINE_PACKET_END()
//-----------------------------------------------------------------------------
//int				iCategory;							// 
//UINT8			iSortKey;							// AUCTION_SORT_ITEMKEY(유저가 지정하지 않은경우이면 기획서에 정한값)
//UINT8			IsAsc;								// 1: 오름차순 0: 내림차순
//iCategory < 8000
		// TCHAR			szItemName[MAX_ITEM_NAME+1];		// 아이템명
		// short			iItemLvMin;							// 아이템레벨이상: 기본 1
		// short			iItemLvMax;							// 아이템레벨이하: 기본 999 (검색가능 범위가 체크시 본인레벨까지)
		// UINT8			iItemQuility;						// 아이템품질
	 //iCategory >= 8000
		// int				iMinPoint;							// 전체검색일경우 iMinPoint iMaxPoint 0
		// int				iMaxPoint;
	
DEFINE_PACKET_PROC2(AUCTION_CS_SEARCH, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	DECLARE_STRUCT(AUCTION_KEY,	stSearchKey);
	GETVALUE((int&)stSearchKey.iCategory);
	GETVALUE(stSearchKey.iSortKey);
	GETVALUE(stSearchKey.IsAsc);

	if(CHECK_AUCTION_ITEM_CATEGORY(stSearchKey.iCategory))
	{
		GETDATA(stSearchKey.szItemName, MAX_ITEM_NAME);
		GETVALUE(stSearchKey.iItemLvMin);
		GETVALUE(stSearchKey.iItemLvMax);
		GETVALUE(stSearchKey.iItemQuality);
	}
	else
	{
		GETVALUE(stSearchKey.iMinPoint);
		GETVALUE(stSearchKey.iMaxPoint);
	}

	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_SEARCH);
		packet << pPC->GetID();
		packet << pPC->GetCharID();
		packet.PushBack(&stSearchKey, sizeof(AUCTION_KEY));
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return ;
	}

	CPacketComposer packet(AUCTION_SC_SEARCH_INFO);
	packet << pPC->GetGUID();
	packet << AUCTION_ERROR_NOT_OPENED;
	SENDPACKET2(pPC, packet);

}
DEFINE_PACKET_END()

// int				iCategory;							// 
// UINT8			iSortKey;							// AUCTION_SORT_ITEMKEY(유저가 지정하지 않은경우이면 기획서에 정한값)
// UINT8			IsAsc;								// 1: 오름차순 0: 내림차순
// iCategory < 8000
	// TCHAR			szItemName[MAX_ITEM_NAME];		// 아이템명
	// short			iItemLvMin;							// 아이템레벨이상: 기본 1
	// short			iItemLvMax;							// 아이템레벨이하: 기본 999 (검색가능 범위가 체크시 본인레벨까지)
	// UINT8			iItemQuility;						// 아이템품질								// 1: 오름차순 0: 내림차순
// iCategory >= 8000
	// int				iMinPoint;							// 전체검색일경우 iMinPoint iMaxPoint 0
	// int				iMaxPoint;
DEFINE_PACKET_PROC2(AUCTION_CS_SORTING, pPC) 
{
	CLTAutoPtr<CPC> apPC(pPC);

	DECLARE_STRUCT(AUCTION_KEY,	stSearchKey);
	GETVALUE((int&)stSearchKey.iCategory);
	GETVALUE(stSearchKey.iSortKey);
	GETVALUE(stSearchKey.IsAsc);

	if(CHECK_AUCTION_ITEM_CATEGORY(stSearchKey.iCategory))
	{
		GETDATA(stSearchKey.szItemName, MAX_ITEM_NAME);
		GETVALUE(stSearchKey.iItemLvMin);
		GETVALUE(stSearchKey.iItemLvMax);
		GETVALUE(stSearchKey.iItemQuality);
	}
	else
	{
		GETVALUE(stSearchKey.iMinPoint);
		GETVALUE(stSearchKey.iMaxPoint);
	}

	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_SORTING);
		packet << pPC->GetID();
		packet << pPC->GetCharID();
		packet.PushBack(&stSearchKey, sizeof(AUCTION_KEY));
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return ;
	}

	CPacketComposer packet(AUCTION_SC_SEARCH_INFO);
	packet << pPC->GetGUID();
	packet << AUCTION_ERROR_NOT_OPENED;
	SENDPACKET2(pPC, packet);
}
DEFINE_PACKET_END()

// int				iStartNumber;						// 몇번째것부터 더 받고 싶은지
// int				iCategory;							// 
// UINT8			iSortKey;							// AUCTION_SORT_ITEMKEY(유저가 지정하지 않은경우이면 기획서에 정한값)
// UINT8			IsAsc;								// 1: 오름차순 0: 내림차순
// iCategory < 8000
	// TCHAR			szItemName[MAX_ITEM_NAME];		// 아이템명
	// short			iItemLvMin;							// 아이템레벨이상: 기본 1
	// short			iItemLvMax;							// 아이템레벨이하: 기본 999 (검색가능 범위가 체크시 본인레벨까지)
	// UINT8			iItemQuility;						// 아이템품질		
// iCategory >= 8000
	// int				iMinPoint;							// 전체검색일경우 iMinPoint iMaxPoint 0
	// int				iMaxPoint;

DEFINE_PACKET_PROC2(AUCTION_CS_GETNEXT, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	DECLARE_STRUCT(AUCTION_KEY,	stSearchKey);

	GETVALUE(stSearchKey.iStartNumber);
	GETVALUE((int&)stSearchKey.iCategory);
	GETVALUE(stSearchKey.iSortKey);
	GETVALUE(stSearchKey.IsAsc);

	if(CHECK_AUCTION_ITEM_CATEGORY(stSearchKey.iCategory))
	{
		GETDATA(stSearchKey.szItemName, MAX_ITEM_NAME);
		GETVALUE(stSearchKey.iItemLvMin);
		GETVALUE(stSearchKey.iItemLvMax);
		GETVALUE(stSearchKey.iItemQuality);
	}
	else
	{
		GETVALUE(stSearchKey.iMinPoint);
		GETVALUE(stSearchKey.iMaxPoint);
	}

	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_GETNEXT);
		packet << pPC->GetID();
		packet << pPC->GetCharID();
		packet.PushBack(&stSearchKey, sizeof(AUCTION_KEY));
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return;
	}

	CPacketComposer packet(AUCTION_SC_SEARCH_INFO);
	packet << pPC->GetGUID();
	packet << AUCTION_ERROR_NOT_OPENED;
	SENDPACKET2(pPC, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(AUCTION_CS_INFO_4BIDDER, pPC)			
{
	CLTAutoPtr<CPC> apPC(pPC);
	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_INFO_4BIDDER);
		packet << pPC->GetID();
		packet << pPC->GetCharID();
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return ;
	}
	CPacketComposer packet(AUCTION_SC_INFO_4BIDDER);
	packet << pPC->GetGUID();
	packet << AUCTION_ERROR_NOT_OPENED;
	SENDPACKET2(pPC, packet);

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(AUCTION_CS_INFO_4SELLER, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	if(g_Connector2BS.IsConnected() && AUCTION_OPENED()) 
	{
		CPacketComposer packet(AUCTION_GB_INFO_4SELLER);
		packet << pPC->GetID();
		packet << pPC->GetCharID();
		if(g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength())) return ;
	}

	CPacketComposer packet(AUCTION_SC_INFO_4SELLER);
	packet << pPC->GetGUID();
	packet << AUCTION_ERROR_NOT_OPENED;
	SENDPACKET2(pPC, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(AUCTION_OS_REGISTER)
{
	// 잔고 정보
	int					iErrorMsg			= 0;
	UINT32				uiSequenceID		= 0;
	DECLARE_VAR(TCHAR, szBillingKey, LEN_BILLING_KEY);
	UINT32				uiPlayerID			= 0;
	int					iOz					= 0;
	int					iMilage				= 0;

	GETVALUE(iErrorMsg			);
	GETVALUE(uiSequenceID		);
	GETDATA(szBillingKey, LEN_BILLING_KEY		);
	GETVALUE(uiPlayerID			);
	GETVALUE(iOz				);
	GETVALUE(iMilage			);

	CCashJobMsg tCashJob;
	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pUsePC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pUsePC);
	
		if(pUsePC)
		{
			iErrorMsg = CPCMain::Proc_AUCTION_JOB_REGISTER( pUsePC, szBillingKey, iOz, iMilage, iErrorMsg, tCashJob.GetDataBuffer());
			if(iErrorMsg)
			{
				pUsePC->UnsetBlock(); // 락풀어주어도 무관
				CPCMain::SendPacket_AUCTION_SC_CREATE(pUsePC, iErrorMsg, NULL, NULL, NULL);
			}
		}
		return ;
	}

	// 이미 나갔거나 잡타입이 다른경우 
	//		- 캐쉬락만 발생한 경우이므로 실패 처리해도 무관
	//		- 실패시 Limited Time 이후에 언락됨
	TCHAR szError[1000] = {0,};
	sprintf(szError, "AUCTION_OS_REGISTER [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);

}
DEFINE_PACKET_END()

// 캐쉬로 구매하는 경우
DEFINE_PACKET_PROC(AUCTION_OS_CASH_BUY)
{
	// 잔고 정보
	int					iErrorMsg			= 0;
	UINT32				uiSequenceID		= 0;
	DECLARE_VAR(TCHAR, szBillingKey, LEN_BILLING_KEY);
	UINT32				uiBidderID			= 0;	// 돈쓰는사람
	int					iBidderOz			= 0;
	int					iBidderMile			= 0;
	UINT32				uiSellerID			= 0;	// 수혜자
	int					iSellerOz			= 0;
	int					iSellerMile			= 0;

	GETVALUE(iErrorMsg			);
	GETVALUE(uiSequenceID		);
	GETDATA(szBillingKey, LEN_BILLING_KEY		);
	GETVALUE(uiBidderID			);
	GETVALUE(iBidderOz			);
	GETVALUE(iBidderMile		);
	GETVALUE(uiSellerID			);
	GETVALUE(iSellerOz			);
	GETVALUE(iSellerMile		);

	CCashJobMsg tCashJob;

	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pBidder = GetPCMgr()->FindByCharID(tCashJob.GetCharID()); // 1stBidder
		CLTAutoPtr <CPC> apPC(pBidder);
		if(pBidder)
		{
			CPCMain::Proc_AUCTION_JOB_BUYOUT( pBidder, iBidderOz, iBidderMile, szBillingKey, iSellerOz, iSellerMile, iErrorMsg, tCashJob.GetDataBuffer());
		}
		return ;
	}

	// 이미 나갔거나 잡타입이 다른경우
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_TRADE [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iBidderOz, iBidderMile, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()

// 이미 돈이 옮겨진 상태
DEFINE_PACKET_PROC(AUCTION_OS_ELY_BUY)
{
	// 잔고 정보
	int					iErrorMsg			= 0;
	UINT32				uiSequenceID		= 0;
	DECLARE_VAR(TCHAR, szBillingKey, LEN_BILLING_KEY);
	UINT32				uiSellerID			= 0;	// 돈쓰는사람
	int					iSellerOz			= 0;
	int					iSellerMile			= 0;
	UINT32				uiBidderID			= 0;	// 받는사람
	int					iBidderOz			= 0;
	int					iBidderMile			= 0;

	GETVALUE(iErrorMsg			);
	GETVALUE(uiSequenceID		);
	GETDATA(szBillingKey, LEN_BILLING_KEY		);
	GETVALUE(uiSellerID			);
	GETVALUE(iSellerOz			);
	GETVALUE(iSellerMile		);
	GETVALUE(uiBidderID			);
	GETVALUE(iBidderOz			);
	GETVALUE(iBidderMile		);

	CCashJobMsg tCashJob;

	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pBidder = GetPCMgr()->FindByCharID(tCashJob.GetCharID()); // 1stBidder
		CLTAutoPtr <CPC> apPC(pBidder);
		if(pBidder)
		{
			CPCMain::Proc_AUCTION_JOB_BUYOUT( pBidder, iBidderOz, iBidderMile, szBillingKey, iSellerOz, iSellerMile, iErrorMsg, tCashJob.GetDataBuffer());
		}
		return ;
	}

	// 이미 나갔거나 잡타입이 다른경우
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_TRADE [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iBidderOz, iBidderMile, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()

// 입찰
DEFINE_PACKET_PROC(AUCTION_OS_TENDER)
{
	// 잔고 정보
	int					iErrorMsg			= 0;
	UINT32				uiSequenceID		= 0;
	DECLARE_VAR(TCHAR, szBillingKey, LEN_BILLING_KEY);
	UINT32				uiPlayerID			= 0;
	int					iOz					= 0;
	int					iMilage				= 0;

	GETVALUE(iErrorMsg			);
	GETVALUE(uiSequenceID		);
	GETDATA(szBillingKey, LEN_BILLING_KEY		);
	GETVALUE(uiPlayerID			);
	GETVALUE(iOz				);
	GETVALUE(iMilage			);

	CCashJobMsg tCashJob;
	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pUsePC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pUsePC);
		if(pUsePC)
		{
			iErrorMsg = CPCMain::Proc_AUCTION_JOB_BID( pUsePC,szBillingKey, iOz, iMilage, iErrorMsg, tCashJob.GetDataBuffer());
			if(iErrorMsg)
			{
				pUsePC->UnsetBlock();
				CPCMain::SendPacket_AUCTION_SC_BID(pUsePC, iErrorMsg, NULL);
			}
		}
		return ;
	}

	// 이미 나갔거나 잡타입이 다른경우
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_TRADE [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()

// 입찰취소
DEFINE_PACKET_PROC(AUCTION_OS_CANCEL)
{
	// 잔고 정보
	int					iErrorMsg			= 0;
	UINT32				uiSequenceID		= 0;
	DECLARE_VAR(TCHAR, szBillingKey, LEN_BILLING_KEY);
	UINT32				uiPlayerID			= 0;
	int					iOz					= 0;
	int					iMilage				= 0;
	UINT32				uiRecvPlayerID		= 0;
	int					iRecvRemainOz		= 0;
	int					iRecvRemainMilage	= 0;

	GETVALUE(iErrorMsg			);
	GETVALUE(uiSequenceID		);
	GETDATA(szBillingKey, LEN_BILLING_KEY		);
	GETVALUE(uiPlayerID			);
	GETVALUE(iOz				);
	GETVALUE(iMilage			);
	GETVALUE(uiRecvPlayerID		);
	GETVALUE(iRecvRemainOz		);
	GETVALUE(iRecvRemainMilage	);

	CCashJobMsg tCashJob;

	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CPC *pPC = GetPCMgr()->FindByCharID(tCashJob.GetCharID());
		CLTAutoPtr <CPC> apPC(pPC);
		if(pPC)
		{
			if(tCashJob.GetJobType() == AUCTION_JOB_BID_CANCEL)
			{
				pPC->SetCash(iOz, iMilage);
				CPCMain::AddCash(pPC, iOz, iMilage);
			}
		}
		return ;
	}

	// 이미 나갔거나 잡타입이 다른경우
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_TRADE [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()
