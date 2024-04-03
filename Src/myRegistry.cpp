/ myRegistry.cpp

#include "StdAfx.h"
#include "myRegistry.h"

CmyRegistry::CmyRegistry()
{
}

CmyRegistry::~CmyRegistry()
{
}

bool CmyRegistry::SetString(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,TCHAR* pszValue,DWORD dwLen)
{
	HKEY hRegKey;
	LONG lResult = ERROR_SUCCESS;

	lResult = RegOpenKeyEx(hKey,pszSubKey,0,KEY_WRITE,&hRegKey);
	if(lResult != ERROR_SUCCESS)
	{
		return false;
	}
	lResult = RegSetValueEx(hRegKey,pszValueName,0,REG_SZ,(LPBYTE)pszValue,dwLen);

	RegCloseKey(hRegKey);

	return lResult==ERROR_SUCCESS?true:false;
}


bool CmyRegistry::GetString(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,TCHAR* pszValue,DWORD& dwLen)
{
	HKEY hRegKey;
	LONG lResult = ERROR_SUCCESS;
	DWORD dwType = REG_SZ;

	lResult = RegOpenKeyEx(hKey,pszSubKey,0,KEY_READ,&hRegKey);
	if(lResult != ERROR_SUCCESS)
	{
		return false;
	}
	lResult = RegQueryValueEx(hRegKey,pszValueName,NULL,&dwType,(LPBYTE)pszValue,&dwLen);

	RegCloseKey(hRegKey);

	return lResult==ERROR_SUCCESS?true:false;
}


bool CmyRegistry::SetDWord(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,DWORD dwValue)
{
	HKEY hRegKey;
	LONG lResult = ERROR_SUCCESS;
	DWORD dwLen = sizeof(dwValue);

	lResult = RegOpenKeyEx(hKey,pszSubKey,0,KEY_WRITE,&hRegKey);
	if(lResult != ERROR_SUCCESS)
	{
		return false;
	}
	lResult = RegSetValueEx(hRegKey,pszValueName,0,REG_DWORD,(LPBYTE)&dwValue,dwLen);

	RegCloseKey(hRegKey);

	return lResult==ERROR_SUCCESS?true:false;
}


bool CmyRegistry::GetDWord(HKEY hKey,TCHAR* pszSubKey,TCHAR* pszValueName,DWORD& dwValue)
{
	HKEY hRegKey;
	LONG lResult = ERROR_SUCCESS;
	DWORD dwType = REG_DWORD;
	DWORD dwLen = sizeof(dwValue);

	dwValue = 0;

	lResult = RegOpenKeyEx(hKey,pszSubKey,0,KEY_READ,&hRegKey);
	if(lResult != ERROR_SUCCESS)
	{
		return false;
	}
	lResult = RegQueryValueEx(hRegKey,pszValueName,NULL,&dwType,(LPBYTE)&dwValue,&dwLen);

	RegCloseKey(hRegKey);

	return lResult==ERROR_SUCCESS?true:false;
}