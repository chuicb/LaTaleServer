// MakeDSNStrig.h
#pragma once

class CMakeDSNString
{
public:
	CMakeDSNString(void);
	virtual ~CMakeDSNString(void);

	bool LoadConfigure(TCHAR* pszIniFolder);
	bool LoadConfigureEx(TCHAR* pszIniFolder);

	TCHAR* GetAccountDSN(){return m_szAccountDSN;}
	TCHAR* GetGameDSN(){return m_szGameDSN;}

	TCHAR* GetDSN(TCHAR* pszSection);

private:
	TCHAR m_szAccountDSN[MAX_PATH];
	TCHAR m_szGameDSN[MAX_PATH];

	//<section,dsn>
	typedef std::map<string,string> mapDSNList;
	mapDSNList m_mapDSNList;
};


/*
 *	

 [AccountDB]
 IP = 192.168.74.241
 ID = userLatale_dbAccount
 PW = abio

 [GameDB]
 IP = 192.168.74.241
 ID = userLatale
 PW = abio


 */