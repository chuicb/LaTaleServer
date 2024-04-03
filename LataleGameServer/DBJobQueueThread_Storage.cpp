// DBJobQueueThread_Storage.cpp

#include "StdAfx.h"

#include "pcmain.h"
#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// 창고의 변경된 돈 저장(DB)
// STORAGE_SD_MONEY,
// USERID			UserID;			// User의 DB키
// CHARID			CharID;			// PC의 DB키
// UINT64			uiMoney;		// 변경후 아바타가 가지고 있는 금액
// UINT64			uiStorageMoney;	// 변경후 창고에 저장된 금액
DEFINE_DBJOB_PROC(STORAGE_SD_MONEY)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	USERID			UserID;
	CHARID			CharID;
	UINT64			uiMoney;
	UINT64			uiStorageMoney;

	GETVALUE2(UserID);
	GETVALUE2(CharID);
	GETVALUE2(uiMoney);
	GETVALUE2(uiStorageMoney);

	CPCMain::Proc_STORAGE_SD_MONEY(UserID, CharID, uiMoney, uiStorageMoney);
}
