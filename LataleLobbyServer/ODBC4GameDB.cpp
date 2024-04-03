#include "StdAfx.h"

#include "ODBC4GameDB.h"
#include "SPGameObjectDef.h"
#include "../LataleGameLogic/ItemStruct.h"
#include "../LataleGameLogic/CreateAvatarInfoManager.h"


#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))

CODBC4GameDB::CODBC4GameDB(void)
{
}

CODBC4GameDB::~CODBC4GameDB(void)
{
}

// 특정 유저의 캐릭터 정보(기본 Figure 포함) 얻기. 로긴 과정중 캐릭터 관리시 보여지는 캐릭터 정보 질의
bool CODBC4GameDB::GetCharList(USERID iUserID, UINT8& byCharCnt, CHARACTER_INFO2 arrCharInfo[], UINT8 arrNewbi[], TIMESTAMP_STRUCT& CurrTime)
{
	int iRowCnt = 0;
	DBDataPC stDBDataPC = {0,};

	InitBindParam();
	BindParam(iRowCnt,SQL_PARAM_OUTPUT);
	BindParam(iUserID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_getPCs2(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(stDBDataPC.szName,LEN_NAME+1);
	BindCol(stDBDataPC.uiCharID);
	BindCol(stDBDataPC.Sex);
	BindCol(stDBDataPC.uiLv);
	BindCol(stDBDataPC.iHP); 
	BindCol(stDBDataPC.iSP);
	BindCol(stDBDataPC.iExp);
	BindCol(stDBDataPC.uiMoney);
	BindCol(stDBDataPC.uiClass);
	BindCol(stDBDataPC.uiStageID);
	BindCol(stDBDataPC.uiMapGroupID);
	BindCol(stDBDataPC.iRevivalMap);
	BindCol(stDBDataPC.iTownMap);
	BindCol(stDBDataPC.uiLayer);
	BindCol(stDBDataPC.iX);
	BindCol(stDBDataPC.iY);
	BindCol(stDBDataPC.uiDir);
	BindCol(stDBDataPC.iSkillFreePoint);
	BindCol(stDBDataPC.iSkillExtendPoint);
	BindCol(stDBDataPC.iGameOptions);
	BindCol(stDBDataPC.uiPermission);
	BindCol(stDBDataPC.iFame);
	// 추가
	BindCol(stDBDataPC.Stat[STAT_LUK]);
	BindCol(stDBDataPC.Stat[STAT_ATK]);
	BindCol(stDBDataPC.Stat[STAT_DEF]);
	BindCol(stDBDataPC.Stat[STAT_ELE]);
	BindCol(stDBDataPC.iTitleID);
	BindCol(CurrTime);

	__try 
	{
		byCharCnt = 0;
		while(Fetch())
		{
			if(MAX_CHAR_NUM <= byCharCnt)
			{
				ClearMoreResults(true);
				break;
			}

			arrCharInfo[byCharCnt].uiUserID = iUserID;
			arrCharInfo[byCharCnt].BaseInfo.uiGlobalID = GetGlobalID(CLASS_ID_AVATAR,stDBDataPC.uiCharID);
			arrCharInfo[byCharCnt].uiClassType = (UINT8)stDBDataPC.uiClass;
			arrCharInfo[byCharCnt].BaseInfo.uiLevel= (UINT16)stDBDataPC.uiLv;
			arrCharInfo[byCharCnt].uiMoney = stDBDataPC.uiMoney;
			arrCharInfo[byCharCnt].uiTitleID = stDBDataPC.iTitleID;
			_tcsncpy(arrCharInfo[byCharCnt].BaseInfo.szName,stDBDataPC.szName,LEN_NAME);
			arrCharInfo[byCharCnt].uiSex = (UINT8)stDBDataPC.Sex;
			
			// 2006.05.11 dhpark 최초접속인지 여부를 경험치와 포지션정보의 변경여부로 판단합니다. 인트로동영상을 보여줄때 사용합니다.
			DBDataPC stCharInfo = {0,};
			GetCreateAvatarInfoManager()->GetCharInfo((CLASS_TYPE)stDBDataPC.uiClass, (int)stDBDataPC.Sex, &stCharInfo);
			if(0 == stDBDataPC.iExp && stCharInfo.iX == stDBDataPC.iX && stCharInfo.iY == stDBDataPC.iY)
			{
				arrNewbi[byCharCnt] = 1;
			}
			else
			{
				arrNewbi[byCharCnt] = 0;
			}

			++byCharCnt;
		}
	} 
	__finally 
	{ 
		CloseCursor(); 
	}

	return true;
}

// 특정 캐릭터 삭제
bool CODBC4GameDB::DeleteChar(WORLD_ID worldID,USERID userID,CHARID charID,RESULTCODE& resultCode, UINT8& iCurDelCount)
{
	int nReturn = -1;
	int rc = 0;
	UINT8 iMaxDelCount = MAX_CHAR_DEL;
	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParam(rc,SQL_PARAM_OUTPUT);
	BindParam(worldID);
	BindParam(userID);
	BindParam(charID);
	BindParam(iMaxDelCount);
	BindParam(iCurDelCount, SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_DeleteChar(?,?,?,?,?,?)}"));
	if(!bOK) return false;

	if(rc == 0)
		resultCode = LT_NO_ERROR;				// 삭제 성공
	else if(rc == 8)
	{
		resultCode = LT_ERROR_PERMISSION;		// 퍼미션 없음
	}
	else
		resultCode = LT_ERROR_FAILED;			// 실패

	return true;
}

// 캐릭터 추가
// 2005. 10  31 New Version 손정이
bool CODBC4GameDB::CreateChar(WORLD_ID worldID, USERID& UserID, RESULTCODE& resultCode, DBDataPC* pDBDataPC)
{

	int nReturn = 0;
	//short iLuck;
	bool bOK = false;

	InitBindParam();
	BindParam(nReturn, SQL_PARAM_OUTPUT); 
	BindParam(worldID);
	BindParam(UserID);
	BindParam(pDBDataPC->uiCharID,SQL_PARAM_INPUT_OUTPUT);
	BindParamVarChar((char*)pDBDataPC->szName,_tcslen(pDBDataPC->szName));
	BindParam((INT8 &)pDBDataPC->Sex);
	BindParam(pDBDataPC->uiClass);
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
	BindParam(pDBDataPC->iFame);
	BindParam(pDBDataPC->iSkillFreePoint);
	BindParam(pDBDataPC->iSkillExtendPoint);
	BindParam(pDBDataPC->iGameOptions);
	BindParam(pDBDataPC->Stat[STAT_LUK]);
	BindParam(pDBDataPC->Stat[STAT_ATK]);
	BindParam(pDBDataPC->Stat[STAT_DEF]);
	BindParam(pDBDataPC->Stat[STAT_ELE]);

	bOK = ExecuteDirect(TEXT("{? = call dbo.xp_addPC(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
	if(!bOK) 
	{
		resultCode = LT_ERROR_FAILED;
		return false;
	}

	if(nReturn != 0)
	{
		resultCode = (RESULTCODE)nReturn;
		return false;
	}


	return bOK;
}
bool CODBC4GameDB::ExAddPCItem2(USERID iUserID, CHARID iCharID, DBPCItem &tItemData)
{
	bool bResult ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iUserID);
	BindParam(iCharID);
	BindParam(tItemData.ItemData.iItemNo);
	BindParam((INT8 &)tItemData.ContainerInfo.ContainerType);
	BindParam((INT8 &)tItemData.ContainerInfo.SlotIndex);
	BindParam(tItemData.ItemData.iItemID);
	BindParam(tItemData.ItemData.iStackCount);
	BindParam(tItemData.ItemData.iRare);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_AddPC_Item(?,?,?,?,?,?,?,?)}"));

	if(!bResult) return false;

	return true;
}

bool CODBC4GameDB::GetCharFigureInfo2(const CHARID uiCharID, DBPCItem &tDBPCItem)
{
	// 2006.11.02 dhpark 유효기간만료아이템에 대한 처리를 위해서 더 많은 정보를 읽어옵니다.
	InitBindParam();
	BindParam((CHARID)uiCharID);	        

	bool bok = ExecuteDirect(TEXT("{ call dbo.xp_Item_GetOnlyFigure2(?)}"));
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

////////////////////////////////////////////////////////////////////////////////
// Update	: 2005.08.30 dhpark
// Note		: 퀵슬롯에 이모티콘 퀵슬롯추가에 따른 DB확장
//			: 탭의 수만큼 레코드를 인서트 또는 업데이트하는 SP를 호출합니다.
//			: 탭은 데이터베이스의 최적필드수를 고려하여 12개의 데이터(24개 필드) + 기본데이터(2개 필드)를 1개의 탭으로 설정함
////////////////////////////////////////////////////////////////////////////////
bool CODBC4GameDB::ExSetPCQuickSlot(CHARID uiCharID, QUICK_SLOT tQuickSlot[])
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
		}

		bResult = ExecuteDirect(TEXT("{? = call dbo.sp_SetPCQuickSlot(?,?,	?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"));
		if(!bResult) return false;
	}

	return  true;
}

bool CODBC4GameDB::ExSetPCSkill(CHARID iCharID, CHAR_SKILL &tSkill, short iBaseLv, UINT8 iInitSave, short iSkillPoint)
{
	bool bResult ;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(iCharID);
	BindParam(tSkill.iSkillID);
	BindParam(tSkill.iSkillLv);
	BindParam(tSkill.iSkillNo);
	BindParam(iBaseLv);
	BindParam(iInitSave);
	BindParam(iSkillPoint);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_SetPCSkill(?,?,?,?,?,?,?)}")); // 실서버 빠진 부분
	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d ExSetPCSkill %d %d,%d,%d", 
			iError, iCharID, tSkill.iSkillID, tSkill.iSkillLv, tSkill.iSkillNo,  iSkillPoint);
		SC_ERROR(szError);
		return false;

	}

	return bResult;
}

bool CODBC4GameDB::CheckHaveCashItem(CHARID uiCharID, UINT8 byContainerType, UINT8& rHaveCashItem)
{
	rHaveCashItem = 0;
	int rowCount= 0;
	InitBindParam();
	BindParam(rowCount,SQL_PARAM_OUTPUT);
	BindParam(uiCharID);
	BindParam(byContainerType);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_CheckHaveCashItem(?,?)}"));
	if(!bok) return false;

	InitBindCol();

	BindCol(rHaveCashItem);

	bool bOK = Fetch();
	if(bOK && rowCount > 0)
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return false;
}

bool CODBC4GameDB::GetGuildGrade(CHARID uiCharID, UINT8& rGuildGrade)
{
	rGuildGrade = 0;
	int rowCount= 0;
	InitBindParam();
	BindParam(rowCount,SQL_PARAM_OUTPUT);
	BindParam(uiCharID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_GetGuildGrade(?)}"));
	if(!bok) return false;

	InitBindCol();

	BindCol(rGuildGrade);

	Fetch();

	ClearMoreResults(); 
	return true;
}

bool CODBC4GameDB::CheckWeddingStatus(CHARID uiCharID, UINT64& rWeddingID )
{
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);
	BindParam(uiCharID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_CheckWeddingStatus(?)}"));
	if(!bok) return false;

	InitBindCol();

	BindCol(rWeddingID);

	Fetch();

	ClearMoreResults(); 
	return true;
}