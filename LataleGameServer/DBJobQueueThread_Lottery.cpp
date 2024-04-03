
#include "StdAfx.h"

#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_DBJOB_PROC(LOTTERY_SD_CHOICE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}

	USERID		iUserID		= 0;
	CHARID		iCharID		= 0;
	UINT16		iRewardID	= 0;
	__int64		iGMoney		= 0; // CurrentEly
	DBPCItem	tDBPCItem	= {0,};
	TRASH_ITEM	tTrashItem	;
	DBPCItem	tDBTrashItem= {0,};
	
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE2(iUserID);
	GETVALUE2(iCharID);
	GETVALUE2(iRewardID);
	GETVALUE2(iGMoney);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));
	GETDATA2(&tTrashItem, sizeof(TRASH_ITEM));
	GETDATA2(&tDBTrashItem, sizeof(DBPCItem));

	bool bResult = pGameDB->ExLotteryChoice(iUserID, iCharID, iGMoney, tDBPCItem, tDBTrashItem);
	if(bResult) // 실패
	{
		// 로그
	}

	CPacketComposer packet(LOTTERY_DS_CHOICE);
	if(bResult)  // 성공인경우
	{
		packet << LT_NO_ERROR;
		packet << iCharID;
		packet << iRewardID;;
		packet << iGMoney;
		packet.PushBack(&tDBPCItem, sizeof(DBPCItem));
		packet.PushBack(&tTrashItem,sizeof(TRASH_ITEM));
		packet.PushBack(&tDBTrashItem,sizeof(DBPCItem));

	}
	else
	{
		packet << LT_ERROR_FAILED;
		packet << iCharID;
	}
	
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}