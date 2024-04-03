#include "StdAfx.h"
#include "ConnectOnly.h"

#include "CIOCP.h"
#include "SessionManager2.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

#define ERRORCHECK(x) (SOCKET_ERROR == x)

CConnectOnly::CConnectOnly(void) : 
	m_Socket(INVALID_SOCKET)
	,m_bConnected(false)
	,m_wsaEvent(WSA_INVALID_EVENT)
	,m_usDestPort(0)
	,m_bWritable(FALSE)
	,m_uiSessionID(0)
{
	memset(m_szDestIP,0,sizeof(m_szDestIP));
}

CConnectOnly::~CConnectOnly(void)
{
}

void CConnectOnly::Close(void)
{
	m_bConnected = false;
	SetWriableFlag(FALSE);

	if(m_Socket != INVALID_SOCKET)
	{
		shutdown(m_Socket,SD_SEND);

		closesocket(m_Socket);
		m_Socket = INVALID_SOCKET;
	}

	if(m_wsaEvent != WSA_INVALID_EVENT)
	{
		WSACloseEvent(m_wsaEvent);
		m_wsaEvent = WSA_INVALID_EVENT;
	}
}

bool CConnectOnly::Init()
{
	WSADATA wsaData;

	int nReturn = WSAStartup(0x0202, &wsaData);		// socket library loading
	if (nReturn != 0)
	{
		return false;
	}

	memset(m_szDestIP,0,sizeof(m_szDestIP));
	m_usDestPort = 0;

	m_bConnected = false;
	SetWriableFlag(FALSE);

	m_uiSessionID = 0;

	return true;
}

void CConnectOnly::Exit()
{
	if(m_Socket != INVALID_SOCKET)
		Close();

	int nReturn = WSACleanup();
	if (nReturn != 0)
	{
		return;
	}
}

bool CConnectOnly::Connect(char* ipaddr,unsigned short port)
{
	if(ipaddr[0] == '\0' || port == 0)
	{
#ifdef _DEBUG
		_ASSERTE(ipaddr[0] != '\0' || port != 0);
#endif
		return false;
	}

	DebugPrint("[%d] CConnectOnly::Connect(%s:%d)\n",GetTickCount(), ipaddr,port);

	SetWriableFlag(FALSE);
	m_bConnected = false;

	m_Socket = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
	if(m_Socket == INVALID_SOCKET)
		return false;

	int nZero = 0;
	int on= 1;
	int len = sizeof(int);

	// Nagle algorithm 를 disable하여 MSS(Maximum Segment Size)가 되지 않는 패킷도 remote로 전송하게 함
	// Nagle algorithm이 enable 된 상태에서는 수신 패킷에 대한 ACK가 바로 송신되지 않고,
	//		일정 크기의 패킷 사이즈가 될때까지나 timeout(200ms정도)까지 ACK 송신이 delay시킨다.
	//		결과적으로 여러 패킷을 묶어서 보내게 되며, 이를 통해 네트웍상의 패킷 수를 줄이는 알고리즘이다.
	if(ERRORCHECK(::setsockopt(m_Socket,IPPROTO_TCP,TCP_NODELAY,(char*)&on,sizeof(on))) )
	{
		SC_WSAERROR(setsocket_nodelay);
		return false;
	}
	if(ERRORCHECK(::getsockopt(m_Socket,IPPROTO_TCP,TCP_NODELAY,(char*)&nZero,&len)) )
	{
		SC_WSAERROR(getsocket_nodelay);
		return false;
	}

	// TIME_WAIT의 종료를 기다리지 않고 서버 재시작 가능케함
	if(ERRORCHECK(::setsockopt(m_Socket,SOL_SOCKET,SO_REUSEADDR,(char*)&on,sizeof(on))) )
	{
		SC_WSAERROR(setsocket_reuseaddr);
		return false;
	}
	//if(ERRORCHECK(::getsockopt(m_Socket,SOL_SOCKET,SO_REUSEADDR,(char*)&nZero,&len)) )
	//{
	//	SC_WSAERROR(getsocket_reuseaddr);
	//	return false;
	//}


	if ((m_wsaEvent = WSACreateEvent()) == WSA_INVALID_EVENT)
	{
		SC_WSAERROR("WSACreateEvent");
		Close();
		return false;
	}

	if (WSAEventSelect(m_Socket, m_wsaEvent, FD_CONNECT|FD_READ|FD_WRITE|FD_CLOSE) == SOCKET_ERROR)
	{
		SC_WSAERROR("WSAEventSelect");
		return false;
	}

	m_addr_in.sin_family = AF_INET;
	m_addr_in.sin_port = htons(port);
	m_addr_in.sin_addr.S_un.S_addr = inet_addr(ipaddr);

	if(m_addr_in.sin_addr.S_un.S_addr == INADDR_NONE)
	{
		struct hostent *h = gethostbyname(ipaddr);
		if(!h)	return false;
		memcpy(&(m_addr_in.sin_addr.S_un.S_addr), h->h_addr, sizeof(int));
	}

	if(connect(m_Socket, (struct sockaddr *)&m_addr_in, sizeof(m_addr_in)) != 0) 
	{
		DWORD dwError = WSAGetLastError();
		if(dwError != WSAEWOULDBLOCK)
		{
			SC_WSAERROR("connect");
			return false;
		}
	}

	_tcscpy((TCHAR*)m_szDestIP,ipaddr);
	m_usDestPort = port;

	DebugPrint("[%d] CConnectOnly::Connect(%s:%d) Sock=[%d]\n",GetTickCount(), m_szDestIP,m_usDestPort,m_Socket);

	return true;
}

bool CConnectOnly::CheckEvent(const DWORD& dwTimeoout /* = WSA_INFINITE */)
{
	DWORD Event;
	WSANETWORKEVENTS NetworkEvents;
	DWORD dwEventTotal = 1;
	bool bOK = false;

	// Wait for one of the sockets to receive I/O notification and 
	if((Event = WSAWaitForMultipleEvents(dwEventTotal, &m_wsaEvent, FALSE,dwTimeoout,FALSE)) == WSA_WAIT_FAILED
		|| Event == WSA_WAIT_TIMEOUT)
	{
		if(Event == WSA_WAIT_TIMEOUT)
		{
			return true;
		}
		return false;
	}

	// m_wsaEvent가 수동 리셋 모드이므로, WSAResetEvent()를 불러주어야 하는데, WSAEnumNetworkEvents()에서
	//		자동 리셋되므로 WSAResetEvent()를 호출할 필요 없어짐.
	if (WSAEnumNetworkEvents(m_Socket, m_wsaEvent, &NetworkEvents) == SOCKET_ERROR)
	{
		return false;
	}

	if (NetworkEvents.lNetworkEvents & FD_CONNECT)
	{
		if (NetworkEvents.iErrorCode[FD_CONNECT_BIT] != 0)
		{
			DebugPrint("FD_CONNECT XXX : ErrorCode=[%d]\n", NetworkEvents.iErrorCode[FD_CONNECT_BIT]);
			OnClose();
			return false;
		}
		return OnConnect();
	}

	// FD_CLOSE 이벤트에 대한 처리		
	if (NetworkEvents.lNetworkEvents & FD_CLOSE)
	{
		DebugPrint("FD_CLOSE XXX : ErrorCode=[%d]\n", NetworkEvents.iErrorCode[FD_CLOSE_BIT]);
		OnClose();
		return false;
	}

	return bOK;
}

bool CConnectOnly::OnConnect()
{
	DebugPrint("CConnectOnly::OnConnect(%s:%d) Sock=[%d] OK\n",m_szDestIP,m_usDestPort,m_Socket);

	UINT32 uiInstanceID = 0;
	CSessionContext* pSessionContext =  GetSessionMgr2()->NewSession(m_Socket,uiInstanceID);
	if(!pSessionContext)
	{
		return NULL;
	}
	m_uiSessionID = pSessionContext->GetSessionID();

	if(!GetIOCPMgr().Associate((const HANDLE&)m_Socket,m_uiSessionID))
	{
		GetSessionMgr2()->DeleteSession(m_uiSessionID);
		return false;
	}

	pSessionContext->SetPeerType(PEERTYPE_SERVER_MW);
	pSessionContext->SetIOOperation(IO_ACCEPT);
	GetIOCPMgr().PostStatus(1,(DWORD)pSessionContext->GetSessionID(),pSessionContext->GetOverlapped());

	m_bConnected = true;
	SetWriableFlag(TRUE);
	
	return true;
}

bool CConnectOnly::OnClose()
{
	DebugPrint("[%d] CConnectOnly::OnClose() : Socket#=[%d]\n", GetTickCount(),m_Socket);

	Close();

	return true;
}

bool CConnectOnly::AddSendQueue(IO_CONTEXT2* pIOContext)
{
#ifdef _DEBUG
		DebugPrint("AddSendQueue()\n");
#endif

	CGuardLock guard(&m_LockObject);

	m_SendQueue.push(pIOContext);

	return true;
}

// SendQueue상의 job를 처리하기 시작함
bool CConnectOnly::SendFromQueue()
{
	if(!m_bConnected)
		return false;

	LONG bWritable = ::InterlockedCompareExchange(&m_bWritable,m_bWritable,m_bWritable);
	if(!bWritable)
		return true;

	if(m_SendQueue.empty())
		return true;

	CGuardLock guard(&m_LockObject);

	DWORD dwFlags = 0;
	DWORD nSentBytes = 0;
	IO_CONTEXT2* pIOContext = NULL;

	pIOContext = m_SendQueue.front();
	if(pIOContext)
	{
		m_SendQueue.pop();
		SetWriableFlag(FALSE);

		pIOContext->wsaBuffer.buf = (char*)(pIOContext->buffer + pIOContext->nSentBytes);
		pIOContext->wsaBuffer.len = max(0,pIOContext->nTotalBytes - pIOContext->nSentBytes);

		if(WSASend(m_Socket, &(pIOContext->wsaBuffer), 1, &nSentBytes, dwFlags,&pIOContext->overlapped, NULL) == SOCKET_ERROR)
		{
			DWORD dwError = WSAGetLastError();
			if(dwError == WSAEWOULDBLOCK)
			{
				//WSASend returns SOCKET_ERROR and indicates error code WSA_IO_PENDING. In this case, lpNumberOfBytesSent is not updated.
				//pIOContext->nSentBytes += nSentBytes;
			}
			else
			{
				goto error;
			}
		}
	}

	return true;

error:
	SC_ERROR("WSASend() was failed\n");
	Close();
	return false;
}
