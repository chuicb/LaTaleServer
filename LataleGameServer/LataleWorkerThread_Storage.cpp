#include "stdafx.h"


#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCManager.h"

#include "GeoObject.h"
#include "NPCManager.h"
#include "NPC.h"
#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 창고에 게임머니 보관하기
// STORAGE_CS_INMONEY = 440,
// UINT64			uiMoney;		// 보관하려는 금액
DEFINE_PACKET_PROC2(STORAGE_CS_INMONEY,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT64			uiMoney;	// 보관하려는 금액

	GETVALUE(uiMoney);

	CPCMain::Proc_STORAGE_CS_INMONEY(pPC, uiMoney);
}
DEFINE_PACKET_END()

// 창고에서 게임머니 가져오기
// STORAGE_CS_OUTMONEY,
// UINT64			uiMoney;		// 꺼내려고하는 금액
DEFINE_PACKET_PROC2(STORAGE_CS_OUTMONEY,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	UINT64			uiMoney;	// 꺼내려고하는 금액

	GETVALUE(uiMoney);

	CPCMain::Proc_STORAGE_CS_OUTMONEY(pPC, uiMoney);
}
DEFINE_PACKET_END()
