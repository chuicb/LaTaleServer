#include "StdAfx.h"

#include "ODBC4GameDB.h"
//#include "SPGameObjectDef.h"


#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))

CODBC4GameDB::CODBC4GameDB(void)
{
}

CODBC4GameDB::~CODBC4GameDB(void)
{
}

bool CODBC4GameDB::GetGuildList(DBGUILD* pDBGuild)
{
	if(!IsConnected()) return false;

	InitBindParam();

#ifdef __ADD_GUILD_MARK
	if(!ExecuteDirect(TEXT("{call dbo.xp_GetGuildList3}"))) return false;
#else
	if(!ExecuteDirect(TEXT("{call dbo.xp_GetGuildList2}"))) return false;
#endif

	InitBindCol();
	BindCol(pDBGuild->iGNum);
	BindCol(pDBGuild->szGName, GUILD_MAX_NAME+1);
	BindCol(pDBGuild->arrGMark[0]);
	BindCol(pDBGuild->arrGMark[1]);
#ifdef __ADD_GUILD_MARK
	BindCol(pDBGuild->arrGMark[2]);
#endif
	BindCol(pDBGuild->byGType);
	BindCol(pDBGuild->byGRank);
	BindCol(pDBGuild->szGSlogan, GUILD_MAX_SLOGAN+1);
	BindCol(pDBGuild->uiCropID);
	BindCol(pDBGuild->iOriginRemainTime);
	BindCol(pDBGuild->iOriginNourishTime);
	BindCol(pDBGuild->stNourishStartTime);
	BindCol(pDBGuild->uiHastenSumTime);
	BindCol(pDBGuild->iEventID);
	BindCol(pDBGuild->byIndunFinish);
	BindCol(pDBGuild->stDBLoadTime);
	return true; 
}

bool CODBC4GameDB::GetGuildMemberList(INT32 iGNum, GUILD_MEMBER* pGuildMember)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(iGNum);

#ifdef __ADD_GUILD_RANKUP
	if(!ExecuteDirect(TEXT("{call dbo.xp_GetGuildMemberList2(?)}"))) return false;
#else
	if(!ExecuteDirect(TEXT("{call dbo.xp_GetGuildMemberList(?)}"))) return false;
#endif

	InitBindCol();
	BindCol(pGuildMember->iCharID);
	BindCol(pGuildMember->iUserID);
	BindCol(pGuildMember->szName, LEN_NAME+1);
	BindCol(pGuildMember->byClass);
	BindCol(pGuildMember->wLevel);
	BindCol(pGuildMember->byGrade);
#ifdef __ADD_GUILD_RANKUP
	BindCol(pGuildMember->iPoint);
#endif
	return true; 
}

bool CODBC4GameDB::Guild_Delete(INT32 iGNum)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Delete(?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::Guild_Update_Slogan(INT32 iGNum, char* pszGSlogan)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(pszGSlogan, strlen(pszGSlogan));

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_Slogan(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GuildMember_Add(INT32 iGNum, INT32 iCharID, UINT8 byGrade)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(iCharID);
	BindParam(byGrade);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GuildMember_Add(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GuildMember_Delete(INT32 iGNum, INT32 iCharID)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(iCharID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GuildMember_Delete(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GuildMember_Update_Grade(INT32 iGNum, INT32 iCharID, UINT8 byGrade)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(iCharID);
	BindParam(byGrade);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GuildMember_Update_Grade(?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::GuildMember_Update_ChangeMaster(INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID, UINT8 byGrade)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(iActCharID);
	BindParam(iRcvCharID);
	BindParam(byGrade);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GuildMember_Update_ChangeMaster(?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::Guild_Update_Grub(INT32 iGNum)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_Grub(?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4GameDB::Guild_Update_Nourish(INT32 iGNum, UINT8 byDBReturnType, INT32 iOriginRemainTime, INT32 iOriginNourishTime, INT32 iHastenSumTime, TIMESTAMP_STRUCT* pNewDBTime)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(byDBReturnType);
	BindParam(iOriginRemainTime);
	BindParam(iOriginNourishTime);
	BindParam(iHastenSumTime);
	BindParam(*pNewDBTime, SQL_PARAM_OUTPUT);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_Nourish(?,?,?,?,?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

// 묘목성장완료시 처리(남은시간과 비료시간은 sp내부적으로 0으로 만듭니다.)
bool CODBC4GameDB::Guild_Update_GrowthCrop(INT32 iGNum, INT32 iEventID)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(iEventID);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_GrowthCrop(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

// 비료시간종료시 처리(비료시간은 sp내부적으로 0으로 만듭니다.)
bool CODBC4GameDB::Guild_Update_Growth(INT32 iGNum, INT32 iOriginRemainTime)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGNum);
	BindParam(iOriginRemainTime);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_Guild_Update_Growth(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

// {{{ add by zjp 2008-12-11
bool CODBC4GameDB::GetWeddingList(DBWEDDING* pDBWedding)
{
	if(!IsConnected()) return false;

	InitBindParam();

	if(!ExecuteDirect(TEXT("{call dbo.xp_GetWeddingList}"))) return false;

	InitBindCol();
	BindCol(pDBWedding->uiWeddingID);
	BindCol(pDBWedding->uiCharID1);
	BindCol(pDBWedding->uiCharID2);
	BindCol(pDBWedding->tMarriageTime);
	BindCol(pDBWedding->tWeddingTime);

	return true; 
}
// }}} add by zjp 2008-12-11
