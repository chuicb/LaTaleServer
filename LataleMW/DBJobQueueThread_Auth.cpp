#include "stdafx.h"
#include "DBJobQueueThread.h"

#include "ODBCAuthDB.h"


DEFINE_DBJOB_PROC(AUTH_SD_LOGIN2)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBCAuthDB * pDB = GetDBJobQueueThread()->GetAuthDB();
	if(!pDB)
	{
		assert(pDB);
		return;
	}

	CODBCAuthDB * pDB_Billing = GetDBJobQueueThread()->GetBillingDB();
	if(!pDB_Billing)
	{
		assert(pDB_Billing);
		return;
	}

	UINT8	lenParam[2] = {0,};
	TCHAR	szParam[2][MAX_PATH] = {0,};

	GETVALUE2(lenParam[0]);
	lenParam[0] = min(lenParam[0],MAX_PATH);
	if(lenParam[0] > 0) 
	{
		GETDATA2(&szParam[0],lenParam[0]);
		//Trim(szParam[0]);
	}

	GETVALUE2(lenParam[1]);
	lenParam[1] = min(lenParam[1],MAX_PATH);
	if(lenParam[1] > 0) 
	{
		GETDATA2(&szParam[1],lenParam[1]);
		//Trim(szParam[0]);
	}


	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	UINT32 uiSessionID = 0;
	UINT32 uiSvrSessionID = 0;

	GETDATA2(&szIP,LEN_IP+1);
	GETVALUE2(uiSessionID);
	GETVALUE2(uiSvrSessionID);

	int rc = -1;
	int iCafeID = 0;
	RESULTCODE resultCode = LT_ERROR_DBERROR;

	if(pDB->LoginAuth_Game(szParam[0], szParam[1],szIP, rc))
	{
		resultCode = rc;

		if(rc == 0)
		{
			if(pDB->LoginAuth_GameCafe(szIP,iCafeID))
			{
				resultCode = LT_NO_ERROR;
			}
		}
	}

//#ifdef _DEBUG
//
//	UINT8 uiTokenLen = 0;
//	DECLARE_VAR(TCHAR,szToken,MAX_PATH);
//
//	_tcscpy(szToken,"UJCqlkuh");
//	uiTokenLen = _tcslen(szToken)+1;
//
//	resultCode = LT_NO_ERROR;
//
//#else
	UINT8 uiTokenLen = 0;
	DECLARE_VAR(TCHAR,szToken,MAX_PATH);

	if(rc == LT_NO_ERROR)
	{
		if(pDB_Billing->LoginAuth_Game_GetToken(szParam[0],szToken,MAX_PATH,rc))
		{
			uiTokenLen = _tcslen(szToken) +1;
		}
	}

	DebugPrint("GetToken : ID=[%s] Token=[%s] [%d][%d]\n",szParam[0],szToken,rc,resultCode);

//#endif

	CPacketComposer packet(AUTH_DS_LOGIN2);
	packet << resultCode << uiSessionID << uiSvrSessionID;
	packet << lenParam[0];
	packet.PushBack(szParam[0],lenParam[0]);
	packet << iCafeID;
	packet << uiTokenLen;
	if(uiTokenLen >0)
		packet.PushBack(szToken,uiTokenLen);


	GetPacketMsgQueue()->AddTail_PlainText(uiSvrSessionID,(BYTE*)packet.GetBuffer(),packet.GetLength());
}



DEFINE_DBJOB_PROC(AUTH_SD_LOGOUT)
{
	UNREFERENCED_PARAMETER(pBuffer);
	UNREFERENCED_PARAMETER(dwLen);

	CODBCAuthDB * pDB = GetDBJobQueueThread()->GetAuthDB();
	if(!pDB)
	{
		assert(pDB);
		return;
	}

	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	int iCafeID = 0;
	UINT16 iServerID = 0;
	TIMESTAMP_STRUCT tmLogin;
	int iPalyMinute;

	GETDATA2(&szID,MAX_LEN_ID);
	GETDATA2(&szIP,LEN_IP+1);
	GETVALUE2(iCafeID);
	GETVALUE2(iServerID);
	GETDATA2(&tmLogin,sizeof(tmLogin));
	GETVALUE2(iPalyMinute);

	int rc = -1;

	if(!pDB->LoginAuth_GameOut(szID,szIP,iCafeID,iServerID,tmLogin,iPalyMinute,rc))
	{
		if(rc != 0)
		{
			//szID,szIP,iCafeID,iServerID,tmLogin,iPalyMinute,rc
			ErrorLog("LoginAuth_GameOut(%d) failed. %s,%s,%d,%d/%d/%d %d:%d:%d,%d\n",rc,szID,szIP,iCafeID,iServerID,
				tmLogin.year,tmLogin.month,tmLogin.day,tmLogin.hour,tmLogin.minute,tmLogin.second,iPalyMinute);
		}
	}
}