// test_LFDS.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"

#include "../../LataleFDSLib/LataleFDSLib.h"


bool g_bLoop = true;


// telnet 61.172.247.235 7329

int FCM_Callback_Notices(const char* pszUserID, const char* pszCharName,int iOnlineMinutes,int iOfflineMinutes)
{
	if(!pszUserID)
	{
		return 1012;		// parameter error
	}

	printf("[%u] FCM_Callback_Notices : [%s] [%s] [%d][%d]\n",
		GetTickCount(),pszUserID,pszCharName,iOnlineMinutes,iOfflineMinutes);

	// ppszUserID : 계정
	// pszCharName : role name
	// iMimutes : 현재 접속 시간(분단위)


	//COnlineUserInfo* pUser = GetOnlineUserListManager()->FindByID((TCHAR*)pszUserID);
	//if(!pUser)
	//{
	//	return 1000;		// offline
	//}


	//// 유저정보를 검사합니다.
	//UINT16 usServerID = pUser->GetServerID();

	//CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(usServerID);
	//if(!pServerInfo)
	//{
	//	ErrorLog("FCM_Callback : Can't find Server(%d) : [%s] [%s] [%d]\n",usServerID,pszUserID,pszCharName,iMinutes);
	//	return 1000;
	//}

	//if(PEERTYPE_SERVER_GS == pServerInfo->GetServerType())
	//{
	//	CSessionContext* pSessionContext = pServerInfo->GetSocketContext();
	//	if(pSessionContext)
	//	{
	//		DECLARE_VAR(TCHAR,szID,MAX_LEN_ID);
	//		DECLARE_VAR(TCHAR,szCharName,MAX_LEN_NAME);

	//		_tcsncpy(szID,pUser->GetID(),MAX_LEN_ID);
	//		_tcsncpy(szCharName,pUser->GetCharName(),MAX_LEN_NAME);

	//		CPacketComposer packet(FDS_AM_NOTICE);
	//		packet << usServerID << (UINT16)iMinutes;
	//		packet.PushBack(szID,MAX_LEN_ID);
	//		packet.PushBack(szCharName,MAX_LEN_ID);
	//		CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());
	//	}
	//}
	//else
	//{
	//	DebugPrint("FCM_Callback : [%s] [%s] [%d] : Server(%d) : !GS\n",pszUserID,pszCharName,iMinutes,usServerID);
	//}

	return 1010;
}

void FCM_Callback_QueryState(const char* pszUserID, const char* pszRoleID,int iState ,int iOnlineMinutes,int iOfflineMinutes)
{
	printf("[%u] FCM_Callback_QueryState : [%s][%s] [%d][%d][%d]\n",
		GetTickCount(),pszUserID,pszRoleID,iState,iOnlineMinutes,iOfflineMinutes);

}


int _tmain(int argc, _TCHAR* argv[])
{

	TCHAR* pszIniFile = "D:/Project/Source/LataleServer/LataleServer/bin/configure.ini";

	// 피로도 시스템
	//{
		if(FDS_Init(NULL,FCM_Callback_Notices,FCM_Callback_QueryState,pszIniFile) != 0)
		{
			//assert(false && "FDS_Init() failed.\n");

			printf("false\n");
			return -1;
		}
	//}

	printf("ok\n");

	// FDS_QueryStateEx() 콜백 테스트용
	//TCHAR szID[100] = "actoz7";
	//TCHAR szCharName[100] = "actoz7";
	//TCHAR szIP[50] = "192.168.2.97";

	//FDS_Online(szID,szCharName,szIP);

	////int iOnlineTime = 0;
	////int iOfflineTime = 0;
	////FDS_QueryState(szID,szCharName,szIP,iOnlineTime,iOfflineTime);

	//Sleep(1000);

	//FDS_QueryStateEx(szID,szCharName,szIP);



	//while(g_bLoop)
	//{

	//	Sleep(1000);
	//	FDS_QueryStateEx(szID,szCharName,szIP);

	//	Sleep(10);
	//}


	//FDS_Offline(szID,szCharName,szIP);



	// FDS_QueryStateEx() 콜백 테스트용
	TCHAR szID[100] = "actoz7";
	TCHAR szCharName[100] = "actoz7";
	TCHAR szIP[50] = "192.168.2.97";

	while(g_bLoop)
	{
		Sleep(1000);
		int iOnline = FDS_Online(szID,szCharName,szIP);
		printf("FDS_Online() : iOnline = %d \n", iOnline);
		Sleep(1000);
		int iOffline = FDS_Offline(szID,szCharName,szIP);
		printf("FDS_Offline() : iOffline = %d \n", iOffline);
	}

	getchar();

	return 0;
}

