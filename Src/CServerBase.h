// CServerBase.h: interface for the CServerBase class.
//
//////////////////////////////////////////////////////////////////////


#pragma once

#include "basetypes.h"
#include "packetID.h"
#include "CVersion.h"

class CServerBase  
{
public:
	bool IsRunning(const TCHAR* pServerName);

	bool FindServerInstance(const TCHAR* pServerName);

	SERVER_PORT GetServerPort() const;
	SERVER_MODE GetServerMode() const;
	SERVER_ID GetServerID() const;
	const TCHAR* GetServerName() const {return m_ServerName;};

	void SetServerMode(const SERVER_MODE serverMode);
	void SetServerPort(const SERVER_PORT serverPort);
	void SetServerName(const TCHAR* lpszName);

	bool IsDebugMode(){return GetServerMode() == SERVERMODE_DEBUG;};

	void ParseCommandLine(int argc,char* argv[]);

	CServerBase(SERVER_ID id = 0);
	virtual ~CServerBase();

protected:
	TCHAR		m_ServerName[MAX_PATH];
	SERVER_ID	m_ServerID;
	SERVER_MODE	m_ServerMode;
	SERVER_PORT m_ServerPort;
	INT16		m_MaxClientCount;
	CVersion	m_Version;

	HANDLE		m_Mutex;			// 동일 ServerName를 갖는 인스턴스가 없도록 함
};


/*
command line option

	/mode <Debug|Service>	: ServerMode = Debug or Service
	/id <serverID>			: SeverID
	/name <ServerName>		: ServerName
*/