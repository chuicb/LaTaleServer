#pragma once

#include "CODBCQuery.h"

class CODBC4UserDB : public CODBCQuery
{
public:
	CODBC4UserDB(void);
	virtual ~CODBC4UserDB(void);

	//bool Login(TCHAR* pszID, TCHAR* pszPW,int* resultCode,USERID* userID,PASSPORT* passport);
	//bool SetPassport(USERID* pUserID, PASSPORT* pPassport);

	// 레벨업 정보를 dbAccount::CharInfo 에 반영.
	bool CharInfo_UpdateChar(UINT16 worldID,TCHAR* pszCharName, UINT8 ClassType, short level, __int64 iMoney,__int64 iStorageMoney,__int64 iExp, PVP_STATUS& stPVPStatus, RESULTCODE& resultCode);

	// GiftBox
	bool ExGetGiftList		( TCHAR *pszAccountID,USER_GIFT &tTmpGift);
	bool ExSetGiftGetting	( TCHAR *pszCharName, __int64 iGiftNO);
	bool ExAddGift			( TCHAR *pszAccountID, USER_GIFT& tGift);

	bool ExGetID(USERID uiUserID, CHAR* pszDBID);


	bool GetDigitID(USERID uiUserID,__int64& iDigitID);
	bool GetBirthdayAndGender(USERID uiUserID,TCHAR* pszBirthday,int& iGender);
	bool GetProviderNo(USERID uiUserID, INT32& iProviderNo);
};
