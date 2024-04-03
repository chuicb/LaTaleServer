// Connector4Server.h

#pragma once

#include "Connector.h"

struct CPacketMsg;

class CConnector4Server : public CConnector
{
public:
	CConnector4Server(void);
	virtual ~CConnector4Server(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	static void DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis);

	void SetServerInfo(USHORT sid){m_usServerID = sid;}

private:
	USHORT	m_usServerID;
};