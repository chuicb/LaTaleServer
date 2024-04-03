#pragma once

#include "CODBCQuery.h"

class CODBC4AccountDB : public CODBCQuery
{
public:
	CODBC4AccountDB(void);
	virtual ~CODBC4AccountDB(void);

	// Authorization
	//{
		// G2O_GAME_LOGIN 수신후, UserID를 dbAccount::tbluUser에 등록
		bool AddAccount(TCHAR* pszID,int& resultCode,USERID& userID);

		// for buddy
		bool AddAccount2(TCHAR* pszID,int& resultCode,USERID& userID,TCHAR* pszRealName,TCHAR* pszSSN,int iGender);

		// for shanda
		bool AddAccount3(TCHAR* pszID,int& resultCode,USERID& userID,__int64 iDigitID);

		// for GamePot
		bool AddAccount4GamePot(TCHAR* pszID,int& resultCode,USERID& userID,TCHAR* pszToken);
		bool AddAccount4GamePot2(TCHAR* pszID,int& resultCode,USERID& userID,TCHAR* pszToken,INT32 iProviderNo);
	//}

	// World/Channel 
	//{
		// 모든 월드 정보(wid,worldName,ip,port) 질의
		bool GetWorldList(USERID& userID,UINT8& numOfWorld,WORLD_INFO worldInfo[],int nMaxWorlds);
	//}

};
