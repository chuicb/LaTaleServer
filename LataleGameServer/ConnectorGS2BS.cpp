// ConnectorGS2MS.cpp

#include "StdAfx.h"
#include "ConnectorGS2BS.h"
#include "CPacketProcManager.h"
#include "../Common/ServerStatisticsDefines.h"
#include "PC.h"
#include "PCManager.h"
#include "pcMain.h"

#include "PacketMsg.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;

extern string g_sServerName;
extern int g_iServerType;

extern CPacketProcManager<LPPACKET_PROC> g_ProcMgr;
extern int g_iAuctionStatus;
extern CConnectorGS2BS	g_Connector2BS;

////////////////////////////////////////////////////////////////////////////////
// CALLBACK


////////////////////////////////////////////////////////////////////////////////
// members

CConnectorGS2BS::CConnectorGS2BS(void) : m_usServerID(0)
{
	m_usWorldID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;
	m_iServerType = 0;
}

CConnectorGS2BS::~CConnectorGS2BS(void)
{
}

bool CConnectorGS2BS::Init()
{
	m_usWorldID = 0;
	m_usServerID = 0;
	memset(&m_szLocalIP,0,sizeof(m_szLocalIP));
	memset(&m_szPublicIP,0,sizeof(m_szPublicIP));
	m_usPort = 0;

	m_iServerType = g_iServerType;

	RegisterFunction();

	SetDispathFunc(CConnectorGS2BS::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnectorGS2BS::Exit()
{
	CConnector::Exit();
	return true;
}

void CConnectorGS2BS::RegisterFunction()
{
	REGISTER_RSPACKET_PROC(BG_REGISTER_SERVER);
	REGISTER_RSPACKET_PROC(AUCTION_BG_START);
	REGISTER_RSPACKET_PROC(AUCTION_BG_SEARCH);
	REGISTER_RSPACKET_PROC(AUCTION_BG_BID_REQ);
	REGISTER_RSPACKET_PROC(AUCTION_BG_BUYOUT_REQ);
	REGISTER_RSPACKET_PROC(AUCTION_BG_CANCEL);
	REGISTER_RSPACKET_PROC(AUCTION_BG_INFO_4BIDDER);
	REGISTER_RSPACKET_PROC(AUCTION_BG_INFO_4SELLER);
	REGISTER_RSPACKET_PROC(AUCTION_BG_BIDLIST);
	REGISTER_RSPACKET_PROC(AUCTION_BG_SELLLIST);
}
void CConnectorGS2BS::SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType)
{
	m_usWorldID = wid;
	m_usServerID = sid;
	_tcsncpy(m_szLocalIP,pszLocalIP,LEN_IP);
	_tcsncpy(m_szPublicIP,pszPublicIP,LEN_IP);
	m_usPort = uiPort;
	m_iServerType = iServerType;
}

int CConnectorGS2BS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;


	SERVER_INFO serverInfo = {0,};

	serverInfo.worldID = m_usWorldID;
	serverInfo.serverID = m_usServerID;
	_tcsncpy(serverInfo.localIP,m_szLocalIP,LEN_IP);
	_tcsncpy(serverInfo.publicIP,m_szPublicIP,LEN_IP);
	serverInfo.port = m_usPort;

	_tcsncpy(serverInfo.name,g_sServerName.c_str(),LEN_SERVERNAME-1);

	serverInfo.maxUsers = 0;
	serverInfo.curUsers = 0;
	serverInfo.serverType = m_iServerType;
	serverInfo.optionFlags = 0;

	CPacketComposer packet(GB_REGISTER_SERVER);
	packet.PushBack(&serverInfo,sizeof(SERVER_INFO));

	if(!SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		return -1;
	}

	return 0;
}

int CConnectorGS2BS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnectorGS2BS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{

	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnectorGS2BS* pConnector = (CConnectorGS2BS*) pThis;

	CPacketMsg msg = *pPacketMsg;
	//TCHAR* pBuffer = (TCHAR*)msg.GetReadPoint();
	TCHAR* pBuffer = (TCHAR*)pPacketMsg->GetReadPoint();
	CSessionContext* pSessionContext = NULL;
	LPPACKET_PROC pPacketProc = g_ProcMgr.FindProc(pPacketMsg->GetPacketID());
	if(pPacketProc)
	{
		pPacketProc(pThis,pSessionContext,pPacketMsg);
	}
	else
	{
		DebugPrint(">>>[%d][%d][%d] \n",msg.GetLength(),msg.GetKey(),msg.GetPacketID());
	}

	return;

}



///////////////////////////////////////////////////////////////////////////////
// User Defined function
///////////////////////////////////////////////////////////////////////////////

DEFINE_PACKET_PROC3(BG_REGISTER_SERVER)
{
	UINT8 iOpened = AUCTION_CLOSED;
	RESULTCODE resultCode = LT_NO_ERROR;
	GETVALUE(resultCode);
	GETVALUE(iOpened);

	if(resultCode == LT_NO_ERROR)
	{
		DebugPrint(">>> BG_CONNECT(%d) : ConnectGS2BS() success!!!\n",resultCode);
	}
	else
	{
		DebugPrint(">>> MG_CONNECT(%d) : ConnectGS2MS() failed!!!\n",resultCode);
	}

	g_iAuctionStatus = AUCTION_OPEN; // 열림

	if(iOpened) // 열기
	{
		g_iAuctionStatus = AUCTION_OPEN; // 열림
		CPacketComposer packet(AUCTION_SC_OPEN);
		packet << (GLOBAL_STRING_ID) 0;
		GetPCMgr()->BroadcastPacket(packet);
	}
}
DEFINE_PACKET_END()

// 모든 유저에게 경매서버 시작됨을 알림
DEFINE_PACKET_PROC3(AUCTION_BG_START)
{
	
	UINT8		iOpened = 0;
	GETVALUE(iOpened);
	if(iOpened) // 열기
	{
		g_iAuctionStatus = AUCTION_OPEN; // 열림
		CPacketComposer packet(AUCTION_SC_OPEN);
		packet << (GLOBAL_STRING_ID) 0;
		GetPCMgr()->BroadcastPacket(packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(AUCTION_BG_SEARCH)
{
		// GU_ID			iObjectGUID;						// 게임오브젝트아이디
		// int				iNumOfTotalCount;					// 총갯수
		// int				iStartNumber;						// 현재전송처음값이 총갯수중 몇번째값에 해당하는지
		// UINT8			iNumOfAuction;						// 전송될옥션정보갯수
			// AUCTION_HEADER	stAuctionHeader;					// 기본정보
			// AUCTION_GOODS_XX stAuctionGoods;						// 올린 물건 정보( AUCTION_GOODS_ITEM or AUCTION_GOODS_POINT)

	INSTANCE_ID			iInstanceID		= 0;						// 게임오브젝트아이디
	GLOBAL_STRING_ID	iErrorMsg		= 0;
	int					iNumOfTotalCount= 0;					// 총갯수
	int					iStartNumber	= 0;						// 현재전송처음값이 총갯수중 몇번째값에 해당하는지
	UINT8				iNumOfAuction	= 0;						// 전송될옥션정보갯수
	UINT8				iIsItemAuction	= 0;					// 1: 아이템 옥션 0 : 포인트 옵션

	GETVALUE(iInstanceID);
	GETVALUE(iErrorMsg);
	

	 CPC* pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(AUCTION_SC_SEARCH_INFO);
		packet << pPC->GetGUID();
		packet << iErrorMsg; 
		if(!iErrorMsg)
		{
			GETVALUE(iNumOfTotalCount);
			packet << iNumOfTotalCount;
			if(iNumOfTotalCount > 0)
			{
				GETVALUE(iStartNumber);
				GETVALUE(iIsItemAuction);
				GETVALUE(iNumOfAuction);

				packet << iStartNumber;
				packet << iNumOfAuction;
				if(iIsItemAuction)
				{
					ITEM_AUCTION stItemAuction[MAX_AUCTION_LIST] ;
					GETDATA(&stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
					packet.PushBack(&stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
				}
				else
				{	
					POINT_AUCTION	stPointAuction[MAX_POINT_AUCTION_LIST];
					GETDATA(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
					packet.PushBack(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
				}
			}
		}
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(AUCTION_BG_BID_REQ)
{

	GLOBAL_STRING_ID iError = 0;	
	DECLARE_STRUCT(AUCTION_BID,	stBid);

	GETVALUE(iError);
	GETDATA(&stBid, sizeof(AUCTION_BID));

	CPC* pPC = GetPCMgr()->Find(stBid.iInstanceID);

	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(iError)
		{
			CPCMain::SendPacket_AUCTION_SC_BID(pPC, iError, NULL);
		}
		else
		{
			DECLARE_STRUCT(AUCTION_SS,	stAuction); 		
			GETDATA(&stAuction, sizeof(AUCTION_SS));

			// 입찰취소자용 Mail만들기( 상회입찰메일)
            DECLARE_STRUCT(MAIL_INFO_SS, tMail);
			if(stAuction.stBidder1st.iUserID) 
				CPCMain::MakeMAIL_INFO_SS4AuctionCancel4Bidder(MAIL_TYPE_AUCTION_OUTBID, &stAuction, tMail);


			// 입찰자 정보
			AUCTION_CHAR szBidder = {0,};
			szBidder.iUserID = pPC->GetUserID();
			strncpy(szBidder.szAccountName, pPC->GetLoginID(), MAX_LEN_ID_DB);
			szBidder.iCharID = pPC->GetCharID();
			strncpy(szBidder.szCharName, pPC->GetName(), LEN_NAME);

			// 3순위자 정보
			AUCTION_CHAR stBidder3 = {0,};
			memcpy(&stBidder3, &stAuction.stBidder2nd, sizeof(AUCTION_CHAR));
		
			// 2순위입찰자
			memcpy(&stAuction.stBidder2nd, &stAuction.stBidder1st, sizeof(AUCTION_CHAR));
			stAuction.iBidPrice2 = stAuction.iBidPrice1;

			// 최상위 입찰자
			memcpy(&stAuction.stBidder1st, &szBidder, sizeof(AUCTION_CHAR));
			stAuction.iBidPrice1 = stAuction.iOutBidPrice;

			bool bSuccess = false;
			if(AUCTION_ELY(stAuction.iType))
			{
				// GS->OSP
				bSuccess = CPCMain::SendPacket_AUCTION_G2O_BID(pPC, &stAuction, &stBidder3, &tMail);
			}
			else
			{
				// 돈체크후
				if(stAuction.iOutBidPrice <= pPC->GetMoney()) 
				{
					pPC->AddMoney(-stAuction.iOutBidPrice);

					// 다음 상회입찰가 설정 
					stAuction.iOutBidPrice = GET_NEXT_BIDPRICE(stAuction.iBidPrice1, GET_ADD_BIDPRICE(stAuction.iStartPrice) );

					// GS->DB
					if(CPCMain::SendPacket_AUCTION_SD_BID(pPC, &stAuction, &stBidder3, &tMail))	bSuccess = true;

				}
			}
				
			// 에러이므로 블럭설정상태 해제
			if(!bSuccess)
			{
				CPCMain::SendPacket_AUCTION_GB_BLOCK_RELEASE(stAuction.iCategory, stAuction.iAuctionID);
				CPCMain::SendPacket_AUCTION_SC_BID(pPC, DEFAULT_ERROR_ID, NULL);
				return;
			}

			pPC->SetBlock();
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(AUCTION_BG_BUYOUT_REQ)
{

	GLOBAL_STRING_ID iError = 0;	
	DECLARE_STRUCT(AUCTION_BID,	stBid);
	DECLARE_STRUCT(AUCTION_KEY, stKey);

	GETVALUE(iError);
	GETDATA(&stBid, sizeof(AUCTION_BID));
	GETDATA(&stKey, sizeof(AUCTION_KEY));

	CPC* pPC = GetPCMgr()->Find(stBid.iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(iError)
		{
			CPCMain::SendPacket_AUCTION_SC_BUYOUT(pPC, iError, 0);
		}
		else
		{
			DECLARE_STRUCT(AUCTION_SS,	stAuction); 		
			GETDATA(&stAuction, sizeof(AUCTION_SS));

			// 입찰취소 Mail만들기(이전입찰자용)
			DECLARE_STRUCT(MAIL_INFO_SS, stMail2);
			if(stAuction.stBidder1st.iUserID) 
				CPCMain::MakeMAIL_INFO_SS4AuctionCancel4Bidder(MAIL_TYPE_AUCTION_CANCEL_BIDDER, &stAuction , stMail2);

			// 현재입찰자 정보
			AUCTION_CHAR szBidder = {0,};
			szBidder.iUserID = pPC->GetUserID();
			strncpy(szBidder.szAccountName, pPC->GetLoginID(), MAX_LEN_ID_DB);
			szBidder.iCharID = pPC->GetCharID();
			strncpy(szBidder.szCharName, pPC->GetName(), LEN_NAME);

			// 3순위자 정보
			AUCTION_CHAR stBidder3 = {0,};
			memcpy(&stBidder3, &stAuction.stBidder2nd, sizeof(AUCTION_CHAR));
			
			// 이전입찰자
			memcpy(&stAuction.stBidder2nd, &stAuction.stBidder1st, sizeof(AUCTION_CHAR));
			stAuction.iBidPrice2 = stAuction.iBidPrice1;

			// 입찰자(구매자)
			memcpy(&stAuction.stBidder1st, &szBidder, sizeof(AUCTION_CHAR));
			stAuction.iBidPrice1 = stAuction.iBuyOutPrice;

			// Mail 만들기 ( 구매자용)
			DECLARE_STRUCT(MAIL_INFO_SS, stMail);
			CPCMain::MakeMAIL_INFO_SS4AuctionBuy(&stAuction, stMail);

			bool bSuccess = false;
			if(AUCTION_CASH(stAuction.iType))
			{
				// 판매자 Mail 만들기
				DECLARE_STRUCT(MAIL_INFO_SS, stMail3);
				CPCMain::MakeMAIL_INFO_SS4AuctionSell(&stAuction, stMail3);

				bSuccess = CPCMain::Proc_AUCTION_BG_BUYOUT_ELY(pPC, stBid.iRefresh, stKey, stAuction, stBidder3, stMail, stMail2, stMail3);
				pPC->SetLogoutBlock(60000);
			}
			else if(AUCTION_ELY(stAuction.iType))
			{
				SET_AUCTION_FEE(stAuction.iBidPrice1, GetLocalizationManager()->GetFlag(LOCAL_DEFINE_AUCTION_FEE), stAuction.iBidFee );

				// 판매자 Mail 만들기
				DECLARE_STRUCT(MAIL_INFO_SS, stMail3);
				CPCMain::MakeMAIL_INFO_SS4AuctionSell(&stAuction, stMail3);

				bSuccess = CPCMain::Proc_AUCTION_BG_BUYOUT_CASH(pPC, stBid.iRefresh, stKey, stAuction, stBidder3, stMail, stMail2, stMail3);
				pPC->SetLogoutBlock(60000);
			}
			else
			{
				// 판매자 Mail 만들기
				DECLARE_STRUCT(MAIL_INFO_SS, stMail3);
				CPCMain::MakeMAIL_INFO_SS4AuctionSell(&stAuction, stMail3);

				// 돈체크후
				if(stAuction.iBuyOutPrice <= pPC->GetMoney())
				{	
					pPC->AddMoney(-stAuction.iBuyOutPrice);		
			
					// 아이템 위치변경
 					stAuction.stUpItem.ContainerInfo.ContainerType = CONTAINER_MAILBOX;

					// GS->DB
					if(CPCMain::SendPacket_AUCTION_SD_BUYOUT(pPC, stBid.iRefresh, &stKey, &stAuction, &stBidder3, &stMail, &stMail2, &stMail3))	bSuccess = true;
				}
			
			}
			if(!bSuccess)
			{
				CPCMain::SendPacket_AUCTION_GB_BLOCK_RELEASE(stAuction.iCategory, stAuction.iAuctionID);
				CPCMain::SendPacket_AUCTION_SC_BUYOUT(pPC, DEFAULT_ERROR_ID, 0);	
				return;
			}

			pPC->SetBlock();
		}
	}
}
DEFINE_PACKET_END()

	//packet << iErrorID; 
	//packet.PushBack(pstFinish,sizeof(AUCTION_FINISH));
	//if(!iErrorID)
	//{
	//	packet.PushBack(pMail,sizeof(MAIL_INFO_SS));
	//	packet.PushBack(pItem,sizeof(DBPCItem));

DEFINE_PACKET_PROC3(AUCTION_BG_CANCEL)
{
	GLOBAL_STRING_ID iError = 0;	
	DECLARE_STRUCT(AUCTION_FINISH,	stFinish);
	DECLARE_STRUCT(MAIL_INFO_SS,	stMail);
	DECLARE_STRUCT(DBPCItem,	stItem);

	GETVALUE(iError);
	GETDATA(&stFinish, sizeof(AUCTION_FINISH));

	CPC* pPC = GetPCMgr()->Find(stFinish.iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{

		CPCMain::SendPacket_AUCTION_SC_CANCEL(pPC, iError, stFinish.iAuctionID);

		// 메일 보내기
		if(!iError)
		{
			GETDATA(&stMail, sizeof(MAIL_INFO_SS));
			GETDATA(&stItem, sizeof(DBPCItem));

			DECLARE_STRUCT(CONTAINER_ITEM, containerItem);
			containerItem.SlotInfo.ContainerType = (CONTAINER_TYPE)stItem.ContainerInfo.ContainerType;
			containerItem.SlotInfo.SlotIndex = (UINT8)stItem.ContainerInfo.SlotIndex;
			CPCMain::ConvertItemDataToItem(&stItem.ItemData, &containerItem.Item);

			CPCMain::SendPacket_MAILBOX_SC_NEWMAIL(LT_NO_ERROR, pPC->GetUserID(), pPC->GetCharID(), stMail, containerItem) ;

			CPCMain::Proc_CASHSHOP_SS_CASH_INFO(pPC);
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(AUCTION_BG_INFO_4BIDDER)
{

	 INSTANCE_ID		iInstanceID = 0;						// 게임오브젝트아이디
	 GLOBAL_STRING_ID	iErrorID	= 0;

 	 GETVALUE(iInstanceID);
	 GETVALUE(iErrorID);
	
	CPC* pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(AUCTION_SC_INFO_4BIDDER);
		packet << pPC->GetGUID();
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
	}

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC3(AUCTION_BG_INFO_4SELLER)
{

	 INSTANCE_ID		iInstanceID = 0;						// 게임오브젝트아이디
	 GLOBAL_STRING_ID	iErrorID	= 0;

 	 GETVALUE(iInstanceID);
	 GETVALUE(iErrorID);
	
	CPC* pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(AUCTION_SC_INFO_4SELLER);
		packet << pPC->GetGUID();
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
	}

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(AUCTION_BG_BIDLIST)
{

	INSTANCE_ID		iInstanceID = 0;						// 게임오브젝트아이디
	UINT8			iNumOfAuction = 0;
	UINT8			iIsItemAuction = 0;		// 1: 아이템 옥션 0 : 포인트 옵션
 	GETVALUE(iInstanceID);
	GETVALUE(iIsItemAuction);
	GETVALUE(iNumOfAuction);

	CPC* pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(AUCTION_SC_BIDLIST);
		packet << pPC->GetGUID();
		packet << iNumOfAuction;
		if(iIsItemAuction)
		{
			ITEM_AUCTION	stItemAuction[MAX_AUCTION_LIST];
			GETDATA(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
			packet.PushBack(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
		}
		else
		{
			POINT_AUCTION	stPointAuction[MAX_POINT_AUCTION_LIST];
			GETDATA(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
			packet.PushBack(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
		}
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC3(AUCTION_BG_SELLLIST)
{

	INSTANCE_ID		iInstanceID = 0;						// 게임오브젝트아이디
	UINT8			iNumOfAuction = 0;
	UINT8			iIsItemAuction = 0;		// 1: 아이템 옥션 0 : 포인트 옵션
 	GETVALUE(iInstanceID);
	GETVALUE(iIsItemAuction);
	GETVALUE(iNumOfAuction);
	
	CPC* pPC = GetPCMgr()->Find(iInstanceID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		CPacketComposer packet(AUCTION_SC_SELLLIST);
		packet << pPC->GetGUID();
		packet << iNumOfAuction;
		if(iIsItemAuction)
		{
			ITEM_AUCTION	stItemAuction[MAX_AUCTION_LIST];
			GETDATA(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
			packet.PushBack(stItemAuction, sizeof(ITEM_AUCTION)*iNumOfAuction);
		}
		else
		{
			POINT_AUCTION	stPointAuction[MAX_POINT_AUCTION_LIST];
			GETDATA(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
			packet.PushBack(stPointAuction, sizeof(POINT_AUCTION)*iNumOfAuction);
		}
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

