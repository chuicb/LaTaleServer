// DBJobQueueThread_Trade.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"


#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 거래완료(DB)
// TRADE_SD_ACCEPT,
// USERID			ActUserID;		// Accept를 누른 User의 DB키
// CHARID			ActCharID;		// Accept를 누른 PC의 DB키
// UINT64			uiActMoney;		// Accept를 누른 PC의 Money(변경후)
// int				iActItemCnt;	// Accept를 누른 PC의 DB저장용아이템 개수
// DBPCItem			stActDBPCItem;	// Accept를 누른 PC의 DB저장용아이템 정보
// DBPCItem			stActDBPCItem;	// Accept를 누른 PC의 DB저장용아이템 정보
// DBPCItem			stActDBPCItem;	// Accept를 누른 PC의 DB저장용아이템 정보
// ...								// Accept를 누른 PC의 DB저장용아이템 개수만큼
// USERID			RcvUserID;		// 상대방 User의 DB키
// CHARID			RcvCharID;		// 상대방 PC의 DB키
// UINT64			uiRcvMoney;		// 상대방 PC의 Money(변경후)
// int				iRcvItemCnt;	// 상대방 PC의 DB저장용아이템 개수
// DBPCItem			stRcvDBPCItem;	// 상대방 PC의 DB저장용아이템 정보
// DBPCItem			stRcvDBPCItem;	// 상대방 PC의 DB저장용아이템 정보
// DBPCItem			stRcvDBPCItem;	// 상대방 PC의 DB저장용아이템 정보
// ...								// 상대방 PC의 DB저장용아이템 개수만큼
DEFINE_DBJOB_PROC(TRADE_SD_ACCEPT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	USERID			ActUserID;
	CHARID			ActCharID;
	UINT64			uiActMoney;
	int				iActItemCnt;
	DBPCItem		arrActDBPCItem[MAX_TRADE_SLOT];
	USERID			RcvUserID;
	CHARID			RcvCharID;
	UINT64			uiRcvMoney;
	int				iRcvItemCnt;
	DBPCItem		arrRcvDBPCItem[MAX_TRADE_SLOT];

	ZeroMemory(arrActDBPCItem, sizeof(DBPCItem)*MAX_TRADE_SLOT);
	ZeroMemory(arrRcvDBPCItem, sizeof(DBPCItem)*MAX_TRADE_SLOT);

	GETVALUE2(ActUserID);
	GETVALUE2(ActCharID);
	GETVALUE2(uiActMoney);
	GETVALUE2(iActItemCnt);
	for(int i=0; i<iActItemCnt; i++)
	{
		GETDATA2(&arrActDBPCItem[i], sizeof(DBPCItem));
	}
	GETVALUE2(RcvUserID);
	GETVALUE2(RcvCharID);
	GETVALUE2(uiRcvMoney);
	GETVALUE2(iRcvItemCnt);
	for(int i=0; i<iRcvItemCnt; i++)
	{
		GETDATA2(&arrRcvDBPCItem[i], sizeof(DBPCItem));
	}

	CPCMain::Proc_TRADE_SD_ACCEPT(ActUserID, ActCharID, uiActMoney, arrActDBPCItem, RcvUserID, RcvCharID, uiRcvMoney, arrRcvDBPCItem);
}
