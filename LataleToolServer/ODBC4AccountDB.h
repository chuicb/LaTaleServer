// ODBC4AccountDB.h

#pragma once

#include "CODBCQuery.h"

class CODBC4AccountDB : public CODBCQuery
{
public:
	CODBC4AccountDB(void);
	virtual ~CODBC4AccountDB(void);

	bool GetData()
	{
		return Fetch();
	}

	bool GetGM(char* pszID, GM_ACCOUNT* pGM_Account);
	bool GetWorldList(GM_WORLD* pGM_World);
	bool GetUserIDByAccountName(char* pszAccountName, UINT32& rUserID);
	bool GetAccountNameByUserID(UINT32 uiUserID, char* pszAccountName);
	bool UPDATE_USER_BLOCK(UINT32 uiUserID, UINT8 byBlock);
	bool GetBlock(UINT32 uiUserID, UINT8& rBlock);
	bool GetGiftList(char* pszAccountName, GM_GIFT* pGM_Gift);
	bool GetGMList(GM_ACCOUNT* pGM_Account);
	bool UPDATE_ACCOUNT(int iGMNum, GM_ACCOUNT* pGM_Account);
	bool CREATE_ACCOUNT(GM_ACCOUNT* pGM_Account);
	
	bool LDT2DB_Select(int iTableType);
	bool LDT2DB_Delete(int iTableType);

};
