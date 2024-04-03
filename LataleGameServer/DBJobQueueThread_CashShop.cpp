//DBJobQueueThread_Cashshop.cpp

#include "StdAfx.h"

#include "pcmain.h"

#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_DBJOB_PROC(CASHSHOP_SD_BUY)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	USERID		iUserID;
	int			iPackageID;
	int			iOz;
	int			iMileage;
	int			iTotalItem;
	CASHITEM	CashItem[MAX_CASHSHOP_TRADE_ITEM];

	GETVALUE2(iCharID);
	GETVALUE2(iUserID);
	GETVALUE2(iPackageID);
	GETVALUE2(iOz);
	GETVALUE2(iMileage);
	GETVALUE2(iTotalItem);
	GETDATA2(CashItem, sizeof(CASHITEM)*iTotalItem);

	UINT8 uiResult = pGameDB->ExBuyCashItem(iUserID, iCharID,iTotalItem, CashItem);
	if(!uiResult) 
	{

	}

	CPacketComposer packet(CASHSHOP_DS_BUY);
	packet << uiResult;
	packet << iCharID;
	packet << iPackageID;
	packet << iOz;
	packet << iMileage;
	packet << iTotalItem;
	packet.PushBack(CashItem, sizeof(CASHITEM)*iTotalItem);

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(CASHSHOP_SD_CHECK_PRESENT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	// Account 얻기
	CODBC4UserDB* pUserDB = GetDBJobQueueThread()->GetUserDB();
	if(!pUserDB)
	{
		assert(pUserDB);
	}

	UINT8		uiResult				= 0;
	CHARID		iCharID					= 0;
	CHARID		iTargetUserID			= 0;
	TCHAR		szTargetAccountID[MAX_LEN_ID + 1] = {0,};
	TCHAR		szTargetCharName[LEN_NAME + 1] = {0,};
	int			iPackageID				= 0;
	int			iBuyOz					= 0;
	int			iBuyMileage				= 0;
	//
	int			iTotalItem				= 0;
	PRESENT_CASHITEM	CashItem[MAX_CASHSHOP_TRADE_ITEM] ;
	//--
	TCHAR		szComment[MAX_MAIl_BODY_LEN+1] = {0,};

	GETVALUE2(iCharID);
	GETDATA2(szTargetCharName, LEN_NAME);
	GETVALUE2(iPackageID);
	GETVALUE2(iBuyOz);
	GETVALUE2(iBuyMileage);
	//--
	GETVALUE2(iTotalItem);
	GETDATA2(CashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
	//--
	GETDATA2(szComment, sizeof(TCHAR)*MAX_MAIl_BODY_LEN);

	// 캐릭터 정보 체크.
	uiResult = pGameDB->ExCheckForCashPresent(iTargetUserID, szTargetCharName);
	if(!uiResult) // 실패
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_DBJOB_PROC(CASHSHOP_SD_CHECK_PRESENT)() -- if(!pUserDB->ExCheckForCashPresent()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s, iCharUserID = %d, szDBID = %s \n", szTargetCharName, iTargetUserID,  szTargetAccountID);
		SC_ERROR(szError);

	}

	if(uiResult )
	{
		uiResult = pUserDB->ExGetID(iTargetUserID, szTargetAccountID);
		if(!uiResult)
		{
			char szError[512] = {0,};
			sprintf(szError, "DEFINE_DBJOB_PROC(CASHSHOP_SD_CHECK_PRESENT)() -- if(!pUserDB->ExGetID()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s, iCharUserID = %d, szDBID = %s \n", szTargetCharName, iTargetUserID,  szTargetAccountID);
			SC_ERROR(szError);
		}
	}

	CPacketComposer packet(CASHSHOP_DS_CHECK_PRESENT);
	packet << uiResult;
	packet << iCharID;
	packet.PushBack(szTargetAccountID, MAX_LEN_ID);
	packet.PushBack(szTargetCharName, LEN_NAME);
	packet << iPackageID;
	packet << iBuyOz;
	packet << iBuyMileage;
	//------------------
	packet << iTotalItem;
	packet.PushBack(CashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
	//------------------
	packet.PushBack(szComment, sizeof(TCHAR)*MAILBOX_MAX_SUBJECT_LEN);

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(CASHSHOP_SD_BUY_PRESENT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}
	USERID		iUserID = 0;
	CHARID		iCharID = 0;
	TCHAR		szCharName[LEN_NAME + 1] = {0,};
	
	CHARID		iTargetCharID = 0;
	USERID		iTargetUserID = 0;
	TCHAR		szTargetCharName[LEN_NAME + 1] = {0,};

	int			iPackageID	= 0;
	int			iOz			= 0;
	int			iMileage	= 0;
	int			iTotalItem	= 0;
	PRESENT_CASHITEM	tCashItem[MAX_CASHSHOP_TRADE_ITEM] ;
	TCHAR		szComment[MAX_MAIl_BODY_LEN+1] = {0,};

	TIMESTAMP_STRUCT aaa = {0,};
	GETVALUE2(iUserID);
	GETVALUE2(iCharID);
	GETDATA2(szCharName, LEN_NAME);
	GETDATA2(szTargetCharName, LEN_NAME);
	GETVALUE2(iPackageID);
	GETVALUE2(iOz);
	GETVALUE2(iMileage);
	GETVALUE2(iTotalItem);
	GETDATA2(tCashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
	GETDATA2(szComment, sizeof(TCHAR)*MAX_MAIl_BODY_LEN);

	UINT8 uiResult = pGameDB->ExBuyCashItemForPresent(iTargetUserID, iTargetCharID, szTargetCharName,
														iUserID, iCharID, szCharName,
														iTotalItem, tCashItem, szComment,aaa);
	if(!uiResult) // 실패
	{
		// Log 필요하듯합니다. ^^;;
	}

	CPacketComposer packet(CASHSHOP_DS_BUY_PRESENT);
	packet << uiResult;
	packet << iCharID;
	packet.PushBack(szCharName, LEN_NAME);
	packet << iTargetUserID;
	packet << iTargetCharID;
	packet.PushBack(szTargetCharName, LEN_NAME);
	packet << iPackageID;
	packet << iOz;
	packet << iMileage;
	packet << iTotalItem;
	packet.PushBack(tCashItem, sizeof(PRESENT_CASHITEM)*iTotalItem);
	packet.PushBack(szComment, sizeof(TCHAR)*MAILBOX_MAX_SUBJECT_LEN);
	packet.PushBack(&aaa, sizeof(TIMESTAMP_STRUCT));

	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

DEFINE_DBJOB_PROC(CASHSHOP_SD_SELL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID = 0;
	DBPCItem	tDBPCItem = {0,};
	TRASH_ITEM	tTrashItem = {CONTAINER_TYPE_INVALID,0,0,};
	int			iRewardMileage = 0;

	DECLARE_VAR(TCHAR,szAccountID,MAX_LEN_ID);
	DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);

	GETVALUE2(iCharID);
	GETDATA2(szAccountID, MAX_LEN_ID);
	GETDATA2(szCharName, sizeof(TCHAR)*LEN_NAME);
	GETVALUE2(iRewardMileage);
	GETDATA2(&tDBPCItem, sizeof(DBPCItem));
	GETDATA2(&tTrashItem, sizeof(TRASH_ITEM));
	

	int		iResult = pGameDB->ExUpdateItemCount(tDBPCItem); // 0: no error

	if(!iResult)
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError, "CASHSHOP_SD_SELL[%d][%d] ::ExUpdateItemCount\n",iCharID,iRewardMileage);
		SC_ERROR(szError);
	}

	//2006. 2. 25 손정이
	CPacketComposer packet(CASHSHOP_DS_SELL);
	packet << iResult;
	packet << iCharID;
	packet.PushBack(szAccountID, MAX_LEN_ID);
	packet.PushBack(szCharName, sizeof(TCHAR)*LEN_NAME);
	packet << iRewardMileage;
	packet.PushBack(&tDBPCItem, sizeof(DBPCItem));
	packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));

	// Push Msg
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
}

// 찜추가(DB)
//CASHSHOP_SD_WISH_ADD,
// USERID				uiUserID;		// 유저아이디
// int					iPackageID;		// 패키지아이디
DEFINE_DBJOB_PROC(CASHSHOP_SD_WISH_ADD)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	USERID			uiUserID;
	int				iPackageID;

	GETVALUE2(uiUserID);
	GETVALUE2(iPackageID);

	CPCMain::Proc_CASHSHOP_SD_WISH_ADD(uiUserID, iPackageID);
}

// 찜삭제(DB)
//CASHSHOP_SD_WISH_DEL,
// USERID				uiUserID;		// 유저아이디
// int					iPackageID;		// 패키지아이디
DEFINE_DBJOB_PROC(CASHSHOP_SD_WISH_DEL)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	USERID			uiUserID;
	int				iPackageID;

	GETVALUE2(uiUserID);
	GETVALUE2(iPackageID);

	CPCMain::Proc_CASHSHOP_SD_WISH_DEL(uiUserID, iPackageID);
}