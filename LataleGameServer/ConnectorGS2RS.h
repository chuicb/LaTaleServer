// ConnectorGS2MS.h

#pragma once

#include "Connector.h"

struct CPacketMsg;
#include "CPacketProcManager.h"

class CConnectorGS2RS : public CConnector
{
public:
	CConnectorGS2RS(void);
	virtual ~CConnectorGS2RS(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	static void DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis);
	void RegisterFunction();

	void SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType);
	USHORT GetServerID(){ return m_usServerID; };

private:
	USHORT	m_usWorldID;
	USHORT	m_usServerID;
	TCHAR	m_szLocalIP[LEN_IP+1];
	TCHAR	m_szPublicIP[LEN_IP+1];
	USHORT	m_usPort;
	int		m_iServerType;
};

DECLARE_PACKET_PROC(RG_REGISTER_SERVER);
DECLARE_PACKET_PROC(CHATROOM_RG_ROOMINFO_CHECK);
//DECLARE_PACKET_PROC(CHATROOM_RG_RESERVE);
DECLARE_PACKET_PROC(CHATROOM_RG_RESULT);
DECLARE_PACKET_PROC(CHATROOM_RG_MODIFY);
//DECLARE_PACKET_PROC(CHATROOM_RG_OUT);
//DECLARE_PACKET_PROC(CHATROOM_RG_INVITE);
DECLARE_PACKET_PROC(CHATROOM_RG_ROOMLIST);
DECLARE_PACKET_PROC(CHATROOM_RG_USERLIST);
DECLARE_PACKET_PROC(CHATROOM_RG_OBJECT);
DECLARE_PACKET_PROC(CHATROOM_RG_OBJECT_MODIFY);
DECLARE_PACKET_PROC(CHATROOM_RG_OBJECT_DESTROY);