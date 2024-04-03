#include "StdAfx.h"

#include "DBJobQueueThread.h"
#include "../LataleGameLogic/AuctionTypes.h"
#include "CPacketComposer.h"


/// 옥션등록
DEFINE_DBJOB_PROC(AUCTION_SD_START)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	AUCTION_SS szTmpAuction ={0,};
	AUCTION_SS tAuctions[MAX_AUCTION_SS] ={0,};

	UINT8	iResult = pGameDB->ExAuctionGet(szTmpAuction);
	int		iNumOfAuction = 0;
	bool	bLoop = false;
	if(iResult) 
	{
		bLoop = true;
		while(bLoop)
		{
			iNumOfAuction = 0;
			ZeroMemory(&szTmpAuction,sizeof(AUCTION_SS));
            ZeroMemory(tAuctions,sizeof(AUCTION_SS)*MAX_AUCTION_SS);
			while((iNumOfAuction < MAX_AUCTION_SS) && (bLoop = pGameDB->GetData()))
			{
				tAuctions[iNumOfAuction] = szTmpAuction;		
				++ iNumOfAuction ;
				ZeroMemory(&szTmpAuction,sizeof(AUCTION_SS));
			}

			// packet 
			if(iNumOfAuction > 0)
			{
				CPacketComposer packet(AUCTION_DS_GET);
				packet << iNumOfAuction ;
				packet.PushBack(&tAuctions, sizeof(AUCTION_SS)*iNumOfAuction);

				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
			}
		}
	}
	else // 실패시 에러송신
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(AUCTION_SD_START)() -- if(!pGameDB->ExAuctionGet())\n");
		SC_ERROR(szError);
		sprintf(szError, "    Auction Start Error !!!!!!\n");
		SC_ERROR(szError);

		CPacketComposer packet(AUCTION_DS_START);
		packet << iResult; // 1:성공, 0:실패
		GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
		return;
	}

	CPacketComposer packet(AUCTION_DS_START);
	packet << iResult; // 1:성공, 0:실패
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

}

//pMsg->Init(AUCTION_SD_BID);
//*pMsg << pPC->GetID();
//*pMsg << pPC->GetMoney();
//pMsg->PushBack(pszAuction,sizeof(AUCTION_SS));
DEFINE_DBJOB_PROC(AUCTION_SD_CANCEL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	UINT32 uiSessionIDForGS = 0;
	DECLARE_STRUCT(AUCTION_FINISH,stFinish) ;
	DECLARE_STRUCT(AUCTION_SS,stAuction) ;
	DECLARE_STRUCT(MAIL_INFO_SS, tMail2);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail3);

	GETVALUE2(uiSessionIDForGS);
	GETDATA2(&stFinish, sizeof(stFinish));
	GETDATA2(&stAuction, sizeof(stAuction));
	GETDATA2(&tMail2, sizeof(MAIL_INFO_SS));  // 입찰취소자
	GETDATA2(&tMail3, sizeof(MAIL_INFO_SS)); // 판매자

	UINT8 uiResult = pGameDB->ExAuctionFinish(&stAuction, tMail2, tMail3);
	if(!uiResult) // 실패
	{

	}

	CPacketComposer packet(AUCTION_DS_CANCEL);
	packet << uiResult;
	packet << uiSessionIDForGS;
	packet.PushBack(&stFinish,sizeof(AUCTION_FINISH));
	packet.PushBack(&stAuction, sizeof(stAuction));
	packet.PushBack(&tMail2,sizeof(MAIL_INFO_SS));
	packet.PushBack(&tMail3,sizeof(MAIL_INFO_SS));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(AUCTION_SD_FINISH_SELL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	DECLARE_STRUCT(AUCTION_SS,stAuction) ;
	DECLARE_STRUCT(MAIL_INFO_SS, tMail4Seller);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail4Buyer);

	GETDATA2(&stAuction, sizeof(stAuction));
	GETDATA2(&tMail4Seller, sizeof(MAIL_INFO_SS)); // 판매자
	GETDATA2(&tMail4Buyer, sizeof(MAIL_INFO_SS)); // 입찰자

	UINT8 uiResult = pGameDB->ExAuctionFinish(&stAuction, tMail4Buyer, tMail4Seller);
	if(!uiResult) // 실패
	{

	}

	CPacketComposer packet(AUCTION_DS_FINISH_SELL);
	packet << uiResult;
	packet.PushBack(&stAuction, sizeof(stAuction));
	packet.PushBack(&tMail4Seller,sizeof(MAIL_INFO_SS)); // 판매자
	packet.PushBack(&tMail4Buyer,sizeof(MAIL_INFO_SS)); // 입찰자
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(AUCTION_SD_FINISH_CANCEL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	DECLARE_STRUCT(AUCTION_SS,stAuction) ;
	DECLARE_STRUCT(MAIL_INFO_SS, tMail1);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail2);

	GETDATA2(&stAuction, sizeof(stAuction));
	GETDATA2(&tMail1, sizeof(MAIL_INFO_SS));

	UINT8 uiResult = pGameDB->ExAuctionFinish(&stAuction, tMail2, tMail1);
	if(!uiResult) // 실패
	{

	}

	CPacketComposer packet(AUCTION_DS_FINISH_CANCEL);
	packet << uiResult;
	packet.PushBack(&stAuction, sizeof(stAuction));
	packet.PushBack(&tMail1,sizeof(MAIL_INFO_SS));
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}
