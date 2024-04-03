// ODBC4AccountDB.cpp

#include "StdAfx.h"

#include "ODBC4AccountDB.h"
#include "SPGameObjectDef.h"

#define DECLARE_VAR(TYPE,VAR,LEN) TYPE VAR[LEN+1]; memset(VAR,0,sizeof(VAR))

CODBC4AccountDB::CODBC4AccountDB(void)
{
}

CODBC4AccountDB::~CODBC4AccountDB(void)
{
}

bool CODBC4AccountDB::CheckAndRegisterCharName(const TCHAR* pszID,const TCHAR* pszNewCharName,RESULTCODE& resultCode)
{
	if(!pszID || !pszNewCharName) return false;

	int nReturn = LT_ERROR_DBERROR;

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParamVarChar((char*)pszID,_tcslen(pszID));
	BindParamVarChar((char*)pszNewCharName,_tcslen(pszNewCharName));

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_CheckAndRegisterCharName(?,?)}"));
	if(!bOK) return false;

	resultCode = nReturn;

	return bOK;
}

bool CODBC4AccountDB::GetMemberID(UINT32 userID,TCHAR* pszID,RESULTCODE& resultCode)
{
	int nReturn = LT_ERROR_DBERROR;

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParam(userID);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_GetMemberID(?)}"));
	if(!bOK) return false;

	InitBindCol();
	BindCol(pszID,MAX_LEN_ID);

	if(Fetch())
	{
		resultCode = LT_NO_ERROR;
		ClearMoreResults(); 
		return true;
	}
	resultCode = LT_ERROR_DBERROR;
	ClearMoreResults(); 
	return false;
}

bool CODBC4AccountDB::UnregisterCharName(const TCHAR* pszCharName)
{
	if(!pszCharName) return false;

	RESULTCODE resultCode = LT_NO_ERROR;
	int nReturn = -1;

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParamVarChar((char*)pszCharName,_tcslen(pszCharName));

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_UnregisterCharName(?)}"));
	if(!bOK) return false;

	// nReturn == resultCode
	if(nReturn == 0)
	{
		resultCode = LT_NO_ERROR;
	}
	else
	{
		resultCode = LT_ERROR_FAILED;
	}

	return bOK;
}

bool CODBC4AccountDB::IncreasePCCount(WORLD_ID worldID, UINT32 userID,RESULTCODE& resultCode)
{
	int nReturn = -1;

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParam(worldID);
	BindParam(userID);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_IncreasePCCount(?,?)}"));
	if(!bOK) return false;

	if(nReturn == 0)
	{
		resultCode = LT_NO_ERROR;
	}
	else
	{
		resultCode = LT_ERROR_FAILED;
	}


	return bOK;
}


bool CODBC4AccountDB::DecreasePCCount(WORLD_ID worldID, UINT32 userID,RESULTCODE& resultCode)
{
	int nReturn = -1;

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParam(worldID);
	BindParam(userID);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_DecreasePCCount(?,?)}"));
	if(!bOK) return false;

	if(nReturn == 0)
	{
		resultCode = LT_NO_ERROR;
	}
	else
	{
		resultCode = LT_ERROR_FAILED;
	}

	return bOK;
}

bool CODBC4AccountDB::CharInfo_InsertChar(UINT32 userID,UINT16 worldID,TCHAR* pszCharName,int classType,int gender,RESULTCODE& resultCode)
{
	if(!pszCharName) return false;

	int nReturn = -1;
	char status[2] = "O";								// Insert('O'), Deleted('X')

#if 0
	int tinyGender = (gender == FEMALE)?0:1;			// Male(1),Female(0)
#else
	// 2006/11/29 패치 예정 작업
	//{
		int tinyGender = (gender == MALE)?0:1;			// Male(0),Female(1)

		// 변경 후
		// 게임 DB : MALE(1),FEMALE(2) : tinyint
		// 로그 DB : male(0),female(1) : bit
	//}
#endif

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParam(userID);
	BindParam(worldID);
	BindParamVarChar((char*)pszCharName,_tcslen(pszCharName));
	BindParam(classType);
	BindParam(tinyGender);
	BindParam(status,1);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_CharInfo_InsertChar2(?,?,?,?,?,?)}"));
	if(!bOK) return false;

	// nReturn == resultCode
	if(nReturn == 0)
	{
		resultCode = LT_NO_ERROR;
	}
	else
	{
		resultCode = LT_ERROR_FAILED;
	}

	return bOK;
}

bool CODBC4AccountDB::CharInfo_DeleteChar(UINT16 worldID,UINT32 userID,TCHAR* pszCharName,RESULTCODE& resultCode)
{
	if(!pszCharName) return false;

	char status[2] = "X";									// Insert('O'), Deleted('X')
	int nReturn = -1;

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParam(worldID);
	BindParam(userID);
	BindParamVarChar((char*)pszCharName,_tcslen(pszCharName));
	BindParam(status,1);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_CharInfo_DeleteChar(?,?,?,?)}"));
	if(!bOK) return false;

	// nReturn == resultCode
	if(nReturn == 0)
	{
		resultCode = LT_NO_ERROR;
	}
	else
	{
		resultCode = LT_ERROR_FAILED;
	}

	return bOK;
}
