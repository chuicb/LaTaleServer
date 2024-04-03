// ODBC4AccountDB.h

#pragma once

#include "CODBCQuery.h"

class CODBC4AccountDB : public CODBCQuery
{
public:
	CODBC4AccountDB(void);
	virtual ~CODBC4AccountDB(void);

	bool CheckAndRegisterCharName(const TCHAR* pszID,const TCHAR* pszNewCharName,RESULTCODE& resultCode);
	bool GetMemberID(UINT32 userID,TCHAR* szID,RESULTCODE& resultCode);


	bool UnregisterCharName(const TCHAR* pszCharName);

	bool IncreasePCCount(WORLD_ID worldID, UINT32 userID,RESULTCODE& resultCode);
	bool DecreasePCCount(WORLD_ID worldID, UINT32 userID,RESULTCODE& resultCode);

	bool CharInfo_InsertChar(UINT32 userID,UINT16 worldID,TCHAR* pszCharName,int classType,int gender,RESULTCODE& resultCode);

	// CharInfo::status에 삭제 표시('X')를 함
	bool CharInfo_DeleteChar(UINT16 worldID,UINT32 userID,TCHAR* pszCharName,RESULTCODE& resultCode);

};
