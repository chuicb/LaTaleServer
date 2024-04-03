// ConnectorGS2MS.h

#pragma once

#include "Connector.h"

struct CPacketMsg;
#include "CPacketProcManager.h"

class CConnectorGS2BS : public CConnector
{
public:
	CConnectorGS2BS(void);
	virtual ~CConnectorGS2BS(void);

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

DECLARE_PACKET_PROC(BG_REGISTER_SERVER) ;
DECLARE_PACKET_PROC(AUCTION_BG_SEARCH) ;
DECLARE_PACKET_PROC(AUCTION_BG_START) ;
DECLARE_PACKET_PROC(AUCTION_BG_BID_REQ) ;
DECLARE_PACKET_PROC(AUCTION_BG_BUYOUT_REQ) ;
DECLARE_PACKET_PROC(AUCTION_BG_CANCEL) ;
DECLARE_PACKET_PROC(AUCTION_BG_INFO_4BIDDER);
DECLARE_PACKET_PROC(AUCTION_BG_INFO_4SELLER);
DECLARE_PACKET_PROC(AUCTION_BG_SELLLIST);
DECLARE_PACKET_PROC(AUCTION_BG_BIDLIST);
