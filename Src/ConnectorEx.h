// ConnectorEx.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CConnectorEx
// Comment     : Asynchronous Socket for Client connector
//
// Creation    : hoshim 2006-03-23 오후 17:03:00
//***************************************************************************

#pragma once

#include <queue>
using namespace std;

#include "LockObject.h"

#define MAX_BUF_LEN		4096

typedef struct 
{
	DWORD	dwIndex;		// Index (구분자)
	WSABUF	wsaBuf;
	CHAR	szBuffer[MAX_BUF_LEN];
	DWORD	dwTransfer;		//처리할 량
	DWORD	dwProcessed;	//현재까지 처리된 량
}IO_BUFFER,*PIO_BUFFER;


// CALLBACK_RECV_FN2에서 해당 수신 버퍼의 처리나 미처리분에 대한 백업을 전담한다.
// return value : 0(no error), <0 (error)
typedef int (*CALLBACK_RECV_FN2)(PIO_BUFFER,LPVOID pThis);


class CConnectorEx
{
public:
	CConnectorEx(void);
	virtual ~CConnectorEx(void);

private:

	WSADATA	m_wsadata;

	SOCKET m_Socket;
	sockaddr_in m_addr_in;
	WSAEVENT m_wsaEvent;

	CALLBACK_RECV_FN2 m_pfnOnReceive;

public:

	bool Init(int iDefaultQueueSize = 100);
	void Exit();

	bool CheckEventEx(const DWORD& dwTimeoout = 0);
	virtual CALLBACK_RECV_FN2 GetCallback(){return m_pfnOnReceive;}
	void SetCallbackFunc(CALLBACK_RECV_FN2 pfnCallback){m_pfnOnReceive = pfnCallback;}

	SOCKET GetSocketHandle(){return m_Socket;};

	bool Connect(char* ipaddr,unsigned short port);
	void Close(void);
	void Shutdown(void);

	virtual bool OnConnect(int iError);
	virtual bool OnReceive(int iError);
	virtual bool OnWritable(int iError);
	virtual bool OnClose(int iError);

	// Send Queue 구현
	PIO_BUFFER Lookup_SendQueue();
	PIO_BUFFER Pop_SendQueue();
	void Push_SendQueue(PIO_BUFFER pIOBuffer);

	bool SendBufferEx(const TCHAR* pszBuffer,const DWORD& dwLen);
	int SendFromQueue(int iMaxProcessCount_Once = 100);
	bool SendChunk(PIO_BUFFER pIOBuffer);

	// Recv Queue
	void Push_RecvQueue(PIO_BUFFER pIOBuffer);
	int ProcessRecvQueue(int iMaxProcessCount_Once = 100);
	PIO_BUFFER Lookup_RecvQueue();
	PIO_BUFFER Pop_RecvQueue();

	// Buffer Management
	//{
		PIO_BUFFER AllocIOBuffer();
		void FreeIOBuffer(PIO_BUFFER pIOBuffer);
	//}

	bool IsConnected(){return m_bConnected;}

private:

	bool m_bConnected;				// 현재 접속 성립된 상태임
	bool m_bConnectTry;				// 현재 접속 시도중

	DWORD m_dwNextIOCount;

	typedef queue<IO_BUFFER*>	qIOQueue;
	
	// RecvQueue
	//{
		CLockObject	m_LockObject_RecvQueue;
		qIOQueue m_RecvQueue;
	//}

	// SendQueue
	//{
		CLockObject	m_LockObject_SendQueue;
		qIOQueue m_SendQueue;

		bool m_bSendNextChunk;
	//}
	
	// DirtyList
	//{
		CLockObject m_LockObject_DirtyList;
		qIOQueue m_qDirtyList;
		int m_nTotalDirtyListCount;
	//}

protected:
	// RecvBuffer
	WSABUF	m_wsaBuf_Recv;
	UCHAR	m_szBuffer_Recv[MAX_BUF_LEN];
	DWORD	m_dwTotal_Recv;
	DWORD	m_dwProcessed_Recv;

};


/*
 *	
usage :

	CConnectorEx   connector;


	while(1)
	{
		if(!connector.CheckEventEx())
			break;


		// ...

		connector.ProcessRecvQueue(100);

		connector.SendFromQueue(100);
	}

 */