// ODBC4GameDB.h

#pragma once

#include "CODBCQuery.h"

#include "GlobalDefines_Share.h"

class CODBC4GameDB : public CODBCQuery
{
public:
	CODBC4GameDB(void);
	virtual ~CODBC4GameDB(void);

	bool GetData()
	{
		return Fetch();
	}

	bool GetGuildList(DBGUILD* pDBGuild);
	bool GetGuildMemberList(INT32 iGNum, GUILD_MEMBER* pGuildMember);
	bool Guild_Delete(INT32 iGNum);
	bool Guild_Update_Slogan(INT32 iGNum, char* pszGSlogan);
	bool GuildMember_Add(INT32 iGNum, INT32 iCharID, UINT8 byGrade);
	bool GuildMember_Delete(INT32 iGNum, INT32 iCharID);
	bool GuildMember_Update_Grade(INT32 iGNum, INT32 iCharID, UINT8 byGrade);
	bool GuildMember_Update_ChangeMaster(INT32 iGNum, INT32 iActCharID, INT32 iRcvCharID, UINT8 byGrade);
	bool Guild_Update_Grub(INT32 iGNum);
	bool Guild_Update_Nourish(INT32 iGNum, UINT8 byDBReturnType, INT32 iOriginRemainTime, INT32 iOriginNourishTime, INT32 iHastenSumTime, TIMESTAMP_STRUCT* pNewDBTime);
	bool Guild_Update_GrowthCrop(INT32 iGNum, INT32 iEventID); // 성장완료
	bool Guild_Update_Growth(INT32 iGNum, INT32 iOriginRemainTime); // 비료시간종료
	// {{{ add by zjp 2008-12-11
	bool GetWeddingList(DBWEDDING* pDBWedding);
	// }}}
};
