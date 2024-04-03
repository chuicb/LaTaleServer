// // LataleWorkerThread4MGMT_proc.cpp
#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "../LataleMGMTServer/ServerInfo.h"
#include "../LataleMGMTServer/ServerManager.h"
#include "../Common/ServerStatisticsDefines.h"
#include "CPacketComposer.h"
#include "SessionManager2.h"
#include "GlobalAuctionManager.h"
#include "AuctionMain.h"
#include "ItemInfo.h"
#include "../LataleGameLogic/CashJobManager.h"
#include "../LataleGameServer/Connector2OSP.h"


extern WORLD_ID g_WorldID ;
extern SERVER_ID g_ServerID ;

#include "GlobalDefines_Share.h"

DEFINE_PACKET_PROC(GB_REGISTER_SERVER)
{
	SERVER_INFO serverInfo = {0,};

	GETDATA(&serverInfo,sizeof(SERVER_INFO));

	RESULTCODE resultCode = LT_ERROR_FAILED;

	if(pSessionContext)
	{
		pSessionContext->SetInstanceID(serverInfo.serverID);
		pSessionContext->SetPeerType(serverInfo.serverType);

		if(GetServerManager()->Register(serverInfo.serverID,serverInfo,pSessionContext))
		{
			resultCode = LT_NO_ERROR;
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}

		// response
		CPacketComposer packet(BG_REGISTER_SERVER);
		packet << resultCode;
		packet << (UINT8) GetAuctionManager()->IsStarted();
		SENDPACKET_PLAINTEXT(packet);

	}
}
DEFINE_PACKET_END()

//-----------------------------------------------------------------------------
// 서버 시작시
DEFINE_PACKET_PROC(AUCTION_DS_GET)
{
	AUCTION_SS			Auction ={0,};
	int					iNumOfAuction = 0;
	bool				bSet = true;
	GETVALUE(iNumOfAuction);
	if(iNumOfAuction > 0)
	{
		for(int i= 0; i< iNumOfAuction; ++i)
		{
			bSet = true;
			GETDATA(&Auction, sizeof(Auction));
			if(AUCTION_ITEM(Auction.iType))
			{
				CItemInfo* pInfo = GetItemInfoManager()->GetInfo(Auction.stUpItem.ItemData.iItemID);
				if(pInfo)
				{
					if(!CHECK_AUCTION_ITEM_CATEGORY(pInfo->m_iAuctionCategory) || pInfo->m_iAuctionCategory < CATEGORY_UNIT)
					{
						TCHAR szError[512] = {0,};
						sprintf(szError, "Proc_AUCTION_CS_CREATE ItemID(%d) AuctionCategory(%d) \n",  pInfo->m_iItemID, pInfo->m_iAuctionCategory);
						SC_ERROR(szError);
						
						bSet = false;
					}
					else
					{
						Auction.iCategory		= pInfo->m_iAuctionCategory;
						Auction.iUpItemLv		= pInfo->m_iItemLv;
						strncpy(Auction.szUpItemName, pInfo->m_strItemName, MAX_ITEM_NAME);
						if(pInfo->m_iQuality)
							Auction.iUpItemQuality	= pInfo->m_iQuality;
						else
							Auction.iUpItemQuality = Auction.stUpItem.ItemData.iRare;
					}
				}
			}

			if(bSet) GetAuctionManager()->Add(&Auction);
		}
	}
}
DEFINE_PACKET_END()

// 시작을 알림
DEFINE_PACKET_PROC(AUCTION_DS_START)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;
	GETVALUE(resultCode);
	CServerInfo* pServerInfo = NULL;

	if(resultCode)// 1: 성공
	{
		GetAuctionManager()->SetStart(true);

		// 각서버에 전송
		int nServers = 0;
		SERVER_INFO serverInfos[MAX_GAMESERVERS];
		GetServerManager()->GetGameServerInfos(g_WorldID,serverInfos,nServers);

		for(int i = 0; i < nServers; ++i)
		{
			pServerInfo = GetServerManager()->GetServerInfo(serverInfos[i].serverID);
			if(pServerInfo)
			{
				CPacketComposer packet(AUCTION_BG_START); 
				packet << (UINT8) 1;
				SENDPACKET_PLAINTEXT(packet);
				CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
			}
		}

	}
	else
	{
		SC_ERROR("AUCTION_DS_START fail!!!!!\n");
	}
}
DEFINE_PACKET_END()

//-----------------------------------------------------------------------------

DEFINE_PACKET_PROC(AUCTION_GB_CREATE)
{
	AUCTION_SS		stAuction = {0, };
	GETDATA(&stAuction,sizeof(AUCTION_SS));

	// 경매물건 추가
	GetAuctionManager()->Add(&stAuction);
}
DEFINE_PACKET_END()


//-----------------------------------------------------------------------------
// 경매 블럭중인 물건 블럭해ㅔ
DEFINE_PACKET_PROC(AUCTION_GB_BLOCK_RELEASE)
{
	short iCategory = 0;
	__int64 iAuctionID = 0;
	GETVALUE(iCategory);
	GETVALUE(iAuctionID);

	GetAuctionManager()->UnsetBlock(iCategory, iAuctionID);
}
DEFINE_PACKET_END()


//-----------------------------------------------------------------------------
// 경매데이타 얻어오기
// 해당 경매건 블럭
DEFINE_PACKET_PROC(AUCTION_GB_BID_REQ)
{

	DECLARE_STRUCT(AUCTION_BID,	stBid);

	GETDATA(&stBid, sizeof(AUCTION_BID));

	GLOBAL_STRING_ID iError = CAuctionMain::Proc_AUCTION_GB_BID_REQ(pSessionContext, &stBid);
	if(iError)
	{
		CAuctionMain::SendPacket_AUCTION_BG_BID_REQ(pSessionContext, iError, &stBid, NULL);
	}
}
DEFINE_PACKET_END()

//-----------------------------------------------------------------------------
// 경매입찰결과 
// 디비로 가야함.
// 해당 경매건 블럭
//CPacketComposer packet(AUCTION_GB_BID);
//packet.PushBack(&stAuction, sizeof(AUCTION_SS));
//packet.PushBack(&szBidder, sizeof(AUCTION_CHAR));
//g_Connector2BS.SendBufferEx(packet.GetBuffer(),packet.GetLength());		

DEFINE_PACKET_PROC(AUCTION_GB_BID)
{
	DECLARE_STRUCT(AUCTION_SS,	stAuction) ;
	GETDATA(&stAuction, sizeof(stAuction));
	
	// 갱신
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(stAuction.iCategory);
	if(pAuctionArchive)
	{
		if(!pAuctionArchive->Bid(&stAuction))
		{
			SC_ERROR("AUCTION_GB_BID !pAuctionArchive->Bid(&stAuction)\n");
			CAuctionMain::WriteAuctionError(stAuction);
		}
	}
}
DEFINE_PACKET_END()
//-----------------------------------------------------------------------------
// 경매데이타 얻어오기
// 해당 경매건 블럭
DEFINE_PACKET_PROC(AUCTION_GB_BUYOUT_REQ)
{
	DECLARE_STRUCT(AUCTION_BID,	stBid);
	DECLARE_STRUCT(AUCTION_KEY, stKey);

	GETDATA(&stBid, sizeof(AUCTION_BID));
	GETDATA(&stKey, sizeof(AUCTION_KEY));

	GLOBAL_STRING_ID iError = CAuctionMain::Proc_AUCTION_GB_BUYOUT_REQ(pSessionContext, &stBid, &stKey);
	if(iError)
	{
		CAuctionMain::SendPacket_AUCTION_BG_BUYOUT_REQ(pSessionContext, iError, &stBid, &stKey, NULL);
	}
}
DEFINE_PACKET_END()

//packet.PushBack(&stAuction, sizeof(AUCTION_SS));
//packet << iRefresh;
//packet << InstanceID;
//packet << iCharID;
//packet.PushBack(&stKey, sizeof(AUCTION_KEY));
DEFINE_PACKET_PROC(AUCTION_GB_BUYOUT)
{
	INSTANCE_ID	iInstanceID = 0;
	CHARID		iCharID = 0;
	UINT8	iRefresh = 0;
	DECLARE_STRUCT(AUCTION_SS,	stAuction) ;
	DECLARE_STRUCT(AUCTION_KEY,	stKey) ;

	GETDATA(&stAuction, sizeof(stAuction));
	GETVALUE(iRefresh);
	GETVALUE(iInstanceID);
	GETVALUE(iCharID);
	GETDATA(&stKey, sizeof(stKey));
	
	// 갱신
	CAuctionArchive* pAuctionArchive = GetAuctionManager()->GetArchive(stAuction.iCategory);
	if(pAuctionArchive)
	{
		if(!pAuctionArchive->Del(stAuction.iAuctionID))
		{
			SC_ERROR("DEFINE_PACKET_PROC(AUCTION_GB_BUYOUT) !pAuctionArchive->Del \n");
			CAuctionMain::WriteAuctionError(stAuction);
		}
	}

	// 재검색
	if(iRefresh && iCharID)
	{
		CPacketComposer packet(AUCTION_BG_SEARCH); 
		packet << iInstanceID;
		GLOBAL_STRING_ID iErrorMsg = GetAuctionManager()->GetNext(stKey, iCharID, packet);
		if(iErrorMsg)
		{
			packet << iErrorMsg; 
		}
		SENDPACKET_PLAINTEXT(packet);
	}
}
DEFINE_PACKET_END()

//-----------------------------------------------------------------------------
// 등록취소요청(취소)

DEFINE_PACKET_PROC(AUCTION_GB_CANCEL)
{
	DECLARE_STRUCT(AUCTION_FINISH,	stFinish);

	GETDATA(&stFinish, sizeof(AUCTION_FINISH));

	GLOBAL_STRING_ID iError = CAuctionMain::Proc_AUCTION_GB_CANCEL(pSessionContext, &stFinish);
	if(iError)
	{
		CAuctionMain::SendPacket_AUCTION_BG_CANCEL(pSessionContext, iError, &stFinish, NULL, NULL);
	}
}
DEFINE_PACKET_END()

// 자기 입찰 내역 가져오기
DEFINE_PACKET_PROC(AUCTION_GB_INFO_4BIDDER)
{
	INSTANCE_ID		iInstanceID		= 0;
	CHARID			iCharID			= 0;

	GETVALUE(iInstanceID);
	GETVALUE(iCharID);

	// 
	GLOBAL_STRING_ID iErrorID = CAuctionMain::Proc_AUCTION_GB_INFO_4BIDDER(pSessionContext, iInstanceID, iCharID);
	if(iErrorID)
	{
		CAuctionMain::SendPacket_AUCTION_BG_INFO_4BIDDER(pSessionContext, iInstanceID, iErrorID);
	}
}
DEFINE_PACKET_END()

// 자기 등록 내역 가져오기 
DEFINE_PACKET_PROC(AUCTION_GB_INFO_4SELLER)
{
	INSTANCE_ID		iInstanceID		= 0;
	CHARID			iCharID			= 0;

	GETVALUE(iInstanceID);
	GETVALUE(iCharID);

	// 
	GLOBAL_STRING_ID iErrorID = CAuctionMain::Proc_AUCTION_GB_INFO_4SELLER(pSessionContext, iInstanceID, iCharID);
	if(iErrorID)
	{
		CAuctionMain::SendPacket_AUCTION_BG_INFO_4SELLER(pSessionContext, iInstanceID, iErrorID);
	}
}
DEFINE_PACKET_END()


//CPacketComposer packet(AUCTION_DS_);
//packet << uiResult;
//packet << InstanceID;
//packet.PushBack(&stKey, sizeof(AUCTION_KEY));
//packet.PushBack(&stAuction, sizeof(stAuction));
//packet.PushBack(&stBidder3, sizeof(AUCTION_CHAR));
//packet.PushBack(&tMail,sizeof(MAIL_INFO_SS));
//packet.PushBack(&tMail2,sizeof(MAIL_INFO_SS));

// 판매자에게 메일
// 입찰자에게 메일
// 전입찰자에게 삭제

DEFINE_PACKET_PROC(AUCTION_DS_CANCEL)
{
	UINT8			iResult = 0;
	UINT32			iSessionIDForGS = 0;

	DECLARE_STRUCT(AUCTION_FINISH,stFinish) ;
	DECLARE_STRUCT(AUCTION_SS,	stAuction) ;
	DECLARE_STRUCT(MAIL_INFO_SS, tMail2);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail3);

	GETVALUE(iResult);
	GETVALUE(iSessionIDForGS);
	GETDATA(&stFinish, sizeof(stFinish));
	GETDATA(&stAuction, sizeof(stAuction));
	GETDATA(&tMail2, sizeof(MAIL_INFO_SS)); // 입찰자
	GETDATA(&tMail3, sizeof(MAIL_INFO_SS)); // 판매자

	CSessionContext* pSessionContext = GetSessionMgr2()->Find(iSessionIDForGS);

	GLOBAL_STRING_ID iErrorID = CAuctionMain::Proc_AUCTION_DS_CANCEL(iResult, pSessionContext, &stFinish, stAuction, tMail2, tMail3 );

	if(iErrorID)
	{
		CAuctionMain::SendPacket_AUCTION_BG_CANCEL(pSessionContext, iErrorID, &stFinish, NULL, NULL);
	}

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(AUCTION_DS_FINISH_SELL)
{
	UINT8			iResult = 0;
	UINT32			iSessionIDForGS = 0;

	DECLARE_STRUCT(AUCTION_FINISH,stFinish) ;
	DECLARE_STRUCT(AUCTION_SS,	stAuction) ;
	DECLARE_STRUCT(MAIL_INFO_SS, tMail2);
	DECLARE_STRUCT(MAIL_INFO_SS, tMail3);

	GETVALUE(iResult);
	GETDATA(&stAuction, sizeof(stAuction));
	GETDATA(&tMail2, sizeof(MAIL_INFO_SS)); // 판매자
	GETDATA(&tMail3, sizeof(MAIL_INFO_SS)); // 입찰자

	GLOBAL_STRING_ID iErrorID = CAuctionMain::Proc_AUCTION_DS_FINISH_SELL(iResult, stAuction, tMail2, tMail3 );

	if(iErrorID)
	{
		//* 경매미결 : 소스검토시 논의 해야함 */		
		SC_ERROR("Proc_AUCTION_DS_FINISH_SELL !Proc_AUCTION_DS_FINISH_SELL \n");
		CAuctionMain::WriteAuctionError(stAuction);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(AUCTION_DS_FINISH_CANCEL)
{
	UINT8			iResult = 0;
	UINT32			iSessionIDForGS = 0;

	DECLARE_STRUCT(AUCTION_FINISH,stFinish) ;
	DECLARE_STRUCT(AUCTION_SS,	stAuction) ;
	DECLARE_STRUCT(MAIL_INFO_SS, tMail);

	GETVALUE(iResult);
	GETDATA(&stAuction, sizeof(stAuction));
	GETDATA(&tMail, sizeof(MAIL_INFO_SS)); // 판매자

	GLOBAL_STRING_ID iErrorID = CAuctionMain::Proc_AUCTION_DS_FINISH_CANCEL(iResult, stAuction, tMail);

	if(iErrorID)
	{
		SC_ERROR("DEFINE_PACKET_PROC(AUCTION_DS_FINISH_CANCEL) !Proc_AUCTION_DS_FINISH_CANCEL \n");
		CAuctionMain::WriteAuctionError(stAuction);
	}

}
DEFINE_PACKET_END()


//-----------------------------------------------------------------------------
// 검색
DEFINE_PACKET_PROC(AUCTION_GB_SEARCH)
{
	INSTANCE_ID		iInstanceID = 0;
	CHARID			iCharID		= 0;
	AUCTION_KEY		stAuctionKey = {0, };
	
	GETVALUE(iInstanceID);
	GETVALUE(iCharID);
	GETDATA(&stAuctionKey,sizeof(AUCTION_KEY));
	
	CPacketComposer packet(AUCTION_BG_SEARCH); 
	packet << iInstanceID;
	GLOBAL_STRING_ID iErrorMsg = GetAuctionManager()->Search(stAuctionKey, iCharID, packet);
	if(iErrorMsg) packet << (int)0;
	SENDPACKET_PLAINTEXT(packet);
}
DEFINE_PACKET_END()
//-----------------------------------------------------------------------------
// 소트
DEFINE_PACKET_PROC(AUCTION_GB_SORTING)
{
	INSTANCE_ID		iInstanceID	= 0;
	CHARID			iCharID		= 0;
	AUCTION_KEY		stAuctionKey = {0, };
	
	GETVALUE(iInstanceID);
	GETVALUE(iCharID);
	GETDATA(&stAuctionKey,sizeof(AUCTION_KEY));
	
	CPacketComposer packet(AUCTION_BG_SEARCH); 
	packet << iInstanceID;
	GLOBAL_STRING_ID iErrorMsg = GetAuctionManager()->Sorting(stAuctionKey, iCharID, packet);
	if(iErrorMsg) packet << (int) 0;
	SENDPACKET_PLAINTEXT(packet);

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(AUCTION_GB_GETNEXT)
{
	INSTANCE_ID		iInstanceID	= 0;
	CHARID			iCharID		= 0;
	int				iStartNumber = 0;
	AUCTION_KEY		stAuctionKey = {0, };
	
	GETVALUE(iInstanceID);
	GETVALUE(iCharID);
	GETDATA(&stAuctionKey,sizeof(AUCTION_KEY));
	
	CPacketComposer packet(AUCTION_BG_SEARCH); 
	packet << iInstanceID;
	GLOBAL_STRING_ID iErrorMsg = GetAuctionManager()->GetNext(stAuctionKey, iCharID, packet);
	if(iErrorMsg) packet << iErrorMsg;
	SENDPACKET_PLAINTEXT(packet);

}
DEFINE_PACKET_END()

// 낙찰
// Cash를 팔경우 : 판매자 -> 구매자
// Ely를 팔경우 : 구매자 -> 판매자
DEFINE_PACKET_PROC(AUCTION_OS_ACCEPT)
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
	GETDATA(szBillingKey, LEN_BILLING_KEY);
	GETVALUE(uiPlayerID			);
	GETVALUE(iOz				);
	GETVALUE(iMilage			);
	GETVALUE(uiRecvPlayerID		);
	GETVALUE(iRecvRemainOz		);
	GETVALUE(iRecvRemainMilage	);

	CCashJobMsg tCashJob;

	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		CAuctionMain::Proc_AUCTION_JOB_ACCEPT(szBillingKey, iErrorMsg, tCashJob.GetDataBuffer());
	}

	// 이미 나갔거나 잡타입이 다른경우
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_TRADE [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()
//-----------------------------------------------------------------------------

// .유찰
// .등록자에 의한 취소요청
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
	GETDATA(szBillingKey, LEN_BILLING_KEY);
	GETVALUE(uiPlayerID			);
	GETVALUE(iOz				);
	GETVALUE(iMilage			);
	GETVALUE(uiRecvPlayerID		);
	GETVALUE(iRecvRemainOz		);
	GETVALUE(iRecvRemainMilage	);

	CCashJobMsg tCashJob;

	if(GetCashJobManager()->PopCashJob(uiSequenceID, &tCashJob))
	{
		if(tCashJob.GetJobType() == AUCTION_JOB_FINISH_CANCEL)
			CAuctionMain::Proc_AUCTION_JOB_FINISH_CANCEL(szBillingKey, iErrorMsg, tCashJob.GetDataBuffer());
		else
			CAuctionMain::Proc_AUCTION_JOB_CANCEL(szBillingKey, iErrorMsg, tCashJob.GetDataBuffer());

		return;
	}

	// 이미 나갔거나 잡타입이 다른경우
	TCHAR szError[1000] = {0,};
	sprintf(szError, "CASHSHOP_OS_TRADE [%d %d %d %d][%d %d %s %d]\n", iErrorMsg, uiSequenceID, iOz, iMilage, tCashJob.GetSeqID(), tCashJob.GetJobType(), tCashJob.GetAccountID(), tCashJob.GetCharID() );
	SC_ERROR(szError);
}
DEFINE_PACKET_END()
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// 
DEFINE_PACKET_PROC(AUCTION_GB_CACHE_CLEAR)
{
	CHARID			iCharID		= 0;
	GETVALUE(iCharID);
	GetAuctionManager()->ClearCache(iCharID);
}
DEFINE_PACKET_END()