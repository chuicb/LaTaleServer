// DBJobQueueThread_Quest.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

/// 옥션등록
DEFINE_DBJOB_PROC(AUCTION_SD_CREATE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	INSTANCE_ID		InstanceID;
	__int64			iCurrEly = 0;

	AUCTION_SS		stAuction ;
	ZeroMemory(&stAuction, sizeof(AUCTION_SS));

	DBPCItem		tConsumeItem;
	ZeroMemory(&tConsumeItem, sizeof(tConsumeItem));

	TRASH_ITEM		tTrashItem;
	ZeroMemory(&tTrashItem, sizeof(tTrashItem));

	TRASH_ITEM		tUpTrashItem;
	ZeroMemory(&tTrashItem, sizeof(tUpTrashItem));

	GETVALUE2(InstanceID);
	GETVALUE2(iCurrEly);
	GETDATA2(&stAuction, sizeof(stAuction));
	GETDATA2(&tConsumeItem, sizeof(tConsumeItem));
	GETDATA2(&tTrashItem, sizeof(tTrashItem));
	GETDATA2(&tUpTrashItem, sizeof(tUpTrashItem));

	UINT8 uiResult = pGameDB->ExAuctionCreate(iCurrEly, &stAuction, &tConsumeItem);
	if(!uiResult) // 실패
	{

	}

	CPacketComposer packet(AUCTION_DS_CREATE);
	packet << uiResult;
	packet << InstanceID;
	packet << iCurrEly;
	packet.PushBack(&stAuction, sizeof(stAuction));
	packet.PushBack(&tConsumeItem, sizeof(tConsumeItem));
	packet.PushBack(&tTrashItem, sizeof(tTrashItem));
	packet.PushBack(&tUpTrashItem, sizeof(tUpTrashItem));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

//pMsg->Init(AUCTION_SD_BID);
//*pMsg << pPC->GetID();
//*pMsg << pPC->GetMoney();
//pMsg->PushBack(pszAuction,sizeof(AUCTION_SS));
DEFINE_DBJOB_PROC(AUCTION_SD_BID)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	INSTANCE_ID		InstanceID;
	__int64			iCurrEly = 0;
	
	AUCTION_SS		stAuction ;
	ZeroMemory(&stAuction, sizeof(AUCTION_SS));

	DECLARE_STRUCT(AUCTION_CHAR, stBidder3);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail);

	GETVALUE2(InstanceID);
	GETVALUE2(iCurrEly);
	GETDATA2(&stAuction, sizeof(stAuction));
	GETDATA2(&stBidder3, sizeof(AUCTION_CHAR));
	GETDATA2(&tMail, sizeof(MAIL_INFO_SS));

	UINT8 uiResult = pGameDB->ExAuctionBid(iCurrEly, &stAuction, tMail);
	if(!uiResult) // 실패
	{

	}

	CPacketComposer packet(AUCTION_DS_BID);
	packet << uiResult;
	packet << InstanceID;
	packet << iCurrEly;
	packet.PushBack(&stAuction, sizeof(stAuction));
	packet.PushBack(&stBidder3, sizeof(AUCTION_CHAR));
	packet.PushBack(&tMail,sizeof(MAIL_INFO_SS));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

//pMsg->Init(AUCTION_SD_BID);
//*pMsg << pPC->GetID();
//*pMsg << pPC->GetMoney();
//pMsg->PushBack(pszAuction,sizeof(AUCTION_SS));
DEFINE_DBJOB_PROC(AUCTION_SD_BUYOUT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	INSTANCE_ID		InstanceID;
	__int64			iCurrEly = 0;
	UINT8			iRefresh = 0;
	DECLARE_STRUCT(AUCTION_KEY, stKey);
	DECLARE_STRUCT(AUCTION_SS, stAuction) ;
	DECLARE_STRUCT(AUCTION_CHAR, stBidder3);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail2);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail3);

	GETVALUE2(InstanceID);
	GETVALUE2(iCurrEly);
	GETVALUE2(iRefresh);
	GETDATA2(&stKey, sizeof(stKey));
	GETDATA2(&stAuction, sizeof(stAuction));
	GETDATA2(&stBidder3, sizeof(AUCTION_CHAR));
	GETDATA2(&tMail, sizeof(MAIL_INFO_SS));	 // 구매자
	GETDATA2(&tMail2, sizeof(MAIL_INFO_SS)); // 이전입찰자
	GETDATA2(&tMail3, sizeof(MAIL_INFO_SS)); // 판매자

	UINT8 uiResult = pGameDB->ExAuctionBuy(iCurrEly, &stAuction, tMail, tMail2, tMail3);
	if(!uiResult) // 실패
	{

	}

	CPacketComposer packet(AUCTION_DS_BUYOUT);
	packet << uiResult;
	packet << InstanceID;
	packet << iRefresh;
	packet.PushBack(&stKey, sizeof(AUCTION_KEY));
	packet.PushBack(&stAuction, sizeof(stAuction));
	packet.PushBack(&stBidder3, sizeof(AUCTION_CHAR));
	packet.PushBack(&tMail,sizeof(MAIL_INFO_SS));
	packet.PushBack(&tMail2,sizeof(MAIL_INFO_SS));
	packet.PushBack(&tMail3,sizeof(MAIL_INFO_SS));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

