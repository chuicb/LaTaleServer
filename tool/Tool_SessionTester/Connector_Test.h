#pragma once

#include "ConnectOnly.h"

class CConnector_Test : public CConnectOnly
{
public:
	CConnector_Test(void);
	virtual ~CConnector_Test(void);


	virtual bool OnConnect();
	virtual bool OnClose();

	void SetSessionID(DWORD dwSessionID){m_dwSessionID = dwSessionID;}
	DWORD GetSessionID(){return m_dwSessionID;}


	void SendPacket_Test(CSessionContext* pSessionContext);

private:
	DWORD m_dwSessionID;

};
