// UDPConnector.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CUDPConnector
// Comment     : UDP Socket for Server/Client
//				
// Creation    : hoshim 2007-03-07 오후 21:53:00
//***************************************************************************

#pragma once

#define DEFAULT_BUFFER_LEN 4096

class CUDPConnector
{
public:
	CUDPConnector(void);
	virtual ~CUDPConnector(void);

private:
	SOCKET			m_Socket;
	WSADATA			m_wsaData;
	BOOL			m_bBroadcast;

	USHORT			m_usPort;

	SOCKADDR_IN		m_SockAddress;
	int				m_nSockAddress;

	WSAOVERLAPPED	m_olRecv;
	SOCKADDR *		m_From;
	int				m_iFromLen;

public:
	bool	Init(void);
	bool	Exit(void);

	bool	Create(USHORT usPort = 0,BOOL bBroadcast = FALSE);
	bool	Close(void);

	int		Process(DWORD dwTimeout);

	int		SendTo(TCHAR* pszPeerIP,USHORT usPort,TCHAR* pszBuffer , int nLen);
	int		PostRecvFrom(TCHAR* pszBuffer,int nMaxLen);

	bool	GetPeerAddress(TCHAR* pszPeerIP,USHORT& usPort);
	USHORT	GetPort(){return m_usPort;}

	int		Multicast_Add(TCHAR* pszMulticastIP,TCHAR* pszLocalIP);		// 가입
	int		Multicast_Drop(TCHAR* pszMulticastIP,TCHAR* pszLocalIP);	// 탈퇴
	int		Multicast_SetNIC(TCHAR* pszLocalIP);						// 특정 NIC를 통해 Multicast data 송신토록 설정

};

/*
 *	

Using:


int Server()
{
	CUDPConnector	server;

	bool bOK = server.Init();
	bOK = server.Create(NULL,"5001");

	int nRead = 0;
	char szBuf[MAX_BUFFER];
	while(true)
	{
		nRead = server.RecvFrom(szBuf,MAX_BUFFER);

		printf("str=[%s] len=[%d] strlen=[%d]\n",szBuf,nRead,strlen(szBuf));
		
		server.SendTo(szBuf,nRead);
	}

	server.Close();

	bOK = server.Exit();

	return 0;
}

int Client()
{
	CUDPConnector	client;

	bool bOK = client.Init();
	bOK = client.Create("localhost","5001");

	int nCount = 10;
	int nSent = 0;
	int nLen = 0;
	char szBuf[1000];
	while(nCount-- < 10)
	{
		sprintf(szBuf,"test_%d",nCount);
		nLen = strlen(szBuf);

		nSent = client.SendTo(szBuf,nLen);
	}

	client.Close();

	bOK = client.Exit();

	return 0;
}

 */