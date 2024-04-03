// Connector4MGMTServer.h

#pragma once

#include "myAsynchSocket4Client.h"

class CConnector4MGMTServer : public CmyAsynchSocket4Client
{
public:
	CConnector4MGMTServer(void);
	virtual ~CConnector4MGMTServer(void);

	bool Init(TCHAR* pszIPAddress,u_short usPort);
	bool Exit();

	bool Connect2MGMTServer(TCHAR* pszServerName,TCHAR* pszLocalIP,SERVER_PORT serverPort);

private:

	static CConnector4MGMTServer* m_pInstance;

	CConnector4MGMTServer(const CConnector4MGMTServer&);				// 복사본 생성 방지
	CConnector4MGMTServer& operator=(const CConnector4MGMTServer&);		// 대입에 의한 생성 방지

public:
	static CConnector4MGMTServer* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CConnector4MGMTServer;
		}
		return m_pInstance;
	}

	static int OnReceivedPacket(TCHAR* pszBuf,int nReceived);
};

#define GetConnector4MGMTServer() (CConnector4MGMTServer::GetInstance())
