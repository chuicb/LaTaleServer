#include "stdafx.h"

class CLataleWorkerThread4Room;

#include "ServerTemplate2.h"
#include "ServerMainThread.h"

class CLataleRoomServerApp : public CServerTemplate2<CLataleWorkerThread4Room> 
{
public :

	CLataleRoomServerApp();
	~CLataleRoomServerApp();

	virtual bool OnStartup();
	virtual bool OnCleanup();

	bool LoadConfigure(TCHAR* pszIniFilePath);

private:
	CServerMainThread		m_ServerMainThread;
	//CODBC4GameDB			m_GameDB;
	//CODBC4UserDB			m_UserDB;
};