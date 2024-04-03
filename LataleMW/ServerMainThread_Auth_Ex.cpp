// ServerMainThread_Auth_Ex.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

extern int g_iOSPMode;


DEFINE_PACKET_PROC(AUTH_SMW_LOGIN2)
{
	UINT8	lenParam[2] = {0,};
	TCHAR	szParam[2][MAX_PATH] = {0,};

	GETVALUE(lenParam[0]);
	lenParam[0] = min(lenParam[0],MAX_PATH);
	if(lenParam[0] > 0) 
	{
		GETDATA(&szParam[0],lenParam[0]);
		//Trim(szParam[0]);
	}

	GETVALUE(lenParam[1]);
	lenParam[1] = min(lenParam[1],MAX_PATH);
	if(lenParam[1] > 0) 
	{
		GETDATA(&szParam[1],lenParam[1]);
		//Trim(szParam[0]);
	}


	DECLARE_VAR(TCHAR,szIP,LEN_IP);
	UINT32 uiSessionID = 0;

	GETDATA(&szIP,LEN_IP+1);
	GETVALUE(uiSessionID);

#ifdef _DEBUG
	DebugPrint("AUTH_SMW_LOGIN2 : %s,%s,%s\n",szParam[0],szParam[1],szIP);
#endif	

	if(g_iOSPMode == SITE_GAMEPOT)
	{
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			pMsg->Init(AUTH_SD_LOGIN2); 
			*pMsg << lenParam[0];
			pMsg->PushBack(szParam[0], lenParam[0]);
			*pMsg << lenParam[1];
			pMsg->PushBack(szParam[1], lenParam[1]);
			pMsg->PushBack(szIP, LEN_IP+1);
			*pMsg << uiSessionID;
			*pMsg << pSessionContext->GetSessionID();

			if(GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				return;
			}
			GetDBJobQueueEx()->Free(pMsg);
		}
	}
	else if(g_iOSPMode == SITE_BUDDYBUDDY)
	{
		DebugPrint("AUTH_SMW_LOGIN2[SITE_BUDDYBUDDY] : NOT SUPPORT : %s,%s,%s\n",szParam[0],szParam[1],szIP);
	}
	else if(g_iOSPMode == SITE_SANDA)
	{
		DebugPrint("AUTH_SMW_LOGIN2[SITE_SANDA] : NOT SUPPORT : %s,%s,%s\n",szParam[0],szParam[1],szIP);
	}
	else if(g_iOSPMode == SITE_ACTOZ)
	{
		DebugPrint("AUTH_SMW_LOGIN2[SITE_ACTOZ] : NOT SUPPORT : %s,%s,%s\n",szParam[0],szParam[1],szIP);
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(AUTH_DS_LOGIN2)
{
	RESULTCODE	resultCode = LT_ERROR_FAILED;
	UINT32		uiSessionID = 0;
	UINT32		uiSvrSessionID = 0;
	UINT8		lenID = 0;
	DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	int			iCafeID = 0;

	GETVALUE(resultCode);
	GETVALUE(uiSessionID);
	GETVALUE(uiSvrSessionID);
	GETVALUE(lenID);
	lenID = min(lenID,MAX_LEN_ID);
	GETDATA(&szID,lenID);
	GETVALUE(iCafeID);

	UINT8 uiTokenLen = 0;
	DECLARE_VAR(TCHAR,szToken,MAX_PATH);

	GETVALUE(uiTokenLen);
	if(uiTokenLen > 0)
	{
		uiTokenLen = min(uiTokenLen,MAX_PATH);
		GETDATA(szToken,uiTokenLen);
	}

#ifdef _DEBUG
	DebugPrint("AUTH_DS_LOGIN : %s,%d,%d,%d,%d\n",szID,iCafeID,resultCode,uiSessionID,uiSvrSessionID);
#endif	

	CSessionContext* pSessionContext2 = GetSessionMgr2()->Find(uiSvrSessionID);
	if(pSessionContext2)
	{
		CPacketComposer packet(AUTH_MWS_LOGIN2);
		packet << resultCode << uiSessionID << lenID;
		packet.PushBack(szID,lenID);
		packet << iCafeID;

		packet << uiTokenLen;
		if(uiTokenLen >0)
			packet.PushBack(szToken,uiTokenLen);


		CIOCPThread2::SendPacket_PlainText(pSessionContext2,packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()