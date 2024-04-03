#pragma once

#include "../LataleGameLogic/AuctionTypes.h"
class CPacketComposer;
class CPacketComposer2;

class CAuctionMain
{
public:
	CAuctionMain(void){;}
	virtual ~CAuctionMain(void){;}

public:

	// about Proc
	static GLOBAL_STRING_ID Proc_AUCTION_GB_BID_REQ(CSessionContext* pSessionContext, AUCTION_BID* pstBid);
	static GLOBAL_STRING_ID Proc_AUCTION_GB_BUYOUT_REQ(CSessionContext* pSessionContext, AUCTION_BID* pstBid, AUCTION_KEY* stKey);
	static void SendPacket_AUCTION_BG_BID_REQ(CSessionContext* pSessionContext, GLOBAL_STRING_ID iErrorID, AUCTION_BID* pstBid, AUCTION_SS* pstAuction);
	static void SendPacket_AUCTION_BG_BUYOUT_REQ(CSessionContext* pSessionContext, GLOBAL_STRING_ID iErrorID, AUCTION_BID* pstBid, AUCTION_KEY* pstKey, AUCTION_SS* pstAuction);

	static GLOBAL_STRING_ID Proc_AUCTION_GB_CANCEL(CSessionContext* pSessionContext, AUCTION_FINISH* pstFinish);
	static GLOBAL_STRING_ID Proc_AUCTION_GB_INFO_4BIDDER(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID);
	static GLOBAL_STRING_ID Proc_AUCTION_GB_INFO_4SELLER(CSessionContext* pSessionContext, INSTANCE_ID iInstanceID, CHARID iCharID);
	static GLOBAL_STRING_ID Proc_AUCTION_DS_CANCEL(UINT8 iResult, CSessionContext* pSessionContext, AUCTION_FINISH* pstFinish, AUCTION_SS& stAuction, MAIL_INFO_SS& mailInfo, MAIL_INFO_SS& mailInfo2);
	static void SendPacket_AUCTION_BG_CANCEL(CSessionContext* pSessionContext, GLOBAL_STRING_ID iErrorID, AUCTION_FINISH* pstFinish,MAIL_INFO_SS* pMail, DBPCItem* pItem = NULL);
	static void SendPacket_AUCTION_BG_INFO_4BIDDER(CSessionContext* pSessionContext,INSTANCE_ID iInstanceID, GLOBAL_STRING_ID iErrorID);
	static void SendPacket_AUCTION_BG_INFO_4SELLER(CSessionContext* pSessionContext,INSTANCE_ID iInstanceID, GLOBAL_STRING_ID iErrorID);
	static bool SendPacket_AUCTION_SD_CANCEL(UINT32 iSessionID, AUCTION_FINISH* pstFinish, AUCTION_SS* pszAuction, MAIL_INFO_SS* pstMail2, MAIL_INFO_SS* pstMail3);
	static bool SendPacket_AUCTION_SD_FINISH_SELL(AUCTION_SS& stAuction, MAIL_INFO_SS& stMail4Seller, MAIL_INFO_SS& stMail4Buyer);
	
	static void SendPacket_MAILBOX_GM_NEWMAIL(UINT32 uiReceiverUserID,UINT32 uiReceiverCharID,_MAIL_HEADER_ATTACHMENT_SS& mailHeaderInfo,CONTAINER_ITEM& containerItem);

	static GLOBAL_STRING_ID Proc_AUCTION_DS_FINISH_SELL(UINT8 iResult, AUCTION_SS& stAuction, MAIL_INFO_SS& mailInfo, MAIL_INFO_SS& mailInfo2);
	static GLOBAL_STRING_ID Proc_AUCTION_DS_FINISH_CANCEL(UINT8 iResult, AUCTION_SS& stAuction, MAIL_INFO_SS& mailInfo);
	static bool SendPacket_AUCTION_SD_FINISH_CANCEL(AUCTION_SS& stAuction, MAIL_INFO_SS& stMail1);


	static void ProcAuctionFinish4Bidder(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);  // 취소시 입찰자처리
	static void ProcAuctionFinish4Buyer(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);	// 낙찰시 구매자처리
	static void ProcAuctionFinish4Seller(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail); // 낙찰시 판매자처리

	static bool ProcFinishSell(AUCTION_SS& stAuction); // 시간이 지나서 낙찰되는 경우
	static bool ProcFinishCancel(AUCTION_SS& stAuction); // 시간이 지나서 취소되는 경우

	static void Proc_AUCTION_JOB_ACCEPT(TCHAR* szBillingKey, int iError, const TCHAR *pBuffer);
	static void Proc_AUCTION_JOB_CANCEL(TCHAR* szBillingKey, int iError, const TCHAR *pBuffer);
	static void Proc_AUCTION_JOB_FINISH_CANCEL(TCHAR* szBillingKey, int iError, const TCHAR *pBuffer); // 유찰

	//------------------------------------------------------------------------------
	// GameServer 와 공통화되어야 할것들... 일단 중복 구현

	static void SendPacket_AUCTION_GM_BIDDEL(AUCTION_CHAR* pUserInfo, __int64 iAuctionID);
	static void SendPacket_AUCTION_GM_FINISH(AUCTION_CHAR* pUserInfo,GLOBAL_STRING_ID iErrorID,  __int64 iAuctionID, UINT8 iRefreshCash = 0);
	static void SendPacket_AUCTION_GM_FINISH_SELL(AUCTION_CHAR* pUserInfo,  AUCTION_CHAR* pBuyerInfo, __int64 iAuctionID, UINT8 iRefreshCash = 0);
	static void ConvertItemDataToItem(const ITEM_DATA* pItemData, ITEM *pItem);

	static void MakeMAIL_INFO_SS4AuctionCancel4Bidder(MAIL_TYPE eMailType, AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail); /* game 서버와 공통*/
	static void MakeMAIL_INFO_SS4AuctionCancel4Seller(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail, MAIL_TYPE iMailType);											
	static void MakeMAIL_INFO_SS4AuctionSell(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);				/* game 서버와 공통*/
	static void MakeMAIL_INFO_SS4AuctionBuy(AUCTION_SS* pstAuction, MAIL_INFO_SS& tMail);				/* game 서버와 공통*/

	static int Proc_AUCTION_CS_CASH(int iSeqID, OSP_TRADE eOSPTrade, TCHAR* pszUseAccountID, char* szBillingKey, int iOz, int iMile, int iFee, int iPeriod, TCHAR* pszBuyAccountID);

	static void WriteAuctionError(AUCTION_SS& stAuction);

	static void Log_Item_Base(TCHAR* pszAccount, TCHAR* pszCharName, int iLogType, UINT uiItemID, UINT64 uiSerialNO, int eItemLogType, COSPPacket4Log& log);
	static void Log_Item_Ex(COSPPacket4Log& log, TCHAR* pszAccount, TCHAR* pszCharName, UINT64 nCount);
	static void Log_Item_Cash(COSPPacket4Log& log, TCHAR* pszAccount, UINT iOz, UINT iMile,  UINT64 nCount);
	static void Log_Auction_Cancel(AUCTION_SS *pstAuction );
	static void Log_Auction_Fail(AUCTION_SS *pstAuction );
	static void Log_Auction_Cancel_Bid(AUCTION_SS *pstAuction);
	static void Log_Auction_Success_Seller(AUCTION_SS *pstAuction);
	static void Log_Auction_Success_Buyer(AUCTION_SS *pstAuction);


	// GameServer 와 공통화되어야 할것들... 일단 중복 구현
	//------------------------------------------------------------------------------


};