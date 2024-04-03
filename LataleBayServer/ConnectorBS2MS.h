// ConnectorBS2MS.h

#pragma once

#include "Connector.h"

struct CPacketMsg;
#include "PacketProcDefines.h"
#include "CPacketProcManager.h"

class CConnectorBS2MS : public CConnector
{
public:
	CConnectorBS2MS(void);
	virtual ~CConnectorBS2MS(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	static void DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis);
	void RegisterFunction();

	void SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType);

private:
	USHORT	m_usWorldID;
	USHORT	m_usServerID;
	TCHAR	m_szLocalIP[LEN_IP+1];
	TCHAR	m_szPublicIP[LEN_IP+1];
	USHORT	m_usPort;
	int		m_iServerType;


};
//

DECLARE_PACKET_PROC2(MG_REGISTER_SERVER) ;
