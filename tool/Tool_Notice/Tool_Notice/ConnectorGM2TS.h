#pragma once


#include "Connector.h"

class CConnectorGM2TS : public CConnector
{
public:
	CConnectorGM2TS(void);
	virtual ~CConnectorGM2TS(void);


	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD dwEvent);
	virtual int OnClose(DWORD dwEvent);

	static void DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis);

	void SetServerInfo(TCHAR* pszIP, USHORT usPort,HTREEITEM hItem);
	HTREEITEM GetTreeItemHandle(){return m_hItem;}

	TCHAR* GetIP(){return (TCHAR*)m_sIP.c_str();}
	USHORT GetPort(){return m_usPort;}

private:
	string m_sIP;
	USHORT m_usPort;
	HTREEITEM m_hItem;
};
