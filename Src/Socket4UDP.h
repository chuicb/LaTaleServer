// Socket4UDP.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CSocket4UDP
// Comment     : UDP Socket for Server/Client
//				
// Creation    : hoshim 2005-09-02 오후 06:30:00
//***************************************************************************

#pragma once

#define DEFAULT_BUFFER_LEN 4096

class CSocket4UDP
{
public:
	CSocket4UDP(void);
	virtual ~CSocket4UDP(void);

private:
	SOCKET m_Socket;
	WSADATA	m_wsaData;
	//struct addrinfo m_Hints;
	BOOL m_bBroadcast;

	USHORT m_usPort;

	SOCKADDR_IN m_SockAddress;
	int m_nSockAddress;

	TCHAR m_Buffer[DEFAULT_BUFFER_LEN];

public:
	bool Init(void);
	bool Exit(void);

	bool Create(USHORT usPort = 0,BOOL bBroadcast = FALSE);
	bool CreateWithoutBind();

	int Multicast_Add(TCHAR* pszMulticastIP,TCHAR* pszLocalIP);		// 가입
	int Multicast_Drop(TCHAR* pszMulticastIP,TCHAR* pszLocalIP);	// 탈퇴
	int Multicast_SetNIC(TCHAR* pszLocalIP);						// 특정 NIC를 통해 Multicast data 송신토록 설정

	bool Close(void);

	USHORT GetPort(){return m_usPort;}

	int SendTo(TCHAR* pszPeerIP,USHORT usPort,TCHAR* pszBuffer , int nLen);
	int RecvFrom(TCHAR* pszBuffer, int nMaxLen);

	bool GetPeerAddress(TCHAR* pszPeerIP,USHORT& usPort);
};

/*
 *	

Using:


int Server()
{
	CSocket4UDP	server;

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
	CSocket4UDP	client;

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