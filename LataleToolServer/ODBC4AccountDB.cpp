// ODBC4AccountDB.cpp

#include "StdAfx.h"

#include "ODBC4AccountDB.h"
#include "SPGameObjectDef.h"

#include "GlobalDefines_Share.h"

#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))

CODBC4AccountDB::CODBC4AccountDB(void)
{
}

CODBC4AccountDB::~CODBC4AccountDB(void)
{
}

bool CODBC4AccountDB::GetGM(char* pszID, GM_ACCOUNT* pGM_Account)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(pszID, (int)strlen(pszID));

#ifdef __ADD_GLOBALEVENT
	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetGM3(?)}"))) return false;
#else
	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetGM2(?)}"))) return false;
#endif

	InitBindCol();
	BindCol(pGM_Account->m_GMNum);
	BindCol(pGM_Account->m_GMID, 21);
	BindCol(pGM_Account->m_GMPW, 21);
	BindCol(pGM_Account->m_GMPermit);
#ifdef __ADD_GLOBALEVENT
	BindCol(pGM_Account->m_GMSubPermit);
#endif
	BindCol(pGM_Account->m_GMName, 21);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4AccountDB::GetWorldList(GM_WORLD* pGM_World)
{
	if(!IsConnected()) return false;

	InitBindParam();

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetWorldList}"))) return false;

	InitBindCol();
	BindCol(pGM_World->m_wid);
	BindCol(pGM_World->m_name, 13);
	BindCol(pGM_World->m_lobbySID);
	BindCol(pGM_World->m_ip, 17);
	BindCol(pGM_World->m_port);
	return true; 
}

bool CODBC4AccountDB::GetUserIDByAccountName(char* pszAccountName, UINT32& rUserID)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(pszAccountName, (int)strlen(pszAccountName));

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetUserIDByAccountName(?)}"))) return false;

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

bool CODBC4AccountDB::GetAccountNameByUserID(UINT32 uiUserID, char* pszAccountName)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(uiUserID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetAccountNameByUserID(?)}"))) return false;

	InitBindCol();
	BindCol(pszAccountName, 21);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4AccountDB::UPDATE_USER_BLOCK(UINT32 uiUserID, UINT8 byBlock)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT); 
	BindParam(uiUserID);
	BindParam(byBlock);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_User_Block(?,?)}"))) return false;

	if(0 != iError) return false;

	return true;
}

bool CODBC4AccountDB::GetBlock(UINT32 uiUserID, UINT8& rBlock)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(uiUserID);

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetBlock(?)}"))) return false;

	InitBindCol();
	BindCol(rBlock);

	if(Fetch())
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return true;
}

bool CODBC4AccountDB::GetGiftList(char* pszAccountName, GM_GIFT* pGM_Gift)
{
	if(!IsConnected()) return false;

	InitBindParam();
	BindParam(pszAccountName, (int)strlen(pszAccountName));

	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetGiftList(?)}"))) return false;

	InitBindCol();
	BindCol(pGM_Gift->m_GiftNO);
	BindCol(pGM_Gift->m_MemberID, 21);
	BindCol(pGM_Gift->m_GiftID);
	BindCol(pGM_Gift->m_Flag);
	BindCol(pGM_Gift->m_CreateTime);
	BindCol(pGM_Gift->m_ExpireTime);
	BindCol(pGM_Gift->m_GetTime);
	BindCol(pGM_Gift->m_GetCharName, 21);
	return true; 
}

bool CODBC4AccountDB::GetGMList(GM_ACCOUNT* pGM_Account)
{
	if(!IsConnected()) return false;

	InitBindParam();

#ifdef __ADD_GLOBALEVENT
	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetGMList2}"))) return false;
#else
	if(!ExecuteDirect(TEXT("{call dbo.xp_GM_GetGMList}"))) return false;
#endif

	InitBindCol();
	BindCol(pGM_Account->m_GMNum);
	BindCol(pGM_Account->m_GMID, 21);
	BindCol(pGM_Account->m_GMPW, 21);
	BindCol(pGM_Account->m_GMPermit);
#ifdef __ADD_GLOBALEVENT
	BindCol(pGM_Account->m_GMSubPermit);
#endif
	BindCol(pGM_Account->m_GMName, 21);
	return true; 
}

bool CODBC4AccountDB::UPDATE_ACCOUNT(int iGMNum, GM_ACCOUNT* pGM_Account)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iGMNum);
	BindParam(pGM_Account->m_GMPermit);
#ifdef __ADD_GLOBALEVENT
	BindParam(pGM_Account->m_GMSubPermit);
#endif

#ifdef __ADD_GLOBALEVENT
	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_GM2(?,?,?)}"))) return false;
#else
	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Update_GM(?,?)}"))) return false;
#endif

	if(0 != iError) return false;

	return true;
}

bool CODBC4AccountDB::CREATE_ACCOUNT(GM_ACCOUNT* pGM_Account)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(pGM_Account->m_GMNum, SQL_PARAM_OUTPUT);
	BindParam(pGM_Account->m_GMID, (int)strlen(pGM_Account->m_GMID));
	BindParam(pGM_Account->m_GMPW, (int)strlen(pGM_Account->m_GMPW));
	BindParam(pGM_Account->m_GMPermit);
#ifdef __ADD_GLOBALEVENT
	BindParam(pGM_Account->m_GMSubPermit);
#endif
	BindParam(pGM_Account->m_GMName, (int)strlen(pGM_Account->m_GMName));

#ifdef __ADD_GLOBALEVENT
	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Create_GM2(?,?,?,?,?,?)}"))) return false;
#else
	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_Create_GM(?,?,?,?,?)}"))) return false;
#endif

	if(0 != iError) return false;

	return true;
}

bool CODBC4AccountDB::LDT2DB_Select(int iTableType)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iTableType);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_LDT2DB_Select(?)}"))) return false;

	if(0 != iError) return false;

	return true;
}


bool CODBC4AccountDB::LDT2DB_Delete(int iTableType)
{
	if(!IsConnected()) return false;

	int iError = 0;

	InitBindParam();
	BindParam(iError, SQL_PARAM_OUTPUT);
	BindParam(iTableType);

	if(!ExecuteDirect(TEXT("{? = call dbo.xp_GM_LDT2DB_Delete(?)}"))) return false;

	if(0 != iError) return false;

	return true;
}
