// ConnectorEx.cpp

#include "StdAfx.h"
#include "ConnectorEx.h"

#include "GuardLock.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CConnectorEx::CConnectorEx(void) : 
m_Socket(INVALID_SOCKET)
,m_wsaEvent(0)
,m_pfnOnReceive(NULL)
,m_nTotalDirtyListCount(0)
,m_dwNextIOCount(0)
,m_bSendNextChunk(false)
,m_bConnected(false)
,m_bConnectTry(false)
{
}

CConnectorEx::~CConnectorEx(void)
{
	// 2008.05.23 dhpark 명시적으로 Exit()를 하지 않았을때를 위해서 추가합니다. 메모리릭 방지
	Exit();
}

void CConnectorEx::Shutdown(void)
{
	if(m_Socket != INVALID_SOCKET)
	{
		shutdown(m_Socket,SD_SEND);
	}
}

void CConnectorEx::Close(void)
{
	m_bConnected = false;
	m_bConnectTry = false;

	if(m_Socket != INVALID_SOCKET)
	{
		////if(!bGraceful)
		//{
		//	LINGER linger;
		//	linger.l_onoff = 1;
		//	linger.l_linger = 0;
		//	::setsockopt(m_Socket,SOL_SOCKET,SO_LINGER,(char*)&linger,sizeof(linger));
		//}

		shutdown(m_Socket,SD_SEND);

		closesocket(m_Socket);
		m_Socket = INVALID_SOCKET;
	}

	// host의 Close()에 의해서는 FD_ClOSE가 발생하지 않음. 그래서 명시적으로 OnClose 호출함.
	//OnClose(0);
}

bool CConnectorEx::Init(int iDefaultQueueSize)
{
	int nReturn = WSAStartup(0x0202, &m_wsadata);		// socket library loading
	if (nReturn != 0)
	{
		return false;
	}

	// for Recv
	memset(&m_wsaBuf_Recv,0,sizeof(m_wsaBuf_Recv));
	memset(&m_szBuffer_Recv,0,sizeof(m_szBuffer_Recv));
	m_dwTotal_Recv = 0L;

	PIO_BUFFER pIOBuffer = NULL;
	for(int i=0;i<iDefaultQueueSize;++i)
	{
		pIOBuffer = new IO_BUFFER;
		if(pIOBuffer)
			m_qDirtyList.push(pIOBuffer);
		else return false;
	}

	m_nTotalDirtyListCount = iDefaultQueueSize;

	m_bConnected = false;
	m_bConnectTry = false;

	return true;
}

void CConnectorEx::Exit()
{
	Close();

	PIO_BUFFER pIOBuffer = NULL;
	if(!m_qDirtyList.empty())
	{
		pIOBuffer = m_qDirtyList.front();
		while(!m_qDirtyList.empty())
		{
			SAFE_DELETE(pIOBuffer);
			m_qDirtyList.pop();
			pIOBuffer = m_qDirtyList.front();
		}
	}

	if(!m_RecvQueue.empty())
	{
		pIOBuffer = m_RecvQueue.front();
		while(!m_RecvQueue.empty())
		{
			SAFE_DELETE(pIOBuffer);
			m_RecvQueue.pop();
			pIOBuffer = m_RecvQueue.front();
		}
	}

	if(!m_SendQueue.empty())
	{
		pIOBuffer = m_SendQueue.front();
		while(!m_SendQueue.empty())
		{
			SAFE_DELETE(pIOBuffer);
			m_SendQueue.pop();
			pIOBuffer = m_SendQueue.front();
		}
	}

	if(m_wsaEvent)
	{
		WSACloseEvent(m_wsaEvent);
		m_wsaEvent = WSA_INVALID_EVENT;
	}

	WSACleanup();
}

bool CConnectorEx::Connect(char* ipaddr,unsigned short port)
{
	if(ipaddr[0] == '\0' || port == 0)
	{
#ifdef _DEBUG
		_ASSERTE(ipaddr[0] != '\0' || port != 0);
#endif
		return false;
	}

	if(m_bConnectTry)
	{
		ErrorLog("CConnectorEx::Connect(%s:%d) : m_bConnectTry == TRUE\n",ipaddr,port);
		return true;
	}

	ErrorLog("CConnectorEx::Connect(%s:%d)\n",ipaddr,port);

	m_Socket = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
	if(m_Socket == INVALID_SOCKET)
		return false;

	int nodelay = 1;
	int len = sizeof(int);

	if(SOCKET_ERROR ==(::setsockopt(m_Socket,IPPROTO_TCP,TCP_NODELAY,(char*)&nodelay,sizeof(nodelay))) )
	{
		SC_WSAERROR(setsocket_nodelay);
		return false;
	}
	if(SOCKET_ERROR ==(::getsockopt(m_Socket,IPPROTO_TCP,TCP_NODELAY,(char*)&nodelay,&len)) )
	{
		SC_WSAERROR(getsocket_nodelay);
		return false;
	}

	if(m_wsaEvent)
	{
		WSACloseEvent(m_wsaEvent);
		m_wsaEvent = WSA_INVALID_EVENT;
	}

	if ((m_wsaEvent = WSACreateEvent()) == WSA_INVALID_EVENT)
	{
		SC_WSAERROR(WSACreateEvent);
		closesocket(m_Socket);
		return false;
	}

	if (WSAEventSelect(m_Socket, m_wsaEvent, FD_CONNECT/* | FD_READ | FD_WRITE | FD_CLOSE*/) == SOCKET_ERROR)
	{
		SC_WSAERROR(WSAEventSelect);
		goto end_error;
	}

	m_addr_in.sin_family = AF_INET;
	m_addr_in.sin_port = htons(port);
	m_addr_in.sin_addr.S_un.S_addr = inet_addr(ipaddr);

	if(m_addr_in.sin_addr.S_un.S_addr == INADDR_NONE)
	{
		struct hostent *h = gethostbyname(ipaddr);
		if(!h)	
		{
			SC_WSAERROR(gethostbyname);
			goto end_error;
		}
		memcpy(&(m_addr_in.sin_addr.S_un.S_addr), h->h_addr, sizeof(int));
	}

	if(connect(m_Socket, (struct sockaddr *)&m_addr_in, sizeof(m_addr_in)) != 0) 
	{
		DWORD dwError = WSAGetLastError();
		if(dwError != WSAEWOULDBLOCK)
		{
			SC_WSAERROR(connect);
			goto end_error;
		}
	}

	m_bConnectTry = true;

	return true;

end_error:

	WSACloseEvent(m_wsaEvent);
	closesocket(m_Socket);
	return false;
}

bool CConnectorEx::CheckEventEx(const DWORD& dwTimeoout)
{
	DWORD dwEvent;
	WSANETWORKEVENTS NetworkEvents;
	DWORD dwEventTotal = 1;
	bool bOK = false;

	// Wait for one of the sockets to receive I/O notification and 
	if((dwEvent = WSAWaitForMultipleEvents(dwEventTotal, &m_wsaEvent, FALSE,dwTimeoout,FALSE)) == WSA_WAIT_FAILED
		|| dwEvent == WSA_WAIT_TIMEOUT)
	{
		if(dwEvent == WSA_WAIT_TIMEOUT)
		{
			return true;
		}

		DebugPrint("WSAWaitForMultipleEvents() : ErrorCode=[%d]\n", WSAGetLastError());

		Close();
		return false;
	}

	// m_wsaEvent가 수동 리셋 모드이므로, WSAResetEvent()를 불러주어야 하는데, WSAEnumNetworkEvents()에서
	//		자동 리셋되므로 WSAResetEvent()를 호출할 필요 없어짐.
	if (WSAEnumNetworkEvents(m_Socket, m_wsaEvent, &NetworkEvents) == SOCKET_ERROR)
	{
		Close();
		return false;
	}

	bOK = true;

	if(bOK && NetworkEvents.lNetworkEvents & FD_CONNECT)
	{
		 bOK = OnConnect(NetworkEvents.iErrorCode[FD_CONNECT_BIT]);
		 if(!bOK)
		 {
			Close();
		 }
	}

	// 바쁜 경우에는 FD_READ 와 FD_WRITE가 동시에 전달될 수 있음.
	if(bOK && NetworkEvents.lNetworkEvents & FD_READ)
	{
		bOK = OnReceive(NetworkEvents.iErrorCode[FD_READ_BIT]);
	}

	if(bOK && NetworkEvents.lNetworkEvents & FD_WRITE)
	{
		bOK = OnWritable(NetworkEvents.iErrorCode[FD_WRITE_BIT]);
	}

	if(bOK && NetworkEvents.lNetworkEvents & FD_CLOSE)
	{
		//  host 의 프로그램에 의해 임의로 Close() 호출시 FD_CLOSE 올라오지 않음.
		// remote host의 연결 종료시에는 올라옴.
		bOK = OnClose(NetworkEvents.iErrorCode[FD_CLOSE_BIT]);
	}

	return bOK;
}

bool CConnectorEx::OnConnect(int iError)
{
	m_bConnectTry = false;

#ifdef _DEBUG
	DebugPrint("CConnectorEx::OnConnect() :  ErrorCode=[%d] Socket=[%d]\n", iError,m_Socket);
#endif		

	if(iError != 0)
	{
		return false;
	}

	if (WSAEventSelect(m_Socket, m_wsaEvent, FD_READ | FD_WRITE | FD_CLOSE) == SOCKET_ERROR)
	{
		SC_ERROR("CConnectorEx::WSAEventSelect() was failed\n");
		Close();
		return false;
	}

	m_bSendNextChunk = true;

	m_bConnected = true;

	return true;
}

bool CConnectorEx::OnClose(int iError)
{
//#ifdef _DEBUG
	ErrorLog("CConnectorEx::OnClose() :  ErrorCode=[%d] Socket=[%d]\n", iError,m_Socket);
//#endif	

	m_bSendNextChunk = false;

	if(m_wsaEvent)
	{
		WSACloseEvent(m_wsaEvent);
		m_wsaEvent = WSA_INVALID_EVENT;
	}

	return true;
}

bool CConnectorEx::OnReceive(int iError)
{
#ifdef _DEBUG
	DebugPrint("CConnectorEx::OnReceive() :  ErrorCode=[%d] Socket=[%d]\n", iError,m_Socket);
#endif		

	if(iError != 0)
	{
		return false;
	}


	PIO_BUFFER pIOBuffer = AllocIOBuffer();
	if(!pIOBuffer)
	{
		SC_ERROR("AllocIOBuffer() was failed\n");
		return false;
	}

	DWORD dwFlags = 0;
	DWORD dwRecv = 0;

	pIOBuffer->wsaBuf.len = sizeof(pIOBuffer->szBuffer);
	pIOBuffer->wsaBuf.buf = pIOBuffer->szBuffer;
	pIOBuffer->dwProcessed = 0;
	pIOBuffer->dwTransfer = 0;

	if (WSARecv(m_Socket,&(pIOBuffer->wsaBuf),1,&dwRecv,&dwFlags,NULL,NULL) == SOCKET_ERROR)
	{
		DWORD dwError = WSAGetLastError();
		if (dwError != WSA_IO_PENDING)
		{
			SC_ERROR("WSARecv() failed\n");
			Close();
			return false;
		}
#ifdef _DEBUG
		DebugPrint("WSARecv() == WSA_IO_PENDING : Socket=[%d]\n",m_Socket);
#endif		

		//....  어디에서 받는가?
	} 
	else
	{
		 pIOBuffer->dwTransfer = dwRecv;

		Push_RecvQueue(pIOBuffer);
	}

	return true;
}
bool CConnectorEx::OnWritable(int iError)
{
#ifdef _DEBUG
	DebugPrint("CConnectorEx::OnWritable() :  ErrorCode=[%d] Socket=[%d]\n", iError,m_Socket);
#endif		

	if(iError != 0)
	{
		return false;
	}

	PIO_BUFFER pIOBuffer = Lookup_SendQueue();
	if(pIOBuffer)
	{
		return SendChunk(pIOBuffer);
	}

	return true;
}

bool CConnectorEx::SendChunk(PIO_BUFFER pIOBuffer)
{
	assert(pIOBuffer);

	DWORD dwSent;

	pIOBuffer->wsaBuf.len = max(0,pIOBuffer->dwTransfer - pIOBuffer->dwProcessed);
	pIOBuffer->wsaBuf.buf = pIOBuffer->szBuffer + pIOBuffer->dwProcessed;

	if(pIOBuffer->wsaBuf.len > 0)
	{
		if (WSASend(m_Socket,&(pIOBuffer->wsaBuf),1,&dwSent,0,NULL,NULL) == SOCKET_ERROR)
		{
			m_bSendNextChunk = false;

			DWORD dwError = WSAGetLastError();
			if (dwError != WSA_IO_PENDING)
			{
				SC_ERROR("WSASend() failed\n");
				Close();
				return false;
			}

			// 다음번 OnWritable()시에 계속 전송 시도

			// Non-Overlapped I/O에서 WSA_IO_PENDING일 경우(Transport Provider's Buffer의 공간 부족의 경우),
			//		일부라도 복사되고, dwSent가 갱신되나????

			return true;
		}
		else
		{
			pIOBuffer->dwProcessed += dwSent;

			if (pIOBuffer->dwTransfer <= pIOBuffer->dwProcessed) 
			{
				PIO_BUFFER pIOBuffer2 = Pop_SendQueue();
				FreeIOBuffer(pIOBuffer2);
			}
		}
	}
	else
	{
		// 이미 처리된 버퍼이거나 잘못된 버퍼이므로 삭제됨
		PIO_BUFFER pIOBuffer2 = Pop_SendQueue();
		FreeIOBuffer(pIOBuffer2);
	}

	m_bSendNextChunk = true;

	return true;
}

///////////////////////////////////////////////////////////
// Send Queue 구현

bool CConnectorEx::SendBufferEx(const TCHAR* pszBuffer,const DWORD& dwLen)
{
	PIO_BUFFER pIOBuffer = NULL;

	pIOBuffer = AllocIOBuffer();
	if(!pIOBuffer)
		return false;

	int nLen = min(dwLen,MAX_BUF_LEN);
	memcpy(pIOBuffer->szBuffer,pszBuffer,nLen);
	pIOBuffer->dwTransfer = nLen;
	pIOBuffer->dwProcessed = 0;

	Push_SendQueue(pIOBuffer);

#ifdef _DEBUG
	DebugPrint("CConnectorEx::SendBufferEx() :  SendQueueSize=[%d] RecvQueueSize=[%d]\n", 
			m_SendQueue.size(),m_RecvQueue.size());
#endif		

	return true;
}

// Send Queue에 추가
void CConnectorEx::Push_SendQueue(PIO_BUFFER pIOBuffer)
{
	assert(pIOBuffer);

	if(pIOBuffer)
	{	
		CGuardLock guard(&m_LockObject_SendQueue);
		m_SendQueue.push(pIOBuffer);
	}
}

// Send Queue로 부터 하나의 전송 요청 얻기
PIO_BUFFER CConnectorEx::Pop_SendQueue()
{
	CGuardLock guard(&m_LockObject_SendQueue);

	PIO_BUFFER pIOBuffer = NULL;
	if(!m_SendQueue.empty())
	{
		pIOBuffer = m_SendQueue.front();
		m_SendQueue.pop();
	}

	return pIOBuffer;
}

PIO_BUFFER CConnectorEx::Lookup_SendQueue()
{
	CGuardLock guard(&m_LockObject_SendQueue);

	PIO_BUFFER pIOBuffer = NULL;
	if(!m_SendQueue.empty())
	{
		pIOBuffer = m_SendQueue.front();
	}
	return pIOBuffer;
}

// Loop에서 현재 쌓여있는 송신 패킷 전송
int CConnectorEx::SendFromQueue(int iMaxProcessCount_Once)
{
	if(!m_bSendNextChunk)
		return 0;

	CGuardLock guard(&m_LockObject_SendQueue);

	int nSentCount = 0;

	if(!m_SendQueue.empty())
	{
		PIO_BUFFER pIOBuffer = NULL;

		while(pIOBuffer = Lookup_SendQueue())
		{
			if(!SendChunk(pIOBuffer))
				break;

			++nSentCount;

			if(--iMaxProcessCount_Once <= 0)	// 나머지는 다음에 처리
				break;
		}
	}

	return nSentCount;
}


////////////////////////////////////////////////////////////////////////////////////
// IO Buffer Management

PIO_BUFFER CConnectorEx::AllocIOBuffer()
{
	CGuardLock guard(&m_LockObject_DirtyList);

	PIO_BUFFER pIOBuffer = NULL;
	if(m_qDirtyList.empty())
	{
		pIOBuffer = new IO_BUFFER;
	}
	else
	{
		pIOBuffer = m_qDirtyList.front();
		m_qDirtyList.pop();
	}

	memset(pIOBuffer,0,sizeof(IO_BUFFER));

	pIOBuffer->dwIndex = ++m_dwNextIOCount;

	return pIOBuffer;
}

void CConnectorEx::FreeIOBuffer(PIO_BUFFER pIOBuffer)
{
	if(pIOBuffer)
	{
		CGuardLock guard(&m_LockObject_DirtyList);

		if(m_nTotalDirtyListCount >= (int)m_qDirtyList.size())
		{
			delete pIOBuffer;
		}
		else
		{
			m_qDirtyList.push(pIOBuffer);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////
// Recv

void CConnectorEx::Push_RecvQueue(PIO_BUFFER pIOBuffer)
{
	assert(pIOBuffer);
	if(pIOBuffer)
	{	
		CGuardLock guard(&m_LockObject_RecvQueue);
		m_RecvQueue.push(pIOBuffer);
	}
}

PIO_BUFFER CConnectorEx::Pop_RecvQueue()
{
	CGuardLock guard(&m_LockObject_RecvQueue);

	PIO_BUFFER pIOBuffer = NULL;
	if(!m_RecvQueue.empty())
	{
		pIOBuffer = m_RecvQueue.front();
		m_RecvQueue.pop();
	}

	return pIOBuffer;
}

PIO_BUFFER CConnectorEx::Lookup_RecvQueue()
{
	CGuardLock guard(&m_LockObject_RecvQueue);

	PIO_BUFFER pIOBuffer = NULL;
	if(!m_RecvQueue.empty())
	{
		pIOBuffer = m_RecvQueue.front();
	}
	return pIOBuffer;
}

// Recv 버퍼 큐의 내용을 App 단에서 처리되도록 올려주는 역활을 수행한다
//
// return value 
//  0 (no error)	: 해당 버퍼 삭제
//  <0 (error)		: 해당 버퍼 잔존
//	>0 (no error with additional informatioon) : 미처리분 존제. 그러나 수신 버퍼에서는 삭제 처리됨
int CConnectorEx::ProcessRecvQueue(int iMaxProcessCount_Once)
{
	int nProcessedCount = 0;

	PIO_BUFFER pIOBuffer = NULL;
	while(pIOBuffer = Lookup_RecvQueue())
	{
		if(m_pfnOnReceive)
		{
			// pfnOnReceive()에서 해당 수신 버퍼의 처리나 미처리분에 대한 백업을 전담한다.
			// 
			int iError = m_pfnOnReceive(pIOBuffer,NULL);
			if(iError >= 0)	// no error
			{
				pIOBuffer = Pop_RecvQueue();
				if(pIOBuffer)
				{
					FreeIOBuffer(pIOBuffer);
				}

				++nProcessedCount;
			}
			else
			{
				// error
				return -1;
			}

			if(--iMaxProcessCount_Once <= 0)	// 나머지는 다음에 처리
				break;
		}
	}

	return nProcessedCount;
}
