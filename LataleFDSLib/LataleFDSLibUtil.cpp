// LataleFDSUtil.cpp

#include "StdAfx.h"
#include <tchar.h>
#include <stdio.h>
#include <Windows.h>

#include "LataleFDSLib.h"

typedef int (*FDS_INIT)(FN_CALLBACK_FATIGUE_NEED_REGISTER,FN_CALLBACK_FATIGUE_NOTICE,FN_CALLBACK_FATIGUE_QUERYSTATE,TCHAR* pszIniFile);
typedef int (*FDS_EXIT)();
typedef int (*FDS_ONLINE)(const char* pszUserID, const char* pszRoleID, const char *pszIP);
typedef int (*FDS_OFFLINE)(const char* pszUserID, const char* pszRoleID, const char *pszIP);
typedef int (*FDS_QUERYSTATE_EX)(const char* pszUserID, const char* pszRoleID, const char *pszIP);
typedef int (*FDS_QUERYSTATE)(const char* pszUserID, const char* pszRoleID, const char *pszIP,int& iOnlineTime,int& iOfflineTime);


HMODULE g_hModuleForLFDS = NULL;

FDS_INIT			g_pfnInit			= NULL;
FDS_EXIT			g_pfnExit			= NULL;
FDS_ONLINE			g_pfnOnline			= NULL;
FDS_OFFLINE			g_pfnOffline		= NULL;
FDS_QUERYSTATE_EX	g_pfnQueryStateEx	= NULL;
FDS_QUERYSTATE		g_pfnQueryState		= NULL;


USING_EXTERN_C int FDS_Init(FN_CALLBACK_FATIGUE_NEED_REGISTER pfnNeedRegister,FN_CALLBACK_FATIGUE_NOTICE pfnNotice,FN_CALLBACK_FATIGUE_QUERYSTATE pfnQueryState,TCHAR* pszIniFile)
{
	TCHAR szDLL[MAX_PATH];

#ifdef _DEBUG
	_stprintf(szDLL,_T("LFDSd.DAT"));
#else
	_stprintf(szDLL,_T("LFDS.DAT"));
#endif
	g_hModuleForLFDS = LoadLibrary(szDLL);
	if(!g_hModuleForLFDS)
	{
		DWORD dwError = GetLastError();
		ErrorLog("LFDS NOT SUPPORT : FDS_Init() : errCode=[%d] [%s]\n",dwError,szDLL);

		// Fatigue Degree System ¹ÌÀû¿ë

		return 0;
	}
	g_pfnInit		= (FDS_INIT)GetProcAddress(g_hModuleForLFDS,"FDS_Init");
	if(!g_pfnInit) goto end_1;

	g_pfnExit		= (FDS_EXIT)GetProcAddress(g_hModuleForLFDS,"FDS_Exit");
	if(!g_pfnExit) goto end_1;
	
	g_pfnOnline		= (FDS_ONLINE)GetProcAddress(g_hModuleForLFDS,"FDS_Online");
	if(!g_pfnOnline) goto end_1;
	
	g_pfnOffline	= (FDS_OFFLINE)GetProcAddress(g_hModuleForLFDS,"FDS_Offline");
	if(!g_pfnOffline) goto end_1;
	
	g_pfnQueryState	= (FDS_QUERYSTATE)GetProcAddress(g_hModuleForLFDS,"FDS_QueryState");
	if(!g_pfnQueryState) goto end_1;

	g_pfnQueryStateEx	= (FDS_QUERYSTATE_EX)GetProcAddress(g_hModuleForLFDS,"FDS_QueryStateEx");
	if(!g_pfnQueryStateEx) goto end_1;

	return g_pfnInit(pfnNeedRegister,pfnNotice,pfnQueryState,pszIniFile);

end_1:

	FDS_Exit();

	return -1;
}

USING_EXTERN_C int FDS_Online(const char* pszUserID, const char* pszRoleID, const char *pszIP)
{
	if(!g_pfnOnline) return 0;
	return g_pfnOnline(pszUserID,pszRoleID,pszIP);
}

USING_EXTERN_C int FDS_Offline(const char* pszUserID, const char* pszRoleID, const char *pszIP)
{
	if(!g_pfnOffline) return 0;
	return g_pfnOffline(pszUserID,pszRoleID,pszIP);
}

USING_EXTERN_C int FDS_QueryState(const char* pszUserID, const char* pszRoleID, const char *pszIP,int& iOnlineTime,int& iOfflineTime)
{
	if(!g_pfnQueryState) return 0;
	return g_pfnQueryState(pszUserID,pszRoleID,pszIP,iOfflineTime,iOfflineTime);
}

USING_EXTERN_C int FDS_QueryStateEx(const char* pszUserID, const char* pszRoleID, const char *pszIP)
{
	if(!g_pfnQueryStateEx) return 0;
	return g_pfnQueryStateEx(pszUserID,pszRoleID,pszIP);
}

USING_EXTERN_C int FDS_Exit()
{
	if(g_pfnExit)
		g_pfnExit();

	if(g_hModuleForLFDS)
	{
		FreeLibrary(g_hModuleForLFDS);
		g_hModuleForLFDS = NULL;
	}
	return 0;
}
