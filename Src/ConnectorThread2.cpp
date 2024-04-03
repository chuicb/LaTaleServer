// ConnectorThread2.cpp

#include "StdAfx.h"
#include "ConnectorThread2.h"

CConnectorThread2::CConnectorThread2(void) : m_nConnect(0),m_pfnOnReceive(NULL),m_dwSleepForConnect(50)
{
	memset(&m_PeerInfos,0,sizeof(m_PeerInfos));
}

CConnectorThread2::~CConnectorThread2(void)
{
}

bool CConnectorThread2::OnStartup()
{
	DebugPrint("CConnectorThread2::OnStartup()\n");

	int nReturn = WSAStartup(0x0202, &m_wsadata);		// socket library loading
	if (nReturn != 0)
	{
		return false;
	}

	if(!Connect())
		return false;

	return true;
}

bool CConnectorThread2::OnCleanup()
{
	DebugPrint("CConnectorThread2::OnCleanup()\n");

	CloseAll();

	WSACleanup();

	return true;
}

// 등록된 위치(index)를 리턴
int CConnectorThread2::AddPeer(TCHAR* pszIP,USHORT usPort)
{
	for(int i = 0;i<MAX_CONNECT;++i)
	{
		if(m_PeerInfos[i].usPort == 0)
		{
			m_PeerInfos[i].usPort = usPort;
			_tcsncpy(m_PeerInfos[i].szIP,pszIP,LEN_IP-1);
			return i;
		}
	}

	return -1;
}

DWORD WINAPI ConnectorThread2Proc_(LPVOID lpData)
{
	CConnectorThread2* pThis = (CConnectorThread2*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CConnectorThread2::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		while(true)
		{
			if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopEvent,1)) break;

			Update();
		}
	}

	OnCleanup();

	return 0L;
}

#pragma warning(default: 4127)

void CConnectorThread2::Update()
{
	CheckEventEx(1);
}

// return value : 처리된 byte
//
//int ConnectorCallbackProc_(TCHAR* pszBuffer,int nReceivedBytes)
//{
//#ifdef _DEBUG
//	_RPT2(_CRT_WARN,"ConnectorCallbackProc_() : [%s] [%d]\n",pszBuffer+8,nReceivedBytes);
//#endif
//
//
//	return nReceivedBytes;
//}


void CConnectorThread2::CloseAll()
{
	for(int i=0;i<MAX_CONNECT;++i)
	{
		closesocket(m_PeerInfos[i].Socket);
		WSACloseEvent(m_wsaEvent[i]);
		m_PeerInfos[i].bConnected = false;
	}

	memset(&m_PeerInfos,0,sizeof(m_PeerInfos));
}

void CConnectorThread2::Close(DWORD dwEvent)
{
	closesocket(m_PeerInfos[dwEvent].Socket);
	WSACloseEvent(m_wsaEvent[dwEvent]);
	m_PeerInfos[dwEvent].bConnected = false;

	// 이후의 모든 데이터를 앞으로 당김
	for(int i = dwEvent;i<MAX_CONNECT-1;++i)
	{
		memcpy(&m_PeerInfos[i],&m_PeerInfos[i+1],sizeof(PEER_INFO));
	}
	memcpy(&m_PeerInfos[i],0,sizeof(PEER_INFO));
}

bool CConnectorThread2::Connect()
{
	for(int i=0;i<MAX_CONNECT;++i)
	{
		if(m_PeerInfos[i].szIP[0] == NULL || m_PeerInfos[i].usPort == 0)
		{
			continue;
		}

		m_PeerInfos[i].Socket = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
		if(m_PeerInfos[i].Socket == INVALID_SOCKET)
			return false;

		m_PeerInfos[i].bConnected = false;

		int nodelay = 1;
		int len = sizeof(int);

		if(SOCKET_ERROR ==(::setsockopt(m_PeerInfos[i].Socket,IPPROTO_TCP,TCP_NODELAY,(char*)&nodelay,sizeof(nodelay))) )
		{
			SC_WSAERROR(setsocket_nodelay);
			return false;
		}
		if(SOCKET_ERROR ==(::getsockopt(m_PeerInfos[i].Socket,IPPROTO_TCP,TCP_NODELAY,(char*)&nodelay,&len)) )
		{
			SC_WSAERROR(getsocket_nodelay);
			return false;
		}

		if ((m_wsaEvent[i] = WSACreateEvent()) == WSA_INVALID_EVENT)
		{
			return false;
		}

		if (WSAEventSelect(m_PeerInfos[i].Socket,m_wsaEvent[i], FD_CONNECT|FD_READ|FD_WRITE|FD_CLOSE) == SOCKET_ERROR)
		{
			SC_WSAERROR("WSAEventSelect");
			return false;
		}

		m_PeerInfos[i].addr_in.sin_family = AF_INET;
		m_PeerInfos[i].addr_in.sin_port = htons(m_PeerInfos[i].usPort);
		m_PeerInfos[i].addr_in.sin_addr.S_un.S_addr = inet_addr(m_PeerInfos[i].szIP);

		if(m_PeerInfos[i].addr_in.sin_addr.S_un.S_addr == INADDR_NONE)
		{
			struct hostent *h = gethostbyname(m_PeerInfos[i].szIP);
			if(!h)	return false;
			memcpy(&(m_PeerInfos[i].addr_in.sin_addr.S_un.S_addr), h->h_addr, sizeof(int));
		}

		if(connect(m_PeerInfos[i].Socket, (struct sockaddr *)&m_PeerInfos[i].addr_in, sizeof(m_PeerInfos[i].addr_in)) != 0) 
		{
			DWORD dwError = WSAGetLastError();
			if(dwError != WSAEWOULDBLOCK)
			{
				SC_WSAERROR("connect");
				return false;
			}
		}
		++m_nConnect;
		Sleep(m_dwSleepForConnect);
	}
	return true;
}


// m_pfnOnReceive 포인터를 사용하지 않고 GetCallback() virtual 함수를 호출하여 적절한 callback 함수를 호출
bool CConnectorThread2::CheckEventEx(const DWORD& dwTimeoout /* = WSA_INFINITE */)
{
	DWORD dwEvent;
	WSANETWORKEVENTS NetworkEvents;
	DWORD dwEventTotal = m_nConnect;

	// Wait for one of the sockets to receive I/O notification and 
	if((dwEvent = WSAWaitForMultipleEvents(dwEventTotal, m_wsaEvent, FALSE,dwTimeoout,FALSE)) == WSA_WAIT_FAILED
		|| dwEvent == WSA_WAIT_TIMEOUT)
	{
		if(dwEvent == WSA_WAIT_TIMEOUT)
		{
			return true;
		}

		//DebugPrint("WSA_WAIT_TIMEOUT XXX : ErrorCode=[%d]\n", WSAGetLastError());
		return false;
	}

	if (WSAEnumNetworkEvents(m_PeerInfos[dwEvent].Socket, m_wsaEvent[dwEvent], &NetworkEvents) == SOCKET_ERROR)
	{
		return false;
	}

	if (NetworkEvents.lNetworkEvents & FD_CONNECT)
	{
		if (NetworkEvents.iErrorCode[FD_CONNECT_BIT] != 0)
		{
			DebugPrint("FD_CONNECT XXX : ErrorCode=[%d]\n", NetworkEvents.iErrorCode[FD_CONNECT_BIT]);

			return (0 == OnClose(dwEvent))?true:false;
		}

		return (0 == OnConnect(dwEvent))?true:false;
	}


	// FD_READ|FD_WRITE 이벤트에 대한 처리		
	if (NetworkEvents.lNetworkEvents & FD_READ)
	{
		if (NetworkEvents.lNetworkEvents & FD_READ && NetworkEvents.iErrorCode[FD_READ_BIT] != 0)
		{
			DebugPrint("FD_READ XXX : ErrorCode=[%d]\n", NetworkEvents.iErrorCode[FD_READ_BIT]);
			return false;
		}

		if(OnReceive(dwEvent) == 0)
		{
			if(m_pfnOnReceive) 
			{
				int nProcessed = m_pfnOnReceive(m_PeerInfos[dwEvent].szBuf,m_PeerInfos[dwEvent].dwRecv,NULL);
				int nRemained = m_PeerInfos[dwEvent].dwRecv - nProcessed;
				m_PeerInfos[dwEvent].dwRemained = max(0,nRemained);
			}
		}
	}

	if (NetworkEvents.lNetworkEvents & FD_WRITE)
	{
		if (NetworkEvents.lNetworkEvents & FD_WRITE && NetworkEvents.iErrorCode[FD_WRITE_BIT] != 0)
		{
			DebugPrint("FD_WRITE XXX : ErrorCode=[%d]\n", NetworkEvents.iErrorCode[FD_WRITE_BIT]);
			return false;
		}

		return (0 == OnWritable(dwEvent))?true:false;
	}
	// FD_CLOSE 이벤트에 대한 처리		
	if (NetworkEvents.lNetworkEvents & FD_CLOSE)
	{
		//if (NetworkEvents.iErrorCode[FD_CLOSE_BIT] != 0)
		//{
			DebugPrint("FD_CLOSE XXX : ErrorCode=[%d]\n", NetworkEvents.iErrorCode[FD_CLOSE_BIT]);
		//	return false;
		//}

		return (0 == OnClose(dwEvent))?true:false;
	}
	return true;
}


int CConnectorThread2::OnConnect(DWORD dwEvent)
{
	if (WSAEventSelect( m_PeerInfos[dwEvent].Socket, m_wsaEvent[dwEvent], FD_READ|FD_WRITE|FD_CLOSE) == SOCKET_ERROR)
	{
		SC_ERROR("CConnectorThread2::WSAEventSelect() was failed\n");
		//closesocket(m_PeerInfos[dwEvent].Socket);
		return -1;
	}

	DebugPrint("CConnectorThread2::OnConnect(%d) OK\n",dwEvent);

	m_PeerInfos[dwEvent].bConnected = true;

	return 0;
}

int CConnectorThread2::OnReceive(DWORD dwEvent)
{
	DWORD dwFlags = 0;
	DWORD dwRecv;

	// 버퍼에 남아 있음. 이어받기 시도
	if(m_PeerInfos[dwEvent].dwRemained > 0)
	{
		// 잔여량 앞으로 이전
		//{
			char szTemp[MAX_BUF_LEN];
			int nProcessed = max(0,m_PeerInfos[dwEvent].dwRecv-m_PeerInfos[dwEvent].dwRemained);
			nProcessed = min(nProcessed,MAX_BUF_LEN);
			memcpy(szTemp,m_PeerInfos[dwEvent].szBuf+nProcessed,m_PeerInfos[dwEvent].dwRemained);
			memcpy(m_PeerInfos[dwEvent].szBuf,szTemp,nProcessed);
		//}

		m_PeerInfos[dwEvent].wsaBuf.buf = m_PeerInfos[dwEvent].szBuf + nProcessed;
		m_PeerInfos[dwEvent].wsaBuf.len = MAX_BUF_LEN - nProcessed;
		m_PeerInfos[dwEvent].dwRecv = nProcessed;
	}
	else 
	{
		m_PeerInfos[dwEvent].wsaBuf.buf = m_PeerInfos[dwEvent].szBuf;
		m_PeerInfos[dwEvent].wsaBuf.len = MAX_BUF_LEN;
		m_PeerInfos[dwEvent].dwRecv = 0;
	}

	//{
		dwFlags = 0;
		if (WSARecv(m_PeerInfos[dwEvent].Socket, &(m_PeerInfos[dwEvent].wsaBuf), 1, &dwRecv,&dwFlags, NULL, NULL) == SOCKET_ERROR)
		{
			DWORD dwError = WSAGetLastError();
			if (dwError != WSAEWOULDBLOCK)
			{
				SC_ERROR("WSARecv() was failed\n");
				Close(dwEvent);
				return -1;
			}
		} 
		else
		{
			m_PeerInfos[dwEvent].dwRecv = dwRecv;
		}
	//}

	return 0;
}

int CConnectorThread2::RecvData(DWORD dwEvent)
{
	DWORD dwFlags = 0;
	DWORD dwRecv;

	// 버퍼에 남아 있음. 이어받기 시도
	if(m_PeerInfos[dwEvent].dwRemained > 0)
	{
		// 잔여량 앞으로 이전
		//{
			char szTemp[MAX_BUF_LEN];
			int nProcessed = max(0,m_PeerInfos[dwEvent].dwRecv-m_PeerInfos[dwEvent].dwRemained);
			nProcessed = min(nProcessed,MAX_BUF_LEN);
			memcpy(szTemp,m_PeerInfos[dwEvent].szBuf+nProcessed,m_PeerInfos[dwEvent].dwRemained);
			memcpy(m_PeerInfos[dwEvent].szBuf,szTemp,nProcessed);
		//}

		m_PeerInfos[dwEvent].wsaBuf.buf = m_PeerInfos[dwEvent].szBuf + nProcessed;
		m_PeerInfos[dwEvent].wsaBuf.len = MAX_BUF_LEN - nProcessed;
		m_PeerInfos[dwEvent].dwRecv = nProcessed;
	}
	else 
	{
		m_PeerInfos[dwEvent].wsaBuf.buf = m_PeerInfos[dwEvent].szBuf;
		m_PeerInfos[dwEvent].wsaBuf.len = MAX_BUF_LEN;
		m_PeerInfos[dwEvent].dwRecv = 0;
	}

	//{
		dwFlags = 0;
		if (WSARecv(m_PeerInfos[dwEvent].Socket, &(m_PeerInfos[dwEvent].wsaBuf), 1, &dwRecv,&dwFlags, NULL, NULL) == SOCKET_ERROR)
		{
			DWORD dwError = WSAGetLastError();
			if (dwError != WSAEWOULDBLOCK)
			{
				SC_ERROR("WSARecv() was failed\n");
				Close(dwEvent);
				return -1;
			}
		} 
		else
		{
			m_PeerInfos[dwEvent].dwRecv = dwRecv;
		}
	//}

	return 0;
}

bool CConnectorThread2::SendBuffer(DWORD dwEvent,const TCHAR* pszBuffer,const DWORD& dwLen)
{
	return (0==SendData(dwEvent,(LPSTR)pszBuffer,(INT)dwLen)?true:false);
}

int CConnectorThread2::SendData(DWORD dwEvent,char* pszData, int nLen)
{
	DWORD dwSent;
	nLen = min(nLen,MAX_BUF_LEN);

	CopyMemory(m_PeerInfos[dwEvent].szBuf,pszData,nLen);
	m_PeerInfos[dwEvent].wsaBuf.buf = m_PeerInfos[dwEvent].szBuf;
	m_PeerInfos[dwEvent].wsaBuf.len = nLen;

	m_PeerInfos[dwEvent].dwSent = 0;
	m_PeerInfos[dwEvent].dwTotalToSend = nLen;

	if (WSASend(m_PeerInfos[dwEvent].Socket, &(m_PeerInfos[dwEvent].wsaBuf), 1, &dwSent, 0,NULL, NULL) == SOCKET_ERROR)
	{
		DWORD dwError = WSAGetLastError();
		if (dwError != WSAEWOULDBLOCK)
		{
			SC_ERROR("WSASend() was failed\n");
			Close(dwEvent);
			return -1;
		}
	}
	else
	{
		m_PeerInfos[dwEvent].dwSent += dwSent;
	}

	if (m_PeerInfos[dwEvent].dwSent >= m_PeerInfos[dwEvent].dwTotalToSend)
	{
		m_PeerInfos[dwEvent].dwSent = 0;
		m_PeerInfos[dwEvent].dwTotalToSend = 0;
	}

	return 0;
}


int CConnectorThread2::OnWritable(DWORD dwEvent)
{
	DWORD dwSent;

	// 출력 버퍼가 사용가능할 때 송신한다.			
	if(m_PeerInfos[dwEvent].dwSent < m_PeerInfos[dwEvent].dwTotalToSend)
	{
		m_PeerInfos[dwEvent].wsaBuf.buf = m_PeerInfos[dwEvent].szBuf + m_PeerInfos[dwEvent].dwSent;
		m_PeerInfos[dwEvent].wsaBuf.len = m_PeerInfos[dwEvent].dwTotalToSend - m_PeerInfos[dwEvent].dwSent;

		if (WSASend(m_PeerInfos[dwEvent].Socket, &(m_PeerInfos[dwEvent].wsaBuf), 1, &dwSent, 0,NULL, NULL) == SOCKET_ERROR)
		{
			DWORD dwError = WSAGetLastError();
			if (dwError != WSAEWOULDBLOCK)
			{
				SC_ERROR("WSASend() was failed\n");
				Close(dwEvent);
				return -1;
			}
		}
		else
		{
			m_PeerInfos[dwEvent].dwSent += dwSent;
		}
	}

	if(m_PeerInfos[dwEvent].dwSent >= m_PeerInfos[dwEvent].dwTotalToSend)
	{
		m_PeerInfos[dwEvent].dwSent = 0;
		m_PeerInfos[dwEvent].dwTotalToSend = 0;
	}

	return 0;
}


int CConnectorThread2::OnClose(DWORD dwEvent)
{
	DebugPrint("Disconnected : Socket#=[%d]\n", m_PeerInfos[dwEvent].Socket);
	Close(dwEvent);
	return 0;
}