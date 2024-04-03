// ConnectorThread2.h
/*
 *	
	등록된 다중 connector들에 대한 송수신 처리 담당

 */



#pragma once

#include "myAsynchSocket4Client.h"
#include "Thread.h"

#ifndef LEN_IP
	#define LEN_IP	16
#endif

#define MAX_CONNECT	20

typedef struct 
{
	char   szBuf[MAX_BUF_LEN];
	SOCKET Socket;
	DWORD  dwSent;				// 현재까지 전송된 사이즈
	DWORD  dwRecv;
	DWORD  dwTotalToSend;		// 전송될 총 사이즈
	WSABUF wsaBuf;
	DWORD  dwRemained;			// 읽기 모드에서 잔여량

	TCHAR		szIP[LEN_IP];
	USHORT		usPort;
	sockaddr_in addr_in;

	bool		bConnected;

} PEER_INFO, *PPEER_INFO;

class CConnectorThread2 : public CThread
{
public:
	CConnectorThread2(void);
	virtual ~CConnectorThread2(void);

	bool OnStartup();
	bool OnCleanup();

	void CloseAll();
	void Close(DWORD dwEvent);
	bool Connect();

	int	 AddPeer(TCHAR* pszIP,USHORT usPort);
	void SetConnectDelay(DWORD dwSleep){m_dwSleepForConnect = dwSleep;}		// 다중 연결 시도시, 각 연결사이의 간격 

	void Update();

	bool CheckEventEx(const DWORD& dwTimeoout = WSA_INFINITE);

	DWORD WINAPI ThreadProc(LPVOID lpData);	

	void SetCallbackFunc(CALLBACK_RECV_FN pfnCallback){m_pfnOnReceive = pfnCallback;}

	virtual int OnConnect(DWORD dwEvent);
	virtual int OnReceive(DWORD dwEvent);
	virtual int OnWritable(DWORD dwEvent);
	virtual int OnClose(DWORD dwEvent);

	int SendData(DWORD dwEvent,char* pszData, int nLen);
	int RecvData(DWORD dwEvent);
	bool SendBuffer(DWORD dwEvent,const TCHAR* pszBuffer,const DWORD& dwLen);

private:
	PEER_INFO	m_PeerInfos[MAX_CONNECT];
	WSAEVENT	m_wsaEvent[MAX_CONNECT];
	int			m_nConnect;
	WSADATA		m_wsadata;

	DWORD		m_dwSleepForConnect;

	CALLBACK_RECV_FN m_pfnOnReceive;
};

extern DWORD WINAPI ConnectorThread2Proc_(LPVOID lpData);
//extern int ConnectorCallbackProc_(TCHAR* pszBuffer,int nReceivedBytes);		// return value : bytes to precessed


/*
	if(!g_Connectors.Create(ConnectorThread2Proc_,&g_Connectors))
		return -1;

	g_Connectors.SetCallbackFunc(OnReceivedPacket);

	//g_Connectors.SetConnectDelay(40);

	int index = g_Connectors.AddPeer("shimhunok",10003);
	index = g_Connectors.AddPeer("shimhunok",10003);
	index = g_Connectors.AddPeer("shimhunok",10003);
	index = g_Connectors.AddPeer("shimhunok",10003);
	index = g_Connectors.AddPeer("shimhunok",10003);
	index = g_Connectors.AddPeer("shimhunok",10003);

	g_Connectors.Run();

	while(!g_bServerStop)
	{
		g_Connectors.WaitForStop(3000);
	}

 */