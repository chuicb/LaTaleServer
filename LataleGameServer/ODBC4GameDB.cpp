#include "StdAfx.h"
#include "PC.h"
#include "Util.h"
#include "ODBC4GameDB.h"
#include "../LataleGameLogic/EffectManager.h"
#include "../LataleGameLogic/ItemMixManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iServerType;

CODBC4GameDB::CODBC4GameDB(void)
{
}

CODBC4GameDB::~CODBC4GameDB(void)
{
}

//////////////////////////////////////////////////////////////////////////
//
//	Execute Query Handle
//
//////////////////////////////////////////////////////////////////////////





//////////////////////////////////////////////////////////////////////////
//
// User Data Area
//
#ifdef _ADD_WEDDING

bool CODBC4GameDB::ExGetPCBasic(TCHAR* pszCharName,USERID& userID,DBDataPC &PCInfo, TIMESTAMP_STRUCT& CurrTime, TIMESTAMP_STRUCT& WeddingPartingTime)
{
	if(!pszCharName) return false;

	int rowCount= 0;
	InitBindParam();
	BindParam(rowCount,SQL_PARAM_OUTPUT);
	BindParam(pszCharName,LEN_NAME);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_getPCByCharName3(?)}"));
	if(!bok) return false;

	InitBindCol();

	_tcsncpy(PCInfo.szName,pszCharName,LEN_NAME);

	BindCol(userID);
	BindCol(PCInfo.uiCharID);
	BindCol(PCInfo.Sex);
	BindCol(PCInfo.uiLv);
	BindCol(PCInfo.iHP);
	BindCol(PCInfo.iSP);
	BindCol(PCInfo.iExp);
	BindCol(PCInfo.uiMoney);
	BindCol(PCInfo.uiClass);
	BindCol(PCInfo.uiStageID);
	BindCol(PCInfo.uiMapGroupID);
	BindCol(PCInfo.iRevivalMap);
	BindCol(PCInfo.iTownMap);
	BindCol(PCInfo.uiLayer);
	BindCol(PCInfo.iX);
	BindCol(PCInfo.iY);
	BindCol(PCInfo.uiDir);
	BindCol(PCInfo.iSkillFreePoint);
	BindCol(PCInfo.iSkillExtendPoint);
	BindCol(PCInfo.iGameOptions);
	BindCol(PCInfo.uiPermission);
	BindCol(PCInfo.iFame);
	// 추가
	BindCol(PCInfo.Stat[STAT_LUK]);
	BindCol(PCInfo.Stat[STAT_ATK]);
	BindCol(PCInfo.Stat[STAT_DEF]);
	BindCol(PCInfo.Stat[STAT_ELE]);
	BindCol(PCInfo.iTitleID);
	BindCol(CurrTime);

	BindCol(PCInfo.iWeddingID);
	BindCol(PCInfo.iWeddingPartingNum);
	BindCol(WeddingPartingTime);

	///add by chenhao 08.7.28
	BindCol((unsigned char *)(&PCInfo.tExtendData), sizeof(USER_EXTEND_DATA));

	bool bOK = Fetch();
	if(bOK && rowCount > 0)
	{
		Trim(PCInfo.szName);
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 

	return false;
}

#else

bool CODBC4GameDB::ExGetPCBasic(TCHAR* pszCharName,USERID& userID,DBDataPC &PCInfo, TIMESTAMP_STRUCT& CurrTime)
{
	if(!pszCharName) return false;

	int rowCount= 0;
	InitBindParam();
	BindParam(rowCount,SQL_PARAM_OUTPUT);
	BindParam(pszCharName,LEN_NAME);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_getPCByCharName2(?)}"));
	if(!bok) return false;

	InitBindCol();

	_tcsncpy(PCInfo.szName,pszCharName,LEN_NAME);

	BindCol(userID);
	BindCol(PCInfo.uiCharID);
	BindCol(PCInfo.Sex);
	BindCol(PCInfo.uiLv);
	BindCol(PCInfo.iHP);
	BindCol(PCInfo.iSP);
	BindCol(PCInfo.iExp);
	BindCol(PCInfo.uiMoney);
	BindCol(PCInfo.uiClass);
	BindCol(PCInfo.uiStageID);
	BindCol(PCInfo.uiMapGroupID);
	BindCol(PCInfo.iRevivalMap);
	BindCol(PCInfo.iTownMap);
	BindCol(PCInfo.uiLayer);
	BindCol(PCInfo.iX);
	BindCol(PCInfo.iY);
	BindCol(PCInfo.uiDir);
	BindCol(PCInfo.iSkillFreePoint);
	BindCol(PCInfo.iSkillExtendPoint);
	BindCol(PCInfo.iGameOptions);
	BindCol(PCInfo.uiPermission);
	BindCol(PCInfo.iFame);
	// 추가
	BindCol(PCInfo.Stat[STAT_LUK]);
	BindCol(PCInfo.Stat[STAT_ATK]);
	BindCol(PCInfo.Stat[STAT_DEF]);
	BindCol(PCInfo.Stat[STAT_ELE]);
	BindCol(PCInfo.iTitleID);
	BindCol(CurrTime);

	///add by chenhao 08.7.28
	BindCol((unsigned char *)(&PCInfo.tExtendData), sizeof(USER_EXTEND_DATA));

	bool bOK = Fetch();
	if(bOK && rowCount > 0)
	{
		Trim(PCInfo.szName);
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 

	return false;
}

#endif

bool CODBC4GameDB::ExGetPCTitle(CHARID iCharID, UINT32& rTitleID)
{ 
	InitBindParam();
	BindParam(iCharID);

	bool bok = ExecuteDirect(TEXT("{call dbo.xp_GetPCTitle(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(rTitleID);
	return true; 
}

bool CODBC4GameDB::ExGetWishList(USERID iUserID, int& rPackageID)
{ 
	InitBindParam();
	BindParam(iUserID);

	bool bok = ExecuteDirect(TEXT("{call dbo.xp_GetWishList(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(rPackageID);
	return true; 
}

bool CODBC4GameDB::ExGetPCMission(CHARID iCharID, MISSION& stMission)
{ 
	InitBindParam();
	BindParam(iCharID);

	bool bok = ExecuteDirect(TEXT("{call dbo.sp_GetPCMission(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(stMission.uiMissionType);
	BindCol(stMission.uiValueID);
	BindCol(stMission.iFinishValue);
	BindCol(stMission.iCurValue);
	return true; 
}

bool CODBC4GameDB::ExGetPCQuest(CHARID iCharID, QUEST& stQuest)
{ 
	InitBindParam();
	BindParam(iCharID);

	bool bok = ExecuteDirect(TEXT("{call dbo.sp_GetPCQuest(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(stQuest.uiQuestID);
	BindCol(stQuest.iFinishCnt);
	BindCol(stQuest.uiStatus);
	return true; 
}
//
//bool CODBC4GameDB::ExGetPCQuickSlot (CHARID uiCharID, UINT8& uiTabIndex, QUICK_SLOT QuickSlot[])
//{
//	InitBindParam();
//	BindParam(uiCharID);
//
//	bool bok = ExecuteDirect(TEXT("{call dbo.sp_GetPCQuickSlot(?)}"));
//	if(!bok) return false;
//
//	InitBindCol();
//	BindCol(uiTabIndex);
//	for(int i=0; i<MAX_QUICKSLOT_DATAPERTAB; ++i)
//	{
//		// 2005.08.30 dhpark iSlotIndex는 MakeQuickSlotInfo()에서 배열순서에 따라서 결정하여 보내므로 DB에서 읽어올때는 모두 0입니다.
//		// iSlotIndex는 패킷용으로 만들어진 서버에서는 사용되지 않는 변수입니다.
//		// QuickSlot[i].iSlotIndex = i;
//		BindCol(QuickSlot[i].LinkedData.iFlag);
//		BindCol(QuickSlot[i].LinkedData.iObjTypeID);
//	}
//
//	return true; 
//}
//
//bool CODBC4GameDB::ExSetPCQuickSlot(CHARID uiCharID, QUICK_SLOT tQuickSlot[])
//{
//	bool bResult ;
//	int iError = 0;
//	UINT8 uiTabIndex = 0;
//
//	for(int j=0; j<MAX_QUICKSLOT_TAB; j++)
//	{
//		InitBindParam();
//		BindParam(iError,SQL_PARAM_OUTPUT); 
//		BindParam(uiCharID);
//		uiTabIndex = (UINT8)j;
//		BindParam(uiTabIndex);
//
//		for(int i=j*MAX_QUICKSLOT_DATAPERTAB; i<(j+1)*MAX_QUICKSLOT_DATAPERTAB; ++i)
//		{
//			BindParam(tQuickSlot[i].LinkedData.iFlag);
//			BindParam(tQuickSlot[i].LinkedData.iObjTypeID);
//		}
//
//		bResult = ExecuteDirect(TEXT("{? = call dbo.sp_SetPCQuickSlot(?,?,	?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
//		if(0 != iError || !bResult)
//		{
//			char szError[512] = {0,};
//			sprintf(szError, "ExSetPCQuickSlot() -- if(0 != iError || !bResult)\n");
//			SC_ERROR(szError);
//			sprintf(szError, "    iError = %d\n", iError);
//			SC_ERROR(szError);
//			sprintf(szError, "    CharID = %d\n", uiCharID);
//			SC_ERROR(szError);
//			for(int i=j*MAX_QUICKSLOT_DATAPERTAB; i<(j+1)*MAX_QUICKSLOT_DATAPERTAB; ++i)
//			{
//				sprintf(szError, "    FieldIndex = %d, iFlag = %d, iObjTypeID = %d\n", i, tQuickSlot[i].LinkedData.iFlag, tQuickSlot[i].LinkedData.iObjTypeID);
//				SC_ERROR(szError);
//			}
//			return false;
//		}
//	}
//
//	return  true;
//}

bool CODBC4GameDB::ExGetPCQuickSlot2(CHARID uiCharID, UINT8& uiTabIndex, QUICK_SLOT QuickSlot[])
{
	InitBindParam();
	BindParam(uiCharID);

	bool bok = ExecuteDirect(TEXT("{call dbo.xp_GetPCQuickSlot(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(uiTabIndex);
	for(int i=0; i<MAX_QUICKSLOT_DATAPERTAB; ++i)
	{
		// 2005.08.30 dhpark iSlotIndex는 MakeQuickSlotInfo()에서 배열순서에 따라서 결정하여 보내므로 DB에서 읽어올때는 모두 0입니다.
		// iSlotIndex는 패킷용으로 만들어진 서버에서는 사용되지 않는 변수입니다.
		// QuickSlot[i].iSlotIndex = i;
		BindCol(QuickSlot[i].LinkedData.iFlag);
		BindCol(QuickSlot[i].LinkedData.iObjTypeID);
		BindCol(QuickSlot[i].LinkedData.iSubTypeID);
	}

	return true; 
}

bool CODBC4GameDB::ExSetPCQuickSlot2(CHARID uiCharID, QUICK_SLOT tQuickSlot[])
{
	bool bResult ;
	int iError = 0;
	UINT8 uiTabIndex = 0;

	for(int j=0; j<MAX_QUICKSLOT_TAB; j++)
	{
		InitBindParam();
		BindParam(iError,SQL_PARAM_OUTPUT); 
		BindParam(uiCharID);
		uiTabIndex = (UINT8)j;
		BindParam(uiTabIndex);

		for(int i=j*MAX_QUICKSLOT_DATAPERTAB; i<(j+1)*MAX_QUICKSLOT_DATAPERTAB; ++i)
		{
			BindParam(tQuickSlot[i].LinkedData.iFlag);
			BindParam(tQuickSlot[i].LinkedData.iObjTypeID);
			BindParam(tQuickSlot[i].LinkedData.iSubTypeID);
		}

		bResult = ExecuteDirect(TEXT("{? = call dbo.xp_SetPCQuickSlot(?,?,	?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,? ,?,?,?)}"));
		if(0 != iError || !bResult)
		{
			char szError[512] = {0,};
			sprintf(szError, "ExSetPCQuickSlot() -- if(0 != iError || !bResult)\n");
			SC_ERROR(szError);
			sprintf(szError, "    iError = %d\n", iError);
			SC_ERROR(szError);
			sprintf(szError, "    CharID = %d\n", uiCharID);
			SC_ERROR(szError);
			for(int i=j*MAX_QUICKSLOT_DATAPERTAB; i<(j+1)*MAX_QUICKSLOT_DATAPERTAB; ++i)
			{
				sprintf(szError, "    FieldIndex = %d, iFlag = %d, iObjTypeID = %d, iSubTypeID = %d \n", i, tQuickSlot[i].LinkedData.iFlag, tQuickSlot[i].LinkedData.iObjTypeID, tQuickSlot[i].LinkedData.iSubTypeID);
				SC_ERROR(szError);
			}
			return false;
		}
	}

	return  true;
}

// 캐릭터 기준아이템
bool CODBC4GameDB::ExGetPCItem2 (CHARID iCharID, DBPCItem &tDBPCItem)
{ 
	InitBindParam();
	BindParam(iCharID);

#if __ADD_EFFECT_CONTAINER
	// {{{ add by zjp 2008-09-01
	bool bok = ExecuteDirect(TEXT("{call dbo.xp_Item_GetEx3(?)}"));
#else
	bool bok = ExecuteDirect(TEXT("{call dbo.xp_Item_Get3(?)}"));
	// }}} add by zjp 2008-09-01
#endif	// __ADD_EFFECT_CONTAINER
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

bool CODBC4GameDB::ExSetPCItem2(USERID iUserID, CHARID iCharID, DBPCItem &tItemData)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);
	BindParam(tItemData.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
	BindParam(tItemData.ContainerInfo.ContainerType	);
	BindParam(tItemData.ContainerInfo.SlotIndex		);
	BindParam(tItemData.ItemData.iItemID			);	
	BindParam(tItemData.ItemData.iStackCount		);
	BindParam(tItemData.ItemData.iRare				);

	// option
	for(int i=0; i<MAX_ITEM_OPT; ++i)
	{
		BindParam(tItemData.ItemData.Opt[i].iID		);
		BindParam(tItemData.ItemData.Opt[i].iValue	);
	}
	BindParam(tItemData.ItemData.iOptPoint			);
	BindParam(tItemData.ItemData.iBackPrice			);
	BindParam(tItemData.ItemData.IsCash				);
	BindParam(tItemData.ItemData.iTimeType			);
	BindParam(tItemData.ItemData.iLifeTime			);
	BindParam(tItemData.ItemData.StartTime,			SQL_PARAM_OUTPUT);


	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Set(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d ExSetPCItem2([%I64d,%d,%d,%d,%d,%d,%d,%d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData.ItemData.iItemNo,			
			tItemData.ContainerInfo.ContainerType,	
			tItemData.ContainerInfo.SlotIndex,		
			tItemData.ItemData.iItemID,			
			tItemData.ItemData.iStackCount,		
			tItemData.ItemData.iRare,
			tItemData.ItemData.iBackPrice,
			tItemData.ItemData.IsCash);
		SC_ERROR(szError);
		return false;

	}
	return true;
}

bool CODBC4GameDB::ExBuyItem( USERID iUserID, 
							 CHARID iCharID, 
							 __int64 iGMoney,
							 DBPCItem &tItemData)
{
	bool bResult ;
	int iError = 0 ;

	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);
	BindParam(iGMoney								);
	BindParam(tItemData.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
	BindParam(tItemData.ContainerInfo.ContainerType	);
	BindParam(tItemData.ContainerInfo.SlotIndex		);
	BindParam(tItemData.ItemData.iItemID			);	
	BindParam(tItemData.ItemData.iStackCount		);
	BindParam(tItemData.ItemData.iRare				);

	// option
	for(int i=0; i<MAX_ITEM_OPT; ++i)
	{
		BindParam(tItemData.ItemData.Opt[i].iID		);
		BindParam(tItemData.ItemData.Opt[i].iValue		);
	}

	BindParam(tItemData.ItemData.iOptPoint			);
	BindParam(tItemData.ItemData.iBackPrice			);
	BindParam(tItemData.ItemData.IsCash			);
	BindParam(tItemData.ItemData.iTimeType			);
	BindParam(tItemData.ItemData.iLifeTime			);
	BindParam(tItemData.ItemData.StartTime, SQL_PARAM_OUTPUT);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Buy(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));	
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d ExBuyItem([%I64d,%d,%d,%d,%d,%d,%d,%d,%d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData.ItemData.iItemNo,			
			tItemData.ContainerInfo.ContainerType,	
			tItemData.ContainerInfo.SlotIndex,		
			tItemData.ItemData.iItemID,			
			tItemData.ItemData.iStackCount,		
			tItemData.ItemData.iRare,
			tItemData.ItemData.iBackPrice,
			tItemData.ItemData.IsCash,
			iGMoney);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}



bool CODBC4GameDB::ExDivideItem(	USERID iUserID, 
								CHARID iCharID, 
								DBPCItem &tItemData,
								DBPCItem &tSrcItemData	)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);

	//---------------------------------------------------tItemData
	BindParam(tItemData.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
	BindParam(tItemData.ContainerInfo.ContainerType	);
	BindParam(tItemData.ContainerInfo.SlotIndex		);
	BindParam(tItemData.ItemData.iItemID			);	
	BindParam(tItemData.ItemData.iStackCount		);
	BindParam(tItemData.ItemData.iRare				);

	// option
	for(int i=0; i<MAX_ITEM_OPT; ++i)
	{
		BindParam(tItemData.ItemData.Opt[i].iID		);
		BindParam(tItemData.ItemData.Opt[i].iValue		);
	}

	BindParam(tSrcItemData.ItemData.iOptPoint			);
	BindParam(tSrcItemData.ItemData.iBackPrice			);
	BindParam(tSrcItemData.ItemData.IsCash				);


	//---------------------------------------------------tSrcItemData
	BindParam(tSrcItemData.ItemData.iItemNo			);
	BindParam(tSrcItemData.ItemData.iStackCount		);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Divide(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?   ,?,?)}"));

	if(iError || !bResult) 
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d ExDivideItem([%I64d,%d,%d,%d,%d,%d,%d,%d][%I64d,%d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData.ItemData.iItemNo,			
			tItemData.ContainerInfo.ContainerType,	
			tItemData.ContainerInfo.SlotIndex,		
			tItemData.ItemData.iItemID,			
			tItemData.ItemData.iStackCount,		
			tItemData.ItemData.iRare,		
			tItemData.ItemData.iBackPrice,
			tItemData.ItemData.IsCash,
			tSrcItemData.ItemData.iItemNo,
			tSrcItemData.ItemData.iStackCount);
		SC_ERROR(szError);
		return false;
		//
	}


	return true;

}

bool CODBC4GameDB::ExGiftItem( USERID iUserID, 
							  CHARID iCharID, 
							  __int64 iGMoney,
							  DBPCItem &tItemData)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);
	BindParam(iGMoney								);
	BindParam(tItemData.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
	BindParam(tItemData.ContainerInfo.ContainerType	);
	BindParam(tItemData.ContainerInfo.SlotIndex		);
	BindParam(tItemData.ItemData.iItemID			);	
	BindParam(tItemData.ItemData.iStackCount		);
	BindParam(tItemData.ItemData.iRare				);

	// option
	for(int i=0; i<MAX_ITEM_OPT; ++i)
	{
		BindParam(tItemData.ItemData.Opt[i].iID		);
		BindParam(tItemData.ItemData.Opt[i].iValue		);
	}

	BindParam(tItemData.ItemData.iOptPoint			);
	BindParam(tItemData.ItemData.iBackPrice			);
	BindParam(tItemData.ItemData.IsCash				);
	BindParam(tItemData.ItemData.iTimeType			);
	BindParam(tItemData.ItemData.iLifeTime			);
	BindParam(tItemData.ItemData.StartTime,			SQL_PARAM_OUTPUT);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Gift(?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));	
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d ExGiftItem([%I64d,%d,%d,%d,%d,%d,%d,%d][%I64d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData.ItemData.iItemNo,			
			tItemData.ContainerInfo.ContainerType,	
			tItemData.ContainerInfo.SlotIndex,		
			tItemData.ItemData.iItemID,			
			tItemData.ItemData.iStackCount,		
			tItemData.ItemData.iRare,	
			tItemData.ItemData.iBackPrice,		
			tItemData.ItemData.IsCash,	
			iGMoney);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExGetPCEffect (CHARID iCharID, EFFECT_DATA &EffectData)
{ 
	InitBindParam();
	BindParam(iCharID);

	bool bok = ExecuteDirect(TEXT("{call dbo.xp_Effect_Get(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(EffectData.iEffectID);
	BindCol(EffectData.iEffectLv);
	BindCol(EffectData.iRemainTime);
	return true; 
}

bool CODBC4GameDB::ExGetPCSkill (CHARID uiCharID ,CHAR_SKILL &tSkill)
{ 
	InitBindParam();
	BindParam(uiCharID);

	bool bok = ExecuteDirect(TEXT("{call dbo.sp_GetPCSkills(?)}"));
	if(!bok) return false;

	InitBindCol();

	BindCol(tSkill.iSkillID);
	BindCol(tSkill.iSkillLv);
	BindCol((INT16&)tSkill.iSkillNo);

	return true; 
}

bool CODBC4GameDB::ExSetSkillExtnededPoint(CHARID iCharID, short iRemainSkillPoint, short iExtendSkillPoint, UINT64 iMoney)
{
	bool bResult ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iCharID);
	BindParam(iRemainSkillPoint);
	BindParam(iExtendSkillPoint);
#ifdef __ADD_SKILLLEVELUP_USING_ELY
	BindParam(iMoney);
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_SkillExtendPoint(?,?,?,?)}")); // 실서버 빠진 부분
#else
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_SkillExtendPoint(?,?,?)}")); // 실서버 빠진 부분
#endif
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExSetPCSkill %d %d", 
			iError, iCharID, iExtendSkillPoint, iMoney);
		SC_ERROR(szError);
		return false;

	}
	return bResult;
}

bool CODBC4GameDB::ExSetPCSkill(CHARID iCharID, CHAR_SKILL &tSkill, short iBaseLv, INT8 iCheckSave, short iSkillPoint)
{
	bool bResult ;
	int iError = 0 ;
	short iSkillNo = tSkill.iSkillNo;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iCharID);
	BindParam(tSkill.iSkillID);
	BindParam(tSkill.iSkillLv);
	BindParam(iSkillNo);
	BindParam(iBaseLv);
	BindParam(iCheckSave);
	BindParam(iSkillPoint);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_SetPCSkill(?,?,?,?,?,?,?)}")); // 실서버 빠진 부분
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExSetPCSkill %d %d,%d,%d,%d,%d", 
			iError, iCharID, tSkill.iSkillID, tSkill.iSkillLv, tSkill.iSkillNo, iBaseLv, iCheckSave,iSkillPoint);
		SC_ERROR(szError);
		return false;

	}

	return bResult;
}

bool CODBC4GameDB::ExSetPCEffect(CHARID iCharID,  EFFECT_DATA &EffectData)
{
	bool bResult = true ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);
	BindParam(iCharID);
	BindParam(EffectData.iEffectID);
	BindParam(EffectData.iEffectLv);
	BindParam(EffectData.iRemainTime);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Effect_Set(?,?,?,?)}")); // 실서버 빠진 부분
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExSetPCEffect %d %d,%d \n", 
			iError, iCharID, EffectData.iEffectID, EffectData.iEffectLv, EffectData.iRemainTime);
		SC_ERROR(szError);
		return false;

	}

	return bResult;
}

bool CODBC4GameDB::ExDelPCEffect(CHARID iCharID,  int iEffectID, UINT8 iEffectLv)
{
	bool bResult = true ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);
	BindParam(iCharID);
	BindParam(iEffectID);
	BindParam(iEffectLv);
	
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Effect_Del(?,?,?)}")); // 실서버 빠진 부분
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExDelPCEffect %d %d \n", 
			iError, iCharID, iEffectID, iEffectLv);
		SC_ERROR(szError);
		return false;

	}

	return bResult;
}
bool CODBC4GameDB::ExInitPCSkill(CHARID iCharID, short iSkillPoint)
{
	bool bResult ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iCharID);
	BindParam(iSkillPoint);
#ifdef __NEW_SKILL_LEARN
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Skill_Init(?,?)}")); // 실서버 빠진 부분
#else
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_InitPCSkill(?,?)}")); // 실서버 빠진 부분
#endif
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExInitPCSkill %d ", iError, iCharID,iSkillPoint);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExInitPCItemMixSkill(CHARID iCharID, UINT8	iLv, int iCurExp)	//  조합경험치 현재량
{
	bool bResult ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iCharID);
	BindParam(iLv);
	BindParam(iCurExp);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Skill_ItemMixInit(?, ?, ?)}")); // 실서버 빠진 부분
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d xp_InitPCItemMixSkill %d ", iError, iCharID,iLv);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExInitPCSkill_Selective(CHARID iCharID, UINT32 iInitSave)
{
	bool bResult ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iCharID);
	BindParam(iInitSave);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Skill_SelectiveInit(?,?)}"));

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExInitPCSkill_Selective %d ", iError, iCharID, iInitSave);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExSellItem( CHARID iCharID, 
								__int64 iGMoney,
							   DBPCItem &tItemData)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iCharID								);
	BindParam(iGMoney								);
	
	BindParam(tItemData.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
	BindParam(tItemData.ItemData.iStackCount		);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Sell(?,?,?,?)}"));	
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExSellItem([%I64d,%d,%d,%d,%I64u,%d,%d]) \n",
			iError,
			iCharID,
			tItemData.ItemData.iItemNo,			
			tItemData.ContainerInfo.ContainerType,	
			tItemData.ContainerInfo.SlotIndex,		
			tItemData.ItemData.iItemID,			
			tItemData.ItemData.iStackCount,		
			tItemData.ItemData.iRare,	
			iGMoney);
		SC_ERROR(szError);
		return false;
		//
	}
	return true;
}




////////////////////////////////////////////////////////////////////////////////////
//
//	Get Result Data 
//
////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.20 dhpark
// Note		: 월드에서 공유해야하는 정보를 읽어옵니다. 현재는 창고정보
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExGetWorldShared(USERID userID, UINT64& uiStorageMoney, int &iOptionalSlot)
{
	int rowCount= 0;
	InitBindParam();
	BindParam(rowCount,SQL_PARAM_OUTPUT);
	BindParam(userID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.sp_GetWorldShared(?)}"));
	if(!bok) return false;

	InitBindCol();

	BindCol(uiStorageMoney);
	BindCol((INT8 &)iOptionalSlot);

	bool bOK = Fetch();
	if(bOK && rowCount > 0)
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return false;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.08.30 dhpark
// Note		: 웨이포인트 정보를 읽어옵니다.
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExGetWayPoint(CHARID uiCharID, int* pWayPoint)
{
	InitBindParam();
	BindParam(uiCharID);

	bool bOK = ExecuteDirect(TEXT("{call dbo.xp_GetWayPoint(?)}"));
	if(!bOK) return false;

	InitBindCol();

	BindCol(pWayPoint[0]);
	BindCol(pWayPoint[1]);
	BindCol(pWayPoint[2]);
	BindCol(pWayPoint[3]);

	bOK = Fetch();
	if(bOK)
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true; // 결과가 없을수도 있어서 true를 반환합니다.
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.04.14 dhpark
// Note		: PC가 속한 길드 정보를 읽어옵니다.
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExGetPCGuild(CHARID uiCharID, DBPCGUILD* pDBPCGuild)
{
	InitBindParam();
	BindParam(uiCharID);

#ifdef __ADD_GUILD_MARK
	bool bOK = ExecuteDirect(TEXT("{call dbo.xp_GetPCGuild4(?)}"));
#else
	#ifdef __ADD_GUILD_RANKUP
		bool bOK = ExecuteDirect(TEXT("{call dbo.xp_GetPCGuild3(?)}"));
	#else
		bool bOK = ExecuteDirect(TEXT("{call dbo.xp_GetPCGuild2(?)}"));
	#endif
#endif
	if(!bOK) return false;

	InitBindCol();

	BindCol(pDBPCGuild->iGNum);
	BindCol(pDBPCGuild->szGName, GUILD_MAX_NAME+1);
	BindCol(pDBPCGuild->arrGMark[0]);
	BindCol(pDBPCGuild->arrGMark[1]);
#ifdef __ADD_GUILD_MARK
	BindCol(pDBPCGuild->arrGMark[2]);
#endif
	BindCol(pDBPCGuild->byGType);
	BindCol(pDBPCGuild->byGRank);
	BindCol(pDBPCGuild->byGrade);
	BindCol(pDBPCGuild->szGSlogan, GUILD_MAX_SLOGAN+1);
	BindCol(pDBPCGuild->uiCropID);
	BindCol(pDBPCGuild->iOriginRemainTime);
	BindCol(pDBPCGuild->iOriginNourishTime);
	BindCol(pDBPCGuild->stNourishStartTime);
	BindCol(pDBPCGuild->uiHastenSumTime);
	BindCol(pDBPCGuild->iEventID);
	BindCol(pDBPCGuild->byIndunFinish);
	BindCol(pDBPCGuild->stDBLoadTime);
#ifdef __ADD_GUILD_RANKUP
	BindCol(pDBPCGuild->iPoint);
#endif

	bOK = Fetch();
	if(bOK)
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true; // 결과가 없을수도 있어서 true를 반환합니다.
}

bool CODBC4GameDB::ExGetFestival(UINT32 iCharID, FESTIVAL &tFestival )
{
	bool bResult ;
	int iError = 0;
	DATE_STRUCT		 tDateTime = {0,};
	
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iCharID);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_GetFestival(?)}"));
	if(!bResult) return false;

	InitBindCol();
	
	BindCol(tDateTime);
	BindCol(tFestival.iAppliedLoginEvent);

	bool bOK = Fetch();
	if(bOK)
	{
		tm ttm;
		ttm.tm_year = tDateTime.year;
		ttm.tm_mon = tDateTime.month;
		ttm.tm_mday = tDateTime.day;

		tFestival.tmLastLoginTime= mktime(&ttm);
		
		ClearMoreResults(); 
		return true;
	}

	//BindCol(tDateTime);

	//bool bOK = Fetch();
	//if(bOK)
	//{
	//	tm ttm;
	//	ttm.tm_year = tDateTime.year;
	//	ttm.tm_mon = tDateTime.month;
	//	ttm.tm_mday = tDateTime.day;

	//	tFestival.tmLastLoginTime= mktime(&ttm);
	//	
	//	ClearMoreResults(); 
	//	return true;
	//}
	ClearMoreResults(); 

	return true;
}


bool CODBC4GameDB::ExGetPCContainer	(CHARID iCharID, CONTAINER_SLOT_INFO ExtendInfo[])
{
	bool bResult ;
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iCharID);

	bResult = ExecuteDirect(TEXT("{? = call dbo.sp_GetPCContainer(?)}"));
	if(!bResult) return false;

	InitBindCol();

	UINT8 iType[DB_MAX_EXTEND_CONTANER_INFO] = {0,};
	UINT8 iOptCount[DB_MAX_EXTEND_CONTANER_INFO] = {0,};
	for(int i=0; i< DB_MAX_EXTEND_CONTANER_INFO; ++i)
	{
		BindCol(iType[i]);
		BindCol(iOptCount[i]);

		//BindCol((UINT8 &)ExtendInfo[i].ContainerType);
		//BindCol((UINT8 &)ExtendInfo[i].iOptionalSlot);
	}

	bool bOK = Fetch();
	if(bOK)
	{
		for(int i=0; i< DB_MAX_EXTEND_CONTANER_INFO; ++i)
		{
			ExtendInfo[i].ContainerType = (CONTAINER_TYPE)iType[i];
			ExtendInfo[i].iOptionalSlot = iOptCount[i];

		}

		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}
///
// 숙련도 // 임시 아이템 조합으로 하드코딩
bool CODBC4GameDB::ExGetPCProfession(CHARID iCharID, ITEMMIX_INFO& stItemMix)
{
	bool bResult ;
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iCharID);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_GetPCProfession(?)}"));
	if(!bResult) return false;

	InitBindCol();
	BindCol(stItemMix.iLv);
	BindCol(stItemMix.iCurExp);

	bool bOK = Fetch();
	if(bOK)
	{
	}
	ClearMoreResults(); 
	return true;
}

///
// PVP
bool CODBC4GameDB::ExGetPCPVP(CHARID iCharID, PVP_STATUS& stStatus)
{
	bool bResult ;
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iCharID);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_GetPCPVP(?)}"));
	if(!bResult) return false;

	InitBindCol();
	BindCol(stStatus.iLv);
	BindCol(stStatus.iGlory);
	BindCol(stStatus.iPoint);

	bool bOK = Fetch();
	if(bOK)
	{
	}
	ClearMoreResults(); 
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
// 컨테이너 확장
//

bool CODBC4GameDB::ExExtendContainer(CHARID iCharID, CONTAINER_SLOT_INFO tSlotInfo[])
{
	bool bResult ;
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iCharID);

	for(int i=0; i< DB_MAX_EXTEND_CONTANER_INFO; ++i)
	{
		INT8 ContainerType = 0; // 사용 안함.
		BindParam(ContainerType);  // 무의미한값
		BindParam((INT8 &)tSlotInfo[i].iOptionalSlot);
	}

	bResult = ExecuteDirect(TEXT("{? = call dbo.sp_SetPCContainer(?, ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,? )}"));

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExExtendContainer \n",
			iError,
			iCharID);
		SC_ERROR(szError);

		return false;
	}

	return true;

}

// 창고 확장
bool CODBC4GameDB::ExExtendStorage(USERID iUserID, CONTAINER_SLOT_INFO &tSlotInfo)
{
	bool bResult ;
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iUserID);
	BindParam(tSlotInfo.iOptionalSlot);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_ExtendStorage(?,? )}"));
	
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d ExExtendStorage \n",
			iError,
			iUserID, tSlotInfo.iOptionalSlot);
		SC_ERROR(szError);
		return false;

	}


	return bResult;

}

//////////////////////////////////////////////////////////////////////////
// 게임내 진행되는 이벤트 정보용 저장.
//
bool CODBC4GameDB::ExSetFestival(CHARID iCharID/*, FESTIVAL &Festival*/)
{
	bool bResult ;
	int iError = 0;
	//tm *ptm = ::localtime(&Festival.tmLastLoginTime);
	//
	//TIMESTAMP_STRUCT	 tDateTime = {0,};
	//tDateTime.year	= ptm->tm_year + 1900;
	//tDateTime.month = ptm->tm_mon+1;
	//tDateTime.day	= ptm->tm_mday;

	//char szLastLoginTime[11] ={0,};
	//sprintf(szLastLoginTime, "%04d/%02d/%02d",ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday);

	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	//BindParam(szLastLoginTime, 10);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_SetFestival(? )}"));

	if(iError || !bResult)
	{
	/*	char szError[512] = {0,};

		sprintf(szError, "Error[%d] : %d SetFestival( %04d-%02d-%02d )\n",
			iError,
			iCharID, ptm->tm_year+1900,ptm->tm_mon+1,ptm->tm_mday);
		SC_ERROR(szError);
	*/	return false;

	}


	return bResult;

}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: PC의 상태중 돈 변경
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_Money(CHARID CharID, UINT64 uiMoney)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(uiMoney);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_Money(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_Money() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiMoney = %I64u\n", CharID, uiMoney);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: PC의 상태중 경험치 변경
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_Exp(CHARID CharID, EXP Exp)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(Exp);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_Exp(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_Exp() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, Exp = %I64d\n", CharID, Exp);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.30 dhpark
// Note		: PC의 상태중 위치 변경
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_Pos(CHARID CharID, PCSTATUS_POS* pPos)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pPos->iRevivalMap);
	BindParam(pPos->iTownMap);
	BindParam(pPos->uiStageID);
	BindParam(pPos->uiMapGroupID);
	BindParam(pPos->uiLayer);
	BindParam(pPos->iPosX);
	BindParam(pPos->iPosY);
	BindParam(pPos->uiDir);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_Pos(?,?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_Pos() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, iRevivalMap = %d, uiStageID = %d, uiMapGroupID = %d, uiLayer = %d, iPosX = %d, iPosY = %d, uiDir = %d\n", CharID, pPos->iRevivalMap, pPos->uiStageID, pPos->uiMapGroupID, pPos->uiLayer, pPos->iPosX, pPos->iPosY, pPos->uiDir);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}





////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.06 dhpark
// Note		: PC의 상태중 경험치, 레벨, 스킬포인트 저장(DB) -- 레벨업/다운시 사용됨
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_LevelUpDown(CHARID CharID, EXP Exp, UINT16 uiLV, short sSkillPoint, short Stat[])
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(Exp);
	BindParam(uiLV);
	BindParam(sSkillPoint);

	// 추가
	BindParam(Stat[STAT_LUK]);
	BindParam(Stat[STAT_ATK]);
	BindParam(Stat[STAT_DEF]);
	BindParam(Stat[STAT_ELE]);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_LevelUpDown(?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_LevelUpDown() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, Exp = %I64d, uiLV = %d, sSkillPoint = %d\n", CharID, Exp, uiLV, sSkillPoint);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}
////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.06 dhpark
// Note		: PC의 상태를 모두 저장합니다. 로그아웃시 사용합니다.
// Update	: 2005.10.17 dhpark
// Note		: HP, SP의 데이터형이 DB와 틀려서 변경합니다. UINT32 -> UINT16
//			: DBDataPC 구조체에서 HP,SP의 데이터형을 변경하는 것이 좋으나 다른곳에 영향을 미칠것이 우려되어 지역변수를 만들어서 처리합니다.
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_Logout(CHARID CharID, DBDataPC* pDBDataPC)
{
#ifndef __ADD_CHATROOM
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pDBDataPC->uiLv);
	BindParam(pDBDataPC->iHP);
	BindParam(pDBDataPC->iSP);
	BindParam(pDBDataPC->iExp);
	BindParam(pDBDataPC->uiMoney);
	BindParam(pDBDataPC->uiStageID);
	BindParam(pDBDataPC->uiMapGroupID);
	BindParam(pDBDataPC->iRevivalMap);
	BindParam(pDBDataPC->iTownMap);
	BindParam(pDBDataPC->uiLayer);
	BindParam(pDBDataPC->iX);
	BindParam(pDBDataPC->iY);
	BindParam(pDBDataPC->uiDir);
	BindParam(pDBDataPC->iSkillFreePoint);
	BindParam(pDBDataPC->iGameOptions);
	// 추가
	BindParam(pDBDataPC->Stat[STAT_LUK]);
	BindParam(pDBDataPC->Stat[STAT_ATK]);
	BindParam(pDBDataPC->Stat[STAT_DEF]);
	BindParam(pDBDataPC->Stat[STAT_ELE]);

	BindParamVarBinary((unsigned char *)&pDBDataPC->tExtendData, sizeof(USER_EXTEND_DATA));

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_Logout(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));

	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_Logout() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiLv = %d, iHP = %d, iSP = %d, uiExp = %I64d, uiMoney = %I64u, uiStageID = %d, uiMapGroupID = %d, uiRevivalMap = %d, uiLayer = %d, iX = %d, iY = %d, uiDir = %d, iSkillFreePoint = %d\n", CharID, pDBDataPC->uiLv, pDBDataPC->iHP, pDBDataPC->iSP, pDBDataPC->iExp, pDBDataPC->uiMoney, pDBDataPC->uiStageID, pDBDataPC->uiMapGroupID, pDBDataPC->iRevivalMap, pDBDataPC->uiLayer, pDBDataPC->iX, pDBDataPC->iY, pDBDataPC->uiDir, pDBDataPC->iSkillFreePoint);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
#else
	bool bOK = false;
	int iError = 0;
		
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pDBDataPC->uiLv);
	BindParam(pDBDataPC->iHP);
	BindParam(pDBDataPC->iSP);
	BindParam(pDBDataPC->iExp);
	BindParam(pDBDataPC->uiMoney);
	BindParam(pDBDataPC->uiStageID);
	BindParam(pDBDataPC->uiMapGroupID);
	BindParam(pDBDataPC->iRevivalMap);
	BindParam(pDBDataPC->iTownMap);
	BindParam(pDBDataPC->uiLayer);
	BindParam(pDBDataPC->iX);
	BindParam(pDBDataPC->iY);
	BindParam(pDBDataPC->uiDir);
	BindParam(pDBDataPC->iSkillFreePoint);
	BindParam(pDBDataPC->iGameOptions);
	// 추가
	BindParam(pDBDataPC->Stat[STAT_LUK]);
	BindParam(pDBDataPC->Stat[STAT_ATK]);
	BindParam(pDBDataPC->Stat[STAT_DEF]);
	BindParam(pDBDataPC->Stat[STAT_ELE]);

	// PC 현재 위치정보를 이전 위치 정보에 저장
	if( PEERTYPE_SERVER_GS == g_iServerType )
	{
		bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_Logout_InChannel(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
		if(0 != iError || !bOK)
		{
			char szError[512] = {0,};
			sprintf(szError, "Ex_PCStatus_Logout() -- if(0 != iError || !bOK)\n");
			SC_ERROR(szError);
			sprintf(szError, "    iError = %d\n", iError);
			SC_ERROR(szError);
			sprintf(szError, "    CharID = %d, uiLv = %d, iHP = %d, iSP = %d, uiExp = %I64d, uiMoney = %I64u, uiStageID = %d, uiMapGroupID = %d, uiRevivalMap = %d, uiLayer = %d, iX = %d, iY = %d, uiDir = %d, iSkillFreePoint = %d\n", CharID, pDBDataPC->uiLv, pDBDataPC->iHP, pDBDataPC->iSP, pDBDataPC->iExp, pDBDataPC->uiMoney, pDBDataPC->uiStageID, pDBDataPC->uiMapGroupID, pDBDataPC->iRevivalMap, pDBDataPC->uiLayer, pDBDataPC->iX, pDBDataPC->iY, pDBDataPC->uiDir, pDBDataPC->iSkillFreePoint);
			SC_ERROR(szError);
			return false;
		}
	}
	else		// 이전 위치 정보를 가져와 사용될 위치 정보에 갱신시킨다.
	{
		bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_Logout_InIndun(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
		if(0 != iError || !bOK)
		{
			char szError[512] = {0,};
			sprintf(szError, "Ex_PCStatus_Logout() -- if(0 != iError || !bOK)\n");
			SC_ERROR(szError);
			sprintf(szError, "    iError = %d\n", iError);
			SC_ERROR(szError);
			sprintf(szError, "    CharID = %d, uiLv = %d, iHP = %d, iSP = %d, uiExp = %I64d, uiMoney = %I64u, uiStageID = %d, uiMapGroupID = %d, uiRevivalMap = %d, uiLayer = %d, iX = %d, iY = %d, uiDir = %d, iSkillFreePoint = %d\n", CharID, pDBDataPC->uiLv, pDBDataPC->iHP, pDBDataPC->iSP, pDBDataPC->iExp, pDBDataPC->uiMoney, pDBDataPC->uiStageID, pDBDataPC->uiMapGroupID, pDBDataPC->iRevivalMap, pDBDataPC->uiLayer, pDBDataPC->iX, pDBDataPC->iY, pDBDataPC->uiDir, pDBDataPC->iSkillFreePoint);
			SC_ERROR(szError);
			return false;
		}
	}
	return bOK;
#endif
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.10.07 dhpark
// Note		: PC의 상태중 명성치 변경
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_Fame(CHARID CharID, short sFame)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(sFame);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_Fame(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_Fame() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, sFame = %d\n", CharID, sFame);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.03 dhpark
// Note		: PC의 상태중 타이틀아이디 변경
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_TitleID(CHARID CharID, UINT32 uiTitleID)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(uiTitleID);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_TitleID(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_TitleID() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiTitleID = %d\n", CharID, uiTitleID);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.28 dhpark
// Note		: 창고의 변경된 돈 저장(DB). PC의 돈도 트랜잭션으로 같이 저장합니다.
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Storage_Money(USERID UserID, CHARID CharID, UINT64 uiMoney, UINT64 uiStorageMoney)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(UserID);
	BindParam(CharID);
	BindParam(uiMoney);
	BindParam(uiStorageMoney);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Storage_Money(?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Storage_Money() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    UserID = %d, CharID = %d, uiMoney = %I64u, uiStorageMoney = %I64u\n", UserID, CharID, uiMoney, uiStorageMoney);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.28 dhpark
// Note		: 교환관련 처리
//			: *** 주의 *** DB저장시는 교환이 완료된 상태의 데이터를 매개변수로 입력해야합니다.
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Trade_Accept(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney, DBPCItem* pRcvDBPCItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(ActUserID);
	BindParam(ActCharID);
	BindParam(uiActMoney);
	for(int j=0; j<MAX_TRADE_SLOT; j++)
	{
		BindParam(pActDBPCItem[j].ItemData.iItemNo);
		BindParam(pActDBPCItem[j].ContainerInfo.ContainerType);
		BindParam(pActDBPCItem[j].ContainerInfo.SlotIndex);
	}
	BindParam(RcvUserID);
	BindParam(RcvCharID);
	BindParam(uiRcvMoney);
	for(int j=0; j<MAX_TRADE_SLOT; j++)
	{
		BindParam(pRcvDBPCItem[j].ItemData.iItemNo);
		BindParam(pRcvDBPCItem[j].ContainerInfo.ContainerType);
		BindParam(pRcvDBPCItem[j].ContainerInfo.SlotIndex);
	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Trade_Accept2(?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Trade_Accept() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    ActUserID = %d, ActCharID = %d, uiActMoney = %I64u\n", ActUserID, ActCharID, uiActMoney);
		SC_ERROR(szError);
		for(int j=0; j<MAX_TRADE_SLOT; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d\n", pActDBPCItem[j].ItemData.iItemNo, pActDBPCItem[j].ContainerInfo.ContainerType, pActDBPCItem[j].ContainerInfo.SlotIndex);
			SC_ERROR(szError);
		}
		sprintf(szError, "    RcvUserID = %d, RcvCharID = %d, uiRcvMoney = %I64u\n", RcvUserID, RcvCharID, uiRcvMoney);
		SC_ERROR(szError);
		for(int j=0; j<MAX_TRADE_SLOT; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d\n", pRcvDBPCItem[j].ItemData.iItemNo, pRcvDBPCItem[j].ContainerInfo.ContainerType, pRcvDBPCItem[j].ContainerInfo.SlotIndex);
			SC_ERROR(szError);
		}
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.22 dhpark
// Note		: 미션 추가
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Mission_Insert(CHARID CharID, MISSION* pMission)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pMission->uiMissionType);
	BindParam(pMission->uiValueID);
	BindParam(pMission->iFinishValue);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Mission_Insert(?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Mission_Insert() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", CharID, pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.22 dhpark
// Note		: 미션 값변경
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Mission_Update(CHARID CharID, MISSION* pMission)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pMission->uiMissionType);
	BindParam(pMission->uiValueID);
	BindParam(pMission->iCurValue);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Mission_Update(?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Mission_Update() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", CharID, pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.22 dhpark
// Note		: 미션 삭제
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Mission_Delete(CHARID CharID, MISSION* pMission)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pMission->uiMissionType);
	BindParam(pMission->uiValueID);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Mission_Delete(?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Mission_Delete() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiMissionType = %d, uiValueID = %d, iFinishValue = %d, iCurValue = %d\n", CharID, pMission->uiMissionType, pMission->uiValueID, pMission->iFinishValue, pMission->iCurValue);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

// 자기 자신에서 위치를 바꿀 경우
// iExist 1은 무조건 1이어야 한다.

bool CODBC4GameDB::ExUpdateItemPosition(USERID iUserID, CHARID iCharID, int iExist1, DBPCItem &DBItem1, int iExist2, DBPCItem &DBItem2 )
{

	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID);
	BindParam(iCharID);

	//---------------------------------------------------  
	BindParam(iExist1);
	BindParam(DBItem1.ItemData.iItemNo				);
	BindParam(DBItem1.ContainerInfo.ContainerType	);
	BindParam(DBItem1.ContainerInfo.SlotIndex		);

	BindParam(iExist2);
	BindParam(DBItem2.ItemData.iItemNo				);
	BindParam(DBItem2.ContainerInfo.ContainerType	);
	BindParam(DBItem2.ContainerInfo.SlotIndex		);


	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_ExchangePosition(?,?,   ?,?,?,?,    ?,?,?,?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d ExUpdateItemPosition([ %d,%I64d,%d,%d,  %d,%I64d,%d,%d]) \n",
			iError,
			iUserID,
			iCharID,
			iExist1,
			DBItem1.ItemData.iItemNo,			
			DBItem1.ContainerInfo.ContainerType,	
			DBItem1.ContainerInfo.SlotIndex,		
			iExist2,
			DBItem2.ItemData.iItemNo,			
			DBItem2.ContainerInfo.ContainerType,	
			DBItem2.ContainerInfo.SlotIndex);

		SC_ERROR(szError);
		return false;

	}


	return true;

}

bool CODBC4GameDB::Ex_Quest_Finish(USERID UserID, CHARID CharID, QUEST* pQuest, DBPCItem* pDBPCDelItem, INT64 iExp, INT64 iEly, INT16 sFame, DBPCItem* pDBPCItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(UserID);
	BindParam(CharID);
	BindParam(pQuest->uiQuestID);
	BindParam(pQuest->iFinishCnt);
	BindParam(pQuest->uiStatus);
	for(int j=0; j<QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM; j++)
	{
		BindParam(pDBPCDelItem[j].ItemData.iItemNo);
		BindParam(pDBPCDelItem[j].ItemData.iStackCount);
	}
	BindParam(iExp);
	BindParam(iEly);
	BindParam(sFame);
	for(int j=0; j<QUESTREWARD_MAX_ITEM; j++)
	{
		BindParam(pDBPCItem[j].ItemData.iItemNo, SQL_PARAM_INPUT_OUTPUT);
		BindParam(pDBPCItem[j].ContainerInfo.ContainerType);
		BindParam(pDBPCItem[j].ContainerInfo.SlotIndex);
		BindParam(pDBPCItem[j].ItemData.iItemID);	
		BindParam(pDBPCItem[j].ItemData.iStackCount);
		BindParam(pDBPCItem[j].ItemData.iRare);
		for(int i=0; i<MAX_ITEM_OPT; ++i)
		{
			BindParam(pDBPCItem[j].ItemData.Opt[i].iID);
			BindParam(pDBPCItem[j].ItemData.Opt[i].iValue);
		}
		BindParam(pDBPCItem[j].ItemData.iOptPoint);
		BindParam(pDBPCItem[j].ItemData.iBackPrice);
		BindParam(pDBPCItem[j].ItemData.IsCash);
		BindParam(pDBPCItem[j].ItemData.iTimeType			);
		BindParam(pDBPCItem[j].ItemData.iLifeTime			);
		BindParam(pDBPCItem[j].ItemData.StartTime,			SQL_PARAM_OUTPUT);
	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Quest_Finish3(?,?,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?		,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Quest_Finish() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    UserID = %d, CharID = %d\n", UserID, CharID);
		SC_ERROR(szError);
		sprintf(szError, "    uiQuestID = %d, iFinishCnt = %d, uiStatus = %d\n", pQuest->uiQuestID, pQuest->iFinishCnt, pQuest->uiStatus);
		SC_ERROR(szError);
		for(int j=0; j<QUEST_MAX_CONSUMPTION_ITEM*QUEST_MAX_DIVIDE_ITEM; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pDBPCDelItem[j].ItemData.iItemNo, pDBPCDelItem[j].ItemData.iStackCount);
			SC_ERROR(szError);
		}
		sprintf(szError, "    iExp = %I64d, iEly = %I64d, sFame = %d \n", iExp, iEly, sFame);
		SC_ERROR(szError);
		for(int j=0; j<QUESTREWARD_MAX_ITEM; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d, Cash[%d %d]\n", pDBPCItem[j].ItemData.iItemNo, pDBPCItem[j].ContainerInfo.ContainerType, pDBPCItem[j].ContainerInfo.SlotIndex, pDBPCItem[j].ItemData.iItemID, pDBPCItem[j].ItemData.iStackCount, pDBPCItem[j].ItemData.iRare,pDBPCItem[j].ItemData.iBackPrice,pDBPCItem[j].ItemData.IsCash);
			SC_ERROR(szError);
			for(int i=0; i<MAX_ITEM_OPT; ++i)
			{
				sprintf(szError, "    iID = %d, iValue = %d\n", pDBPCItem[j].ItemData.Opt[i].iID, pDBPCItem[j].ItemData.Opt[i].iValue);
				SC_ERROR(szError);
			}
		}
		return false;
	}
	return bOK;
}
bool CODBC4GameDB::Ex_Quest_Accept(USERID UserID, CHARID CharID, QUEST* pQuest, DBPCItem* pDBPCItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(UserID);
	BindParam(CharID);
	BindParam(pQuest->uiQuestID);
	BindParam(pQuest->iFinishCnt);
	BindParam(pQuest->uiStatus);
	for(int j=0; j<QUEST_MAX_ACQUISITION_ITEM; j++)
	{
		BindParam(pDBPCItem[j].ItemData.iItemNo, SQL_PARAM_INPUT_OUTPUT);
		BindParam(pDBPCItem[j].ContainerInfo.ContainerType);
		BindParam(pDBPCItem[j].ContainerInfo.SlotIndex);
		BindParam(pDBPCItem[j].ItemData.iItemID);	
		BindParam(pDBPCItem[j].ItemData.iStackCount);
		BindParam(pDBPCItem[j].ItemData.iRare);
		for(int i=0; i<MAX_ITEM_OPT; ++i)
		{
			BindParam(pDBPCItem[j].ItemData.Opt[i].iID);
			BindParam(pDBPCItem[j].ItemData.Opt[i].iValue);
		}
		BindParam(pDBPCItem[j].ItemData.iOptPoint);
		BindParam(pDBPCItem[j].ItemData.iBackPrice);
		BindParam(pDBPCItem[j].ItemData.IsCash);
		BindParam(pDBPCItem[j].ItemData.iTimeType			);
		BindParam(pDBPCItem[j].ItemData.iLifeTime			);
		BindParam(pDBPCItem[j].ItemData.StartTime,			SQL_PARAM_OUTPUT);


	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Quest_Accept3(?,?,?,?,?		,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?	,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Quest_Accept() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    UserID = %d, CharID = %d\n", UserID, CharID);
		SC_ERROR(szError);
		sprintf(szError, "    uiQuestID = %d, iFinishCnt = %d, uiStatus = %d\n", pQuest->uiQuestID, pQuest->iFinishCnt, pQuest->uiStatus);
		SC_ERROR(szError);
		for(int j=0; j<QUEST_MAX_ACQUISITION_ITEM; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d, Cash[%d,%d]\n", pDBPCItem[j].ItemData.iItemNo, pDBPCItem[j].ContainerInfo.ContainerType, pDBPCItem[j].ContainerInfo.SlotIndex, pDBPCItem[j].ItemData.iItemID, pDBPCItem[j].ItemData.iStackCount, pDBPCItem[j].ItemData.iRare, pDBPCItem[j].ItemData.iBackPrice);
			SC_ERROR(szError);
			for(int i=0; i<MAX_ITEM_OPT; ++i)
			{
				sprintf(szError, "    iID = %d, iValue = %d\n", pDBPCItem[j].ItemData.Opt[i].iID, pDBPCItem[j].ItemData.Opt[i].iValue);
				SC_ERROR(szError);
			}
		}
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::ExUpdateItemCount(DBPCItem &tSrcItemData)
{

	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	//---------------------------------------------------tSrcItemData
	BindParam(tSrcItemData.ItemData.iItemNo			);
	BindParam(tSrcItemData.ItemData.iStackCount		);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_UpdateCount(?,?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : ExUpdateItemCount([%I64d,%d,%d,%d,%d,%d]) \n",
			iError,
			tSrcItemData.ItemData.iItemNo,			
			tSrcItemData.ContainerInfo.ContainerType,	
			tSrcItemData.ContainerInfo.SlotIndex,		
			tSrcItemData.ItemData.iItemID,			
			tSrcItemData.ItemData.iStackCount,		
			tSrcItemData.ItemData.iRare);
		SC_ERROR(szError);
		return false;
	}
	return true;

}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.22 dhpark
// Note		: 퀘스트 포기
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Quest_Cancel(CHARID CharID, QUEST* pQuest)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pQuest->uiQuestID);
	BindParam(pQuest->iFinishCnt);
	BindParam(pQuest->uiStatus);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Quest_Cancel(?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Quest_Cancel() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d\n", CharID);
		SC_ERROR(szError);
		sprintf(szError, "    uiQuestID = %d, iFinishCnt = %d, uiStatus = %d\n", pQuest->uiQuestID, pQuest->iFinishCnt, pQuest->uiStatus);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}
//
//bool CODBC4GameDB::GameOption_Get(UINT32 uiCharID,int& iGameOptions)
//{
//	InitBindParam();
//	BindParam(uiCharID);
//	BindParam(iGameOptions,SQL_PARAM_OUTPUT);
//
//	uiGameOptions = 0;
//
//	bool bOK = ExecuteDirect(TEXT("{call dbo.xp_GetGameOptions(?,?)}"));
//	if(!bOK) return false;
//
//	CloseCursor(); 
//
//	return true;
//}
//
//bool CODBC4GameDB::GameOption_Set(UINT32 uiCharID,int iGameOptions)
//{
//	int iError = 0;
//	InitBindParam();
//	BindParam(iError,SQL_PARAM_OUTPUT); 
//	BindParam(uiCharID);
//	BindParam(iGameOptions);
//
//	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_SetGameOptions(?,?)}"));
//	if(!bOK || iError != 0)
//	{
//		return false;
//	}
//	CloseCursor();
//
//	return true;
//}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.04.03 dhpark
// Note		: 타이틀 추가
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_Title_Insert(CHARID CharID, UINT32 uiTitleID)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(uiTitleID);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Title_Insert(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Title_Insert() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiTitleID = %d\n", CharID, uiTitleID);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.05.16 dhpark
// Note		: 개인상점에서 물건 사기처리
//			: *** 주의 *** DB저장시는 교환이 완료된 상태의 데이터를 매개변수로 입력해야합니다.
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_FreeMarket_Buy(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(ActUserID);
	BindParam(ActCharID);
	BindParam(uiActMoney);
	BindParam(pActDBPCItem->ItemData.iItemNo);
	BindParam(pActDBPCItem->ContainerInfo.ContainerType);
	BindParam(pActDBPCItem->ContainerInfo.SlotIndex);
	BindParam(RcvUserID);
	BindParam(RcvCharID);
	BindParam(uiRcvMoney);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_FreeMarket_Buy(?,?,?	,?,?,?	,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "xp_FreeMarket_Buy() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    ActUserID = %d, ActCharID = %d, uiActMoney = %I64u\n", ActUserID, ActCharID, uiActMoney);
		SC_ERROR(szError);
		sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d\n", pActDBPCItem->ItemData.iItemNo, pActDBPCItem->ContainerInfo.ContainerType, pActDBPCItem->ContainerInfo.SlotIndex);
		SC_ERROR(szError);
		sprintf(szError, "    RcvUserID = %d, RcvCharID = %d, uiRcvMoney = %I64u\n", RcvUserID, RcvCharID, uiRcvMoney);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::ExItemEnchant(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem& MaterialItem)
{

	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	//---------------------------------------------------MainItem
	BindParam(iMainDel);
	BindParam(MainItem.ItemData.iItemNo			);
	BindParam(MainItem.ItemData.iItemID			);	
	BindParam(MainItem.ItemData.iStackCount		);
	BindParam(MainItem.ItemData.iRare				);
	for(int i=0; i<MAX_ITEM_OPT; ++i)
	{
		BindParam(MainItem.ItemData.Opt[i].iID		);
		BindParam(MainItem.ItemData.Opt[i].iValue	);
	}
	BindParam(MainItem.ItemData.iOptPoint			);

	//---------------------------------------------------MaterialItem 
	BindParam(MaterialItem.ItemData.iItemNo			);
	BindParam(MaterialItem.ItemData.iStackCount		);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Enchant(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_Enchant(%d, [%d %I64d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d]) \n",
			iError,
			iCharID,
			iMainDel,
			MainItem.ItemData.iItemNo,			
			MainItem.ItemData.iItemID,			
			MainItem.ItemData.iStackCount,		
			MainItem.ItemData.iRare,
			MainItem.ItemData.iOptPoint,
			MainItem.ItemData.Opt[0].iID,MainItem.ItemData.Opt[0].iValue,
			MainItem.ItemData.Opt[1].iID,MainItem.ItemData.Opt[1].iValue,
			MainItem.ItemData.Opt[2].iID,MainItem.ItemData.Opt[2].iValue,
			MainItem.ItemData.Opt[3].iID,MainItem.ItemData.Opt[3].iValue,
			MainItem.ItemData.Opt[4].iID,MainItem.ItemData.Opt[4].iValue
			);
		SC_ERROR(szError);
		return false;
	}
	return true;

}

bool CODBC4GameDB::ExItemEnchant2(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem& MaterialItem, DBPCItem OptItem[])
{

	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	//---------------------------------------------------MainItem
	BindParam(iMainDel);
	BindParam(MainItem.ItemData.iItemNo			);
	BindParam(MainItem.ItemData.iItemID			);	
	BindParam(MainItem.ItemData.iStackCount		);
	BindParam(MainItem.ItemData.iRare				);
	for(int i=0; i<MAX_ITEM_OPT; ++i)
	{
		BindParam(MainItem.ItemData.Opt[i].iID		);
		BindParam(MainItem.ItemData.Opt[i].iValue	);
	}
	BindParam(MainItem.ItemData.iOptPoint			);

	//---------------------------------------------------MaterialItem 
	BindParam(MaterialItem.ItemData.iItemNo			);
	BindParam(MaterialItem.ItemData.iStackCount		);

	//---------------------------------------------------OptionItem
	for(int i=0; i< MAX_ITEM_UPGRADE_OPT_METERIALS; ++i)
	{
		BindParam(OptItem[i].ItemData.iItemNo			);
		BindParam(OptItem[i].ItemData.iStackCount		);
	}

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Enchant2(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,  ?,?, ?,?, ?,?, ?,?, ?,?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_Enchant2(%d, [%d %I64d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d]) \n",
			iError,
			iCharID,
			iMainDel,
			MainItem.ItemData.iItemNo,			
			MainItem.ItemData.iItemID,			
			MainItem.ItemData.iStackCount,		
			MainItem.ItemData.iRare,
			MainItem.ItemData.iOptPoint,
			MainItem.ItemData.Opt[0].iID,MainItem.ItemData.Opt[0].iValue,
			MainItem.ItemData.Opt[1].iID,MainItem.ItemData.Opt[1].iValue,
			MainItem.ItemData.Opt[2].iID,MainItem.ItemData.Opt[2].iValue,
			MainItem.ItemData.Opt[3].iID,MainItem.ItemData.Opt[3].iValue,
			MainItem.ItemData.Opt[4].iID,MainItem.ItemData.Opt[4].iValue
			);
		SC_ERROR(szError);
		return false;
	}
	return true;

}

bool CODBC4GameDB::ExItemUpgrade2(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem MaterialItem[])
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	//---------------------------------------------------MainItem
	BindParam(iMainDel);
	BindParam(MainItem.ItemData.iItemNo			);
	BindParam(MainItem.ItemData.iItemID			);	
	BindParam(MainItem.ItemData.iOptPoint		);	
	BindParam(MainItem.ItemData.iItemExp		);	
	//---------------------------------------------------MaterialItem 
	for(int i=0; i< MAX_ITEM_UPGRADE_MATERIALS; ++i)
	{
		BindParam(MaterialItem[i].ItemData.iItemNo			);
		BindParam(MaterialItem[i].ItemData.iStackCount		);
	}

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Upgrade2(?,?,?,?,?,   ?,?, ?,?, ?,?, ?,?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_Upgrade(%d, [%d %I64d %d %d %I64d] %I64d,%d,%I64d,%d,%I64d,%d,%I64d,%d]) \n",
			iError,
			iCharID,
			iMainDel,
			MainItem.ItemData.iItemNo,			
			MainItem.ItemData.iItemID,	
			MainItem.ItemData.iOptPoint,
			MainItem.ItemData.iItemExp,
			MaterialItem[0].ItemData.iItemNo,			
			MaterialItem[0].ItemData.iStackCount,		
			MaterialItem[1].ItemData.iItemNo,			
			MaterialItem[1].ItemData.iStackCount,		
			MaterialItem[2].ItemData.iItemNo,			
			MaterialItem[2].ItemData.iStackCount,
			MaterialItem[3].ItemData.iItemNo,		
			MaterialItem[3].ItemData.iStackCount);
		SC_ERROR(szError);
		return false;
	}
	return true;

}

bool CODBC4GameDB::ExItemUpgrade3(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem MaterialItem[], DBPCItem OptItem[])
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	//---------------------------------------------------MainItem
	BindParam(iMainDel);
	BindParam(MainItem.ItemData.iItemNo			);
	BindParam(MainItem.ItemData.iItemID			);	
	BindParam(MainItem.ItemData.iOptPoint		);	
	BindParam(MainItem.ItemData.iItemExp		);	
	//---------------------------------------------------MaterialItem 
	for(int i=0; i< MAX_ITEM_UPGRADE_MATERIALS; ++i)
	{
		BindParam(MaterialItem[i].ItemData.iItemNo			);
		BindParam(MaterialItem[i].ItemData.iStackCount		);
	}
	//---------------------------------------------------OptionItem
	for(int i=0; i< MAX_ITEM_UPGRADE_OPT_METERIALS; ++i)
	{
		BindParam(OptItem[i].ItemData.iItemNo			);
		BindParam(OptItem[i].ItemData.iStackCount		);
	}

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Upgrade3(?,?,?,?,?,   ?,?, ?,?, ?,?, ?,?,   ?,?, ?,?, ?,?, ?,?, ?,?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_Upgrade3(%d, [%d %I64d %d %d %I64d] %I64d,%d,%I64d,%d,%I64d,%d,%I64d,%d]) \n",
			iError,
			iCharID,
			iMainDel,
			MainItem.ItemData.iItemNo,			
			MainItem.ItemData.iItemID,	
			MainItem.ItemData.iOptPoint,
			MainItem.ItemData.iItemExp,
			MaterialItem[0].ItemData.iItemNo,			
			MaterialItem[0].ItemData.iStackCount,		
			MaterialItem[1].ItemData.iItemNo,			
			MaterialItem[1].ItemData.iStackCount,		
			MaterialItem[2].ItemData.iItemNo,			
			MaterialItem[2].ItemData.iStackCount,
			MaterialItem[3].ItemData.iItemNo,		
			MaterialItem[3].ItemData.iStackCount);
		SC_ERROR(szError);
		return false;
	}
	return true;

}

bool CODBC4GameDB::ExItemAddTime(CHARID iCharID, DBPCItem& MainItem, UINT8 byChangeStartTime, DBPCItem& MaterialItem)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	//---------------------------------------------------MainItem
	BindParam(MainItem.ItemData.iItemNo				);
	BindParam(MainItem.ItemData.iLifeTime			);
	BindParam(byChangeStartTime						);

	//---------------------------------------------------MaterialItem 
	BindParam(MaterialItem.ItemData.iItemNo			);
	BindParam(MaterialItem.ItemData.iStackCount		);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_AddTime(?,?,?,?,?)}"));

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_AddTime(%d, [%I64d,%d], byChangeStartTime = %d, [%I64d,%d]) \n",
			iError,
			iCharID,
			MainItem.ItemData.iItemNo,			
			MainItem.ItemData.iLifeTime,
			byChangeStartTime,
			MaterialItem.ItemData.iItemNo,			
			MaterialItem.ItemData.iStackCount
			);
		SC_ERROR(szError);
		return false;
	}
	return true;
}

bool CODBC4GameDB::ExItemAddSP(INT64 iMainItemNo, INT16 sMainItemSP, INT64 iMaterialItemNo, UINT8 byMaterialItemCount)
{
	bool bResult = false;
	int iError = 0;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	//---------------------------------------------------MainItem
	BindParam(iMainItemNo);
	BindParam(sMainItemSP);
	//---------------------------------------------------MaterialItem 
	BindParam(iMaterialItemNo);
	BindParam(byMaterialItemCount);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_AddSP(?,?,?,?)}"));

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_AddSP([%I64d,%d], [%I64d,%d]) \n",
			iError,
			iMainItemNo,			
			sMainItemSP,
			iMaterialItemNo,			
			byMaterialItemCount
			);
		SC_ERROR(szError);
		return false;
	}
	return true;
}

bool CODBC4GameDB::ExItemUpdateLifeTime(CHARID iCharID, int iNumOfDBPCItem, DBPCItem tDBPCItem[])
{

	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(iCharID);

	for(int i=0; i< iNumOfDBPCItem; ++i)
	{
		BindParam(tDBPCItem[i].ItemData.iItemNo);
		BindParam((int&)tDBPCItem[i].ItemData.iLifeTime);
	}

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_UpdateLifeTime(?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,? )}"));	

	if(iError || !bResult)
	{
		for(int i=0; i <2; ++i)
		{
			char szError[2000] = {0,};
			sprintf(szError, "Error[%d] : xp_Item_UpdateLifeTime(%d, [%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d]) \n",
				iError,
				iCharID,
				tDBPCItem[i*10+0].ItemData.iItemNo,			
				tDBPCItem[i*10+0].ItemData.iLifeTime,		
				tDBPCItem[i*10+1].ItemData.iItemNo,			
				tDBPCItem[i*10+1].ItemData.iLifeTime,		
				tDBPCItem[i*10+2].ItemData.iItemNo,			
				tDBPCItem[i*10+2].ItemData.iLifeTime,		
				tDBPCItem[i*10+3].ItemData.iItemNo,			
				tDBPCItem[i*10+3].ItemData.iLifeTime,		
				tDBPCItem[i*10+4].ItemData.iItemNo,			
				tDBPCItem[i*10+4].ItemData.iLifeTime,		
				tDBPCItem[i*10+5].ItemData.iItemNo,			
				tDBPCItem[i*10+5].ItemData.iLifeTime,		
				tDBPCItem[i*10+6].ItemData.iItemNo,			
				tDBPCItem[i*10+6].ItemData.iLifeTime,		
				tDBPCItem[i*10+7].ItemData.iItemNo,			
				tDBPCItem[i*10+7].ItemData.iLifeTime,		
				tDBPCItem[i*10+8].ItemData.iItemNo,			
				tDBPCItem[i*10+8].ItemData.iLifeTime,		
				tDBPCItem[i*10+9].ItemData.iItemNo,			
				tDBPCItem[i*10+9].ItemData.iLifeTime
				);
			SC_ERROR(szError);

		}
		return false;
	}
	return true;

}

bool CODBC4GameDB::ExBasicFigureItemChange(CHARID iCharID,  DBPCItem& tDBPCItem, DBPCItem& tTrashItem1, DBPCItem& tTrashItem2)
{

	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(tDBPCItem.ItemData.iItemNo);
	BindParam(tDBPCItem.ItemData.iItemID);
	BindParam(tTrashItem1.ItemData.iItemNo);
	BindParam(tTrashItem1.ItemData.iStackCount);
	BindParam(tTrashItem2.ItemData.iItemNo);
	BindParam(tTrashItem2.ItemData.iStackCount);


	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_BasicFigureChange(?,?,?,?,?,? )}"));	

	if(iError || !bResult)
	{
			//char szError[2000] = {0,};
			//sprintf(szError, "Error[%d] : xp_Item_UpdateLifeTime(%d, [%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d][%I64d %d]) \n",
			//	iError,
			//	iCharID,
			//	tDBPCItem[i*10+0].ItemData.iItemNo,			
			//	tDBPCItem[i*10+0].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+1].ItemData.iItemNo,			
			//	tDBPCItem[i*10+1].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+2].ItemData.iItemNo,			
			//	tDBPCItem[i*10+2].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+3].ItemData.iItemNo,			
			//	tDBPCItem[i*10+3].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+4].ItemData.iItemNo,			
			//	tDBPCItem[i*10+4].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+5].ItemData.iItemNo,			
			//	tDBPCItem[i*10+5].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+6].ItemData.iItemNo,			
			//	tDBPCItem[i*10+6].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+7].ItemData.iItemNo,			
			//	tDBPCItem[i*10+7].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+8].ItemData.iItemNo,			
			//	tDBPCItem[i*10+8].ItemData.iLifeTime,		
			//	tDBPCItem[i*10+9].ItemData.iItemNo,			
			//	tDBPCItem[i*10+9].ItemData.iLifeTime
			//	);
			//SC_ERROR(szError);

	}
	return true;

}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.08.29 dhpark
// Note		: 새 웨이포인트 발견
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_WayPoint_Find(CHARID CharID, int* pWayPoint)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pWayPoint[0]);	// sp의 매개변수와 맞추어야하므로 하드코딩합니다.
	BindParam(pWayPoint[1]);
	BindParam(pWayPoint[2]);
	BindParam(pWayPoint[3]);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_WayPoint_Find(?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "xp_WayPoint_Find() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d\n", CharID);
		SC_ERROR(szError);
		sprintf(szError, "    pWayPoint[0] = 0x%08X, pWayPoint[1] = 0x%08X, pWayPoint[2] = 0x%08X, pWayPoint[3] = 0x%08X \n", pWayPoint[0], pWayPoint[1], pWayPoint[2], pWayPoint[3]);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.08.29 dhpark
// Note		: 선택한 웨이포인트로 이동
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_WayPoint_Move(USERID UserID, CHARID CharID, DBPCItem* pDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	for(int j=0; j<WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM; j++)
	{
		BindParam(pDBPCDelItem[j].ItemData.iItemNo);
		BindParam(pDBPCDelItem[j].ItemData.iStackCount);
	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_WayPoint_Move(?,?,?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_WayPoint_Move() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    UserID = %d, CharID = %d\n", UserID, CharID);
		SC_ERROR(szError);
		for(int j=0; j<WAYPOINT_MAX_CONSUMPTION_ITEM*WAYPOINT_MAX_DIVIDE_ITEM; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pDBPCDelItem[j].ItemData.iItemNo, pDBPCDelItem[j].ItemData.iStackCount);
			SC_ERROR(szError);
		}
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::ExItemExp(INT64 iItemNo, INT64 iItemExp)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iItemNo);
	BindParam(iItemExp);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_UpdateItemExp(?,?)}"));

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_UpdateItemExp(%I64d, %I64d) \n",
			iError,
			iItemNo,
			iItemExp
			);
		SC_ERROR(szError);
		return false;
	}
	return true;
}

bool CODBC4GameDB::ExItemSP(INT64 iItemNo, INT16 sItemSP)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iItemNo);
	BindParam(sItemSP);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_UpdateItemSP(?,?)}"));

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_UpdateItemSP(%I64d, %d) \n",
			iError,
			iItemNo,
			sItemSP
			);
		SC_ERROR(szError);
		return false;
	}
	return true;
}

bool CODBC4GameDB::Ex_Guild_Create(CHARID CharID, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, DBPCItem* pDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(byGrade);
	BindParam(pGuild->iGNum, SQL_PARAM_INPUT_OUTPUT);
	BindParam(pGuild->szGName, strlen(pGuild->szGName));
	BindParam(pGuild->arrGMark[0]);
	BindParam(pGuild->arrGMark[1]);
#ifdef __ADD_GUILD_MARK
	BindParam(pGuild->arrGMark[2]);
#endif
	BindParam(pGuild->byGType);
	BindParam(pGuild->byGRank);
	BindParam(iRemainEly);
	for(int j=0; j<GUILD_MAX_CONSUMPTION_ITEM_CREATE; j++)
	{
		BindParam(pDBPCDelItem[j].ItemData.iItemNo);
		BindParam(pDBPCDelItem[j].ItemData.iStackCount);
	}

#ifdef __ADD_GUILD_MARK
	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Create2(?,?    ,?,?,?,?,?,?,?    ,?    ,?,?)}"));
#else
	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Create(?,?    ,?,?,?,?,?,?    ,?    ,?,?)}"));
#endif
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Guild_Create() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, byGrade = %d \n", CharID, byGrade);
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, szGName = %s \n", pGuild->iGNum, pGuild->szGName);
		SC_ERROR(szError);
		sprintf(szError, "    arrGMark[0] = %d, arrGMark[1] = %d, byGType = %d, byGRank = %d \n", pGuild->arrGMark[0], pGuild->arrGMark[1], pGuild->byGType, pGuild->byGRank);
		SC_ERROR(szError);
		sprintf(szError, "    iRemainEly = %I64d \n", iRemainEly);
		SC_ERROR(szError);
		for(int j=0; j<GUILD_MAX_CONSUMPTION_ITEM_CREATE; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pDBPCDelItem[j].ItemData.iItemNo, pDBPCDelItem[j].ItemData.iStackCount);
			SC_ERROR(szError);
		}
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::Ex_Guild_Update_Plant(CHARID CharID, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime, DBPCItem* pDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(iGNum);
	BindParam(uiCropID);
	BindParam(iRemainTime);
	BindParam(pDBPCDelItem->ItemData.iItemNo);
	BindParam(pDBPCDelItem->ItemData.iStackCount);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_Plant(?,?,?,?		,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Guild_Update_Plant() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, iGNum = %d \n", CharID, iGNum);
		SC_ERROR(szError);
		sprintf(szError, "    uiCropID = %u, iRemainTime = %d \n", uiCropID, iRemainTime);
		SC_ERROR(szError);
		sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pDBPCDelItem->ItemData.iItemNo, pDBPCDelItem->ItemData.iStackCount);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::Ex_Guild_Update_NourishItem(CHARID CharID, DBPCItem* pDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	for(int j=0; j<NOURISH_MAX_CONSUMPTION_ITEM; j++)
	{
		BindParam(pDBPCDelItem[j].ItemData.iItemNo);
		BindParam(pDBPCDelItem[j].ItemData.iStackCount);
	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_NourishItem(?,		?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Guild_Update_NourishItem() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d \n", CharID);
		SC_ERROR(szError);
		for(int j=0; j<NOURISH_MAX_CONSUMPTION_ITEM; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pDBPCDelItem[j].ItemData.iItemNo, pDBPCDelItem[j].ItemData.iStackCount);
			SC_ERROR(szError);
		}
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::Ex_Guild_Update_Rank(CHARID CharID, INT32 iGNum, UINT8 byGRank, INT64 iRemainEly, DBPCItem* pDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(iGNum);
	BindParam(byGRank);
	BindParam(iRemainEly);
	BindParam(pDBPCDelItem->ItemData.iItemNo);
	BindParam(pDBPCDelItem->ItemData.iStackCount);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_Rank(?,?,?,?		,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Guild_Update_Rank() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, iGNum = %d \n", CharID, iGNum);
		SC_ERROR(szError);
		sprintf(szError, "    byGRank = %d, iRemainEly = %I64d \n", byGRank, iRemainEly);
		SC_ERROR(szError);
		sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pDBPCDelItem->ItemData.iItemNo, pDBPCDelItem->ItemData.iStackCount);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::Ex_GuildMember_Update_Point(CHARID CharID, INT32 iGNum, INT32 iGPoint)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParam(CharID);
	BindParam(iGPoint);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_GuildMember_Update_Point(?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_GuildMember_Update_Point() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iGNum = %d, CharID = %d \n", iGNum, CharID);
		SC_ERROR(szError);
		sprintf(szError, "    iGPoint = %d \n", iGPoint);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::Ex_Guild_Update_Mark(CHARID CharID, INT32 iGNum, UINT8* pGMark, INT64 iRemainEly, DBPCItem* pDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(iGNum);
	BindParam(pGMark[0]);
	BindParam(pGMark[1]);
	BindParam(pGMark[2]);
	BindParam(iRemainEly);
	BindParam(pDBPCDelItem->ItemData.iItemNo);
	BindParam(pDBPCDelItem->ItemData.iStackCount);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_Mark(?,?,?,?,?,?		,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Guild_Update_Rank() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, iGNum = %d \n", CharID, iGNum);
		SC_ERROR(szError);
		sprintf(szError, "    pGMark[0] = %d, pGMark[1] = %d, pGMark[2] = %d, iRemainEly = %I64d \n", pGMark[0], pGMark[1], pGMark[2], iRemainEly);
		SC_ERROR(szError);
		sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pDBPCDelItem->ItemData.iItemNo, pDBPCDelItem->ItemData.iStackCount);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::ExLotteryChoice( USERID iUserID, 
							  CHARID iCharID, 
							  __int64 iGMoney,
							  DBPCItem &tItemData,
							  DBPCItem &tTrashItemData)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);
	BindParam(iGMoney								);
	BindParam(tItemData.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
	BindParam(tItemData.ContainerInfo.ContainerType	);
	BindParam(tItemData.ContainerInfo.SlotIndex		);
	BindParam(tItemData.ItemData.iItemID			);	
	BindParam(tItemData.ItemData.iStackCount		);
	BindParam(tItemData.ItemData.iRare				);

	// option
	for(int i=0; i<MAX_ITEM_OPT; ++i)
	{
		BindParam(tItemData.ItemData.Opt[i].iID		);
		BindParam(tItemData.ItemData.Opt[i].iValue		);
	}

	BindParam(tItemData.ItemData.iOptPoint			);
	BindParam(tItemData.ItemData.iBackPrice			);
	BindParam(tItemData.ItemData.IsCash				);
	BindParam(tItemData.ItemData.iTimeType			);
	BindParam(tItemData.ItemData.iLifeTime			);
	BindParam(tItemData.ItemData.StartTime,			SQL_PARAM_OUTPUT);
	BindParam(tTrashItemData.ItemData.iItemNo);
	BindParam(tTrashItemData.ItemData.iStackCount);


	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Lottery_Choice(?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?, ?,?)}"));	
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d ExLotteryChoice([%I64d,%d,%d,%d,%d,%d,%d,%d][%I64d][%I64d %d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData.ItemData.iItemNo,			
			tItemData.ContainerInfo.ContainerType,	
			tItemData.ContainerInfo.SlotIndex,		
			tItemData.ItemData.iItemID,			
			tItemData.ItemData.iStackCount,		
			tItemData.ItemData.iRare,	
			tItemData.ItemData.iBackPrice,		
			tItemData.ItemData.IsCash,	
			iGMoney,
			tTrashItemData.ItemData.iItemNo,	
			tTrashItemData.ItemData.iStackCount	);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExItemUse( CHARID iCharID, 
							  __int64 iGMoney,
							  DBPCItem &tTrashItemData)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iCharID								);
	BindParam(iGMoney								);
	BindParam(tTrashItemData.ItemData.iItemNo);
	BindParam(tTrashItemData.ItemData.iStackCount);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Use(?,?, ?,?)}"));	
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d xp_Item_Use(%I64d [%I64d %d]) \n",
			iError,
			iCharID,
			iGMoney,
			tTrashItemData.ItemData.iItemNo,	
			tTrashItemData.ItemData.iStackCount	);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExItemNPCReward( USERID iUserID, 
							  CHARID iCharID, 
							  __int64 iGMoney,
							  DBPCItem tItemData[],
							  DBPCItem tTrashItemData[],
							  int iPVPPoint)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);
	BindParam(iGMoney								);

	for(int i = 0; i < MAX_NPC_REWARD_ITEM; ++i)
	{
		BindParam(tItemData[i].ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
		BindParam(tItemData[i].ContainerInfo.ContainerType	);
		BindParam(tItemData[i].ContainerInfo.SlotIndex		);
		BindParam(tItemData[i].ItemData.iItemID			);	
		BindParam(tItemData[i].ItemData.iStackCount		);
		BindParam(tItemData[i].ItemData.iRare				);

		// option
		for(int j=0; j<MAX_ITEM_OPT; ++j)
		{
			BindParam(tItemData[i].ItemData.Opt[j].iID		);
			BindParam(tItemData[i].ItemData.Opt[j].iValue		);
		}

		BindParam(tItemData[i].ItemData.iOptPoint			);
		BindParam(tItemData[i].ItemData.iBackPrice			);
		BindParam(tItemData[i].ItemData.IsCash				);
		BindParam(tItemData[i].ItemData.iTimeType			);
		BindParam(tItemData[i].ItemData.iLifeTime			);
		BindParam(tItemData[i].ItemData.StartTime,			SQL_PARAM_OUTPUT);
	}

	for(int i = 0; i < MAX_NPC_REWARD_REQITEM_TOT ; ++i)
	{
		BindParam(tTrashItemData[i].ItemData.iItemNo);
		BindParam(tTrashItemData[i].ItemData.iStackCount);
	}


#ifdef __ADD_PVP
	BindParam(iPVPPoint); // 20071128 mijin pvp포인트

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_NPCReward2(?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,	?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d xp_Item_NPCReward([%I64d,%d,%d,%d,%d,%d,%d,%d][%I64d][%I64d %d][%d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData[0].ItemData.iItemNo,			
			tItemData[0].ContainerInfo.ContainerType,	
			tItemData[0].ContainerInfo.SlotIndex,		
			tItemData[0].ItemData.iItemID,			
			tItemData[0].ItemData.iStackCount,		
			tItemData[0].ItemData.iRare,	
			tItemData[0].ItemData.iBackPrice,		
			tItemData[0].ItemData.IsCash,	
			iGMoney,
			tTrashItemData[0].ItemData.iItemNo,	
			tTrashItemData[0].ItemData.iStackCount,
			
			iPVPPoint);
		SC_ERROR(szError);
		return false;
	}


#else
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_NPCReward(?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?)}"));	


	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d %d xp_Item_NPCReward([%I64d,%d,%d,%d,%d,%d,%d,%d][%I64d][%I64d %d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData[0].ItemData.iItemNo,			
			tItemData[0].ContainerInfo.ContainerType,	
			tItemData[0].ContainerInfo.SlotIndex,		
			tItemData[0].ItemData.iItemID,			
			tItemData[0].ItemData.iStackCount,		
			tItemData[0].ItemData.iRare,	
			tItemData[0].ItemData.iBackPrice,		
			tItemData[0].ItemData.IsCash,	
			iGMoney,
			tTrashItemData[0].ItemData.iItemNo,	
			tTrashItemData[0].ItemData.iStackCount);

		SC_ERROR(szError);
		return false;
	}
#endif

	return bResult;
}

bool CODBC4GameDB::ExItemMix(USERID iUserID, CHARID iCharID, DBPCItem& stItem, DBPCItem MaterialItem[], ITEMMIX_INFO& stItemMixInfo)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);

	//---------------------------------------------------MaterialItem 

	BindParam(stItem.ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
	BindParam(stItem.ContainerInfo.ContainerType	);
	BindParam(stItem.ContainerInfo.SlotIndex		);
	BindParam(stItem.ItemData.iItemID			);	
	BindParam(stItem.ItemData.iStackCount		);
	BindParam(stItem.ItemData.iRare				);

	// option
	for(int j=0; j<MAX_ITEM_OPT; ++j)
	{
		BindParam(stItem.ItemData.Opt[j].iID		);
		BindParam(stItem.ItemData.Opt[j].iValue		);
	}

	BindParam(stItem.ItemData.iOptPoint			);
	BindParam(stItem.ItemData.iBackPrice			);
	BindParam(stItem.ItemData.IsCash				);
	BindParam(stItem.ItemData.iTimeType			);
	BindParam(stItem.ItemData.iLifeTime			);
	BindParam(stItem.ItemData.StartTime,			SQL_PARAM_OUTPUT);

	//---------------------------------------------------MaterialItem 
	for(int i=0; i< MAX_ITEM_MIX_MATERIALS; ++i)
	{
		BindParam(MaterialItem[i].ItemData.iItemNo			);
		BindParam(MaterialItem[i].ItemData.iStackCount		);
	}

	//---------------------------------------------------MaterialItem 
	BindParam(stItemMixInfo.iLv		);
	BindParam(stItemMixInfo.iCurExp );

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Mix(?,?, ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,      ?,?,?,?,?,?,?,?,?,?,?,?)}"));	

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : xp_Item_Mix(%d, [%d %I64d %d %d] [%I64d,%d,%I64d,%d,%I64d,%d,%I64d,%d, %I64d,%d],[%d %d] ) \n",
			iError,
			iCharID,
			stItem.ItemData.iItemNo,			
			stItem.ItemData.iItemID,	
			stItem.ItemData.iOptPoint,
			stItem.ItemData.iStackCount,
			MaterialItem[0].ItemData.iItemNo,			
			MaterialItem[0].ItemData.iStackCount,		
			MaterialItem[1].ItemData.iItemNo,			
			MaterialItem[1].ItemData.iStackCount,		
			MaterialItem[2].ItemData.iItemNo,			
			MaterialItem[2].ItemData.iStackCount,
			MaterialItem[3].ItemData.iItemNo,		
			MaterialItem[3].ItemData.iStackCount, 
			MaterialItem[4].ItemData.iItemNo,		
			MaterialItem[4].ItemData.iStackCount, 
			stItemMixInfo.iLv,		//  조합레벨
			stItemMixInfo.iCurExp	//  조합경험치 현재량
		);
		SC_ERROR(szError);
		return false;
	}
	return true;

}

bool CODBC4GameDB::ExLearnPCSkill(CHARID iCharID, CHAR_SKILL &tSkill, short iBaseLv, INT8 iCheckSave, short iSkillPoint, DBPCItem& tTrashItemData, __int64 iCurEly)
{
	bool bResult ;
	int iError = 0 ;
	short iSkillNo = tSkill.iSkillNo;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iCharID);
	BindParam(tSkill.iSkillID);
	BindParam(tSkill.iSkillLv);
	BindParam(iSkillNo);
	BindParam(iBaseLv);
	BindParam(iCheckSave);
	BindParam(iSkillPoint);
	BindParam(tTrashItemData.ItemData.iItemNo);
	BindParam(tTrashItemData.ItemData.iStackCount);
	BindParam(iCurEly);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Skill_Learn(?,?,?,?,?,?,?,?,?,?)}")); // 실서버 빠진 부분
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d xp_LearnPCSkill %d %d,%d,%d,%d,%d,%d,%d,%d\n", 
			iError, iCharID, tSkill.iSkillID, tSkill.iSkillLv, tSkill.iSkillNo, iBaseLv, iCheckSave,iSkillPoint, tTrashItemData.ItemData.iItemNo, tTrashItemData.ItemData.iStackCount, iCurEly);
		SC_ERROR(szError);
		return false;

	}

	return bResult;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.10.07 dhpark
// Note		: 이벤트미션정보를 읽어옵니다.
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExGetEventMission(CHARID uiCharID, int* pEventMission)
{
	InitBindParam();
	BindParam(uiCharID);

	bool bOK = ExecuteDirect(TEXT("{call dbo.xp_GetEventMission(?)}"));
	if(!bOK) return false;

	InitBindCol();

	BindCol(pEventMission[0]);
	BindCol(pEventMission[1]);
	BindCol(pEventMission[2]);
	BindCol(pEventMission[3]);
	BindCol(pEventMission[4]);
	BindCol(pEventMission[5]);
	BindCol(pEventMission[6]);
	BindCol(pEventMission[7]);
	BindCol(pEventMission[8]);
	BindCol(pEventMission[9]);
	BindCol(pEventMission[10]);
	BindCol(pEventMission[11]);
	BindCol(pEventMission[12]);
	BindCol(pEventMission[13]);
	BindCol(pEventMission[14]);
	BindCol(pEventMission[15]);
	BindCol(pEventMission[16]);
	BindCol(pEventMission[17]);
	BindCol(pEventMission[18]);
	BindCol(pEventMission[19]);
	BindCol(pEventMission[20]);
	BindCol(pEventMission[21]);
	BindCol(pEventMission[22]);
	BindCol(pEventMission[23]);
	BindCol(pEventMission[24]);
	BindCol(pEventMission[25]);
	BindCol(pEventMission[26]);
	BindCol(pEventMission[27]);
	BindCol(pEventMission[28]);
	BindCol(pEventMission[29]);
	BindCol(pEventMission[30]);
	BindCol(pEventMission[31]);

	bOK = Fetch();
	if(bOK)
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true; // 결과가 없을수도 있어서 true를 반환합니다.
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.10.07 dhpark
// Note		: 강제이벤트 발생(플래그저장, 아이템주기)
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_EventMission_Raise(USERID UserID, CHARID CharID, int* pEventMission, DBPCItem* pDBPCItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(UserID);
	BindParam(CharID);
	BindParam(pEventMission[0]);	// sp의 매개변수와 맞추어야하므로 하드코딩합니다.
	BindParam(pEventMission[1]);
	BindParam(pEventMission[2]);
	BindParam(pEventMission[3]);
	BindParam(pEventMission[4]);
	BindParam(pEventMission[5]);
	BindParam(pEventMission[6]);
	BindParam(pEventMission[7]);
	BindParam(pEventMission[8]);
	BindParam(pEventMission[9]);
	BindParam(pEventMission[10]);
	BindParam(pEventMission[11]);
	BindParam(pEventMission[12]);
	BindParam(pEventMission[13]);
	BindParam(pEventMission[14]);
	BindParam(pEventMission[15]);
	BindParam(pEventMission[16]);
	BindParam(pEventMission[17]);
	BindParam(pEventMission[18]);
	BindParam(pEventMission[19]);
	BindParam(pEventMission[20]);
	BindParam(pEventMission[21]);
	BindParam(pEventMission[22]);
	BindParam(pEventMission[23]);
	BindParam(pEventMission[24]);
	BindParam(pEventMission[25]);
	BindParam(pEventMission[26]);
	BindParam(pEventMission[27]);
	BindParam(pEventMission[28]);
	BindParam(pEventMission[29]);
	BindParam(pEventMission[30]);
	BindParam(pEventMission[31]);
	for(int j=0; j<MAX_EVENT_MISSION_ITEM; j++)
	{
		BindParam(pDBPCItem[j].ItemData.iItemNo, SQL_PARAM_INPUT_OUTPUT);
		BindParam(pDBPCItem[j].ContainerInfo.ContainerType);
		BindParam(pDBPCItem[j].ContainerInfo.SlotIndex);
		BindParam(pDBPCItem[j].ItemData.iItemID);	
		BindParam(pDBPCItem[j].ItemData.iStackCount);
		BindParam(pDBPCItem[j].ItemData.iRare);
		for(int i=0; i<MAX_ITEM_OPT; ++i)
		{
			BindParam(pDBPCItem[j].ItemData.Opt[i].iID);
			BindParam(pDBPCItem[j].ItemData.Opt[i].iValue);
		}
		BindParam(pDBPCItem[j].ItemData.iOptPoint);
		BindParam(pDBPCItem[j].ItemData.iBackPrice);
		BindParam(pDBPCItem[j].ItemData.IsCash);
		BindParam(pDBPCItem[j].ItemData.iTimeType			);
		BindParam(pDBPCItem[j].ItemData.iLifeTime			);
		BindParam(pDBPCItem[j].ItemData.StartTime,			SQL_PARAM_OUTPUT);
	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_EventMission_Raise(?,?		,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?		,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?		,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "xp_EventMission_Raise() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, UserID = %d \n", CharID, UserID);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[0] = 0x%08X, pEventMission[1] = 0x%08X, pEventMission[2] = 0x%08X, pEventMission[3] = 0x%08X \n", pEventMission[0], pEventMission[1], pEventMission[2], pEventMission[3]);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[4] = 0x%08X, pEventMission[5] = 0x%08X, pEventMission[6] = 0x%08X, pEventMission[7] = 0x%08X \n", pEventMission[4], pEventMission[5], pEventMission[6], pEventMission[7]);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[8] = 0x%08X, pEventMission[9] = 0x%08X, pEventMission[10] = 0x%08X, pEventMission[11] = 0x%08X \n", pEventMission[8], pEventMission[9], pEventMission[10], pEventMission[11]);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[12] = 0x%08X, pEventMission[13] = 0x%08X, pEventMission[14] = 0x%08X, pEventMission[15] = 0x%08X \n", pEventMission[12], pEventMission[13], pEventMission[14], pEventMission[15]);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[16] = 0x%08X, pEventMission[17] = 0x%08X, pEventMission[18] = 0x%08X, pEventMission[19] = 0x%08X \n", pEventMission[16], pEventMission[17], pEventMission[18], pEventMission[19]);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[20] = 0x%08X, pEventMission[21] = 0x%08X, pEventMission[22] = 0x%08X, pEventMission[23] = 0x%08X \n", pEventMission[20], pEventMission[21], pEventMission[22], pEventMission[23]);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[24] = 0x%08X, pEventMission[25] = 0x%08X, pEventMission[26] = 0x%08X, pEventMission[27] = 0x%08X \n", pEventMission[24], pEventMission[25], pEventMission[26], pEventMission[27]);
		SC_ERROR(szError);
		sprintf(szError, "    pEventMission[28] = 0x%08X, pEventMission[29] = 0x%08X, pEventMission[30] = 0x%08X, pEventMission[31] = 0x%08X \n", pEventMission[28], pEventMission[29], pEventMission[30], pEventMission[31]);
		SC_ERROR(szError);
		for(int j=0; j<MAX_EVENT_MISSION_ITEM; j++)
		{
			sprintf(szError, "    iItemNo = %I64d, ContainerType = %d, SlotIndex = %d, iItemID = %d, iStackCount = %d, iRare = %d, Cash[%d %d]\n", pDBPCItem[j].ItemData.iItemNo, pDBPCItem[j].ContainerInfo.ContainerType, pDBPCItem[j].ContainerInfo.SlotIndex, pDBPCItem[j].ItemData.iItemID, pDBPCItem[j].ItemData.iStackCount, pDBPCItem[j].ItemData.iRare,pDBPCItem[j].ItemData.iBackPrice,pDBPCItem[j].ItemData.IsCash);
			SC_ERROR(szError);
			for(int i=0; i<MAX_ITEM_OPT; ++i)
			{
				sprintf(szError, "    iID = %d, iValue = %d\n", pDBPCItem[j].ItemData.Opt[i].iID, pDBPCItem[j].ItemData.Opt[i].iValue);
				SC_ERROR(szError);
			}
		}
		return false;
	}
	return bOK;
}

// 겜블
bool CODBC4GameDB::ExGambleReq( USERID iUserID, 
							  CHARID iCharID, 
							  __int64 iGMoney,
							  DBPCItem tItemData[],
							  DBPCItem tTrashItemData[])
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);
	BindParam(iGMoney								);

	// modify by zjp 2008-10-07 MAX_GAMBLE_BETTING from 3 => 5
#if 0
	for(int i = 0; i < MAX_GAMBLE_BETTING; ++i)
#else
	for(int i = 0; i < MAX_GAMBLE_RESULT; ++i)
#endif
	{
		BindParam(tItemData[i].ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
		BindParam(tItemData[i].ContainerInfo.ContainerType	);
		BindParam(tItemData[i].ContainerInfo.SlotIndex		);
		BindParam(tItemData[i].ItemData.iItemID			);	
		BindParam(tItemData[i].ItemData.iStackCount		);
		BindParam(tItemData[i].ItemData.iRare				);

		// option
		for(int j=0; j<MAX_ITEM_OPT; ++j)
		{
			BindParam(tItemData[i].ItemData.Opt[j].iID		);
			BindParam(tItemData[i].ItemData.Opt[j].iValue		);
		}

		BindParam(tItemData[i].ItemData.iOptPoint			);
		BindParam(tItemData[i].ItemData.iBackPrice			);
		BindParam(tItemData[i].ItemData.IsCash				);
		BindParam(tItemData[i].ItemData.iTimeType			);
		BindParam(tItemData[i].ItemData.iLifeTime			);
		BindParam(tItemData[i].ItemData.StartTime,			SQL_PARAM_OUTPUT);
	}

	for(int i = 0; i < MAX_GAMBLE_MATERIALS; ++i)
	{
		BindParam(tTrashItemData[i].ItemData.iItemNo);
		BindParam(tTrashItemData[i].ItemData.iStackCount);
	}

#if 0
	// remove by zjp 2008-10-07
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Gamble(?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,  ?,?)}"));	
#else
	// add by zjp 2008-10-07
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Item_Gamble2(?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,  ?,?,  ?,?)}"));	
#endif
	if(iError || !bResult)
	{
		char szError[1000] = {0,};
		sprintf(szError, "Error[%d] : %d %d xp_Item_Gamble([%I64d,%d,%d,%d,%d,%d,%d,%d][%I64d][%I64d %d]) \n",
			iError,
			iUserID,
			iCharID,
			tItemData[0].ItemData.iItemNo,			
			tItemData[0].ContainerInfo.ContainerType,	
			tItemData[0].ContainerInfo.SlotIndex,		
			tItemData[0].ItemData.iItemID,			
			tItemData[0].ItemData.iStackCount,		
			tItemData[0].ItemData.iRare,	
			tItemData[0].ItemData.iBackPrice,		
			tItemData[0].ItemData.IsCash,	
			iGMoney,
			tTrashItemData[0].ItemData.iItemNo,	
			tTrashItemData[0].ItemData.iStackCount	);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

//
// 직업바꾸기
bool CODBC4GameDB::ExChangeClass( USERID iUserID, 
							  CHARID iCharID, 
							  __int64 iGMoney,
							  UINT8		iNewClassType,
							  short		iSkillPoint,
							  DBPCItem tItemData[],
							  DBPCItem& tTrashItemData)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);

	BindParam(iUserID								);
	BindParam(iCharID								);
	BindParam(iNewClassType							);
	BindParam(iSkillPoint							);
	BindParam(iGMoney								);

	for(int i = 0; i < MAX_CLASS_CHANGE_ITEM; ++i)
	{
		BindParam(tItemData[i].ItemData.iItemNo			, SQL_PARAM_INPUT_OUTPUT);
		BindParam(tItemData[i].ContainerInfo.ContainerType	);
		BindParam(tItemData[i].ContainerInfo.SlotIndex		);
		BindParam(tItemData[i].ItemData.iItemID			);	
		BindParam(tItemData[i].ItemData.iStackCount		);
		BindParam(tItemData[i].ItemData.iRare				);

		// option
		for(int j=0; j<MAX_ITEM_OPT; ++j)
		{
			BindParam(tItemData[i].ItemData.Opt[j].iID		);
			BindParam(tItemData[i].ItemData.Opt[j].iValue		);
		}

		BindParam(tItemData[i].ItemData.iOptPoint			);
		BindParam(tItemData[i].ItemData.iBackPrice			);
		BindParam(tItemData[i].ItemData.IsCash				);
		BindParam(tItemData[i].ItemData.iTimeType			);
		BindParam(tItemData[i].ItemData.iLifeTime			);
		BindParam(tItemData[i].ItemData.StartTime,			SQL_PARAM_OUTPUT);
	}

	BindParam(tTrashItemData.ItemData.iItemNo);
	BindParam(tTrashItemData.ItemData.iStackCount);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Char_Change_Class(?,?,?,?,?,  ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,    ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,   ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,    ?,?)}"));	
	if(iError || !bResult)
	{
		char szError[1000] = {0,};
		sprintf(szError, "Error[%d] : %d %d %d %d xp_Char_Change_Class([%I64d,%d,%d,%d,%d,%d,%d,%d][%I64d][%I64d %d]) \n",
			iError,
			iUserID,
			iCharID,
			iSkillPoint,
			iNewClassType,
			tItemData[0].ItemData.iItemNo,			
			tItemData[0].ContainerInfo.ContainerType,	
			tItemData[0].ContainerInfo.SlotIndex,		
			tItemData[0].ItemData.iItemID,			
			tItemData[0].ItemData.iStackCount,		
			tItemData[0].ItemData.iRare,	
			tItemData[0].ItemData.iBackPrice,		
			tItemData[0].ItemData.IsCash,	
			iGMoney,
			tTrashItemData.ItemData.iItemNo,	
			tTrashItemData.ItemData.iStackCount	);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.29 dhpark
// Note		: PC의 PVP정보 갱신
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PVP_Finish(CHARID CharID, PVP_STATUS* pPVP_Status)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	BindParam(pPVP_Status->iPoint);
	BindParam(pPVP_Status->iLv);
	BindParam(pPVP_Status->iGlory);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PVP_Finish(?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PVP_Finish() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, iPoint = %d, iLv = %d, iGlory = %I64u\n", CharID, pPVP_Status->iPoint, pPVP_Status->iLv, pPVP_Status->iGlory);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.19 hoony
// Note		: PC의 상태중 대화방 진입 이전 위치 변경(pPos != NULL 이면 PrevPos 저장, pPos == NULL 이면 PrevPos 를 Pos 에 저장
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_PCStatus_SetPreviousPos(CHARID CharID, PCSTATUS_POS* pPos)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	if(pPos)
	{
		BindParam(pPos->iRevivalMap);
		BindParam(pPos->iTownMap);
		BindParam(pPos->uiStageID);
		BindParam(pPos->uiMapGroupID);
		BindParam(pPos->uiLayer);
		BindParam(pPos->iPosX);
		BindParam(pPos->iPosY);
		BindParam(pPos->uiDir);
	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_PCStatus_SetPreviousPos(?,?,?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_PCStatus_SetPreviousPos() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		if(pPos)
		{
			sprintf(szError, "    CharID = %d, iRevivalMap = %d, uiStageID = %d, uiMapGroupID = %d, uiLayer = %d, iPosX = %d, iPosY = %d, uiDir = %d\n", CharID, pPos->iRevivalMap, pPos->uiStageID, pPos->uiMapGroupID, pPos->uiLayer, pPos->iPosX, pPos->iPosY, pPos->uiDir);
			SC_ERROR(szError);
		}
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.21 hoony
// Note		: PC의 상태중 대화방 진입 이전 위치 로드
////////////////////////////////////////////////////////////////////////////////
//bool CODBC4GameDB::Ex_PCStatus_GetPreviousPos(CHARID CharID, PCSTATUS_POS& stOutPos)
//{
//	InitBindParam();
//	BindParam(CharID);
//
//	bool bok = ExecuteDirect(TEXT("{call dbo.xp_PCStatus_GetPreviousPos(?)}"));
//	if(!bok) return false;
//
//	InitBindCol();
//	BindCol(stOutPos.iRevivalMap);
//	BindCol(stOutPos.iTownMap);
//	BindCol(stOutPos.uiStageID);
//	BindCol(stOutPos.uiMapGroupID);
//	BindCol(stOutPos.uiLayer);
//	BindCol(stOutPos.iPosX);
//	BindCol(stOutPos.iPosY);
//	BindCol(stOutPos.uiDir);
//	return true; 
//}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.20 hoony
// Note		: PC의 스타일 정보 저장
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_SetPCStyle(CHARID CharID, PCSTATUS_STYLE* pStyle)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(CharID);
	if(pStyle)
	{
		BindParam(pStyle->uiHair);
		BindParam(pStyle->uiFashion);
		BindParam(pStyle->uiPersonality);
		BindParam(pStyle->uiCondition);
	}

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_SetPCStyle(?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_SetPCStyle() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		if(pStyle)
		{
			sprintf(szError, "    CharID = %d, uiHair = %d, uiFashion = %d, uiPersonality = %d, uiCondition = %d\n", CharID, pStyle->uiHair, pStyle->uiFashion, pStyle->uiPersonality, pStyle->uiCondition);
			SC_ERROR(szError);
		}
		return false;
	}
	return bOK;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.20 hoony
// Note		: PC의 스타일 정보 로드
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::Ex_GetPCStyle(CHARID CharID, PCSTATUS_STYLE& stStyle)
{
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(CharID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_GetPCStyle(?)}"));
	if(!bok)
	{
		//// 임시 코드... (새로 추가된 테이블이라서 없으면 Insert 하도록 한다.)
		//PCSTATUS_STYLE Temp = {0, };
		//if(Ex_SetPCStyle(CharID, &Temp))
		//{
		//	bok = ExecuteDirect(TEXT("{call dbo.xp_GetPCStyle(?)}"));
		//	if(!bok)
				return false;
		//}
	}

	InitBindCol();
	BindCol(stStyle.uiHair);
	BindCol(stStyle.uiFashion);
	BindCol(stStyle.uiPersonality);
	BindCol(stStyle.uiCondition);

	if(Fetch())
	{
		CloseCursor(); 
		return true;
	}

	CloseCursor(); 
	return false;

	//return true; 
}


////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: 쿨타임 setting
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExSetCoolTime(CHARID iCharID, int iCoolTimeID, int iApplyCoolTime)
{
	bool bResult = true ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);
	BindParam(iCharID);
	BindParam(iCoolTimeID);
	BindParam(iApplyCoolTime);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_CoolTime_Set(?,?,?)}"));
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExSetCoolTime %d %d \n", 
			iError, iCharID, iCoolTimeID, iApplyCoolTime);
		SC_ERROR(szError);
		return false;

	}

	return bResult;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: mijin
// Note		: 쿨타임 가져온다
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExGetCoolTime(CHARID iCharID, COOLTIME_DATA& tCoolTime)
{
	InitBindParam();
	BindParam(iCharID);

	bool bResult = ExecuteDirect(TEXT("{call dbo.xp_CoolTime_Get(?)}"));
	if(!bResult) return false;

	InitBindCol();
	BindCol(tCoolTime.iCoolTimeID);
	BindCol(tCoolTime.iMaxCoolTime);
	BindCol(tCoolTime.iApplyCoolTime);

	return bResult;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: zjp
// Note		: 뗍혤녘膠圈玖斤口
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExGetPetDetail(ITEMNO& itemno, t_PetAttr_Info& info)
{
	bool bResult ;
	int iError = 0 ;

	// 임시 
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemno);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetDetail_Get(?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetDetail_Get() \n",
			iError,
			itemno);
		SC_ERROR(szError);
		return false;
	}

	char szPetName[LEN_NAME + 1];
	memset(szPetName, 0, sizeof(szPetName));
	InitBindCol();
	BindCol(info.uPetStatus);
	BindCol(info.uStayServerID);
	BindCol(szPetName, sizeof(szPetName));
	BindCol(info.lv);
	BindCol(info.hp);
	BindCol(info.sp);
	BindCol(info.exp);
	BindCol(info.ssp);

	bool bOK = Fetch();
	if (!bOK)
		return false;
	memcpy(info.szPetName, szPetName, LEN_NAME);
	return true;
}

bool CODBC4GameDB::ExRemovePetDetail(ITEMNO& itemno)
{
	bool bResult;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(itemno);

	bResult = ExecuteDirect(TEXT("{call dbo.xp_PetDetail_Remove(?)}")); 
	if(!bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "%I64d xp_PetDetail_Remove() \n",
			itemno);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExSetPetDetail(ITEMNO& itemno, t_PetAttr_Info& info)
{
	bool bResult;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(itemno);
	BindParam(info.uPetStatus);
	BindParam(info.uStayServerID);
	char szPetName[LEN_NAME + 1];
	memset(szPetName, 0, sizeof(szPetName));
	memcpy(szPetName, info.szPetName, LEN_NAME);
	BindParam(szPetName, strlen(szPetName));
	BindParam(info.lv);
	BindParam(info.hp);
	BindParam(info.sp);
	BindParam(info.exp);
	BindParam(info.ssp);

	bResult = ExecuteDirect(TEXT("{call dbo.xp_PetDetail_Set(?,?,?,?,?, ?,?,?,?)}")); 
	if(!bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "%I64d xp_PetDetail_Set() \n",
			itemno);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetItemGet(ITEMNO& itemno, t_Pet_Shop_Info& info)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemno);

	// xp_PetItem_Get
	// @ItemNo bigint
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetItem_Get(?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetItem_Get() \n",
			iError,
			itemno);
		SC_ERROR(szError);
		return false;
	}

	InitBindCol();
	BindCol(info.viewItem.stItem.iItemNo		);
	BindCol(info.viewItem.stFM_Item.uiPrice		);
	BindCol(info.uSelledFlag					);
	BindCol(info.viewItem.stFM_Item.bySlot		);

	return bResult;
}

bool CODBC4GameDB::ExPetOpenShop(ITEMNO& itemno, UINT32 sServerID, FM_VIEWITEM items[MAX_SLOT])
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemno);
	BindParam(sServerID);

	for (int n = 0; n < MAX_SLOT; ++n)
	{
		BindParam(items[n].stItem.iItemNo);
		BindParam(items[n].stFM_Item.bySlot);
		BindParam(items[n].stFM_Item.uiPrice);
	}

	// xp_PetOpenShop
	// @ItemNo			bigint,
	// @uStayServerID	smallint = 0,

	// {
	//		@ItemNo_1		bigint,
	//		@Slot_1			tinyint,
	//		@Price_1		int,
	// } * 16
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetOpenShop(?,?, ?,?,?,?,?,?,?,?,?,?,?,?, ?,?,?,?,?,?,?,?,?,?,?,?, ?,?,?,?,?,?,?,?,?,?,?,?, ?,?,?,?,?,?,?,?,?,?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetOpenShop() \n",
			iError,
			itemno);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetShopBuyItem(ITEMNO& itemno, UINT8 uSlotIndex, USERID userID, CHARID charID, __int64  money, CONTAINER_SLOT& slot, DBPCItem& dbPcItem)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	DBSlotInfo			dbSlot;
	dbSlot.ContainerType			= (UINT8)slot.ContainerType;
	dbSlot.SlotIndex				= (UINT8)slot.SlotIndex;

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemno);
	BindParam(uSlotIndex);
	BindParam(userID);
	BindParam(charID);
	BindParam(dbSlot.ContainerType);
	BindParam(dbSlot.SlotIndex);
	BindParam(money);

	// xp_PetShopBuyItem
	// @ItemNo			bigint,
	// @Slot			tinyint,
	// @UID				int,
	// @CharID			int,
	// @ContainerType	tinyint,
	// @ContainerSlot	tinyint,
	// @money			bigint

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetShopBuyItem(?,?,?,?,?, ?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetShopBuyItem() \n",
			iError,
			itemno);
		SC_ERROR(szError);
		return false;
	}

	InitBindCol();
	BindCol(dbPcItem.ItemData.iItemNo			);
	BindCol(dbPcItem.ContainerInfo.ContainerType	);
	BindCol(dbPcItem.ContainerInfo.SlotIndex		);
	BindCol(dbPcItem.ItemData.iItemID			);
	BindCol(dbPcItem.ItemData.iStackCount		);
	BindCol(dbPcItem.ItemData.iRare				);

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		BindCol(dbPcItem.ItemData.Opt[i].iID		);
		BindCol(dbPcItem.ItemData.Opt[i].iValue	);
	}

	BindCol(dbPcItem.ItemData.iOptPoint			);
	BindCol(dbPcItem.ItemData.iBackPrice			);
	BindCol(dbPcItem.ItemData.IsCash				);
	BindCol(dbPcItem.ItemData.iTimeType			);
	BindCol(dbPcItem.ItemData.iLifeTime			);
	BindCol(dbPcItem.ItemData.StartTime			);
	BindCol(dbPcItem.ItemData.iItemExp			);
	BindCol(dbPcItem.ItemData.iItemSP			);

	bool bOK = Fetch();
	if (!bOK)
		return false;
	return true;
}

bool CODBC4GameDB::ExPetCloseShop(ITEMNO& itemno)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemno);

	// xp_PetCloseShop
	// @ItemNo			bigint

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetCloseShop(?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetCloseShop() \n",
			iError,
			itemno);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetSettleShop(ITEMNO& itemno, USERID userID, CHARID charID, __int64 nMoney, t_Pet_Shop_Info_To_House info[MAX_SLOT], DBPCItem& tPCItem)
{
	bool bResult;
	int iError = 0 ;
	DBSlotInfo		dbSlot[MAX_SLOT];
	ClearMoreResults(); 


	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemno);
	BindParam(userID);
	BindParam(charID);
	BindParam(nMoney);

	for (int n = 0; n < MAX_SLOT; ++n)
	{
		BindParam(info[n].itemNo);
		dbSlot[n].ContainerType		= info[n].slot.ContainerType;
		dbSlot[n].SlotIndex			= info[n].slot.SlotIndex;
		BindParam(dbSlot[n].ContainerType);
		BindParam(dbSlot[n].SlotIndex);		
	}

	// xp_PetSettleShop
	// @ItemNo			bigint,
	// @UID				int,
	// @CharID			int,
	// @money			bigint,
	// {
	//		@SellItemNo_1		bigint,
	//		@ContainerType_1	tinyint,
	//		@ContainerSlot_1	tinyint,
	// } * 16

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetSettleShop(?,?,?,?, ?,?,?,?,?,?,?,?,?,?,?,?, ?,?,?,?,?,?,?,?,?,?,?,?, ?,?,?,?,?,?,?,?,?,?,?,?, ?,?,?,?,?,?,?,?,?,?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetSettleShop() \n",
			iError,
			itemno);
		SC_ERROR(szError);
		return false;
	}

	InitBindCol();
	BindCol(tPCItem.ItemData.iItemNo			);
	BindCol(tPCItem.ContainerInfo.ContainerType	);
	BindCol(tPCItem.ContainerInfo.SlotIndex		);
	BindCol(tPCItem.ItemData.iItemID			);
	BindCol(tPCItem.ItemData.iStackCount		);
	BindCol(tPCItem.ItemData.iRare				);

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		BindCol(tPCItem.ItemData.Opt[i].iID		);
		BindCol(tPCItem.ItemData.Opt[i].iValue	);
	}

	BindCol(tPCItem.ItemData.iOptPoint			);
	BindCol(tPCItem.ItemData.iBackPrice			);
	BindCol(tPCItem.ItemData.IsCash				);
	BindCol(tPCItem.ItemData.iTimeType			);
	BindCol(tPCItem.ItemData.iLifeTime			);
	BindCol(tPCItem.ItemData.StartTime			);
	BindCol(tPCItem.ItemData.iItemExp			);
	BindCol(tPCItem.ItemData.iItemSP			);

	return bResult;
}

bool CODBC4GameDB::ExPetGetItemDetail(ITEMNO& itemno, t_Pet_Shop_Info InfoToHouse[MAX_SLOT], DBPCItem& tPCItem)
{
	bool bResult;
	int iError = 0 ;
	ITEMNO	iZero	= 0;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemno);

	for (int n = 0; n < MAX_SLOT; ++n)
	{
		if (InfoToHouse[n].uSelledFlag != 0)
		{
			BindParam(iZero);
			continue;
		}
		BindParam(InfoToHouse[n].viewItem.stItem.iItemNo);
	}

	// xp_PetGetItemDetail
	// @ItemNo				bigint,
	// @SellItemNo_1		bigint,
	// @SellItemNo_2		bigint,
	// @SellItemNo_3		bigint,
	// @SellItemNo_4		bigint,
	// @SellItemNo_5		bigint,
	// @SellItemNo_6		bigint,
	// @SellItemNo_7		bigint,
	// @SellItemNo_8		bigint,
	// @SellItemNo_9		bigint,
	// @SellItemNo_10		bigint,
	// @SellItemNo_11		bigint,
	// @SellItemNo_12		bigint,
	// @SellItemNo_13		bigint,
	// @SellItemNo_14		bigint,
	// @SellItemNo_15		bigint,
	// @SellItemNo_16		bigint

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetGetItemDetail(?, ?,?,?,?, ?,?,?,?, ?,?,?,?, ?,?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetGetItemDetail() \n",
			iError,
			itemno);
		SC_ERROR(szError);
		return false;
	}

	InitBindCol();
	BindCol(tPCItem.ItemData.iItemNo			);
	BindCol(tPCItem.ContainerInfo.ContainerType	);
	BindCol(tPCItem.ContainerInfo.SlotIndex		);
	BindCol(tPCItem.ItemData.iItemID			);
	BindCol(tPCItem.ItemData.iStackCount		);
	BindCol(tPCItem.ItemData.iRare				);

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		BindCol(tPCItem.ItemData.Opt[i].iID		);
		BindCol(tPCItem.ItemData.Opt[i].iValue	);
	}

	BindCol(tPCItem.ItemData.iOptPoint			);
	BindCol(tPCItem.ItemData.iBackPrice			);
	BindCol(tPCItem.ItemData.IsCash				);
	BindCol(tPCItem.ItemData.iTimeType			);
	BindCol(tPCItem.ItemData.iLifeTime			);
	BindCol(tPCItem.ItemData.StartTime			);
	BindCol(tPCItem.ItemData.iItemExp			);
	BindCol(tPCItem.ItemData.iItemSP			);

	return bResult;
}

bool CODBC4GameDB::ExPetLoadSkill(ITEMNO& itemNo, t_Pet_Skill& skill)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);

	// xp_Pet_Load_Skill
	// @ItemNo			bigint

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Pet_Load_Skill(?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_Pet_Load_Skill() \n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	InitBindCol();
	BindCol(skill.nSkillID			);
	BindCol(skill.nSkillLevel		);	

	return bResult;
}
bool CODBC4GameDB::ExPetLearnSkill(ITEMNO& itemNo, int nSkillID, int nSkillLevel)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(nSkillID);
	BindParam(nSkillLevel);

	//	[xp_Pet_Learn_Skill]
	//	@itemNo bigint,
	//	@SkillID int,
	//	@SkillLevel int

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Pet_Learn_Skill(?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_Pet_Learn_Skill() \n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}
bool CODBC4GameDB::ExPetDiscardSkill(ITEMNO& itemNo, int nSkillID, int nSkillLevel)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(nSkillID);
	BindParam(nSkillLevel);

	//	[xp_Pet_Discard_Skill]
	//	@itemNo bigint,
	//	@SkillID int,
	//	@SkillLevel int

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Pet_Discard_Skill(?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_Pet_Discard_Skill() \n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetUseSSP(ITEMNO& itemNo, int sspUse, int& sspNow)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(sspUse);
	BindParam(sspNow								, SQL_PARAM_OUTPUT);

	// [dbo].[xp_PetUseSSP]
	// @itemNo bigint,
	// @ssp	int,
	// @sspnow int OUTPUT

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetUseSSP(?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetUseSSP() \n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetAddAddSSP(ITEMNO& itemNo, int addssp)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(addssp);

	// [dbo].[xp_PetAddAddSSP]
	// @itemNo bigint,
	// @addssp	int

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetAddAddSSP(?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetAddAddSSP() \n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetCombineSSP(ITEMNO& itemNo, int& sspNow)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(sspNow								, SQL_PARAM_OUTPUT);

	// [dbo].[xp_PetCombineSSP]
	// @itemNo bigint,
	// @ssp	int OUTPUT

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_PetCombineSSP(?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_PetCombineSSP() \n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetChangeName(ITEMNO& itemNo, char szPetName[LEN_NAME + 1])
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(szPetName, strlen(szPetName));

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Pet_Set_Name(?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_Pet_Set_Name() \n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetSetLevelExp(ITEMNO& itemNo, int nLevel, int nExp)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(nLevel);
	BindParam(nExp);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Pet_Set_Level(?,?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d ExPetSetLevelExp() %d,%d \n",
			iError,
			itemNo, nLevel, nExp);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetSetSp(ITEMNO&itemNo, int nSp)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);
	BindParam(nSp);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Pet_Set_Sp(?,?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_Pet_Set_Sp() %d \n",
			iError,
			itemNo, nSp);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExPetDelAll(ITEMNO& itemNo)
{
	bool bResult;
	int iError = 0 ;
	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(itemNo);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Pet_Del_All(?)}")); 
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %I64d xp_Pet_Del_All()\n",
			iError,
			itemNo);
		SC_ERROR(szError);
		return false;
	}

	return bResult;
}

bool CODBC4GameDB::ExGetMarriageInfo(CHARID uiCharID, DBMARRIAGE& stDBMarriage)
{
	int iError = 0 ;

	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(uiCharID);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_GetMarriageInfo(?)}"));
	if(!bOK || iError) return false;

	InitBindCol();
	BindCol(stDBMarriage.uiMarriageID);
	BindCol(stDBMarriage.uiState);
	BindCol(stDBMarriage.uiCharID1);
	BindCol(stDBMarriage.uiCharID2);
	BindCol(stDBMarriage.uiCertificateCode);
	BindCol(stDBMarriage.tMarriageTime);
	BindCol(stDBMarriage.uiWeddingState);
	BindCol(stDBMarriage.tWeddingTime);
	BindCol(stDBMarriage.szName1, LEN_NAME+1);
	BindCol(stDBMarriage.byClass1);
	BindCol(stDBMarriage.wLevel1);
	BindCol(stDBMarriage.szName2, LEN_NAME+1);
	BindCol(stDBMarriage.byClass2);
	BindCol(stDBMarriage.wLevel2);

	bOK = Fetch();
	if(bOK)
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true; // 결과가 없을수도 있어서 true를 반환합니다.
}

bool CODBC4GameDB::ExGetDivorceInfo(CHARID uiCharID, DBDIVORCEINFO& stDBDivorceInfo)
{
	int iError = 0 ;

	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(uiCharID);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_GetDivorceInfo(?)}"));
	if(!bOK || iError) return false;

	InitBindCol();
	BindCol(stDBDivorceInfo.uiDivorceID);
	BindCol(stDBDivorceInfo.uiCharID);
	BindCol(stDBDivorceInfo.uiCharID2);
	BindCol(stDBDivorceInfo.uiCertificateCode);
	BindCol(stDBDivorceInfo.tDivorceTime);
	BindCol(stDBDivorceInfo.szName, LEN_NAME+1);
	BindCol(stDBDivorceInfo.szName2, LEN_NAME+1);

	return true;
}

bool CODBC4GameDB::ExCouple(DBMARRIAGE& stDBMarriage)
{
	int iError = 0 ;

	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(stDBMarriage.uiMarriageID				, SQL_PARAM_OUTPUT);
	BindParam(stDBMarriage.uiState);
	BindParam(stDBMarriage.uiCharID1);
	BindParam(stDBMarriage.uiCharID2);
	BindParam(stDBMarriage.uiCertificateCode);
	BindParam(stDBMarriage.tMarriageTime			, SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_Couple(?,?,?,?,?,?)}"));
	if(!bOK || iError) return false;

	return true;
}

bool CODBC4GameDB::ExDivorce(DBDIVORCE& stDBDivorce)
{
	int iError = 0 ;

	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(stDBDivorce.uiMarriageID);
	BindParam(stDBDivorce.uiCharID1);
	BindParam(stDBDivorce.uiCharID2);
	BindParam(stDBDivorce.uiType);
	BindParam(stDBDivorce.uiDivorceID				, SQL_PARAM_OUTPUT);
	BindParam(stDBDivorce.tDivorceIDTime			, SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_Divorce(?,?,?,?,?,?)}"));
	if(!bOK || iError) return false;

	return true;
}

bool CODBC4GameDB::ExDeleteDivorce(UINT32 uiDivorceID, UINT32 uiCharID)
{
	int iError = 0 ;

	ClearMoreResults(); 

	InitBindParam();
	BindParam(iError								, SQL_PARAM_OUTPUT);
	BindParam(uiDivorceID);
	BindParam(uiCharID);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_DeleteDivorceInfo(?,?)}"));
	if(!bOK || iError) return false;

	return true;
}

///
// WEDDING
bool CODBC4GameDB::ExGetPCWedding(UINT32 iWeddingID, DBDataPCWedding& stDBInfo)
{
	bool bResult ;
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_GetPCWedding(?)}"));
	if(!bResult) return false;

	InitBindCol();
	BindCol(stDBInfo.iWeddingID);
	BindCol(stDBInfo.uiCharID1);
	BindCol(stDBInfo.uiCharID2);
	BindCol(stDBInfo.szName1, LEN_NAME+1);
	BindCol(stDBInfo.szName2, LEN_NAME+1);
	BindCol(stDBInfo.uiLv);
	BindCol(stDBInfo.uiLP1);
	BindCol(stDBInfo.uiLP2);
	BindCol(stDBInfo.uiLPM);
	BindCol(stDBInfo.iDay);
	BindCol(stDBInfo.uiStatus);
	BindCol(stDBInfo.iLPMUpdateDay);
	BindCol(stDBInfo.uiChat);
	//BindCol(stDBInfo.uiPartingNum);
	//BindCol(stDBInfo.tmPartingTime);

	bool bOK = Fetch();
	if(bOK)
	{
	}
	ClearMoreResults(); 
	return true;
}


bool CODBC4GameDB::Ex_Wedding_Create(UINT64& iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, UINT64 iActEly, UINT8 iActElyFlag, DBPCItem* pActDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID, SQL_PARAM_INPUT_OUTPUT);
	BindParam(ActCharID);
	BindParam(RcvCharID);

	BindParamVarChar(ActCharName, LEN_NAME+1);
	BindParamVarChar(RcvCharName, LEN_NAME+1);

	BindParam(iActEly);
	BindParam(iActElyFlag);

	BindParam(pActDBPCDelItem[0].ItemData.iItemNo);
	BindParam(pActDBPCDelItem[0].ItemData.iStackCount);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_Create(?,?,?,?,?,?,?,?,?)}"));

	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wedding_Create() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    ActCharID = %d, RcvCharID = %d\n", ActCharID, RcvCharID);
		SC_ERROR(szError);
		
		sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pActDBPCDelItem[0].ItemData.iItemNo, pActDBPCDelItem[0].ItemData.iStackCount);
		SC_ERROR(szError);

		sprintf(szError, "    iActEly = %I64d\n", iActEly);
		SC_ERROR(szError);

		return false;
	}
	return bOK;
}


bool CODBC4GameDB::Ex_Wedding_StatUpdate(UINT64& iWeddingID, CHARID ActCharID, UINT8 iStat, UINT64 iActEly, UINT8 iActElyFlag, DBPCItem* pActDBPCDelItem)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID);
	BindParam(ActCharID);
	BindParam(iStat);

	BindParam(iActEly);
	BindParam(iActElyFlag);

	BindParam(pActDBPCDelItem[0].ItemData.iItemNo);
	BindParam(pActDBPCDelItem[0].ItemData.iStackCount);


	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_StatUpdate(?,?,?,?,?,?,?)}"));

	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wedding_StatUpdate() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    ActCharID = %d\n", ActCharID);
		SC_ERROR(szError);
		
		sprintf(szError, "    iItemNo = %I64d, iStackCount = %d\n", pActDBPCDelItem[0].ItemData.iItemNo, pActDBPCDelItem[0].ItemData.iStackCount);
		SC_ERROR(szError);

		sprintf(szError, "    iActEly = %I64d\n", iActEly);
		SC_ERROR(szError);

		return false;
	}
	return bOK;
}


bool CODBC4GameDB::Ex_Wedding_LevelUpDown(UINT64 iWeddingID, UINT8 iLv)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID);
	BindParam(iLv);


	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_LevelUpDown(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wedding_LevelUpDown() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iWeddingID = %64d, iLv = %d\n", iWeddingID, iLv);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::Ex_Wedding_UpdateLP(UINT64 iWeddingID, CHARID CharID, int iLP)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID);
	BindParam(CharID);
	BindParam(iLP);


	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_UpdateLP(?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wedding_LP() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iWeddingID = %64d, iLP = %d\n", iWeddingID, iLP);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}


bool CODBC4GameDB::Ex_Wedding_Parting(UINT64 iWeddingID, TIMESTAMP_STRUCT& partingTime, CHARID ActCharID, CHARID PartCharID, UINT64 iActEly, UINT8 iActElyFlag, UINT8 oldStatus)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID);
	BindParam(partingTime, SQL_PARAM_OUTPUT);
	BindParam(ActCharID);
	BindParam(PartCharID);
	BindParam(iActEly);
	BindParam(iActElyFlag);
	BindParam(oldStatus);


	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_Parting(?,?,?,?,?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wedding_Parting() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iWeddingID = %64d, ActCharID = %d, PartCharID = %d, iActEly = %64d\n", iWeddingID, ActCharID, PartCharID, iActEly);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}


bool CODBC4GameDB::Ex_Wedding_UpdateLPM(UINT64 iWeddingID, int iLPM, UINT8 iLPMUpdateTime)
{
	bool bOK = false;
	int iError = 0;
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID);
	BindParam(iLPM);
	BindParam(iLPMUpdateTime);


	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_UpdateLPM(?,?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "Ex_Wedding_UpdateLPM() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iWeddingID = %64d, iLPM = %d, iLPMUpdateTime = %d\n", iWeddingID, iLPM, iLPMUpdateTime);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}

bool CODBC4GameDB::Ex_Wedding_UpdateChat(UINT64 iWeddingID)
{
	bool bOK = false;
	int iError = 0;
	UINT8 iChat = 1; // 외치기상태일때만 보내기때문에 
	InitBindParam();

	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iWeddingID);
	BindParam(iChat);


	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_Wedding_UpdateChat(?,?)}"));
	if(0 != iError || !bOK)
	{
		char szError[512] = {0,};
		sprintf(szError, "xp_Wedding_UpdateChat() -- if(0 != iError || !bOK)\n");
		SC_ERROR(szError);
		sprintf(szError, "    iError = %d\n", iError);
		SC_ERROR(szError);
		sprintf(szError, "    iWeddingID = %64d\n", iWeddingID);
		SC_ERROR(szError);
		return false;
	}
	return bOK;
}
