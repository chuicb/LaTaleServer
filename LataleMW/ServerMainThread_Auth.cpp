#include "stdafx.h"
#include "ServerMainThread.h"

extern int g_iOSPMode;

DEFINE_PACKET_PROC(AUTH_SMW_LOGOUT)
{
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	int iCafeID = 0;
	UINT16 iServerID = 0;
	TIMESTAMP_STRUCT tmLogin;
	int iPalyMinute;

	GETDATA(&szID,MAX_LEN_ID);
	GETDATA(&szIP,LEN_IP+1);
	GETVALUE(iCafeID);
	GETVALUE(iServerID);
	GETDATA(&tmLogin,sizeof(tmLogin));
	GETVALUE(iPalyMinute);

#ifdef _DEBUG
	DebugPrint("AUTH_SMW_LOGOUT : %s,%s,%d,%d,%d/%d/%d %d:%d:%d,%d \n",szID,szIP,iCafeID,iServerID,
		tmLogin.year,tmLogin.month,tmLogin.day,tmLogin.hour,tmLogin.minute,tmLogin.second,iPalyMinute);
#endif	

	if(szID[0] == NULL)
	{
		return;
	}

	if(g_iOSPMode == 1)			// OSPLogin(1)
	{
		// ignore
		return;
	}
	else if(g_iOSPMode == 2)	// GamePot
	{
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			pMsg->Init(AUTH_SD_LOGOUT);
			pMsg->PushBack(szID, MAX_LEN_ID);
			pMsg->PushBack(szIP, LEN_IP+1);
			*pMsg << iCafeID << iServerID;
			pMsg->PushBack(&tmLogin,sizeof(tmLogin));
			*pMsg << iPalyMinute;

			if(GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				return;
			}
			GetDBJobQueueEx()->Free(pMsg);
		}
	}
}
DEFINE_PACKET_END()
