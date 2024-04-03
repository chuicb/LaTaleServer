#include "stdafx.h"

class CLataleWorkerThread4Bay;

#include "ServerTemplate2.h"
#include "ServerMainThread.h"
#include "ODBC4GameDB.h"
#include "ODBC4AccountDB.h"
#include "../LataleGameServer/OSPConnectorThread.h"

class CLataleBayServerApp : public CServerTemplate2<CLataleWorkerThread4Bay> 
{
public :

	CLataleBayServerApp();
	~CLataleBayServerApp();

	virtual bool OnStartup();
	virtual bool OnCleanup();

	bool LoadConfigure(TCHAR* pszIniFilePath);

private:
	CServerMainThread		m_ServerMainThread;
	COSPConnectorThread		m_OSPConnectorThread;
	CODBC4GameDB			m_GameDB;
};