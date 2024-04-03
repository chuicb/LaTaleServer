#pragma once

#include "PacketID.h"

class CCMSODBCConfig
{
private:
	TCHAR m_szAccountDSN[MAX_PATH];
	TCHAR m_szGameDSN[MAX_WORLDS][MAX_PATH];

public:
	CCMSODBCConfig(void);
	~CCMSODBCConfig(void);

public:
	bool Init(TCHAR* pszPath);
	TCHAR* GetAccountDSN() { return m_szAccountDSN; }
	TCHAR* GetGameDSN(int iWID) { if(1 > iWID) return NULL; return m_szGameDSN[iWID-1]; }
	int GetLength_GameDSN(int iWID) { if(1 > iWID) return 0; return (int)strlen(m_szGameDSN[iWID-1]); }

};
