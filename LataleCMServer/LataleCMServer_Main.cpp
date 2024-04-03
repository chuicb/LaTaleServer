// LataleCMServer_Main.cpp

#include "stdafx.h"
#include "Util.h"

#include "StringTable.h"

#include "CMServerApp.h"

#include "../LataleAtzChecker/LataleAtzChecker.h"

extern TCHAR g_szRootPath[MAX_PATH];
extern TCHAR g_szIniFilePath[MAX_PATH];

CCMServerApp g_app;

int LataleMCServer_Init()
{
	if(!Latale_AtzCheck())
	{
		return -1;
	}

	GetCurrentDir(g_szRootPath);
	_tcscpy(g_szIniFilePath,g_szRootPath);
	_tcscat(g_szIniFilePath,STRING_INI_FILE);

	DebugInit();

	return 0;
}
