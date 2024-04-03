// ConnectorThread.h

#pragma once

#include "Thread.h"
#include "Connector.h"

#ifndef LEN_IP
	#define LEN_IP	16
#endif

class CConnectorThread : public CThread
{
public:
	CConnectorThread(void);
	virtual ~CConnectorThread(void);

	bool OnStartup();
	bool OnCleanup();

	void SetPeerInfo(TCHAR* pszIP,USHORT usPort);

	void Update();

	DWORD WINAPI ThreadProc(LPVOID lpData);	

	CConnector& GetConnector(){return m_Connector;}

private:
	CConnector			m_Connector;
	DWORD				m_dwRunPeriodTime;
	DWORD				m_dwRetryPeriodForReconnect;

	TCHAR				m_szPeerIP[LEN_IP];
	USHORT				m_usPort;
};

extern DWORD WINAPI ConnectorThreadProc_(LPVOID lpData);
extern int ConnectorCallbackProc_(TCHAR* pszBuffer,int nReceivedBytes);		// return value : bytes to precessed



/*
	if(!m_ConnectorThread.Create(ConnectorThreadProc_,(LPVOID)&m_ConnectorThread))
		return false;
	m_ConnectorThread.SetPeerInfo((TCHAR*)g_sOSPServerIP.c_str(),g_OSPServerPort);
	m_ConnectorThread.GetConnector().SetCallbackFunc(ConnectorCallbackProc_);
	m_ConnectorThread.Run();

	//...


	m_ConnectorThread.Stop();
	m_ConnectorThread.WaitForStop(3000L);


*/