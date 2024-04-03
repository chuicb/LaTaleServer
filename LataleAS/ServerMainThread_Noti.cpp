// ServerMainThread_Noti.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "../LataleFDSLib/LataleFDSLib.h"

extern int AS_FDS(COnlineUserInfo* pUserInfo,LPVOID pData);
extern int FCM_Callback(const char* pszUserID, const char* pszRoleID,int iMinutes);


// 현재는 ChannelIn 상태에서 FDS 만 처리한다.

DEFINE_PACKET_PROC(CHANNEL_MA_IN)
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
		_tcsncpy(pUser->GetUserInfoData()->szID,szID,MAX_LEN_ID);
		_tcsncpy(pUser->GetUserInfoData()->szCharName,szCharName,MAX_LEN_NAME);
	}

	// 2007.10.29 dhpark 피로도 로그인/로그아웃을 유저인정보관리에서 하도록 변경합니다.
	// online
	//AS_FDS(pUser,(LPVOID)1);
}
DEFINE_PACKET_END()



DEFINE_PACKET_PROC(CHANNEL_MA_OUT)
{
	SERVER_ID usServerID = 0;
	UINT32 uiUserID = 0;
	UINT32 uiCharID = 0;

	GETVALUE(uiUserID);
	GETVALUE(uiCharID);
	GETVALUE(usServerID);


	COnlineUserInfo* pUser = GetOnlineUserListManager()->Find(uiUserID);
	if(pUser)
	{
		// 2007.10.29 dhpark 피로도 로그인/로그아웃을 유저인정보관리에서 하도록 변경합니다.
		// offline
		//AS_FDS(pUser,(LPVOID)0);
	}
}
DEFINE_PACKET_END()