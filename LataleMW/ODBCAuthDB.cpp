// ODBCAuthDB.cpp

#include "StdAfx.h"

#include "ODBCAuthDB.h"

CODBCAuthDB::CODBCAuthDB(void)
{
}

CODBCAuthDB::~CODBCAuthDB(void)
{
}

// 로그인 처리
bool CODBCAuthDB::LoginAuth_Game(TCHAR* pszID,TCHAR* pszPW,TCHAR* pszIP,int& resultCode)
{
	int iProviderType = 0;
	int iGender = 0;
	TIMESTAMP_STRUCT tmBirth;

	resultCode = -2;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszID,strlen(pszID));
	BindParam(pszPW,strlen(pszPW));
	BindParam(pszIP,strlen(pszIP));
	BindParam(iProviderType,SQL_PARAM_OUTPUT);			
	BindParam(iGender,SQL_PARAM_OUTPUT);				// int <= tinyint
	BindParam(tmBirth,SQL_PARAM_OUTPUT);				// TIMESTAMP_STRUCT <= datetime

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.SP_LoginAuth_Game(?,?,?,?,?,?)}"));
	if(!bOK) return false;

	if(resultCode == 0)
	{
		switch(iProviderType)
		{
			case 0:										// 성공 (GamePot)
				resultCode = LT_NO_ERROR;
				break;
			case -2:						// 이 아이디는 클로즈 베타에 당첨되지 않았습니다.
			case -1:						// 가둥록, 등록인증이 완료되지 않았습니다. 등록하신 메일을 확인하세요.
				resultCode = LT_ERROR_UNAVAILABLEID;
				break;
			case 2:										// Gamania
			case 4:										// Hangame
			case 5:										// BBGames
			case 6:										// NetMarble
				resultCode = LT_ERROR_FAILED;
				break;
			case 254:
				resultCode = LT_ERROR_BLOCKED;			// 임시 블럭됨
				break;
			case 255:
				resultCode = LT_ERROR_DISABLEDID;		// 탈퇴 계정
				break;
			default:
				resultCode = LT_ERROR_FAILED;
				break;
		}
	}
	else if(resultCode == -1)				// 가둥록, 등록인증이 완료되지 않았습니다. 등록하신 메일을 확인하세요.
	{
		resultCode = LT_ERROR_INVALID_ID_PW;
	}
	else
	{
		resultCode = LT_ERROR_FAILED;
	}

	return true;
}


// 로그아웃 처리
bool CODBCAuthDB::LoginAuth_GameOut(TCHAR* pszID,TCHAR* pszIP,int iCafeID,int iServerID,TIMESTAMP_STRUCT& tmLogin,int iPlayMinute,int& resultCode)
{
	resultCode = -2;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszID,strlen(pszID));
	BindParam(iCafeID);
	BindParam(iServerID);
	BindParam(tmLogin);
	BindParam(iPlayMinute);
	BindParam(pszIP,strlen(pszIP));

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.SP_LoginAuth_GameOut(?,?,?,?,?,?)}"));
	if(!bOK) return false;

	return true;
}


//NetCafe ID 확인
// result : -1(not found), 0(iCafeID)
bool CODBCAuthDB::LoginAuth_GameCafe(TCHAR* pszIP,int& iCafeID)
{
	int resultCode = -2;

	iCafeID = 0;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszIP,strlen(pszIP));
	BindParam(iCafeID,SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.SP_LoginAuth_GameCafe(?,?)}"));
	if(!bOK) return false;

	if(resultCode != 0)
	{
		iCafeID = 0;
	}

	return true;
}


// 로그아웃 처리
bool CODBCAuthDB::LoginAuth_Game_GetToken(TCHAR* pszID,TCHAR* pszToken,int iLenMax,int& resultCode)
{
	resultCode = -2;

	InitBindParam();
	BindParam(pszID,strlen(pszID));

	bool bOK = ExecuteDirect(TEXT("{call dbo.SP_LoginAuth_Game_GetToken_2(?)}"));
	if(!bOK) return false;

	InitBindCol();
	BindCol(pszToken,iLenMax);

	if(!Fetch())
		return false;

	resultCode = 0;

	return true;
}

