// LataleFDSLib.cpp 
//

// Fatigue Degree System


#include "stdafx.h"
#include "LataleFDSLib.h"

#ifdef _LATALE_FATIGUE_SHANDA
	#include "Shanda/FCMsdkBase.h"
	#pragma comment(lib,"fcmsdk.lib")
	CFCMSDKBase* g_pFCMSDK = NULL;
#else
#endif


BOOL APIENTRY DllMain( HANDLE hModule,DWORD  ul_reason_for_call,LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
		case DLL_PROCESS_DETACH:
			break;
	}
    return TRUE;
}

int FCM_Callback_Notice(const char* pszUserID, const char* pszRoleID,int iOnlineMinutes,int iOfflineMinutes)
{
	// ppszUserID : 계정
	// pszRoleID : role name
	// iMimutes : 현재 접속 시간(분단위)

	int iReturn = 1010;


	// 1000 : offline
	// 1010 : success
	// 1011 : system error
	// 1012 : parameter error

	return iReturn;
}

void FCM_Callback_NeedFCM(int iNeedFCM)
{
	//printf("call back iNeedFCM %d\n",iNeedFCM);
}

void FCM_Callback_QueryState(const char* pszUserID, const char* pszRoleID,int iState ,int iOnlineMinutes,int iOfflineMinutes)
{
	//printf("call back query id [%s] role [%s] state [%d] ontime:[%d] offtime:[%d]\n",pszUserID, pszRoleID,istate ,iOnlineMinutes,iOfflineMinutes);
}

USING_EXTERN_C LATALEFDSLIB_API int FDS_Init(FN_CALLBACK_FATIGUE_NEED_REGISTER pfnNeedRegister,FN_CALLBACK_FATIGUE_NOTICE pfnNotice,FN_CALLBACK_FATIGUE_QUERYSTATE pfnQueryState,TCHAR* pszIniFile)
{
#ifdef _LATALE_FATIGUE_SHANDA
	ErrorLog("LATALE_FATIGUE_SHANDA >>\n");

#ifndef _DEBUG
	unsigned short usGameType = 0;
	unsigned short usAreaCode = 0;
	unsigned short usServerCode = 0;


	// configure.ini
	if(pszIniFile)
	{
		TCHAR* pszSection_FDS = "FDS";

		int iCheck = -1;
		iCheck = GetPrivateProfileInt(pszSection_FDS,"GameType",iCheck,pszIniFile);
		if(iCheck <= 0)
		{
			WritePrivateProfileString(pszSection_FDS,"GameType","39",pszIniFile);
			WritePrivateProfileString(pszSection_FDS,"AreaCode","1",pszIniFile);
			WritePrivateProfileString(pszSection_FDS,"ServerCode","1",pszIniFile);
		}

		usGameType = GetPrivateProfileInt(pszSection_FDS,"GameType",usGameType,pszIniFile);
		usAreaCode = GetPrivateProfileInt(pszSection_FDS,"AreaCode",usAreaCode,pszIniFile);
		usServerCode = GetPrivateProfileInt(pszSection_FDS,"ServerCode",usServerCode,pszIniFile);
	}
	else
	{
		ErrorLog("FDS : NOT SUPPORT : INI_FDS=[%d][%d][%d]\n",usGameType,usAreaCode,usServerCode);
		return 0;
	}
#else
	unsigned short usGameType = 39;
	unsigned short usAreaCode = 1;
	unsigned short usServerCode = 1;
#endif

	// 기본 callback function 설정
	if(!pfnNeedRegister)
		pfnNeedRegister = FCM_Callback_NeedFCM;
	if(!pfnNotice)
		pfnNotice = FCM_Callback_Notice;
	if(!pfnQueryState)
		pfnQueryState = FCM_Callback_QueryState;

	g_pFCMSDK = CreateSDKInstance();
	if(g_pFCMSDK)
	{
		bool bOK = g_pFCMSDK->initFCMSDK(usGameType,usAreaCode,usServerCode,pfnNotice,pfnNeedRegister,pfnQueryState);
		if(!bOK)
		{
			ErrorLog("FDS_Init : CFCMSDKBase::initFCMSDK() failed.\n");
			return -1;
		}
	}
#else
	ErrorLog("LATALE_FATIGUE_ACTOZ >>\n");
#endif

	return 0;
}

USING_EXTERN_C LATALEFDSLIB_API int FDS_Exit(void)
{
	return 0;
}

USING_EXTERN_C LATALEFDSLIB_API int FDS_Online(const char* pszUserID, const char* pszRoleID, const char *pszIP)
{
#ifdef _LATALE_FATIGUE_SHANDA

	if(!g_pFCMSDK) return -2;

	// 로그인
	// return value : 1010(success),1011(system error),10012(parameter error)
	int iReturn = g_pFCMSDK->FCMIDOnline(pszUserID,pszRoleID,pszIP);
	if(iReturn == 1010)
		return 0;
	else
	{
		ErrorLog("FCMIDOnline() : ErrorCode=[%d] [%s][%s][%s]\n",iReturn,pszUserID,pszRoleID,pszIP);
		return -1;
	}

#else
#endif
	return 0;
}

USING_EXTERN_C LATALEFDSLIB_API int FDS_Offline(const char* pszUserID, const char* pszRoleID, const char *pszIP)
{
#ifdef _LATALE_FATIGUE_SHANDA

	if(!g_pFCMSDK) return -2;

	// 로그아웃
	// return value : 1010(success),1011(system error),10012(parameter error)
	int iReturn = g_pFCMSDK->FCMIDOffline(pszUserID, pszRoleID,pszIP);
	if(iReturn == 1010)
		return 0;
	else
	{
		ErrorLog("FCMIDOffline() : ErrorCode=[%d] [%s][%s][%s]\n",iReturn,pszUserID,pszRoleID,pszIP);
		return -1;
	}

#else
#endif
	return 0;
}

USING_EXTERN_C LATALEFDSLIB_API int FDS_QueryState(const char* pszUserID, const char* pszRoleID, const char *pszIP, int& iOnlineTime, int& iOfflineTime)
{
	iOnlineTime = 0;
	iOfflineTime = 0;

#ifdef _LATALE_FATIGUE_SHANDA

	if(!g_pFCMSDK) return -2;

	// GM이나 시스템에서 강제로 특정 유저의 접속 시간 확인 용도로 사용
	// return value : 1000(offline),1001(관리대상 아님,피로도 신청을 하지 않은 자),1002(주민번호 부정확유저),1003(성인),1004(미성년자),1011(system error),10012(parameter error)

	int iReturn = g_pFCMSDK->FCMQueryState(pszUserID, pszRoleID,pszIP,&iOnlineTime,&iOfflineTime);
	if(iReturn == 1011 || iReturn == 1012)
	{
		ErrorLog("FCMQueryState() : ErrorCode=[%d] [%s][%s][%s] [%d]\n",iReturn,pszUserID,pszRoleID,pszIP,iOnlineTime);
		iOnlineTime = 0;
		iOfflineTime = 0;

		return -1;
	}

#else
#endif
	return 0;
}


USING_EXTERN_C LATALEFDSLIB_API int FDS_QueryStateEx(const char* pszUserID, const char* pszRoleID, const char *pszIP)
{
#ifdef _LATALE_FATIGUE_SHANDA

	if(!g_pFCMSDK) return -2;

	// GM이나 시스템에서 강제로 특정 유저의 접속 시간 확인 용도로 사용
	// return value : 1000(offline),1001(관리대상 아님),1002(주민번호 부정확유저),1003(성인),1004(미성년자),1011(system error),10012(parameter error)

	int iReturn = g_pFCMSDK->FCMQueryStateNoBlock(pszUserID, pszRoleID,pszIP);
	if(iReturn == 1011 || iReturn == 1012)
	{
		ErrorLog("FCMQueryStateEx() : ErrorCode=[%d] [%s][%s][%s]\n",iReturn,pszUserID,pszRoleID,pszIP);
		return -1;
	}

#else
#endif
	return 0;
}
