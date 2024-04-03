#include "StdAfx.h"
#include "PC.h"
#include "ODBC4GameDB.h"
#include "../LataleGameLogic/CashShopInfo.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

bool CODBC4GameDB::ExGetUserItem2(USERID iUserID,DBPCItem &tDBPCItem,UINT8 iContainerType)
{ 
	InitBindParam();
	BindParam(iUserID);
	BindParam(iContainerType);

	bool bok = ExecuteDirect(TEXT("{call dbo.xp_Item_GetByUserID3(?,?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(tDBPCItem.ItemData.iItemNo				);
	BindCol(tDBPCItem.ContainerInfo.ContainerType	);
	BindCol(tDBPCItem.ContainerInfo.SlotIndex		);
	BindCol(tDBPCItem.ItemData.iItemID				);
	BindCol(tDBPCItem.ItemData.iStackCount			);
	BindCol(tDBPCItem.ItemData.iRare				);

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		BindCol(tDBPCItem.ItemData.Opt[i].iID		);
		BindCol(tDBPCItem.ItemData.Opt[i].iValue	);
	}

	BindCol(tDBPCItem.ItemData.iOptPoint			);
	BindCol(tDBPCItem.ItemData.iBackPrice			);
	BindCol(tDBPCItem.ItemData.IsCash				);
	BindCol(tDBPCItem.ItemData.iTimeType			);
	BindCol(tDBPCItem.ItemData.iLifeTime			);
	BindCol(tDBPCItem.ItemData.StartTime			);
	BindCol(tDBPCItem.ItemData.iItemExp				);
	BindCol(tDBPCItem.ItemData.iItemSP				);

	return true; 
}

bool CODBC4GameDB::ExBuyCashItem( USERID iUserID,CHARID iCharID, int iTotalItem, CASHITEM CashItem[])
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);

	// 캐쉬샵은 옵션 붙이지 않기로 함.
	for(int j =0; j<MAX_CASHSHOP_TRADE_ITEM; ++j)
	{
		BindParam(CashItem[j].DBItem.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
		BindParam(CashItem[j].DBItem.ContainerInfo.ContainerType	);
		BindParam(CashItem[j].DBItem.ContainerInfo.SlotIndex		);
		BindParam(CashItem[j].DBItem.ItemData.iItemID			);	
		BindParam(CashItem[j].DBItem.ItemData.iStackCount		);
		BindParam(CashItem[j].DBItem.ItemData.iRare				);
		BindParam(CashItem[j].DBItem.ItemData.iOptPoint			);
		BindParam(CashItem[j].DBItem.ItemData.iBackPrice			);
		BindParam(CashItem[j].DBItem.ItemData.IsCash			);
		BindParam(CashItem[j].DBItem.ItemData.iTimeType			);
		BindParam(CashItem[j].DBItem.ItemData.iLifeTime			);
		BindParam(CashItem[j].DBItem.ItemData.StartTime,			SQL_PARAM_OUTPUT);

	}

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_CashItem_Buy(?,?, ?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?)}"));	
	if(iError || !bResult)
	{

		for(int i =0; i<iTotalItem; ++i)
		{
			char szError[512] = {0,};
			sprintf(szError, "Error[%d] : %d %d xp_BuyCashItem([%I64d,%d,%d,%d,%d,%d,%d,%d ]) \n",
				iError,
				iUserID,
				iCharID,
				CashItem[j].DBItem.ItemData.iItemNo,			
				CashItem[j].DBItem.ContainerInfo.ContainerType,	
				CashItem[j].DBItem.ContainerInfo.SlotIndex,		
				CashItem[j].DBItem.ItemData.iItemID,			
				CashItem[j].DBItem.ItemData.iStackCount,		
				CashItem[j].DBItem.ItemData.iRare,
				CashItem[j].DBItem.ItemData.iBackPrice,
				CashItem[j].DBItem.ItemData.IsCash);
			SC_ERROR(szError);
			return false;
		}
	}

	return bResult;
}

bool CODBC4GameDB::ExBuyCashItemForPresent( USERID &iTargetUserID, CHARID &iTargetCharID, TCHAR *pszTargetCharName, 
										   USERID &iUserID, CHARID &iCharID, TCHAR *pszCharName, 
										   int iTotalItem, PRESENT_CASHITEM tCashItem[], TCHAR *pszComment, TIMESTAMP_STRUCT &aaa)
{
	bool bResult ;
	int iError = 0 ;

	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError		, SQL_PARAM_OUTPUT);

	BindParam(iUserID	);
	BindParam(iCharID	);
	BindParamVarChar(pszCharName,_tcslen(pszCharName));

	BindParam(iTargetUserID		, SQL_PARAM_INPUT_OUTPUT);
	BindParam(iTargetCharID		, SQL_PARAM_INPUT_OUTPUT);
	BindParamVarChar(pszTargetCharName	, _tcslen(pszTargetCharName) );

	for(int j =0; j<MAX_CASHSHOP_TRADE_ITEM; ++j)
	{
		BindParam(tCashItem[j].DBItem.ItemData.iItemNo				, SQL_PARAM_INPUT_OUTPUT);
		BindParam(tCashItem[j].DBItem.ContainerInfo.ContainerType	);
		BindParam(tCashItem[j].DBItem.ContainerInfo.SlotIndex		);
		BindParam(tCashItem[j].DBItem.ItemData.iItemID				);	
		BindParam(tCashItem[j].DBItem.ItemData.iStackCount			);
		BindParam(tCashItem[j].DBItem.ItemData.iRare				);
		BindParam(tCashItem[j].DBItem.ItemData.iOptPoint			);
		BindParam(tCashItem[j].DBItem.ItemData.iBackPrice			);
		BindParam(tCashItem[j].DBItem.ItemData.IsCash				);
		BindParam(tCashItem[j].DBItem.ItemData.iTimeType			);
		BindParam(tCashItem[j].DBItem.ItemData.iLifeTime			);
		BindParam(tCashItem[j].DBItem.ItemData.StartTime			,SQL_PARAM_OUTPUT		);
		BindParam(tCashItem[j].iMailID								,SQL_PARAM_INPUT_OUTPUT	);

		BindParamVarChar(tCashItem[j].szSubject,MAILBOX_MAX_SUBJECT_LEN);
	}

	BindParamVarChar(pszComment,MAILBOX_MAX_MEMO_LEN);


	BindParam(aaa, SQL_PARAM_OUTPUT);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_CashItem_BuyForPresent(?,?,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,     ?,?)}"));	
	if(iError || !bResult)
	{
		for(int i =0; i<iTotalItem; ++i)
		{
			char szError[512] = {0,};
			sprintf(szError, "Error[%d] : actor[%d %d] target[%d %d %s] xp_BuyCashItemForPresent([%I64d,%d,%d,%d,%d,%d,%d,%d ]) \n",
				iError,
				iUserID,
				iCharID,
				iTargetUserID,
				iTargetCharID,
				pszTargetCharName,
				tCashItem[j].DBItem.ItemData.iItemNo,			
				tCashItem[j].DBItem.ContainerInfo.ContainerType,	
				tCashItem[j].DBItem.ContainerInfo.SlotIndex,		
				tCashItem[j].DBItem.ItemData.iItemID,			
				tCashItem[j].DBItem.ItemData.iStackCount,		
				tCashItem[j].DBItem.ItemData.iRare,
				tCashItem[j].DBItem.ItemData.iBackPrice,
				tCashItem[j].DBItem.ItemData.IsCash);
			SC_ERROR(szError);
			return false;
		}
	}

	return bResult;
}

bool CODBC4GameDB::ExCheckForCashPresent(USERID& iTargetUserID, TCHAR *pszTargetCharName)
{
	bool bResult ;
	int iError = 0 ;
	iTargetUserID = 0;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError		, SQL_PARAM_OUTPUT);
	BindParam(iTargetUserID	, SQL_PARAM_OUTPUT);
	BindParamVarChar(pszTargetCharName, _tcslen(pszTargetCharName));

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_CheckForCashPresent(?,?)}"));	
	if(iError || !bResult)
	{
		//for(int i =0; i<iTotalItem; ++i)
		//{
		//	char szError[512] = {0,};
		//	sprintf(szError, "Error[%d] : %d %d xp_BuyCashItem([%I64d,%d,%d,%d,%d,%d,%d,%d ]) \n",
		//		iError,
		//		iUserID,
		//		iCharID,
		//		tItemData[i].ItemData.iItemNo,			
		//		tItemData[i].ContainerInfo.ContainerType,	
		//		tItemData[i].ContainerInfo.SlotIndex,		
		//		tItemData[i].ItemData.iItemID,			
		//		tItemData[i].ItemData.iStackCount,		
		//		tItemData[i].ItemData.iRare,
		//		tItemData[i].ItemData.iBackPrice,
		//		tItemData[i].ItemData.IsCash);
		//	SC_ERROR(szError);
		//	return false;
		//}
		return false;
	}

	return bResult;
}



////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.11 dhpark
// Note		: 찜 추가
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Wish_Insert(USERID iUserID, int iPackageID)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iUserID);
	BindParam(iPackageID);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wish_Insert(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wish_Insert() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iUserID = %d, iPackageID = %d\n", iUserID, iPackageID);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.11 dhpark
// Note		: 찜 삭제
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Wish_Delete(USERID iUserID, int iPackageID)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iUserID);
	BindParam(iPackageID);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wish_Delete(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wish_Delete() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iUserID = %d, iPackageID = %d\n", iUserID, iPackageID);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}
