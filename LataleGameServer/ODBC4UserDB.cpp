#include "StdAfx.h"
#include "ODBC4UserDB.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CODBC4UserDB::CODBC4UserDB(void)
{
}

CODBC4UserDB::~CODBC4UserDB(void)
{
}

//bool CODBC4UserDB::Login(TCHAR* pszID, TCHAR* pszPW,int* resultCode,USERID* userID,PASSPORT* passport)
//{
//	InitBindParam();
//	BindParam(pszID,LEN_NAME);
//	BindParam(pszPW,LEN_PW);
//	BindParam(*passport);
//	BindParam(*resultCode,SQL_PARAM_OUTPUT);
//	BindParam(*userID,SQL_PARAM_OUTPUT);
//	
//
//	return ExecuteDirect(TEXT("{? = call dbo.sp_authUser (?,?,?,?,?)}"));
//}
//
//bool CODBC4UserDB::SetPassport(USERID* pUserID, PASSPORT* pPassport)
//{
//	if(!pUserID || !pPassport) return false;
//
//	int nReturn = -1;
//
//	InitBindParam();
//	BindParam(nReturn,SQL_PARAM_OUTPUT);
//	BindParam(*pUserID);
//	//BindParam(pPassport,LEN_PASSPORT);
//	BindParam(*pPassport);
//
//	return ExecuteDirect(TEXT("{? = call dbo.spSetPassport(?,?)}"));
//}


// 레벨업다운 및 로그아웃시 이용
bool CODBC4UserDB::CharInfo_UpdateChar(UINT16 worldID,TCHAR* pszCharName, UINT8 ClassType, short level, __int64 iMoney,__int64 iStorageMoney,__int64 iExp, PVP_STATUS& stPVPStatus, RESULTCODE& resultCode)
{
	if(!pszCharName) return false;

	int nReturn = -1;

	InitBindParam();
	BindParam(nReturn,SQL_PARAM_OUTPUT);
	BindParam(worldID);
	BindParam((char*)pszCharName,LEN_NAME);
	BindParam(level);
	BindParam(iMoney);
	BindParam(iStorageMoney);
	BindParam(iExp);
#ifdef __ADD_PVP
	BindParam(ClassType);
	BindParam(stPVPStatus.iLv);
	BindParam(stPVPStatus.iGlory);
	BindParam(stPVPStatus.iPoint);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_CharInfo_UpdateChar3(?,?,?,?,?,?,?,?,?,?)}"));
#else
	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_CharInfo_UpdateChar2(?,?,?,?,?,?)}"));

#endif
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

bool CODBC4UserDB::ExGetGiftList(TCHAR *pszAccoutID, USER_GIFT &tGift)
{
	bool bResult = true;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);

	BindParam(pszAccoutID, MAX_LEN_ID);
	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Gift_GetList(?)}")); 
	if(!bResult) return false;

	InitBindCol();
	BindCol(tGift.iGiftNO);
	BindCol(tGift.iGiftID);

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %s xp_Gift_GetList ", 	iError, pszAccoutID);
		SC_ERROR(szError);
		return false;
	}
	return bResult;
}

bool CODBC4UserDB::ExAddGift		( TCHAR *pszAccountID, USER_GIFT& tGift)
{
	bool bResult = true;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);
	BindParam((char*)pszAccountID,MAX_LEN_ID);
	BindParam(tGift.iGiftID);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_Gift_Add(?,?)}")); 
	if(!bResult) return false;

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %s xp_Gift_Add %d\n", 	iError, pszAccountID, tGift.iGiftID);
		SC_ERROR(szError);
		return false;
	}
	return bResult;
}

bool CODBC4UserDB::ExSetGiftGetting		( TCHAR *pszCharName, __int64 iGiftNO)
{
	bool bResult = true;
	int iError = 0 ;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);
	BindParam((char*)pszCharName,LEN_NAME);
	BindParam(iGiftNO);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_SetGiftGetting(?,?)}")); 
	if(!bResult) return false;

	if(iError || !bResult)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %s xp_SetGiftGetting %I64d\n", 	iError, pszCharName, iGiftNO);
		SC_ERROR(szError);
		return false;
	}
	return bResult;
}

// UserID로 ID를 가져옵니다.
bool CODBC4UserDB::ExGetID(USERID uiUserID, CHAR* pszDBID)
{
	int iError = 0 ;
	bool bResult = false;

	InitBindParam();
	BindParam(iError,SQL_PARAM_OUTPUT);
	BindParam(uiUserID);

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_GetID(?)}")); 
	if(!bResult) return false;

	InitBindCol();
	BindCol(pszDBID, MAX_LEN_ID+1);

	bool bOK = Fetch();
	if(bOK)
	{
		Trim(pszDBID);
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 
	return false;
}

bool CODBC4UserDB::GetDigitID(USERID uIUserID,__int64& iDigitID)
{
	int resultCode;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(uIUserID);
	BindParam(iDigitID,SQL_PARAM_OUTPUT);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_GetDigitID(?,?)}"));
	if(!bok) return false;

	return true;
}

bool CODBC4UserDB::GetBirthdayAndGender(USERID uIUserID,TCHAR* pszBirthday,int&iGender)
{
	int resultCode;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(uIUserID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_GetBirthdayAndGender(?)}"));
	if(!bok) return false;

	InitBindCol();
	BindCol(pszBirthday, 20);
	BindCol(iGender);

	bool bOK = Fetch();
	if(bOK)
	{
		ClearMoreResults(); 
		return true;
	}
	ClearMoreResults(); 

	return true;
}

bool CODBC4UserDB::GetProviderNo(USERID uIUserID, INT32& iProviderNo)
{
	int resultCode;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(uIUserID);
	BindParam(iProviderNo,SQL_PARAM_OUTPUT);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_GetProviderNo(?,?)}"));
	if(!bok) return false;

	return true;
}
