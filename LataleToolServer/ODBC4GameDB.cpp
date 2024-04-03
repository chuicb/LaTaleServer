#include "StdAfx.h"

#include "ODBC4GameDB.h"
#include "SPGameObjectDef.h"
#include "../LataleGameLogic/ItemStruct.h"


#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))

CODBC4GameDB::CODBC4GameDB(void)
{
}

CODBC4GameDB::~CODBC4GameDB(void)
{
}

bool CODBC4GameDB::GetUserIDByCharName(char* pszCharName, UINT32& rUserID)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(pszCharName, (int)strlen(pszCharName));

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetUserIDByCharName(?)}"))) return false;

	InitBindCol();
	BindCol(rUserID);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4GameDB::GetPCList(UINT32 uiUserID, GM_PC* pGM_PC)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(uiUserID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetPCList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_PC->m_uID);
	BindCol(pGM_PC->m_charID);
	BindCol(pGM_PC->m_charName, 21);
	BindCol(pGM_PC->m_sex);
	BindCol(pGM_PC->m_lv);
	BindCol(pGM_PC->m_revivalMap);
	BindCol(pGM_PC->m_townMap);
	BindCol(pGM_PC->m_curStage);
	BindCol(pGM_PC->m_curMapGroup);
	BindCol(pGM_PC->m_layer);
	BindCol(pGM_PC->m_x);
	BindCol(pGM_PC->m_y);
	BindCol(pGM_PC->m_dir);
	BindCol(pGM_PC->m_speed);
	BindCol(pGM_PC->m_statLuk);
	BindCol(pGM_PC->m_statAtk);
	BindCol(pGM_PC->m_statDef);
	BindCol(pGM_PC->m_statEle);
	BindCol(pGM_PC->m_hp);
	BindCol(pGM_PC->m_sp);
	BindCol(pGM_PC->m_exp);
	BindCol(pGM_PC->m_money);
	BindCol(pGM_PC->m_class);
	BindCol(pGM_PC->m_skillPoint);
	BindCol(pGM_PC->m_skillExtendPoint);
	BindCol(pGM_PC->m_Del);
	BindCol(pGM_PC->m_fame);
	BindCol(pGM_PC->m_createdTime);
	BindCol(pGM_PC->m_deletedTime);
	BindCol(pGM_PC->m_gameOptions);
	BindCol(pGM_PC->m_permission);
	BindCol(pGM_PC->m_TitleID);
	return true; 
}

bool CODBC4GameDB::UPDATE_PC_PERMISSION(int iCharID, UINT8 byPermission)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	BindParam(byPermission);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_PC_Permission(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_PC_CHARNAME(int iCharID, char* pszOldCharName, char* pszNewCharName)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iCharID);
	BindParam(pszOldCharName, (int)strlen(pszOldCharName));
	BindParam(pszNewCharName, (int)strlen(pszNewCharName));

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_PC_CharName(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

#ifdef __ADD_CHARDELCOUNT
bool CODBC4GameDB::GetStorage(UINT32 uiUserID, INT64& rStorageMoney, UINT8& rExpandSlot, UINT8& rCharDelCount)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(uiUserID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetStorage2(?)}"))) return false;

	InitBindCol();
	BindCol(rStorageMoney);
	BindCol(rExpandSlot);
	BindCol(rCharDelCount);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}
#else
bool CODBC4GameDB::GetStorage(UINT32 uiUserID, INT64& rStorageMoney, UINT8& rExpandSlot)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(uiUserID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetStorage(?)}"))) return false;

	InitBindCol();
	BindCol(rStorageMoney);
	BindCol(rExpandSlot);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}
#endif

bool CODBC4GameDB::GetExpandSlot(int iCharID, UINT8* pExpandSlot)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetExpandSlot(?)}"))) return false;

	InitBindCol();
	BindCol(pExpandSlot[0]);
	BindCol(pExpandSlot[1]);
	BindCol(pExpandSlot[2]);
	BindCol(pExpandSlot[3]);
	BindCol(pExpandSlot[4]);
	BindCol(pExpandSlot[5]);
	BindCol(pExpandSlot[6]);
	BindCol(pExpandSlot[7]);
	BindCol(pExpandSlot[8]);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4GameDB::GetItemList(UINT32 uiUserID, int iCharID, UINT8 byContainerType, GM_ITEM* pGM_Item)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(uiUserID);
	BindParam(iCharID);
	BindParam(byContainerType);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetItemList(?,?,?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Item->m_ItemNo);
	BindCol(pGM_Item->m_UID);
	BindCol(pGM_Item->m_CharID);
	BindCol(pGM_Item->m_ContainerType);
	BindCol(pGM_Item->m_ContainerSlot);
	BindCol(pGM_Item->m_TypeID);
	BindCol(pGM_Item->m_Cnt);
	BindCol(pGM_Item->m_Rare);
	BindCol(pGM_Item->m_OptType1);
	BindCol(pGM_Item->m_OptVal1);
	BindCol(pGM_Item->m_OptType2);
	BindCol(pGM_Item->m_OptVal2);
	BindCol(pGM_Item->m_OptType3);
	BindCol(pGM_Item->m_OptVal3);
	BindCol(pGM_Item->m_OptType4);
	BindCol(pGM_Item->m_OptVal4);
	BindCol(pGM_Item->m_OptType5);
	BindCol(pGM_Item->m_OptVal5);
	BindCol(pGM_Item->m_OptPoint);
	BindCol(pGM_Item->m_BackPrice);
	BindCol(pGM_Item->m_IsCash);
	BindCol(pGM_Item->m_TimeType);
	BindCol(pGM_Item->m_StartTime);
	BindCol(pGM_Item->m_LifeTime);
	BindCol(pGM_Item->m_ItemExp);
	BindCol(pGM_Item->m_ItemSP);
	return true; 
}

bool CODBC4GameDB::UPDATE_PC(int iCharID, GM_PC* pGM_PC)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iCharID);
	BindParam(pGM_PC->m_lv);
	BindParam(pGM_PC->m_revivalMap);
	BindParam(pGM_PC->m_townMap);
	BindParam(pGM_PC->m_curStage);
	BindParam(pGM_PC->m_curMapGroup);
	BindParam(pGM_PC->m_x);
	BindParam(pGM_PC->m_y);
	BindParam(pGM_PC->m_statLuk);
	BindParam(pGM_PC->m_statAtk);
	BindParam(pGM_PC->m_statDef);
	BindParam(pGM_PC->m_statEle);
	BindParam(pGM_PC->m_hp);
	BindParam(pGM_PC->m_sp);
	BindParam(pGM_PC->m_exp);
	BindParam(pGM_PC->m_money);
	BindParam(pGM_PC->m_skillPoint);
	BindParam(pGM_PC->m_skillExtendPoint);
	BindParam(pGM_PC->m_fame);
	BindParam(pGM_PC->m_gameOptions);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_PC(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_STORAGE_MONEY(UINT32 uiUserID, INT64 iStorageMoney)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(uiUserID);
	BindParam(iStorageMoney);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Storage_Money(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_CHARDELCOUNT(UINT32 uiUserID, UINT8 byCharDelCount)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(uiUserID);
	BindParam(byCharDelCount);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_CharDelCount(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_STORAGE_EXPANDSLOT(UINT32 uiUserID, UINT8 byExpandSlot)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(uiUserID);
	BindParam(byExpandSlot);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Storage_ExpandSlot(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_EXPANDSLOT(int iCharID, UINT8 byContainerType, UINT8 byExpandSlot)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	BindParam(byExpandSlot);

	switch(byContainerType)
	{
	case INVENTORY_EQUIP:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot0(?,?)}"))) return false;
		break;
	case INVENTORY_CONSUME:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot1(?,?)}"))) return false;
		break;
	case INVENTORY_ETC:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot2(?,?)}"))) return false;
		break;
	case INVENTORY_EVENT:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot3(?,?)}"))) return false;
		break;
	case INVENTORY_PET:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot4(?,?)}"))) return false;
		break;
	case INVENTORY_HOUSING:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot5(?,?)}"))) return false;
		break;
	case FIGURE_EQUIP:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot6(?,?)}"))) return false;
		break;
	case FIGURE_FASHION:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot7(?,?)}"))) return false;
		break;
	case FIGURE_BASIC:
		if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_ExpandSlot8(?,?)}"))) return false;
		break;
	default:
		return false;
	}

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_ITEM(INT64 iItemNo, GM_ITEM* pGM_Item)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iItemNo);
	BindParam(pGM_Item->m_ContainerSlot);
	BindParam(pGM_Item->m_Cnt);
	BindParam(pGM_Item->m_Rare);
	BindParam(pGM_Item->m_OptType1);
	BindParam(pGM_Item->m_OptVal1);
	BindParam(pGM_Item->m_OptType2);
	BindParam(pGM_Item->m_OptVal2);
	BindParam(pGM_Item->m_OptType3);
	BindParam(pGM_Item->m_OptVal3);
	BindParam(pGM_Item->m_OptType4);
	BindParam(pGM_Item->m_OptVal4);
	BindParam(pGM_Item->m_OptType5);
	BindParam(pGM_Item->m_OptVal5);
	BindParam(pGM_Item->m_OptPoint);
	BindParam(pGM_Item->m_LifeTime);
	// datetime형의 범위 1753.01.01 ~ 9999.12.31
	if(1753 > pGM_Item->m_StartTime.year || 9999 < pGM_Item->m_StartTime.year)
	{
		SYSTEMTIME stTime;
		GetSystemTime(&stTime);
		pGM_Item->m_StartTime.year = stTime.wYear;
		pGM_Item->m_StartTime.month = stTime.wMonth;
		pGM_Item->m_StartTime.day = stTime.wDay;
		pGM_Item->m_StartTime.hour = stTime.wHour;
		pGM_Item->m_StartTime.minute = stTime.wMinute;
		pGM_Item->m_StartTime.second = stTime.wSecond;
	}
	BindParam(pGM_Item->m_StartTime);
	BindParam(pGM_Item->m_ItemExp);
	BindParam(pGM_Item->m_ItemSP);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Item(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::CREATE_ITEM(GM_ITEM* pGM_Item)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Item->m_ItemNo, SQL_PARAM_OUTPUT);
	BindParam(pGM_Item->m_UID);
	BindParam(pGM_Item->m_CharID);
	BindParam(pGM_Item->m_ContainerType);
	BindParam(pGM_Item->m_ContainerSlot);
	BindParam(pGM_Item->m_TypeID);
	BindParam(pGM_Item->m_Cnt);
	BindParam(pGM_Item->m_Rare);
	BindParam(pGM_Item->m_OptType1);
	BindParam(pGM_Item->m_OptVal1);
	BindParam(pGM_Item->m_OptType2);
	BindParam(pGM_Item->m_OptVal2);
	BindParam(pGM_Item->m_OptType3);
	BindParam(pGM_Item->m_OptVal3);
	BindParam(pGM_Item->m_OptType4);
	BindParam(pGM_Item->m_OptVal4);
	BindParam(pGM_Item->m_OptType5);
	BindParam(pGM_Item->m_OptVal5);
	BindParam(pGM_Item->m_OptPoint);
	BindParam(pGM_Item->m_BackPrice);
	BindParam(pGM_Item->m_IsCash);
	BindParam(pGM_Item->m_TimeType);
	BindParam(pGM_Item->m_LifeTime);
	// datetime형의 범위 1753.01.01 ~ 9999.12.31
	if(1753 > pGM_Item->m_StartTime.year || 9999 < pGM_Item->m_StartTime.year)
	{
		SYSTEMTIME stTime;
		GetSystemTime(&stTime);
		pGM_Item->m_StartTime.year = stTime.wYear;
		pGM_Item->m_StartTime.month = stTime.wMonth;
		pGM_Item->m_StartTime.day = stTime.wDay;
		pGM_Item->m_StartTime.hour = stTime.wHour;
		pGM_Item->m_StartTime.minute = stTime.wMinute;
		pGM_Item->m_StartTime.second = stTime.wSecond;
	}
	BindParam(pGM_Item->m_StartTime);
	BindParam(pGM_Item->m_ItemExp);
	BindParam(pGM_Item->m_ItemSP);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Create_Item(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::DELETE_ITEM(INT64 iItemNo)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iItemNo);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Item(?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_PC_DEL(int iCharID, int iWID, UINT8 byDel)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	BindParam(iWID);
	BindParam(byDel);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_PC_Del2(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetSkillList(int iCharID, GM_SKILL* pGM_Skill)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetSkillList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Skill->m_CharID);
	BindCol(pGM_Skill->m_SkillID);
	BindCol(pGM_Skill->m_SkillLv);
	BindCol(pGM_Skill->m_SkillNo);
	BindCol(pGM_Skill->m_BaseLv);
	BindCol(pGM_Skill->m_InitSave);
	return true; 
}

bool CODBC4GameDB::UPDATE_SKILL(GM_SKILL* pGM_Skill)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Skill->m_CharID);
	BindParam(pGM_Skill->m_SkillID);
	BindParam(pGM_Skill->m_SkillLv);
	BindParam(pGM_Skill->m_SkillNo);
	BindParam(pGM_Skill->m_BaseLv);
	BindParam(pGM_Skill->m_InitSave);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Skill(?,?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::CREATE_SKILL(GM_SKILL* pGM_Skill)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Skill->m_CharID);
	BindParam(pGM_Skill->m_SkillID);
	BindParam(pGM_Skill->m_SkillLv);
	BindParam(pGM_Skill->m_SkillNo);
	BindParam(pGM_Skill->m_BaseLv);
	BindParam(pGM_Skill->m_InitSave);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Create_Skill(?,?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::DELETE_SKILL(GM_SKILL* pGM_Skill)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Skill->m_CharID);
	BindParam(pGM_Skill->m_SkillID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Skill(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetQuestList(int iCharID, GM_QUEST* pGM_Quest)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetQuestList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Quest->m_CharID);
	BindCol(pGM_Quest->m_QuestID);
	BindCol(pGM_Quest->m_FinishCnt);
	BindCol(pGM_Quest->m_Status);
	return true; 
}

bool CODBC4GameDB::UPDATE_QUEST(GM_QUEST* pGM_Quest)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Quest->m_CharID);
	BindParam(pGM_Quest->m_QuestID);
	BindParam(pGM_Quest->m_FinishCnt);
	BindParam(pGM_Quest->m_Status);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Quest(?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::CREATE_QUEST(GM_QUEST* pGM_Quest)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Quest->m_CharID);
	BindParam(pGM_Quest->m_QuestID);
	BindParam(pGM_Quest->m_FinishCnt);
	BindParam(pGM_Quest->m_Status);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Create_Quest(?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::DELETE_QUEST(GM_QUEST* pGM_Quest)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Quest->m_CharID);
	BindParam(pGM_Quest->m_QuestID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Quest(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetMissionList(int iCharID, GM_MISSION* pGM_Mission)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetMissionList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Mission->m_CharID);
	BindCol(pGM_Mission->m_MissionType);
	BindCol(pGM_Mission->m_ValueID);
	BindCol(pGM_Mission->m_FinishValue);
	BindCol(pGM_Mission->m_CurValue);
	return true; 
}

bool CODBC4GameDB::UPDATE_MISSION(GM_MISSION* pGM_Mission)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Mission->m_CharID);
	BindParam(pGM_Mission->m_MissionType);
	BindParam(pGM_Mission->m_ValueID);
	BindParam(pGM_Mission->m_FinishValue);
	BindParam(pGM_Mission->m_CurValue);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Mission(?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::CREATE_MISSION(GM_MISSION* pGM_Mission)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Mission->m_CharID);
	BindParam(pGM_Mission->m_MissionType);
	BindParam(pGM_Mission->m_ValueID);
	BindParam(pGM_Mission->m_FinishValue);
	BindParam(pGM_Mission->m_CurValue);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Create_Mission(?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::DELETE_MISSION(GM_MISSION* pGM_Mission)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Mission->m_CharID);
	BindParam(pGM_Mission->m_MissionType);
	BindParam(pGM_Mission->m_ValueID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Mission(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetMailList(int iCharID, GM_MAIL* pGM_Mail)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetMailList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Mail->m_MailID);
	BindCol(pGM_Mail->m_Receiver, 21);
	BindCol(pGM_Mail->m_SendTime);
	BindCol(pGM_Mail->m_DeliveryTime);
	BindCol(pGM_Mail->m_VerifyTime);
	BindCol(pGM_Mail->m_ExpireTime);
	BindCol(pGM_Mail->m_Sender, 21);
	BindCol(pGM_Mail->m_Subject, 51);
	BindCol(pGM_Mail->m_Memo, 101);
	BindCol(pGM_Mail->m_Ely);
	BindCol(pGM_Mail->m_ItemNo);
	BindCol(pGM_Mail->m_SenderUserID);
	BindCol(pGM_Mail->m_SenderCharID);
	BindCol(pGM_Mail->m_ReceiverUserID);
	BindCol(pGM_Mail->m_ReceiverCharID);
	BindCol(pGM_Mail->m_ReadFlag);
	BindCol(pGM_Mail->m_UID);
	BindCol(pGM_Mail->m_CharID);
	BindCol(pGM_Mail->m_ContainerType);
	BindCol(pGM_Mail->m_ContainerSlot);
	BindCol(pGM_Mail->m_TypeID);
	BindCol(pGM_Mail->m_Cnt);
	BindCol(pGM_Mail->m_Rare);
	BindCol(pGM_Mail->m_OptType1);
	BindCol(pGM_Mail->m_OptVal1);
	BindCol(pGM_Mail->m_OptType2);
	BindCol(pGM_Mail->m_OptVal2);
	BindCol(pGM_Mail->m_OptType3);
	BindCol(pGM_Mail->m_OptVal3);
	BindCol(pGM_Mail->m_OptType4);
	BindCol(pGM_Mail->m_OptVal4);
	BindCol(pGM_Mail->m_OptType5);
	BindCol(pGM_Mail->m_OptVal5);
	BindCol(pGM_Mail->m_OptPoint);
	BindCol(pGM_Mail->m_BackPrice);
	BindCol(pGM_Mail->m_IsCash);
	BindCol(pGM_Mail->m_TimeType);
	BindCol(pGM_Mail->m_StartTime);
	BindCol(pGM_Mail->m_LifeTime);
	return true; 
}

bool CODBC4GameDB::DELETE_MAIL(GM_MAIL* pGM_Mail)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Mail->m_ReceiverCharID);
	BindParam(pGM_Mail->m_MailID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Mail(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_MAIL(GM_MAIL* pGM_Mail)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Mail->m_ReceiverCharID);
	BindParam(pGM_Mail->m_Cnt);
	BindParam(pGM_Mail->m_MailID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Mail(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}


bool CODBC4GameDB::GetEffectList(int iCharID, GM_EFFECT* pGM_Effect)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetEffectList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Effect->m_CharID);
	BindCol(pGM_Effect->m_EffectID);
	BindCol(pGM_Effect->m_RemainTime);		// 1/10초 단위 ex) 1000 ==> 100초 남았다는 뜻
	BindCol(pGM_Effect->m_EffectLv);
	BindCol(pGM_Effect->m_EffectValue);		// 2006.08.09 현재 사용되지 않는 필드
	return true; 
}

bool CODBC4GameDB::DELETE_EFFECT(GM_EFFECT* pGM_Effect)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Effect->m_CharID);
	BindParam(pGM_Effect->m_EffectID);
	BindParam(pGM_Effect->m_EffectLv);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Effect(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetTitleList(int iCharID, GM_TITLE* pGM_Title)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetTitleList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Title->m_CharID);
	BindCol(pGM_Title->m_TitleID);
	BindCol(pGM_Title->m_CreatedTime);
	return true; 
}

bool CODBC4GameDB::CREATE_TITLE(GM_TITLE* pGM_Title)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Title->m_CharID);
	BindParam(pGM_Title->m_TitleID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Create_Title(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::DELETE_TITLE(GM_TITLE* pGM_Title)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Title->m_CharID);
	BindParam(pGM_Title->m_TitleID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Title(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_PC_TITLEID(int iCharID, int iTitleID)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	BindParam(iTitleID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_PC_TitleID(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetWayPointList(int iCharID, GM_WAYPOINT* pGM_WayPoint)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetWayPointList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_WayPoint->m_CharID);
	BindCol(pGM_WayPoint->m_WayPoint1);
	BindCol(pGM_WayPoint->m_WayPoint2);
	BindCol(pGM_WayPoint->m_WayPoint3);
	BindCol(pGM_WayPoint->m_WayPoint4);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4GameDB::UPDATE_WAYPOINT_SAVE(GM_WAYPOINT* pGM_WayPoint)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(pGM_WayPoint->m_CharID);
	BindParam(pGM_WayPoint->m_WayPoint1);
	BindParam(pGM_WayPoint->m_WayPoint2);
	BindParam(pGM_WayPoint->m_WayPoint3);
	BindParam(pGM_WayPoint->m_WayPoint4);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_WayPoint_Save(?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetGuild(char* pszCharName, GM_GUILD* pGM_Guild)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParamVarChar(pszCharName, (int)strlen(pszCharName));

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetGuild(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Guild->m_GNum);
	BindCol(pGM_Guild->m_GName, 21);
	BindCol(pGM_Guild->m_GMark1);
	BindCol(pGM_Guild->m_GMark2);
	BindCol(pGM_Guild->m_GType);
	BindCol(pGM_Guild->m_GRank);
	BindCol(pGM_Guild->m_GSlogan, 101);
	BindCol(pGM_Guild->m_CropID);
	BindCol(pGM_Guild->m_RemainTime);
	BindCol(pGM_Guild->m_NourishTime);
	BindCol(pGM_Guild->m_NourishStartTime);
	BindCol(pGM_Guild->m_HastenSumTime);
	BindCol(pGM_Guild->m_IndunEventID);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4GameDB::DELETE_GUILD(int iGNum)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_Guild(?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_GNAME(int iGNum, char* pszGName)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParamVarChar(pszGName, (int)strlen(pszGName));

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_GName(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_GSLOGAN(int iGNum, char* pszGSlogan)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParamVarChar(pszGSlogan, (int)strlen(pszGSlogan));

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_GSlogan(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_CROPID(int iGNum, int iCropID)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParam(iCropID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_CropID(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_REMAINTIME(int iGNum, int iRemainTime)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParam(iRemainTime);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_RemainTime(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_NOURISHTIME(int iGNum, int iNourishTime)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParam(iNourishTime);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_NourishTime(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_NOURISHSTARTTIME(int iGNum, TIMESTAMP_STRUCT stNourishStartTime)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	// datetime형의 범위 1753.01.01 ~ 9999.12.31
	if(1753 > stNourishStartTime.year || 9999 < stNourishStartTime.year)
	{
		SYSTEMTIME stTime;
		GetSystemTime(&stTime);
		stNourishStartTime.year = stTime.wYear;
		stNourishStartTime.month = stTime.wMonth;
		stNourishStartTime.day = stTime.wDay;
		stNourishStartTime.hour = stTime.wHour;
		stNourishStartTime.minute = stTime.wMinute;
		stNourishStartTime.second = stTime.wSecond;
	}
	BindParam(stNourishStartTime);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_NourishStartTime(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_HASTENSUMTIME(int iGNum, int iHastenSumTime)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParam(iHastenSumTime);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_HastenSumTime(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::UPDATE_GUILD_INDUNEVENTID(int iGNum, int iIndunEventID)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParam(iIndunEventID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_IndunEventID(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetGuildMemberList(int iGNum, GM_GUILDMEMBER* pGM_GuildMember)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iGNum);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetGuildMemberList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_GuildMember->m_CharID);
	BindCol(pGM_GuildMember->m_class);
	BindCol(pGM_GuildMember->m_charName, 21);
	BindCol(pGM_GuildMember->m_lv);
	BindCol(pGM_GuildMember->m_Grade);
	BindCol(pGM_GuildMember->m_point); //20071115 mijin 길드포인트 추가
	return true; 
}

bool CODBC4GameDB::DELETE_GUILDMEMBER(int iCharID)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Delete_GuildMember(?)}"))) return false;

	if(0 != iError) return false;

	return true;
}


bool CODBC4GameDB::UPDATE_GUILDMEMBER_GRADE(int iCharID, UINT8 byGrade)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	BindParam(byGrade);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_GuildMember_Grade(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

// 20071113 mijin ability
bool CODBC4GameDB::GetMixInfo(int iCharID, UINT32& rMixLv, UINT32& rMixExp)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetPCProfession(?)}"))) return false;

	InitBindCol();
	BindCol(rMixLv);
	BindCol(rMixExp);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}


bool CODBC4GameDB::UPDATE_MIXINFO(int iCharID, int iMixLv, int iMixExp )
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	BindParam(iMixLv);
	BindParam(iMixExp);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_PC_Profession(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GetPVPInfo(int iCharID, UINT32& iPVPLv, INT64& iPVPGlory, UINT32& iPVPPoint)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetPCPVP(?)}"))) return false;

	InitBindCol();
	BindCol(iPVPLv);
	BindCol(iPVPGlory);
	BindCol(iPVPPoint);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4GameDB::UPDATE_PVPINFO(int iCharID, int iPVPLv, INT64 iPVPGlory, int iPVPPoint )
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iCharID);
	BindParam(iPVPLv);
	BindParam(iPVPGlory);
	BindParam(iPVPPoint);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_PC_PVP(?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

//20071116 mijin event
bool CODBC4GameDB::GetEventList(int iCharID, GM_EVENT* pGM_Event)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetEventMission(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Event->m_CharID);
	BindCol(pGM_Event->m_Event1);
	BindCol(pGM_Event->m_Event2);
	BindCol(pGM_Event->m_Event3);
	BindCol(pGM_Event->m_Event4);
	BindCol(pGM_Event->m_Event5);
	BindCol(pGM_Event->m_Event6);
	BindCol(pGM_Event->m_Event7);
	BindCol(pGM_Event->m_Event8);
	BindCol(pGM_Event->m_Event9);
	BindCol(pGM_Event->m_Event10);
	BindCol(pGM_Event->m_Event11);
	BindCol(pGM_Event->m_Event12);
	BindCol(pGM_Event->m_Event13);
	BindCol(pGM_Event->m_Event14);
	BindCol(pGM_Event->m_Event15);
	BindCol(pGM_Event->m_Event16);
	BindCol(pGM_Event->m_Event17);
	BindCol(pGM_Event->m_Event18);
	BindCol(pGM_Event->m_Event19);
	BindCol(pGM_Event->m_Event20);
	BindCol(pGM_Event->m_Event21);
	BindCol(pGM_Event->m_Event22);
	BindCol(pGM_Event->m_Event23);
	BindCol(pGM_Event->m_Event24);
	BindCol(pGM_Event->m_Event25);
	BindCol(pGM_Event->m_Event26);
	BindCol(pGM_Event->m_Event27);
	BindCol(pGM_Event->m_Event28);
	BindCol(pGM_Event->m_Event29);
	BindCol(pGM_Event->m_Event30);
	BindCol(pGM_Event->m_Event31);
	BindCol(pGM_Event->m_Event32);
		
	

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4GameDB::UPDATE_EVENT_CHECK(GM_EVENT* pGM_Event/*int iCharID, int iEventGroup, int iEventValue*/)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(pGM_Event->m_CharID);
	BindParam(pGM_Event->m_Event1);
	BindParam(pGM_Event->m_Event2);
	BindParam(pGM_Event->m_Event3);
	BindParam(pGM_Event->m_Event4);
	BindParam(pGM_Event->m_Event5);
	BindParam(pGM_Event->m_Event6);
	BindParam(pGM_Event->m_Event7);
	BindParam(pGM_Event->m_Event8);
	BindParam(pGM_Event->m_Event9);
	BindParam(pGM_Event->m_Event10);
	BindParam(pGM_Event->m_Event11);
	BindParam(pGM_Event->m_Event12);
	BindParam(pGM_Event->m_Event13);
	BindParam(pGM_Event->m_Event14);
	BindParam(pGM_Event->m_Event15);
	BindParam(pGM_Event->m_Event16);
	BindParam(pGM_Event->m_Event17);
	BindParam(pGM_Event->m_Event18);
	BindParam(pGM_Event->m_Event19);
	BindParam(pGM_Event->m_Event20);
	BindParam(pGM_Event->m_Event21);
	BindParam(pGM_Event->m_Event22);
	BindParam(pGM_Event->m_Event23);
	BindParam(pGM_Event->m_Event24);
	BindParam(pGM_Event->m_Event25);
	BindParam(pGM_Event->m_Event26);
	BindParam(pGM_Event->m_Event27);
	BindParam(pGM_Event->m_Event28);
	BindParam(pGM_Event->m_Event29);
	BindParam(pGM_Event->m_Event30);
	BindParam(pGM_Event->m_Event31);
	BindParam(pGM_Event->m_Event32);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Event_Check(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}


//길드타입 변경
bool CODBC4GameDB::UPDATE_GUILD_GTYPE(int iGNum, int iNewGType)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(iGNum);
	BindParam(iNewGType);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_Guild_GType(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}