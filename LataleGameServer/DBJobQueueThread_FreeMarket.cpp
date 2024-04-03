// DBJobQueueThread_FreeMarket.cpp

#include "StdAfx.h"

#include "pcmain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 개인상점에서 물건 사기(DB)
//FREEMARKET_SD_BUY = 871,
// USERID			ActUserID;		// Buyer User의 DB키
// CHARID			ActCharID;		// Buyer PC의 DB키
// UINT64			uiActMoney;		// Buyer PC의 Money(변경후)
// DBPCItem			stActDBPCItem;	// Buyer PC의 DB저장용아이템 정보
// USERID			RcvUserID;		// Seller User의 DB키
// CHARID			RcvCharID;		// Seller PC의 DB키
// UINT64			uiRcvMoney;		// Seller PC의 Money(변경후)
DEFINE_DBJOB_PROC(FREEMARKET_SD_BUY)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	USERID			ActUserID;
	CHARID			ActCharID;
	UINT64			uiActMoney;
	DBPCItem		stActDBPCItem;
	USERID			RcvUserID;
	CHARID			RcvCharID;
	UINT64			uiRcvMoney;

	GETVALUE2(ActUserID);
	GETVALUE2(ActCharID);
	GETVALUE2(uiActMoney);
	GETDATA2(&stActDBPCItem, sizeof(DBPCItem));
	GETVALUE2(RcvUserID);
	GETVALUE2(RcvCharID);
	GETVALUE2(uiRcvMoney);

	CPCMain::Proc_FREEMARKET_SD_BUY(ActUserID, ActCharID, uiActMoney, &stActDBPCItem, RcvUserID, RcvCharID, uiRcvMoney);
}
