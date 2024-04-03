// Connector2MW.h

#pragma once

#include "ConnectOnly.h"

class CSessionContext;

class CConnector2MW : public CConnectOnly
{
public:
	CConnector2MW(void);
	virtual ~CConnector2MW(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	CSessionContext* Associate(SOCKET sock);

private:

};