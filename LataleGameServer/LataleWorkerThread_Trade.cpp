#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 거래요청
// TRADE_CS_REQUEST = 460,
// GU_ID			DstCharGUID;				// 거래대상자
DEFINE_PACKET_PROC2(TRADE_CS_REQUEST,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID	DstCharGUID = 0;
	UINT32	uiRequestCount = 0;

	GETVALUE(DstCharGUID);
	GETVALUE(uiRequestCount);

	CPCMain::Proc_TRADE_CS_REQUEST(pPC, DstCharGUID,uiRequestCount);
}
DEFINE_PACKET_END()

// 거래대상자의 수락여부
// TRADE_CS_RESPONSE,
// UINT8			bAccept;					// 수락/거절
DEFINE_PACKET_PROC2(TRADE_CS_RESPONSE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT8			byAccept;

	GETVALUE(byAccept);

	CPCMain::Proc_TRADE_CS_RESPONSE(pPC, byAccept);
}
DEFINE_PACKET_END()


// 돈을 거래창에 올린다.
// TRADE_CS_PUSHMONEY,
// UINT64	uiMoney;							// 올린 돈
#ifndef __USE_TRADE_CASH
DEFINE_PACKET_PROC2(TRADE_CS_PUSHMONEY,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT64			uiMoney;

	GETVALUE(uiMoney);

	CPCMain::Proc_TRADE_CS_PUSHMONEY(pPC, uiMoney);

}
#else
DEFINE_PACKET_PROC2(TRADE_CS_PUSHMONEY,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT64			uiMoney;
	int				iCash;								// 올린 오즈
	int				iMile;								// 올린 마일리지

	GETVALUE(uiMoney);

	GETVALUE(iCash);
	GETVALUE(iMile);

	CPCMain::Proc_TRADE_CS_PUSHMONEY(pPC, uiMoney, iCash, iMile);
}
#endif
DEFINE_PACKET_END()

// 아이템을 거래창에 올린다.
// TRADE_CS_PUSHITEM,
// TRADE_ITEM		stTradeItem;				// 아이템을 올린 유저의 컨테이너,슬롯,트레이드슬롯 정보가 들어있는 구조체
DEFINE_PACKET_PROC2(TRADE_CS_PUSHITEM,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	TRADE_ITEM		stTradeItem;

	GETVALUE(stTradeItem);

	CPCMain::Proc_TRADE_CS_PUSHITEM(pPC, &stTradeItem);
}
DEFINE_PACKET_END()

// 아이템을 거래창에서 내린다. Accept상태를 해제함. 
// TRADE_CS_POPITEM,
// SLOT_INDEX		TradeSlotIndex;				// 거래슬롯의 인덱스
DEFINE_PACKET_PROC2(TRADE_CS_POPITEM,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	SLOT_INDEX		TradeSlotIndex;

	GETVALUE(TradeSlotIndex);

	CPCMain::Proc_TRADE_CS_POPITEM(pPC, TradeSlotIndex);
}
DEFINE_PACKET_END()

#ifdef __ADD_PCTRADE
// 상대방이 이미 WAIT한 상태면 거래대기완료모드로, 아니면 WAIT상태
// TRADE_CS_WAIT,
DEFINE_PACKET_PROC2(TRADE_CS_WAIT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_TRADE_CS_WAIT(pPC);
}
DEFINE_PACKET_END()
#endif

// 상대방이 이미 accept한 상태면 거래완료, 아니면 accept상태
// TRADE_CS_ACCEPT,
DEFINE_PACKET_PROC2(TRADE_CS_ACCEPT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_TRADE_CS_ACCEPT(pPC);
}
DEFINE_PACKET_END()

// 거래를 취소합니다.
// TRADE_CS_CANCEL,
DEFINE_PACKET_PROC2(TRADE_CS_CANCEL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CPCMain::Proc_TRADE_CS_CANCEL(pPC);
}
DEFINE_PACKET_END()
