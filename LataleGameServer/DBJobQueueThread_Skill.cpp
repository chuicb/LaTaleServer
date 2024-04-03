// DBJobQueueThread_Skill.cpp

#include "StdAfx.h"

#include "DBJobQueueThread.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

DEFINE_DBJOB_PROC(SKILL_SD_EXTEND_POINT)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	CHARID		iCharID;
	short		iRemainSkillPoint;
	short		iExtendSkillPoint;
	UINT64		iMoney;

	GETVALUE2(iCharID);
	GETVALUE2(iRemainSkillPoint);
	GETVALUE2(iExtendSkillPoint);
#ifdef __ADD_SKILLLEVELUP_USING_ELY
	GETVALUE2(iMoney);
#endif

	if(!pGameDB->ExSetSkillExtnededPoint(iCharID, iRemainSkillPoint, iExtendSkillPoint, iMoney))
	{
		/** Logging */
	}
}

DEFINE_DBJOB_PROC(SKILL_SD_ADD)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	CHARID		iCharID;
	short		iSkillFreePoint;
	short		iBaseLv;
	UINT8		iCheckSave;
	CHAR_SKILL	CharSkill={0,};
	
	GETVALUE2(iCharID);
	GETDATA2(&CharSkill, sizeof(CHAR_SKILL));
	GETVALUE2(iBaseLv);
	GETVALUE2(iCheckSave);
	GETVALUE2(iSkillFreePoint);

	if(pGameDB->ExSetPCSkill(iCharID, CharSkill, iBaseLv, iCheckSave, iSkillFreePoint))
	{
		/** Logging */
	}
}

DEFINE_DBJOB_PROC(SKILL_SD_INIT)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	CHARID		iCharID;
	short		iSkillFreePoint;

	GETVALUE2(iCharID);
	GETVALUE2(iSkillFreePoint);

	if(pGameDB->ExInitPCSkill(iCharID,iSkillFreePoint))
	{
		/** Logging */
	}
}

DEFINE_DBJOB_PROC(SKILL_SD_INIT_ITEMMIX)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	CHARID		iCharID			= 0;
	ITEMMIX_INFO	stItemMix	= {0,};

	GETVALUE2(iCharID);
	GETDATA2(&stItemMix, sizeof(ITEMMIX_INFO));

	if(pGameDB->ExInitPCItemMixSkill(iCharID, stItemMix.iLv, stItemMix.iCurExp))
	{
		/** Logging */
	}
}

DEFINE_DBJOB_PROC(SKILL_SD_LEARN)
{

	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}

	CHARID		iCharID;
	short		iSkillFreePoint;
	short		iBaseLv;
	UINT8		iCheckSave;
	CHAR_SKILL	CharSkill={0,};
	__int64		iCurEly = 0;
	TRASH_ITEM	tTrashItem ;
	DBPCItem	tDBTrashItem = {0, };

   	GETVALUE2(iCharID);
	GETDATA2(&CharSkill, sizeof(CHAR_SKILL));
	GETVALUE2(iBaseLv);
	GETVALUE2(iCheckSave);
	GETVALUE2(iSkillFreePoint);
	GETVALUE2(iCurEly);
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));
	GETDATA2(&tTrashItem,sizeof(TRASH_ITEM));
	GETDATA2(&tDBTrashItem,sizeof(DBPCItem));

	if(pGameDB->ExLearnPCSkill(iCharID, CharSkill, iBaseLv, iCheckSave, iSkillFreePoint, tDBTrashItem, iCurEly))
	{
		/** Logging */
	}
}

DEFINE_DBJOB_PROC(SKILL_SD_INIT_SELECTIVE)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		assert(pGameDB);
	}


	CHARID		iCharID;
	UINT8		iInitSave;

	GETVALUE2(iCharID);
	GETVALUE2(iInitSave);

	if(pGameDB->ExInitPCSkill_Selective(iCharID, iInitSave))
	{
		/** Logging */
	}
}