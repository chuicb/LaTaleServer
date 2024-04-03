#include "StdAfx.h"
#include "PC.h"
#include "ODBC4GameDB.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

bool CODBC4GameDB::ExAuctionCreate( __int64 iCurrEly, AUCTION_SS* pAuction, DBPCItem* pConsumeItem)
{ 
	int iError = 0 ;

	InitBindParam();
	BindParam(iError		, SQL_PARAM_OUTPUT);
	BindParam(pAuction->stSeller.iUserID); // USERID
	BindParamVarChar(pAuction->stSeller.szAccountName, MAX_LEN_ID_DB);
	BindParam(pAuction->stSeller.iCharID	);	// CHARID
	BindParamVarChar(pAuction->stSeller.szCharName,LEN_NAME);
	BindParam(iCurrEly	);
	BindParam(pAuction->iAuctionID, SQL_PARAM_INPUT_OUTPUT);
	BindParam(pAuction->iCategory	);
	BindParam(pAuction->iType	);
	BindParam(pAuction->iDuration	);
	BindParam(pAuction->iRemainTime	);
	BindParam(pAuction->iStartPrice );
	BindParam(pAuction->iBidPrice1	);
	BindParam(pAuction->iBuyOutPrice	);
	BindParam(pAuction->iOutBidPrice	);
	BindParam(pAuction->stUpItem.ItemData.iItemNo	);
	//BindParamVarChar(pAuction->szUpItemName, MAX_ITEM_NAME);
	//BindParam(pAuction->iUpItemLv);
	//BindParam(pAuction->iUpItemQuality);
	BindParam(pAuction->stUpItem.ContainerInfo.ContainerType);
	BindParam(pAuction->stUpItem.ContainerInfo.SlotIndex);
	BindParam(pAuction->stPoint.SellPoint);
	BindParam(pAuction->stPoint.FeePoint);
	BindParamVarChar(pAuction->stSeller.szBillingKey, LEN_BILLING_KEY);
	BindParam(pConsumeItem->ItemData.iItemNo);
	BindParam(pConsumeItem->ItemData.iStackCount);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_Auction_Create(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
	if(!bok) return false;

	return true; 
}
// 최상위입찰자 갱신
// 취소자 메일 처리
bool CODBC4GameDB::ExAuctionBid( __int64 iCurrEly, AUCTION_SS* pAuction, MAIL_INFO_SS& mailInfo)
{ 
	int iError = 0 ;

	InitBindParam();
	BindParam(iError		, SQL_PARAM_OUTPUT);
	BindParam(iCurrEly	);
	BindParam(pAuction->iAuctionID);
	BindParam(pAuction->iOutBidPrice);

	BindParam(pAuction->stBidder1st.iUserID); // USERID
	BindParamVarChar(pAuction->stBidder1st.szAccountName, MAX_LEN_ID_DB);
	BindParam(pAuction->stBidder1st.iCharID	);	// CHARID
	BindParamVarChar(pAuction->stBidder1st.szCharName,LEN_NAME);
	BindParam(pAuction->iBidPrice1);
	BindParamVarChar(pAuction->stBidder1st.szBillingKey, LEN_BILLING_KEY);

	BindParam(pAuction->stBidder2nd.iUserID); // USERID
	BindParamVarChar(pAuction->stBidder2nd.szAccountName, MAX_LEN_ID_DB);
	BindParam(pAuction->stBidder2nd.iCharID	);	// CHARID
	BindParamVarChar(pAuction->stBidder2nd.szCharName,LEN_NAME);

	// MailBox
	BindParam(mailInfo.uiMailID, SQL_PARAM_OUTPUT);			
	BindParam(mailInfo.iType);			
	//---------------------------------------------// Sender
	BindParam(mailInfo.iSenderUserID);			
	BindParam(mailInfo.iSenderCharID);			
	BindParamVarChar(mailInfo.szSender,LEN_NAME);
	//---------------------------------------------// Receiver
	BindParam(mailInfo.iReceiverUserID);			
	BindParam(mailInfo.iReceiverCharID);			
	BindParamVarChar(mailInfo.szReceiver,LEN_NAME);

	BindParamVarChar(mailInfo.szSubject,MAILBOX_MAX_SUBJECT_LEN);
	BindParamVarChar(mailInfo.szMemo,MAILBOX_MAX_MEMO_LEN);
	BindParam(mailInfo.uiEly);		
	BindParam(mailInfo.tmSendTime, SQL_PARAM_OUTPUT);

	// 
	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_Auction_Bid(?,?,?,  ?,?,?,?,?,?  ,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,   ?)}"));
	if(!bok) return false;

	return true; 
}

// 구매에 의한 경매물건 삭제
// 구매자 메일 처리
// 취소자 메일 처리

bool CODBC4GameDB::ExAuctionBuy(__int64 iCurrEly, AUCTION_SS* pAuction, MAIL_INFO_SS& mail4Buyer, MAIL_INFO_SS& mail4Bidder, MAIL_INFO_SS& mail4Seller )
{ 
	int iError = 0 ;

	InitBindParam();
	BindParam(iError		, SQL_PARAM_OUTPUT);
	BindParam(iCurrEly	);
	BindParam(pAuction->iAuctionID);

	// MailBox ( 구매자)
	BindParam(mail4Buyer.uiMailID, SQL_PARAM_OUTPUT);			
	BindParam(mail4Buyer.iType);			
	BindParam(mail4Buyer.iSenderUserID);			// Sender
	BindParam(mail4Buyer.iSenderCharID);			
	BindParamVarChar(mail4Buyer.szSender,_tcslen(mail4Buyer.szSender));
	BindParam(mail4Buyer.iReceiverUserID);		// Receiver	
	BindParam(mail4Buyer.iReceiverCharID);			
	BindParamVarChar(mail4Buyer.szReceiver, _tcslen(mail4Buyer.szReceiver));
	BindParamVarChar(mail4Buyer.szSubject,MAILBOX_MAX_SUBJECT_LEN);
	BindParamVarChar(mail4Buyer.szMemo,MAILBOX_MAX_MEMO_LEN);
	BindParam(mail4Buyer.uiEly);
	BindParam(mail4Buyer.uiItemNo);				// 첨부템 key

	UINT8	iMailBox = CONTAINER_MAILBOX;
	UINT8	iMailSlot = 0;
	BindParam(iMailBox);		// 우편위치
	BindParam(iMailSlot);		// 우편위치

	// MailBox 입찰취소자
	BindParam(mail4Bidder.uiMailID, SQL_PARAM_OUTPUT);			
	BindParam(mail4Bidder.iType);								
	BindParam(mail4Bidder.iSenderUserID);						
	BindParam(mail4Bidder.iSenderCharID);						
	BindParamVarChar(mail4Bidder.szSender,LEN_NAME);			
	BindParam(mail4Bidder.iReceiverUserID);					
	BindParam(mail4Bidder.iReceiverCharID);					
	BindParamVarChar(mail4Bidder.szReceiver, LEN_NAME);					
	BindParamVarChar(mail4Bidder.szSubject,MAILBOX_MAX_SUBJECT_LEN);	
	BindParamVarChar(mail4Bidder.szMemo,MAILBOX_MAX_MEMO_LEN);			
	BindParam(mail4Bidder.uiEly);										

	// MailBox 판매자
	BindParam(mail4Seller.uiMailID, SQL_PARAM_OUTPUT);			
	BindParam(mail4Seller.iType);			
	BindParam(mail4Seller.iSenderUserID);			// Sender
	BindParam(mail4Seller.iSenderCharID);			// Sender
	BindParamVarChar(mail4Seller.szSender, LEN_NAME);
	BindParam(mail4Seller.iReceiverUserID);			// RECV
	BindParam(mail4Seller.iReceiverCharID);			// 
	BindParamVarChar(mail4Seller.szReceiver, LEN_NAME);
	BindParamVarChar(mail4Seller.szSubject,MAILBOX_MAX_SUBJECT_LEN);
	BindParamVarChar(mail4Seller.szMemo,MAILBOX_MAX_MEMO_LEN);
	BindParam(mail4Seller.uiEly);		

	BindParam(mail4Buyer.tmSendTime, SQL_PARAM_OUTPUT);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_Auction_Buy(?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?, ?)}"));
	if(!bok) return false;

	mail4Bidder.tmSendTime = mail4Buyer.tmSendTime;
	mail4Seller.tmSendTime = mail4Buyer.tmSendTime;

	return true; 
}