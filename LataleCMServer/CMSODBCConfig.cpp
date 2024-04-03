#include "StdAfx.h"
#include "CMSODBCConfig.h"

CCMSODBCConfig::CCMSODBCConfig(void)
{
	memset(m_szAccountDSN, 0, MAX_PATH);
	memset(m_szGameDSN, 0, MAX_WORLDS*MAX_PATH);
}

CCMSODBCConfig::~CCMSODBCConfig(void)
{
}

bool CCMSODBCConfig::Init(TCHAR* pszPath)
{
	DECLARE_VAR(TCHAR,szIniFile,MAX_PATH);

	_stprintf(szIniFile,"%s%s",pszPath,"Latale_CMS_ODBC.ini");

	TCHAR* pszAccountDBSecion = "AccountDB";
	TCHAR* pszGameDBSecion = "GameDB";
	TCHAR* pszIP = "IP";
	TCHAR* pszID = "ID";
	TCHAR* pszPW = "PW";

	DECLARE_VAR(TCHAR,szDSN,MAX_PATH);
	
	DECLARE_VAR(TCHAR,szIP,50);
	DECLARE_VAR(TCHAR,szID,50);
	DECLARE_VAR(TCHAR,szPW,50);

	// AccountDB
	GetPrivateProfileString(pszAccountDBSecion,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
	GetPrivateProfileString(pszAccountDBSecion,pszID,"",szID,sizeof(szID),szIniFile);
	GetPrivateProfileString(pszAccountDBSecion,pszPW,"",szPW,sizeof(szPW),szIniFile);
	_stprintf(m_szAccountDSN,"DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",szIP,szID,szPW);

	DECLARE_VAR(TCHAR,szGameDBSection,50);

	// GameDB
	for(int i=1; i<MAX_WORLDS+1; i++)
	{
		_stprintf(szGameDBSection,"%s_%d",pszGameDBSecion,i);
		GetPrivateProfileString(szGameDBSection,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
		GetPrivateProfileString(szGameDBSection,pszID,"",szID,sizeof(szID),szIniFile);
		GetPrivateProfileString(szGameDBSection,pszPW,"",szPW,sizeof(szPW),szIniFile);
		if(1 > strlen(szIP) || 1 > strlen(szID) || 1 > strlen(szPW))
		{
			_stprintf(m_szGameDSN[i-1],"");
		}
		else
		{
			_stprintf(m_szGameDSN[i-1],"DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",szIP,szID,szPW);
		}
	}

	return true;
}
