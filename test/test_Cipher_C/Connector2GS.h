// Connector2GS.h

#pragma once

#include "Connector.h"

struct CPacketMsg;

class CConnector2GS : public CConnector
{
public:
	CConnector2GS(void);
	virtual ~CConnector2GS(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	virtual LPVOID GetThis(){return this;}

	static void DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis);

private:

	int m_nTest;

};