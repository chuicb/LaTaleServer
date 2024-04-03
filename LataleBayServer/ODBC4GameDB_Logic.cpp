#include "StdAfx.h"
#include "ODBC4GameDB.h"

bool CODBC4GameDB::ExAuctionGet (AUCTION_SS &szTmpAuction)
{ 
	InitBindParam();
	bool bok = ExecuteDirect(TEXT("{call dbo.xp_Auction_Get}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(szTmpAuction.iAuctionID);    
	BindCol(szTmpAuction.iCategory);		 //      ,[Category] 
	BindCol(szTmpAuction.iType);			 //      ,[Type] 
	BindCol(szTmpAuction.iDuration);		 //      ,[DurationType] 
	BindCol(szTmpAuction.iRemainTime);		 //      ,DATEDIFF(second, GetDate(), DATEADD (second,[LifeTime], [StartTime]))
	BindCol(szTmpAuction.iStartPrice);					 //      ,[StartPrice] 
	BindCol(szTmpAuction.iBuyOutPrice);					 //      ,[BuyOutPrice] 
	BindCol(szTmpAuction.iOutBidPrice);					 //	  ,[OutBidPrice] 
	BindCol(szTmpAuction.stSeller.iUserID);							//      ,[SellUserID] 
	BindCol(szTmpAuction.stSeller.szAccountName, MAX_LEN_ID_DB+1);		//      ,[SellUserName] 
	BindCol(szTmpAuction.stSeller.iCharID);							//      ,[SellCharID] 
	BindCol(szTmpAuction.stSeller.szCharName,LEN_NAME+1);			//      ,[SellCharName] 

	BindCol(szTmpAuction.stPoint.SellPoint);					 //      ,[UpPoint] 
	BindCol(szTmpAuction.stPoint.FeePoint);					 //      ,[UpPointFee] 
	BindCol(szTmpAuction.stSeller.szBillingKey, LEN_BILLING_KEY+1);					 //	  ,[BillingKey] 

	BindCol(szTmpAuction.stBidder1st.iUserID);						//      ,[BidUserID] 
	BindCol(szTmpAuction.stBidder1st.szAccountName, MAX_LEN_ID_DB+1);	//      ,[BidUserName] 
	BindCol(szTmpAuction.stBidder1st.iCharID);						//      ,[BidCharID] 
	BindCol(szTmpAuction.stBidder1st.szCharName,LEN_NAME+1);		//      ,[BidCharName] 
	BindCol(szTmpAuction.stBidder1st.szBillingKey, LEN_BILLING_KEY+1);		//      ,[BidCharName] 
	BindCol(szTmpAuction.iBidPrice1);								//      ,[BidPrice] 
	BindCol(szTmpAuction.stBidder2nd.iUserID);						//      ,[BidUserID] 
	BindCol(szTmpAuction.stBidder2nd.szAccountName, MAX_LEN_ID_DB+1);	//      ,[BidUserName] 
	BindCol(szTmpAuction.stBidder2nd.iCharID);						//      ,[BidCharID] 
	BindCol(szTmpAuction.stBidder2nd.szCharName,LEN_NAME+1);		//      ,[BidCharName] 

	DBPCItem& tDBPCItem = szTmpAuction.stUpItem;
	//------------------------------------------------------------------------
	BindCol(tDBPCItem.ItemData.iItemNo				);
	BindCol(tDBPCItem.ContainerInfo.ContainerType	);
	BindCol(tDBPCItem.ContainerInfo.SlotIndex		);
	BindCol(tDBPCItem.ItemData.iItemID				);
	BindCol(tDBPCItem.ItemData.iStackCount			);
	BindCol(tDBPCItem.ItemData.iRare				);

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		BindCol(tDBPCItem.ItemData.Opt[i].iID		);
		BindCol(tDBPCItem.ItemData.Opt[i].iValue	);
	}

	BindCol(tDBPCItem.ItemData.iOptPoint			);
	BindCol(tDBPCItem.ItemData.iBackPrice			);
	BindCol(tDBPCItem.ItemData.IsCash				);
	BindCol(tDBPCItem.ItemData.iTimeType			);
	BindCol(tDBPCItem.ItemData.iLifeTime			);
	BindCol(tDBPCItem.ItemData.StartTime			);
	BindCol(tDBPCItem.ItemData.iItemExp				);
	BindCol(tDBPCItem.ItemData.iItemSP				);

	//-------------------------------------------------------------------------

	//BindCol(szTmpAuction.szUpItemName, MAX_ITEM_NAME);					 //      ,[UpItemName] 
	//BindCol(szTmpAuction.iUpItemLv);					 //      ,[UpItemLv] 
	//BindCol(szTmpAuction.iUpItemQuality);					 //      ,[UpItemQuality] 

	return true; 
}

bool CODBC4GameDB::ExAuctionFinish(AUCTION_SS* pAuction, MAIL_INFO_SS& mail4Buyer, MAIL_INFO_SS& mail4Seller)
{ 
	int iError = 0 ;

	InitBindParam();
	BindParam(iError		, SQL_PARAM_OUTPUT);
	BindParam(pAuction->iAuctionID);

	// MailBox 1(입찰자)
	BindParam(mail4Buyer.uiMailID, SQL_PARAM_OUTPUT);			
	BindParam(mail4Buyer.iType);			
	BindParam(mail4Buyer.iSenderUserID);			// Sender
	BindParam(mail4Buyer.iSenderCharID);			 
	BindParamVarChar(mail4Buyer.szSender, LEN_NAME);

	BindParam(mail4Buyer.iReceiverUserID);			// Recver
	BindParam(mail4Buyer.iReceiverCharID);			
	BindParamVarChar(mail4Buyer.szReceiver, LEN_NAME);

	BindParamVarChar(mail4Buyer.szSubject,MAILBOX_MAX_SUBJECT_LEN);
	BindParamVarChar(mail4Buyer.szMemo,MAILBOX_MAX_MEMO_LEN);
	BindParam(mail4Buyer.uiEly);
	BindParam(mail4Buyer.uiItemNo);				// 첨부템 key

	// MailBox 2(판매자)
	BindParam(mail4Seller.uiMailID, SQL_PARAM_OUTPUT);
	BindParam(mail4Seller.iType);						
	BindParam(mail4Seller.iSenderUserID);				// Sender	
	BindParam(mail4Seller.iSenderCharID);			
	BindParamVarChar(mail4Seller.szSender,LEN_NAME);	
	BindParam(mail4Seller.iReceiverUserID);				// Recver
	BindParam(mail4Seller.iReceiverCharID);			
	BindParamVarChar(mail4Seller.szReceiver, LEN_NAME);	
	BindParamVarChar(mail4Seller.szSubject,MAILBOX_MAX_SUBJECT_LEN);				//	,@Subject2		varchar(50)
	BindParamVarChar(mail4Seller.szMemo,MAILBOX_MAX_MEMO_LEN);						//,@Memo2			varchar(100) = null
	BindParam(mail4Seller.uiEly);													//	,@AttachEly2	bigint = 0
	BindParam(mail4Seller.uiItemNo);													//	,@AttachEly2	bigint = 0

	UINT8	iMailBox = CONTAINER_MAILBOX;
	UINT8	iMailSlot = 0;
	BindParam(iMailBox);		// 우편위치
	BindParam(iMailSlot);		// 우편위치

	BindParam(mail4Seller.tmSendTime, SQL_PARAM_OUTPUT);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_Auction_Finish(?,  ?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,    ?,?,  ?)}"));
	if(!bok) return false;

	mail4Buyer.tmSendTime = mail4Seller.tmSendTime;

	return true; 
}

