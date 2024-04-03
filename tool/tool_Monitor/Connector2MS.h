// Connector2MS.h

#pragma once

#include "myAsynchSocket4Client.h"

class CConnector2MS : public CmyAsynchSocket4Client
{
public:
	CConnector2MS(void);
	virtual ~CConnector2MS(void);

	bool Init();
	bool Exit();

	virtual int OnConnect(DWORD Event);
	virtual int OnClose(DWORD Event);

	CALLBACK_RECV_FN GetCallback(){return OnReceivedPacketEx;}

	static int DispatchPacketChunk(TCHAR* pszBuf,int nReceived,LPVOID pThis);
	static int OnReceivedPacketEx(TCHAR* pszBuf,int nReceived,LPVOID pThis);

	void SetServerInfo(USHORT wid,USHORT sid,TCHAR* pszLocalIP,TCHAR* pszPublicIP,USHORT uiPort,int iServerType);

private:
	USHORT	m_usWorldID;
	USHORT	m_usServerID;
	TCHAR	m_szLocalIP[50];
	TCHAR	m_szPublicIP[50];
	USHORT	m_usPort;
	int		m_iServerType;
};