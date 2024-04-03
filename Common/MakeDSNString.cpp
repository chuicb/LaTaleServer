// MakeDSNStrig.cpp

#include "StdAfx.h"
#include ".\makedsnstring.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CMakeDSNString::CMakeDSNString(void)
{
	memset(m_szAccountDSN,0,sizeof(m_szAccountDSN));
	memset(m_szGameDSN,0,sizeof(m_szGameDSN));
}

CMakeDSNString::~CMakeDSNString(void)
{
}

bool CMakeDSNString::LoadConfigure(TCHAR* pszIniFolder)
{
#if 1
	// add by zjp 2008-08-18
	DECLARE_VAR(TCHAR,szIniFile,MAX_PATH);

	_stprintf(szIniFile,"%s%s",pszIniFolder,"Latale_ODBC.ini");

	// DB包访 汲沥 贸府
	//{
		TCHAR* pszAccountDBSecion = "AccountDB";
		TCHAR* pszGameDBSecion = "GameDB";
        TCHAR* pszIP = "IP";
        TCHAR* pszDatabase = "DB";
		TCHAR* pszID = "ID";
		TCHAR* pszPW = "PW";

		DECLARE_VAR(TCHAR,szDSN,MAX_PATH);
		
		DECLARE_VAR(TCHAR,szIP,50);
		DECLARE_VAR(TCHAR,szID,50);
		DECLARE_VAR(TCHAR,szPW,50);
        DECLARE_VAR(TCHAR,szDatabase,50);

        // AccountDB
        GetPrivateProfileString(pszAccountDBSecion,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
        GetPrivateProfileString(pszAccountDBSecion,pszID,"",szID,sizeof(szID),szIniFile);
        GetPrivateProfileString(pszAccountDBSecion,pszPW,"",szPW,sizeof(szPW),szIniFile);
        GetPrivateProfileString(pszAccountDBSecion,pszDatabase,"",szDatabase,sizeof(szDatabase),szIniFile);

		if (strlen(szDatabase) > 0)
		{
	        _stprintf(m_szAccountDSN,"DRIVER={SQL Server};SERVER=%s;DATABASE=%s;UID=%s;PWD=%s;",szIP,szDatabase,szID,szPW);
		}
		else
		{
	        _stprintf(m_szAccountDSN,"DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",szIP,szID,szPW);
		}

        // GameDB
        GetPrivateProfileString(pszGameDBSecion,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
        GetPrivateProfileString(pszGameDBSecion,pszID,"",szID,sizeof(szID),szIniFile);
        GetPrivateProfileString(pszGameDBSecion,pszPW,"",szPW,sizeof(szPW),szIniFile);
        GetPrivateProfileString(pszGameDBSecion,pszDatabase,"",szDatabase,sizeof(szDatabase),szIniFile);

		if (strlen(szDatabase) > 0)
		{
	        _stprintf(m_szGameDSN,"DRIVER={SQL Server};SERVER=%s;DATABASE=%s;UID=%s;PWD=%s;",szIP,szDatabase,szID,szPW);
		}
		else
		{
	        _stprintf(m_szGameDSN,"DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",szIP,szID,szPW);
		}
	//}

	return true;
#else
	// remove by zjp 2008-08-18
	DECLARE_VAR(TCHAR,szIniFile,MAX_PATH);

	_stprintf(szIniFile,"%s%s",pszIniFolder,"Latale_ODBC.ini");

	// DB包访 汲沥 贸府
	//{
		TCHAR* pszAccountDBSecion = "AccountDB";
		TCHAR* pszGameDBSecion = "GameDB";
		TCHAR* pszIP = "IP";
        TCHAR* pszDatabase = "DB";
		TCHAR* pszID = "ID";
		TCHAR* pszPW = "PW";

		DECLARE_VAR(TCHAR,szDSN,MAX_PATH);
		
		DECLARE_VAR(TCHAR,szIP,50);
		DECLARE_VAR(TCHAR,szID,50);
		DECLARE_VAR(TCHAR,szPW,50);
        DECLARE_VAR(TCHAR,szDatabase,50);

		// AccountDB
		GetPrivateProfileString(pszAccountDBSecion,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
		GetPrivateProfileString(pszAccountDBSecion,pszID,"",szID,sizeof(szID),szIniFile);
		GetPrivateProfileString(pszAccountDBSecion,pszPW,"",szPW,sizeof(szPW),szIniFile);
        GetPrivateProfileString(pszAccountDBSecion,pszDatabase,"",szDatabase,sizeof(szDatabase),szIniFile);

        _stprintf(m_szAccountDSN,"DRIVER={SQL Server};SERVER=%s;DATABASE=%s;UID=%s;PWD=%s;",szIP,szDatabase,szID,szPW);

		// GameDB
		GetPrivateProfileString(pszGameDBSecion,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
		GetPrivateProfileString(pszGameDBSecion,pszID,"",szID,sizeof(szID),szIniFile);
		GetPrivateProfileString(pszGameDBSecion,pszPW,"",szPW,sizeof(szPW),szIniFile);
        GetPrivateProfileString(pszGameDBSecion,pszDatabase,"",szDatabase,sizeof(szDatabase),szIniFile);

        _stprintf(m_szGameDSN,"DRIVER={SQL Server};SERVER=%s;DATABASE=%s;UID=%s;PWD=%s;",szIP,szDatabase,szID,szPW);

	//}

	return true;
#endif
}

bool CMakeDSNString::LoadConfigureEx(TCHAR* pszIniFolder)
{
	DECLARE_VAR(TCHAR,szIniFile,MAX_PATH);

	_stprintf(szIniFile,"%s%s",pszIniFolder,"Latale_ODBC.ini");

	// DB包访 汲沥 贸府
	//{
		TCHAR* pszSecion = "GamePot";
		TCHAR* pszIP = "IP";
		TCHAR* pszID = "ID";
		TCHAR* pszPW = "PW";

		DECLARE_VAR(TCHAR,szDSN,MAX_PATH);

		DECLARE_VAR(TCHAR,szIP,50);
		DECLARE_VAR(TCHAR,szID,50);
		DECLARE_VAR(TCHAR,szPW,50);

		GetPrivateProfileString(pszSecion,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
		GetPrivateProfileString(pszSecion,pszID,"",szID,sizeof(szID),szIniFile);
		GetPrivateProfileString(pszSecion,pszPW,"",szPW,sizeof(szPW),szIniFile);

		_stprintf(szDSN,"DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",szIP,szID,szPW);

		m_mapDSNList.insert(mapDSNList::value_type(pszSecion,szDSN));

		TCHAR* pszSecion2 = "GamePot_Billing";
		
		GetPrivateProfileString(pszSecion2,pszIP,"127.0.0.1",szIP,sizeof(szIP),szIniFile);
		GetPrivateProfileString(pszSecion2,pszID,"",szID,sizeof(szID),szIniFile);
		GetPrivateProfileString(pszSecion2,pszPW,"",szPW,sizeof(szPW),szIniFile);

		_stprintf(szDSN,"DRIVER={SQL Server};SERVER=%s;UID=%s;PWD=%s;",szIP,szID,szPW);

		m_mapDSNList.insert(mapDSNList::value_type(pszSecion2,szDSN));


	//}

	return true;
}

TCHAR* CMakeDSNString::GetDSN(TCHAR* pszSection)
{
	TCHAR* pszDSN = NULL;

	mapDSNList::iterator pos = m_mapDSNList.find(pszSection);
	if(pos != m_mapDSNList.end())
	{
		pszDSN = (TCHAR*)((*pos).second).c_str();
	}

	return pszDSN;
}
