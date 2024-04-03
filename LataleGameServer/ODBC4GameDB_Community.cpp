// ODBC4GameDB_Community.cpp

#include "StdAfx.h"
#include "PC.h"
#include "ODBC4GameDB.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

// Friend List
bool CODBC4GameDB::FriendList_Check(UINT32 charID,TCHAR* pszFriendName,int& resultCode, USERID& uiFriendUserID, CHARID& uiFriendCharID)
{
	bool bResult;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);   
	BindParam(charID); 
	BindParamVarChar(pszFriendName,_tcslen(pszFriendName));

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_FriendList_Check(?,?)}"));   
	if(bResult && resultCode == 0) 
	{
		InitBindCol();
		BindCol(uiFriendUserID);
		BindCol(uiFriendCharID);

		Fetch();
		CloseCursor(); 

		return true;
	}

	return false;
}

bool CODBC4GameDB::FriendList_Add3(int& resultCode,FRIEND_INFO& friendInfo1, FRIEND_INFO& friendInfo2)
{
	bool bResult;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);   
	BindParam(friendInfo1.friendCharID); 
	BindParamVarChar(friendInfo1.szCharName,_tcslen(friendInfo1.szCharName));
	BindParam(friendInfo1.uiClassType); 

	BindParam(friendInfo2.friendCharID); 
	BindParamVarChar(friendInfo2.szCharName,_tcslen(friendInfo2.szCharName));
	BindParam(friendInfo2.uiClassType); 

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_FriendList_Add3(?,?,?,?,?,?)}"));   
	if(bResult && resultCode == 0) 
	{
		return true;
	}

	return false;
}

bool CODBC4GameDB::FriendList_Add(int& resultCode, int iCharID, FRIEND_INFO& friendInfo)
{
	bool bResult;

	InitBindParam();
	BindParam(resultCode,SQL_PARAM_OUTPUT);   
	BindParam(iCharID); 
	BindParam(friendInfo.friendCharID); 
	BindParamVarChar(friendInfo.szCharName,_tcslen(friendInfo.szCharName));
	BindParam(friendInfo.uiClassType); 

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_FriendList_Add(?,?,?,?)}"));   
	if(bResult && resultCode == 0) 
	{
		return true;
	}

	return false;
}

bool CODBC4GameDB::FriendList_Delete(UINT32 charID,TCHAR* pszFriendName)
{
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(charID);
	BindParamVarChar(pszFriendName,_tcslen(pszFriendName));

	return ExecuteDirect(TEXT("{? = call dbo.xp_FriendList_Delete(?,?)}"));
}
bool CODBC4GameDB::FriendList_GetList(UINT32 uiCharID,CFriendList& friendList)
{
	InitBindParam();
	BindParam(uiCharID);

	bool bOK = ExecuteDirect(TEXT("{call dbo.xp_FriendList_GetList(?)}"));
	if(!bOK) return false;

	DECLARE_VAR(TCHAR,szFriendName,MAX_LEN_NAME);
	FRIEND_INFO friendInfo = {0,};

	InitBindCol();
	BindCol(szFriendName,LEN_NAME+1);
	BindCol(friendInfo.uiClassType);
	BindCol(friendInfo.uiLevel);
	BindCol(friendInfo.friendCharID);

	while(Fetch())
	{
		Trim(szFriendName);
		_tcsncpy(friendInfo.szCharName,szFriendName,LEN_NAME);
		friendInfo.uiServerID = 0;

		friendList.Add(szFriendName,&friendInfo);

		memset(&friendInfo,0,sizeof(FRIEND_INFO));
		memset(szFriendName,0,sizeof(szFriendName));
	}
	CloseCursor(); 

	return true;
}

// Block List
bool CODBC4GameDB::BlockList_Add(UINT32 charID,TCHAR* pszBlockName,int& resultCode)
{
	bool bResult;
	InitBindParam();

	BindParam(resultCode,SQL_PARAM_OUTPUT);  
	BindParam(charID);
	BindParamVarChar(pszBlockName,_tcslen(pszBlockName));

	bResult = ExecuteDirect(TEXT("{? = call dbo.xp_BlockList_Add2(?,?)}"));
	if(bResult && resultCode == 0)
	{
		DECLARE_VAR(TCHAR,szBlockName2,MAX_LEN_NAME);
		InitBindCol();
		BindCol(szBlockName2,LEN_NAME+1);

		Fetch();

		CloseCursor(); 

		_tcsncpy(pszBlockName,szBlockName2,LEN_NAME);

		return true;
	}

	return false;
}
bool CODBC4GameDB::BlockList_Delete(UINT32 charID,TCHAR* pszBlockName)
{
	int iError = 0;
	InitBindParam();

	BindParam(iError,SQL_PARAM_OUTPUT); 
	BindParam(charID);
	BindParamVarChar(pszBlockName,_tcslen(pszBlockName));

	return ExecuteDirect(TEXT("{? = call dbo.xp_BlockList_Delete(?,?)}"));
}
bool CODBC4GameDB::BlockList_GetList(UINT32 uiCharID,CBlockList& blockList)
{
	InitBindParam();
	BindParam(uiCharID);

	bool bOK = ExecuteDirect(TEXT("{call dbo.xp_BlockList_GetList(?)}"));
	if(!bOK) return false;

	DECLARE_VAR(TCHAR,szBlockName,MAX_LEN_NAME);

	InitBindCol();
	BindCol(szBlockName,LEN_NAME+1);

	while(Fetch())
	{
		Trim(szBlockName);
		blockList.Add(szBlockName);
	}
	CloseCursor(); 

	return true;
}