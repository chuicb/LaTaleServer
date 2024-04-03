#include "StdAfx.h"
#include "ODBC4AccountDB.h"

CODBC4AccountDB::CODBC4AccountDB(void)
{
}

CODBC4AccountDB::~CODBC4AccountDB(void)
{
}

// for Actoz,GamePot
// G2O_GAME_LOGIN 수신후, UserID를 dbAccount::tbluAccount에 등록
bool CODBC4AccountDB::AddAccount(TCHAR* pszID,int& resultCode,USERID& userID)
{
	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszID,strlen(pszID));
	BindParam(userID,SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_AddAccount(?,?)}"));
	if(!bOK) return false;

	if(resultCode != 0 || userID == 0)
	{
		if(-1 == resultCode)
		{
			resultCode = LT_ERROR_BLOCKED;
		}
		else
		{
            resultCode = LT_ERROR_FAILED;
		}
	}
	else
	{
		resultCode = LT_NO_ERROR;
	}

	return true;
}

// for BuddyBuddy
bool CODBC4AccountDB::AddAccount2(TCHAR* pszID,int& resultCode,USERID& userID,TCHAR* pszRealName,TCHAR* pszSSN,int iGender)
{
	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszID,strlen(pszID));
	BindParam(pszRealName,strlen(pszRealName));
	BindParam(pszSSN,strlen(pszSSN));
	BindParam(iGender);
	BindParam(userID,SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_AddAccount2(?,?,?,?,?)}"));
	if(!bOK) return false;

	if(resultCode != 0 || userID == 0)
	{
		if(-1 == resultCode)
		{
			resultCode = LT_ERROR_BLOCKED;
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}
	}
	else
	{
		resultCode = LT_NO_ERROR;
	}

	return true;
}

// for Sanda
bool CODBC4AccountDB::AddAccount3(TCHAR* pszID,int& resultCode,USERID& userID,__int64 iDigitID)
{
	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszID,strlen(pszID));
	BindParam(iDigitID);
	BindParam(userID,SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_AddAccount3(?,?,?)}"));
	if(!bOK) return false;

	if(resultCode != 0 || userID == 0)
	{
		if(-1 == resultCode)
		{
			resultCode = LT_ERROR_BLOCKED;
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}
	}
	else
	{
		resultCode = LT_NO_ERROR;
	}

	return true;
}

// for GamePot
bool CODBC4AccountDB::AddAccount4GamePot(TCHAR* pszID,int& resultCode,USERID& userID,TCHAR* pszToken)
{
	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszID,strlen(pszID));
	BindParam(pszToken,strlen(pszToken));
	BindParam(userID,SQL_PARAM_OUTPUT);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_AddAccount4GamePot(?,?,?)}"));
	if(!bOK) return false;

	if(resultCode != 0 || userID == 0)
	{
		if(-1 == resultCode)
		{
			resultCode = LT_ERROR_BLOCKED;
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}
	}
	else
	{
		resultCode = LT_NO_ERROR;
	}

	return true;
}

// for GamePot & @Games
bool CODBC4AccountDB::AddAccount4GamePot2(TCHAR* pszID,int& resultCode,USERID& userID,TCHAR* pszToken, INT32 iProviderNo)
{
	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(pszID,strlen(pszID));
	BindParam(pszToken,strlen(pszToken));
	BindParam(userID,SQL_PARAM_OUTPUT);
	BindParam(iProviderNo);

	bool bOK = ExecuteDirect(TEXT("{? = call dbo.xp_AddAccount4GamePot2(?,?,?,?)}"));
	if(!bOK) return false;

	if(resultCode != 0 || userID == 0)
	{
		if(-1 == resultCode)
		{
			resultCode = LT_ERROR_BLOCKED;
		}
		else
		{
			resultCode = LT_ERROR_FAILED;
		}
	}
	else
	{
		resultCode = LT_NO_ERROR;
	}

	return true;
}


// 모든 월드 정보(wid,worldName,ip,port,nCharCount) 질의
bool CODBC4AccountDB::GetWorldList(USERID& userID,UINT8& numOfWorld,WORLD_INFO worldInfo[],int nMaxWorlds)
{
	int resultCode;

	numOfWorld = 0;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);
	BindParam(userID);

	bool bok = ExecuteDirect(TEXT("{? = call dbo.xp_GetWorldList2(?)}"));
	if(!bok) return false;

	int wid;
	TCHAR name[LEN_NAME+1];
	SERVER_ID usLobbySID;
	TCHAR ip[LEN_IP+1];
	int port;
	int nCharCount;

	InitBindCol();
	BindCol(wid);
	BindCol(name,LEN_NAME);
	BindCol(usLobbySID);
	BindCol(ip,LEN_IP);
	BindCol(port);
	BindCol(nCharCount);

	nCharCount = 0;
	__try 
	{
		while(Fetch())
		{
			worldInfo[numOfWorld].wid = (WORLD_ID)wid;
			_tcsncpy(worldInfo[numOfWorld].name,name,LEN_NAME);
			worldInfo[numOfWorld].usLobbySID = usLobbySID;
			_tcsncpy(worldInfo[numOfWorld].ip,ip,LEN_IP);
			worldInfo[numOfWorld].port = (SERVER_PORT)port;
			worldInfo[numOfWorld].nCharCount = (UINT8)nCharCount;

			// 해당 월드의 부하 상태 계산
			worldInfo[numOfWorld].status = 0;

			++numOfWorld;
			if(nMaxWorlds <= numOfWorld) 
			{
				ClearMoreResults();
				break;
			}

			nCharCount = 0;
		}
	} 
	__finally 
	{ 
		CloseCursor(); 
	}

	return true;
}
