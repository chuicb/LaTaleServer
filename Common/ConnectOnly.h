// ConnectOnly.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CConnectOnly
// Comment     : Asynchronous Socket for server connector (connect only)
//
// Creation    : hoshim 2006-09-22 18:21:00 PM
//***************************************************************************

#pragma once

#include <queue>

using namespace std;

class CConnectOnly
{
public:
	CConnectOnly(void);
	virtual ~CConnectOnly(void);

private:
	SOCKET m_Socket;
	sockaddr_in m_addr_in;
	WSAEVENT m_wsaEvent;

	bool m_bConnected;
	volatile LONG m_bWritable;
public:

	bool Init();
	void Exit();

	SOCKET GetSocketHandle(){return m_Socket;}

	void SetSessionID(UINT32 uiSessionID){m_uiSessionID = uiSessionID;}
	UINT32 GetSessionID(){return m_uiSessionID;}

	bool Connect(char* ipaddr,unsigned short port);
	void Close(void);

	bool CheckEvent(const DWORD& dwTimeoout = WSA_INFINITE);	// check event once

	bool IsConnected(){return m_bConnected;	}

	virtual bool OnConnect();
	virtual bool OnClose();

	// SendQueue
	bool AddSendQueue(IO_CONTEXT2* pIOContext);
	bool SendFromQueue();
	void SetWriableFlag(BOOL bValue){::InterlockedExchange(&m_bWritable,bValue);}

private:
	TCHAR	m_szDestIP[50];
	USHORT	m_usDestPort;

	HANDLE	m_hIOCP;
	UINT32	m_uiSessionID; 

	CLockObject	m_LockObject;

	typedef queue<IO_CONTEXT2*>	queueForSendQueueEntry;
	queueForSendQueueEntry m_SendQueue;
};
