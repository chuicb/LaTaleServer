// LataleWorkerThread_ETC.cpp

#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;
extern CConnectorGS2MS g_Connector2MS;

DEFINE_PACKET_PROC2(GAME_CS_SETOPTION,pPC)
{
	int iGameOptions;
	GETVALUE(iGameOptions);

	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		// 새로운 값으로 설정
		pPC->SetGameOptions(iGameOptions);

		// 설정된 값을 주변에 알림
		GLOBAL_STRING_ID ErrorID = 0; // 오직 성공뿐
		CPacketComposer objPacket(GAME_SC_SETOPTION);
		objPacket.PushBack(pPC->GetGUID());
		objPacket.PushBack(ErrorID);
		objPacket.PushBack(iGameOptions);
		CPCMain::SendPacketToAroundRegions(pPC, objPacket);

#ifdef __ADD_CHATROOM		// 2008.04.15 Hoony		(대화방 서버에 캐릭터의 레벨 정보 갱신)
		if(!pPC->CheckPermission(CHEAT_CS_COMMAND))
		{
			if(pPC->ActionRestrict_IsAllowed(SSO_REQ_CHATROOM_UNUSED))
				CPCMain::SendPacket_CHATROOM_GR_PCINOUT(pPC, g_WorldID, g_ServerID, 1);
			else
				CPCMain::SendPacket_CHATROOM_GR_PCINOUT(pPC, g_WorldID, g_ServerID, 0);
		}
#endif
	}
}
DEFINE_PACKET_END()

/////////////////////////////////////////////////////////////////
// DBJobQ ==> MsgQ  --> Client
//
//// PC가 게임서버로 로긴시 최초 한번 호출되어 DB Load한 결과 처리 부분
//DEFINE_PACKET_PROC(GAME_DS_GETOPTION)
//{
//	CHARID	uiCharID = 0;
//	UINT16	uiGameOptions = 0;
//	GLOBAL_STRING_ID errorID = 0;
//
//	GETVALUE(uiCharID);
//	GETVALUE(errorID);
//	if(errorID == 0)
//		GETVALUE(uiGameOptions);
//
//	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
//	CLTAutoPtr<CPC> apPC(pPC);
//	if(pPC && errorID == 0)
//	{
//		pPC->SetGameOptions(uiGameOptions);
//	}
//}
//DEFINE_PACKET_END()
//
//
//// PC가 게임서버로 로긴아웃시 DB Save한 결과 처리 부분
//DEFINE_PACKET_PROC(GAME_DS_SETOPTION)
//{
//	CHARID	uiCharID = 0;
//	UINT16	uiGameOptions = 0;
//	GLOBAL_STRING_ID errorID = 0;
//
//	GETVALUE(uiCharID);
//	GETVALUE(errorID);
//	if(errorID == 0)
//		GETVALUE(uiGameOptions);
//
//	//CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
//	//CLTAutoPtr<CPC> apPC(pPC);
//	//if(pPC && errorID == 0)
//	//{
//	//}
//	//else
//	//{
//	//}
//}
//DEFINE_PACKET_END()

//////////////////////////////////////////////////////////////////////////
//
// Gift Box
//

DEFINE_PACKET_PROC2(GIFT_CS_LIST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GLOBAL_STRING_ID iError = CPCMain::Proc_GIFT_CS_LIST(pPC);
	if(iError)
	{
		// ERROR PACKET 보내기
		CPacketComposer packet(GIFT_SC_LIST);
		packet << pPC->GetGUID();
		packet << iError;
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GIFT_CS_GET,pPC)
{
	__int64	iGiftNO = 0;
	GETVALUE(iGiftNO);

	CLTAutoPtr<CPC> apPC(pPC);

	LogicError iError = (LogicError)CPCMain::Proc_GIFT_CS_GET(pPC, iGiftNO) ;
	if(iError != ErrNoError)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_GIFT_CS_GET() -- PC %s(%d)  %d %I64d \n", pPC->GetName(), pPC->GetCharID(), iError, iGiftNO);
		SC_ERROR(szError);
		
		// ERROR PACKET 보내기
		CPacketComposer packet(GIFT_SC_GET);
		packet << pPC->GetGUID();
		packet << DEFAULT_ERROR_ID;
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GIFT_DS_LIST)
{
	CHARID	uiCharID	= 0;
	int		iNum		= 0;
	RESULTCODE iError	= 0;
	USER_GIFT tGift[120] ={0,};

	GETVALUE(uiCharID);
	GETVALUE(iError);
	GETVALUE(iNum);
	GETDATA(tGift, sizeof(USER_GIFT)*iNum);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(iError)
		{
			CPacketComposer packet(GIFT_SC_LIST);
			packet << pPC->GetGUID();
			packet << (GLOBAL_STRING_ID)iError;
			SENDPACKET2(pPC, packet);
		}
		else
			CPCMain::Proc_GIFT_DS_LIST(pPC, iNum, tGift);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(GIFT_DS_GET)
{
	CHARID	uiCharID	= 0;	
	int iError			= LT_NO_ERROR;
	__int64 iGiftNO		= 0;
	int		iGiftID		= 0;
	__int64 iGMoney		= 0;
	int		iNum		= 0;
	DBPCItem tDBPCItem = {0,};

	GETVALUE(iError);
	GETVALUE(uiCharID);
	
	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->UnsetBlock();
		if(iError == LT_NO_ERROR )
		{
			GETVALUE(iGiftNO);
			GETVALUE(iGiftID);
			GETVALUE(iGMoney);
			GETVALUE(iNum);
			GETDATA(&tDBPCItem, sizeof(DBPCItem));

			CPCMain::Proc_GIFT_DS_GET(pPC, iGiftNO, iGMoney, iNum, &tDBPCItem);
		}
		else
		{
			CPacketComposer packet(GIFT_SC_GET);
			packet << pPC->GetGUID();
			packet << DEFAULT_ERROR_ID;
			SENDPACKET2(pPC, packet);
		}
	}
}
DEFINE_PACKET_END()

// 서버시간/정보 요청
DEFINE_PACKET_PROC2(SERVERTIME_CS_INFO,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_SERVERTIME_CS_INFO(pPC);
}
DEFINE_PACKET_END()

// 서버가 보낸 보안툴 검사패킷에 대한 응답
DEFINE_PACKET_PROC2(SECURITY_CS_CHECK,pPC)
{
	SECURITY_PACKDATA		stPackData = {0,};			// 보안툴 검증용 데이터
	GETDATA(&stPackData, sizeof(SECURITY_PACKDATA));

	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_SECURITY_CS_CHECK(pPC, &stPackData);
}
DEFINE_PACKET_END()


