// myRegistry.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CmyRegistry
// Comment     : Registry 처리 클래스
//
// Creation    : hoshim 2006-05-17 오전 11:50:00
//***************************************************************************

#pragma once

class CmyRegistry
{
public:

	CmyRegistry();
	virtual ~CmyRegistry();

	bool GetString(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,TCHAR* pszValue,DWORD& dwLen);
	bool SetString(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,TCHAR* pszValue,DWORD dwLen);
	bool GetDWord(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,DWORD& dwValue);
	bool SetDWord(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,DWORD dwValue);

};


/*
 *	

 usage:

	CmyRegistry mm;
	char buf[MAX_PATH];
	DWORD dwLen = MAX_PATH;

	TCHAR* pszSubKey = "SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters";

	mm.GetString(HKEY_LOCAL_MACHINE,pszSubKey,"DhcpDomain",buf,dwLen);

	DWORD dwValue = 0;
	mm.SetDWord(HKEY_LOCAL_MACHINE,pszSubKey,"MaxUserPort",8888);
	mm.GetDWord(HKEY_LOCAL_MACHINE,pszSubKey,"MaxUserPort",dwValue);


 */