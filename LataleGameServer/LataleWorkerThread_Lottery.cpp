#include "stdafx.h"

#include "LataleGameLogicThread.h"
#include "LT_Error.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"
#include "LTAutoPtr.h"

#include "CPacketComposer.h"

#include "../LataleGameLogic/Localize.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/LotteryManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CThread_DynamicLoading* g_pThread_DynamicLoading;

DEFINE_PACKET_PROC(LOTTERY_SS_MAKING)
{
	GLOBAL_STRING_ID uiErrorID = 0;

	GETVALUE(uiErrorID);

	// Log
	char szError[512] = {0,};
	sprintf(szError, "LOTTERY_SS_MAKING %d %d \n",uiErrorID,  GetLotteryManager()->GetVersion());
	SC_ERROR(szError);

	if(!uiErrorID) // 성공인 경우만 뽑기 오픈이 가능함
		GetLotteryManager()->SetStatus(1);

	// 모든 유저에게 뽑기판 생성 알림
	CPacketComposer packet(LOTTERY_SC_START);
	GetPCMgr()->BroadcastPacket(packet);

	SAFE_DELETE(g_pThread_DynamicLoading);
}
DEFINE_PACKET_END()


// 데이타 갱신
DEFINE_PACKET_PROC2(LOTTERY_CS_UPDATE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	UINT32			iVer;
	
	GETVALUE(iVer);

	int iError = CPCMain::Proc_LOTTERY_CS_UPDATE(pPC, iVer);

	if(iError)
	{
		GLOBAL_STRING_ID iErrorMsg = DEFAULT_ERROR_ID;
		char szError[512] = {0,};
		sprintf(szError, "LOTTERY_CS_UPDATE %d [%d,%d,%s] %d %d %d %d %d\n", iError, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)));
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

// 번호 뽑기
DEFINE_PACKET_PROC2(LOTTERY_CS_CHOICE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	UINT32			iVer		= 0;								// 판버전
	UINT16			iNumber		= 0;							// 선택번호
	TRASH_ITEM		tTrashItem	   ;				// 사용할 아이템 위치정보
	ITEMNO			iUsingItemNo= 0;				// 사용할 아이템 키번호
	int				iUsingEly	= 0;					// 사용할 게임 머니	

	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iVer);
	GETVALUE(iNumber);
	GETDATA(&tTrashItem.iContainerSlot, sizeof(CONTAINER_SLOT));
	GETVALUE(iUsingItemNo);
	GETVALUE(iUsingEly);

	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_LOTTERY_CS_CHOICE(pPC, iVer, iNumber, tTrashItem, iUsingItemNo, iUsingEly);

	if(iErrorMsg)
	{
		CPCMain::SendPacket_LOTTERY_SC_CHOICE(pPC, iErrorMsg,0, NULL,NULL);
		char szError[512] = {0,};
		sprintf(szError, "LOTTERY_CS_UPDATE %d [%d,%d,%s] %d %d %d %d %d\n", iErrorMsg, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)));
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(LOTTERY_DS_CHOICE)
{
	int			iError		= LT_NO_ERROR;
	CHARID		uiCharID		= 0;
	UINT16		iRewardID	= 0;
	__int64		iGMoney		= 0; // CurrentEly
	DBPCItem	tDBPCItem	= {0,};
	TRASH_ITEM	tTrashItem	;
	DBPCItem	tDBTrashItem= {0,};
	
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iError);
	GETVALUE(uiCharID);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->UnsetBlock();
		if(iError == LT_NO_ERROR )
		{
			GETVALUE(iRewardID);
			GETVALUE(iGMoney);
			GETDATA(&tDBPCItem, sizeof(DBPCItem));
			GETDATA(&tTrashItem, sizeof(TRASH_ITEM));
			GETDATA(&tDBTrashItem, sizeof(DBPCItem));

			CPCMain::Proc_LOTTERY_DS_CHOICE(pPC, iRewardID, iGMoney, tDBPCItem, tDBTrashItem, tTrashItem);
		}
		else
		{
			CPacketComposer packet(LOTTERY_SC_CHOICE);
			packet << pPC->GetGUID();
			packet << DEFAULT_ERROR_ID;
			SENDPACKET2(pPC, packet);
		}
	}
}
DEFINE_PACKET_END()
