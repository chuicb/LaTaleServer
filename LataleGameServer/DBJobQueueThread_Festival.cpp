// DBJobQueueThread_Festival.cpp

#include "StdAfx.h"

#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// Quick slot
DEFINE_DBJOB_PROC(FESTIVAL_SD_LAST_LOGIN)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CHARID			CharID;
	//FESTIVAL		tFestival = {0,};

	GETVALUE2(CharID);
	//GETDATA2(&tFestival, sizeof(FESTIVAL));


	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	if(!pGameDB->ExSetFestival(CharID/*, tFestival*/))
	{
		/** Logging */
		//char szError[512] = {0,};
		//sprintf(szError, "DEFINE_DBJOB_PROC(PCSTATUS_SD_QUICKSLOT) -- if(!pGameDB->ExSetPCQuickSlot())\n");
		//SC_ERROR(szError);
		//sprintf(szError, "CharID = %d\n", CharID);
		//SC_ERROR(szError);
	}
}

DEFINE_DBJOB_PROC(GIFT_SD_LIST)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}
	bool		bLoop = false;
	int			iNum = 0;
	RESULTCODE  iError = LT_NO_ERROR;

	DECLARE_VAR(TCHAR,szAccountID,MAX_LEN_ID);
	CHARID		iCharID = 0;
	
	GETDATA2(szAccountID, MAX_LEN_ID);
	GETVALUE2(iCharID);

	USER_GIFT tTmpGift ={0,};
	USER_GIFT tGift[120]={0,};

	if(pUserDB->ExGetGiftList(szAccountID,tTmpGift))
	{
		bLoop = true;

		iNum = 0;
		// 2008.04.15 dhpark 일본요청에 의해서 100 -> 120으로 변경합니다. sp도 변경해야함.
		while((iNum < 120) && (bLoop = pUserDB->Fetch())) // 무조건 100 개 이하 // sp내에서도 top 100 설정됨.
		{
			tGift[iNum] = tTmpGift;
			++ iNum ;
		}

	
	}
	else
		iError = LT_ERROR_FAILED;

	CPacketComposer packet(GIFT_DS_LIST);
	packet << iCharID;
	packet << iError;
	packet << iNum;
	packet.PushBack(tGift, sizeof(USER_GIFT)*iNum);
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(GIFT_SD_GET)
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

	CHARID		iCharID		= 0;
	TCHAR		szCharName[LEN_NAME+1] = {0,};
	USERID		iUserID		= 0;
	__int64		iGiftNO		= 0;
	int			iGiftID		= 0;
	__int64		iGMoney		= 0; // CurrentEly
	int			iNum		= 0;
	DBPCItem	tDBPCItem	= {0,};
	
	GETVALUE2(iCharID);
	GETDATA2(szCharName, LEN_NAME);
	GETVALUE2(iUserID);
	GETVALUE2(iGiftNO);
	GETVALUE2(iGiftID);
	GETVALUE2(iGMoney);
	GETVALUE2(iNum);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));

	bool bResult = pUserDB->ExSetGiftGetting(szCharName, iGiftNO);
	if(bResult) // 실패
	{
		bResult = pGameDB->ExGiftItem(iUserID, iCharID, iGMoney, tDBPCItem);
		if(!bResult) // 실패
		{
			// 로그
		}
	}

	CPacketComposer packet(GIFT_DS_GET);
	if(bResult)  // 성공인경우
	{
		packet << LT_NO_ERROR;
		packet << iCharID;
		packet << iGiftNO;
		packet << iGiftID;
		packet << iGMoney;
		packet << iNum;
		packet.PushBack(&tDBPCItem, sizeof(DBPCItem));
	}
	else
	{
		packet << LT_ERROR_FAILED;
		packet << iCharID;
	}
	
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(GIFT_SD_ADD)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}

	CHARID		iCharID = 0;
	USER_GIFT	tGift = {0,}; 
	
	DECLARE_VAR(TCHAR,szAccount,MAX_LEN_ID);

	GETVALUE2(iCharID);
	GETDATA2(szAccount, MAX_LEN_ID);
	GETDATA2(&tGift, sizeof(USER_GIFT));

	bool bResult = pUserDB->ExAddGift(szAccount, tGift);
	if(!bResult) // 실패
	{
		/** Gift 미결 : 로그*/
	}
}