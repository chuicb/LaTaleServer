// // LataleWorkerThread4MGMT_Auction.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"
#include "SessionManager2.h"
#include "../LataleGameLogic/AuctionTypes.h"

DEFINE_PACKET_PROC(AUCTION_GM_BIDDEL)
{
	__int64		iAuctionID = 0;
	DECLARE_STRUCT(AUCTION_CHAR, stBidder3);
	GETDATA(&stBidder3, sizeof(AUCTION_CHAR));
	GETVALUE(iAuctionID);

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stBidder3.iUserID);

	if(!pUser) return;

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetServerID());
	if(!pServerInfo || !pServerInfo->IsGameServer())
	{
		return ;
	}

	CPacketComposer packet(AUCTION_MG_BIDDEL);
	packet.PushBack(&stBidder3, sizeof(AUCTION_CHAR));
	packet << iAuctionID;
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	return;	
}
DEFINE_PACKET_END()

// 이전 입찰자
// 입찰리스트 관리용 패킷
DEFINE_PACKET_PROC(AUCTION_GM_BID)
{
	DECLARE_STRUCT(AUCTION_CHAR, stUser);
	DECLARE_STRUCT(AUCTION_SS, stAuction);

	GETDATA(&stUser, sizeof(stUser));
	GETDATA(&stAuction, sizeof(AUCTION_SS));

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.iUserID);

	if(!pUser) return;

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetServerID());
	if(!pServerInfo || !pServerInfo->IsGameServer())
	{
		return ;
	}

	CPacketComposer packet(AUCTION_MG_BID);
	packet.PushBack(&stUser, sizeof(AUCTION_CHAR));
	packet.PushBack(&stAuction, sizeof(AUCTION_SS));
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	return;	
}
DEFINE_PACKET_END()

// 경매물건종료
// 입찰리스트 관리용 패킷
DEFINE_PACKET_PROC(AUCTION_GM_FINISH)
{
	GLOBAL_STRING_ID iErrorID = 0;
	__int64		iAuctionID = 0;
	DECLARE_STRUCT(AUCTION_CHAR, stUser);
	UINT8		iRefreshCash = 0;
	
	GETDATA(&stUser, sizeof(stUser));
	GETVALUE(iErrorID);
	GETVALUE(iAuctionID);
	GETVALUE(iRefreshCash);

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.iUserID);

	if(!pUser) return;

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetServerID());
	if(!pServerInfo || !pServerInfo->IsGameServer())
	{
		return ;
	}

	CPacketComposer packet(AUCTION_MG_FINISH);
	packet.PushBack(&stUser, sizeof(AUCTION_CHAR));
	packet << iErrorID ;
	packet << iAuctionID;
	packet << iRefreshCash;
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	return;	
}
DEFINE_PACKET_END()

// 경매물건종료
// 입찰리스트 관리용 패킷
DEFINE_PACKET_PROC(AUCTION_GM_FINISH_SELL)
{
	__int64		iAuctionID = 0;
	DECLARE_STRUCT(AUCTION_CHAR, stUser);
	UINT8		iRefreshCash = 0;
	DECLARE_STRUCT(AUCTION_CHAR, stBuyer);
	
	GETDATA(&stUser, sizeof(stUser));
	GETVALUE(iAuctionID);
	GETVALUE(iRefreshCash);
	GETDATA(&stBuyer, sizeof(stBuyer));

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(stUser.iUserID);

	if(!pUser) return;

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(pUser->GetServerID());
	if(!pServerInfo || !pServerInfo->IsGameServer())
	{
		return ;
	}

	CPacketComposer packet(AUCTION_MG_FINISH_SELL);
	packet.PushBack(&stUser, sizeof(AUCTION_CHAR));
	packet << iAuctionID;
	packet << iRefreshCash;
	packet.PushBack(&stBuyer, sizeof(AUCTION_CHAR));
	CIOCPThread2::SendPacket_PlainText(pServerInfo->GetSocketContext(),packet.GetBuffer(),packet.GetLength());
	return;	
}
DEFINE_PACKET_END()