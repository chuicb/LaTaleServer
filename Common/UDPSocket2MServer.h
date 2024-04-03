// UDPSocket2MServer.h

#pragma once

#include "Socket4UDP.h"

#include "LockObject.h"
#include "ServerStatisticsManager.h"

class CUDPSocket2MServer : public CSocket4UDP
{
public:
	CUDPSocket2MServer(void);
	virtual ~CUDPSocket2MServer(void);

	int Send_G2M_ServerStatisticsInfo(SERVER_STATISTICS_INFO* pServerStatInfo);
	int Send_G2M_ServerInfo(SERVER_INFO* pServerInfo);

	int SendData(TCHAR* pszData,int nLen);

	void SetPeriod4SendServerStatus(DWORD dwTime = 10000)
	{
		m_dwSendPeriod = dwTime;
	}
	DWORD GetPeriod4SendServerStatus(){return m_dwSendPeriod;}

	void SetPeerInfo(TCHAR* pszPeerIP,USHORT usPeerPort);
	TCHAR* GetPeerIP(){return m_szPeerIPAddress;}
	USHORT GetPeerPort(){return m_usPeerPort;}

private:
	DWORD m_dwSendPeriod;
	TCHAR m_szPeerIPAddress[20];
	USHORT m_usPeerPort;
};
