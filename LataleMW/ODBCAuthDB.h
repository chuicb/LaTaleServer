// ODBCAuthDB.h

#pragma once

#include "CODBCQuery.h"

class CODBCAuthDB : public CODBCQuery
{
public:
	CODBCAuthDB(void);
	virtual ~CODBCAuthDB(void);

	// 로그인 처리
	bool LoginAuth_Game(TCHAR* pszID,TCHAR* pszPW,TCHAR* pszIP,int& resultCode);

	// 로그아웃 처리
	bool LoginAuth_GameOut(TCHAR* pszID,TCHAR* pszIP,int iCafeID,int iServerID,TIMESTAMP_STRUCT& tmLogin,int iPlayMinute,int& resultCode);

	//NetCafe ID 확인
	bool LoginAuth_GameCafe(TCHAR* pszIP,int& iCafeID);

	//충전을 위한 token 얻기
	bool LoginAuth_Game_GetToken(TCHAR* pszID,TCHAR* pszToken,int iLenMax,int& resultCode);

};
