// ConnectorTS2MS.h

#pragma once

#include "Connector.h"

struct CPacketMsg;

class CConnectorTS2MS : public CConnector
{
public:
	CConnectorTS2MS(void);
	virtual ~CConnectorTS2MS(void);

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
};