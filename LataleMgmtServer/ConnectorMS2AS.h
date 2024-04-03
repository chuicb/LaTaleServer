// ConnectorMS2AS.h

#pragma once


#include "Connector.h"


class CConnectorMS2AS  : public CConnector
{
public:
	CConnectorMS2AS(void);
	virtual ~CConnectorMS2AS(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	static void DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis);

	void SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType);

private:
	USHORT	m_usWorldID;
	USHORT	m_usServerID;
	TCHAR	m_szLocalIP[LEN_IP+1];
	TCHAR	m_szPublicIP[LEN_IP+1];
	USHORT	m_usPort;
	int		m_iServerType;


	bool	m_bRegistered;
};
