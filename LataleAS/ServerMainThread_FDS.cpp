// ServerMainThread_FDS.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "../LataleFDSLib/LataleFDSLib.h"


// 1(default, Need Anti-addiction), 0(Do not need Anti-addiction)
int g_iNeedFCM = 1;


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 피로도 시스템 

/*

	성년자(IsLimited = 1)

		Online시  자동으로 접속 시간 알림 (X)
		재로긴시 접속 시간 누적값 초기화됨

	미성년자(IsLimited = 0)
		
		Online시 자동으로 접속 시간 한번 알려줌 (disable 가능) : 현재 disable 요청함(2007-7-11 18:00)
		재로긴시 접속 시간 누적 관리됨

		<2007-7-12 12:00 에 전달 받음>
		3시간 이내 : 1시간 마다 알림 발생
		3~5시간 이내 : 30분 마다
		5시간 이후 : 15분마다

		<2007-9-4 19:41 김성>

			성년 : 피로도 관련 메세지 전무
			미성년 : 첫 채널 입장(CHANNEL_CS_IN)시에만 피로도 관련 메세지 출력
						채널 이동시에는 피로도 관련 메세지 없음.
*/

// 1000 : offline
// 1001 : 관리대상 아님,피로도 신청을 하지 않은 자
// 1002	: 주민번호 부정확유저
// 1003	: 성인
// 1004	: 미성년자 (이 대상자만 피로도 관련 패널티를 적용한다)
// 1010 : success
// 1011 : system error
// 1012 : parameter error

int FCM_Callback_Notice(const char* pszUserID, const char* pszRoleID,int iOnlineMinutes,int iOfflineMinutes)
{
	if(!pszUserID || !pszRoleID)
	{
		return 1012;		// parameter error
	}

#ifdef _DEBUG
	DebugPrint("FCM_Callback_Notice : [%s] [%s] [%d]\n",pszUserID,pszRoleID,iOnlineMinutes);
#endif

	// iOnlineMinutes : 현재 접속 시간(분단위)

	UINT32 uiUserID = _ttoi(pszRoleID);
	if(uiUserID == 0)
	{
		ErrorLog("FCM_Callback_Notice : Invalid RoleID : [%s] [%s] [%d]\n",pszUserID,pszRoleID,iOnlineMinutes);

		return 1012;		// parameter error
	}

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		ErrorLog("FCM_Callback_Notice : Can't find the user : [%s] [%d] [%d]\n",pszUserID,uiUserID,iOnlineMinutes);

		return 1000;		// offline
	}


	// 유저정보를 검사합니다.
	UINT16 usServerID = pUser->GetServerID();

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(usServerID);
	if(!pServerInfo)
	{
		ErrorLog("FCM_Callback_Notice : Can't find Server(%d) : [%s] [%s] [%d]\n",usServerID,pszUserID,pszRoleID,iOnlineMinutes);
		return 1000;
	}

	if(PEERTYPE_SERVER_GS == pServerInfo->GetServerType() 
		|| PEERTYPE_SERVER_IDS == pServerInfo->GetServerType() 
		|| PEERTYPE_SERVER_PS == pServerInfo->GetServerType())
	{
		UINT32 uiOption = 1;	// OnLine에 의해 콜백되는 FCM_Callback_Notice()에서는 모두 적용

		CSessionContext* pSessionContext = pServerInfo->GetSocketContext();
		if(pSessionContext)
		{
			CPacketComposer packet(FDS_AM_NOTICE);
			packet << usServerID << (UINT32)iOnlineMinutes<< (UINT32)iOfflineMinutes;
			packet << pUser->GetUserID();
			packet << uiOption;
			CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());
		}
	}
	else
	{
		DebugPrint("FCM_Callback_Notice : [%s] [%s] [%d] : Server(%d) : !GS\n",pszUserID,pszRoleID,iOnlineMinutes,usServerID);
	}

	return 1010;
}

void FCM_Callback_QueryState(const char* pszUserID, const char* pszRoleID,int iState ,int iOnlineMinutes,int iOfflineMinutes)
{
#ifdef _DEBUG
	DebugPrint("FCM_Callback_QueryState : [%s][%s] [%d][%d][%d]\n",pszUserID,pszRoleID,iState,iOnlineMinutes,iOfflineMinutes);
#endif

	//FCM_Callback_Notice(pszUserID,pszRoleID,iOnlineMinutes,iOfflineMinutes);

	if(!pszUserID || !pszRoleID)
	{
		return ;
	}

	// iOnlineMinutes : 현재 접속 시간(분단위)

	UINT32 uiUserID = _ttoi(pszRoleID);
	if(uiUserID == 0)
	{
		ErrorLog("FCM_Callback_QueryState : Invalid RoleID : [%s] [%s] [%d]\n",pszUserID,pszRoleID,iOnlineMinutes);

		return;
	}

	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		ErrorLog("FCM_Callback_QueryState : Can't find the user : [%s] [%d] [%d]\n",pszUserID,uiUserID,iOnlineMinutes);

		return;
	}

	// 유저정보를 검사합니다.
	UINT16 usServerID = pUser->GetServerID();

	CServerInfo* pServerInfo = GetServerManager()->GetServerInfo(usServerID);
	if(!pServerInfo)
	{
		ErrorLog("FCM_Callback_QueryState : Can't find Server(%d) : [%s] [%s] [%d]\n",usServerID,pszUserID,pszRoleID,iOnlineMinutes);
		return;
	}

	if(PEERTYPE_SERVER_GS == pServerInfo->GetServerType() 
		|| PEERTYPE_SERVER_IDS == pServerInfo->GetServerType()
		|| PEERTYPE_SERVER_PS == pServerInfo->GetServerType())
	{
		UINT32 uiOption = 0;

		if(g_iNeedFCM > 0)		// 피로도 시스템 적용 여부 확인
		{
			if(iState == 1004)	// 미성년자 (피로도 시스템 활성 상태이고, 미성년자이면 적용됨)
			{
				uiOption = 1;	// 피로도 적용
			}
			else uiOption = 0;

		}

		CSessionContext* pSessionContext = pServerInfo->GetSocketContext();
		if(pSessionContext)
		{
			CPacketComposer packet(FDS_AM_QUERYSTATE);
			packet << usServerID << (UINT32)iOnlineMinutes<< (UINT32)iOfflineMinutes;
			packet << pUser->GetUserID();
			packet << uiOption;
			CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());
		}
	}
	else
	{
		DebugPrint("FCM_Callback_QueryState : [%s] [%s] [%d] : Server(%d) : !GS\n",pszUserID,pszRoleID,iOnlineMinutes,usServerID);
	}
}

void FCM_Callback_NeedFCM(int iNeedFCM)
{
	DebugPrint("FCM_Callback_NeedFCM : iNeedFCM=[%d]\n",iNeedFCM);

	// iNeedFCM : 0(Don't need Anti-addiction), 1(Need Anti-addiction)
	g_iNeedFCM = iNeedFCM;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int AS_FDS(COnlineUserInfo* pUserInfo,LPVOID pData)
{
	int iType = reinterpret_cast<int>(pData);

	if(!pUserInfo)
	{
		return -1;
	}

	DECLARE_TCHAR(szRoleID,MAX_LEN_ID);
	_stprintf(szRoleID,"%u",pUserInfo->GetUserID());

	TCHAR* pszID = pUserInfo->GetMemberID();
	if(pszID[0] == NULL)
	{
		pszID = pUserInfo->GetID();
		if(pszID[0] == NULL)
		{
			ErrorLog("AS_FDS : pszID=[%s][%s][%s]\n",pszID,szRoleID,pUserInfo->GetIPAddress());
			assert(false && "pszID== NULL");
			//return -1;
		}
		else
			pUserInfo->SetMemberID(pszID);
	}

	if(iType == 1)		// online
	{
		ErrorLog(" FDS_Online : pszID=[%s][%s][%s]",pszID,szRoleID,pUserInfo->GetIPAddress());
		FDS_Online(pszID,szRoleID,pUserInfo->GetIPAddress());
		ErrorLog(" ...[OK]\n");
		pUserInfo->FDS_SetOnline(true);
	}
	else if(iType == 0)	// offline
	{
		ErrorLog(" FDS_Offline : pszID=[%s][%s][%s]",pszID,szRoleID,pUserInfo->GetIPAddress());
		FDS_Offline(pszID,szRoleID,pUserInfo->GetIPAddress());
		ErrorLog(" ...[OK]\n");
		pUserInfo->FDS_SetOnline(false);
	}

	return 0;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


DEFINE_PACKET_PROC(FDS_MA_QUERYSTATE)
{
	DECLARE_TCHAR(szID,MAX_LEN_ID);
	DECLARE_TCHAR(szCharName,MAX_LEN_NAME);
	DECLARE_TCHAR(szIP,LEN_IP);
	DECLARE_TCHAR(szRoleID,MAX_LEN_ID);
	int iOnlineTime = 0;
	int iOfflineTime = 0;

	SERVER_ID usServerID = 0;
	UINT32 uiUserID = 0;
	UINT32 uiCharID = 0;

	GETVALUE(uiUserID);
	GETVALUE(uiCharID);
	GETVALUE(usServerID);
	GETDATA(szID,MAX_LEN_ID);
	GETDATA(szCharName,MAX_LEN_NAME);


	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(!pUser)
	{
		_tcscpy(szIP,"127.0.0.1");
	}
	else
	{
		_tcsncpy(szIP,pUser->GetIPAddress(),LEN_IP);
	}

	_stprintf(szRoleID,"%u",uiUserID);

	ErrorLog(" FDS_QueryStateEx : pszID=[%s][%s][%s]",szID,szRoleID,szIP);
	if(FDS_QueryStateEx(szID,szRoleID,szIP) == 0)
	{
		// success
	}
	ErrorLog(" ...[OK]\n");
}
DEFINE_PACKET_END()