// UDPConnector.cpp

#include "StdAfx.h"

#include "UDPConnector.h"
#include "DebugPrint.h"

CUDPConnector::CUDPConnector(void) : m_Socket(INVALID_SOCKET),m_usPort(0),m_bBroadcast(FALSE)
{
}

CUDPConnector::~CUDPConnector(void)
{
}

bool CUDPConnector::Init(void)
{
	int nReturn = WSAStartup(0x0202, &m_wsaData);		// socket library loading
	if (nReturn != 0)
	{
		return false;
	}

	m_usPort = 0;

	return true;
}

bool CUDPConnector::Exit(void)
{
	WSACleanup();

	return true;
}

bool CUDPConnector::Create(USHORT usPort /* = 0*/,BOOL bBroadcast  /* = FALSE*/)
{
	m_Socket = WSASocket(AF_INET, SOCK_DGRAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
	if(m_Socket == INVALID_SOCKET)
	{
		assert(false && "socket failed");
		return false;
	}

	int iReturn = setsockopt ( m_Socket, SOL_SOCKET,SO_BROADCAST,(CHAR *) &bBroadcast,sizeof ( BOOL ));
	if ( SOCKET_ERROR == iReturn )
	{
		assert(false && "setsockopt(SO_BROADCAST) failed");
		return false;
	}

	//BOOL fFlag = TRUE;
	//int iReturn = setsockopt ( m_Socket, SOL_SOCKET,SO_REUSEADDR,(CHAR *) &fFlag,sizeof (fFlag));
	//if ( SOCKET_ERROR == iReturn )
	//{
	//	assert(false && "setsockopt(SO_REUSEADDR) failed");
	//	return false;
	//}

	// bind to a local socket and an interface.
	SOCKADDR_IN sockAddr4UDP = {0};
	sockAddr4UDP.sin_family = AF_INET;
	sockAddr4UDP.sin_addr.s_addr = htonl ( INADDR_ANY );
	sockAddr4UDP.sin_port = htons ( usPort );

	iReturn = bind( m_Socket, (SOCKADDR *) &sockAddr4UDP, sizeof (SOCKADDR) );
	if(iReturn == SOCKET_ERROR)
	{
		SC_WSAERROR("bind() failed");
		assert(false && "bind failed");
		return false;
	}

	m_usPort = usPort;
	m_bBroadcast = bBroadcast;

	memset(&m_olRecv, 0, sizeof(m_olRecv));

	m_olRecv.hEvent = WSACreateEvent();
	if(m_olRecv.hEvent == WSA_INVALID_EVENT)
	{
		SC_WSAERROR("WSACreateEvent() failed");
		return false;
	}

	return true;
}

// Multicast Group에 가입
int CUDPConnector::Multicast_Add(TCHAR* pszMulticastIP,TCHAR* pszLocalIP)
{
	ip_mreq mreq;

	mreq.imr_multiaddr.s_addr = inet_addr(pszMulticastIP);
	mreq.imr_interface.s_addr = inet_addr(pszLocalIP);

	return setsockopt(m_Socket,IPPROTO_IP,IP_ADD_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
}

// Multicast Group에서 탈퇴
int CUDPConnector::Multicast_Drop(TCHAR* pszMulticastIP,TCHAR* pszLocalIP)
{
	ip_mreq mreq;

	mreq.imr_multiaddr.s_addr = inet_addr(pszMulticastIP);
	mreq.imr_interface.s_addr = inet_addr(pszLocalIP);

	return setsockopt(m_Socket,IPPROTO_IP,IP_DROP_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
}

// 특정 NIC를 통해 Multicast data 송신토록 설정
int CUDPConnector::Multicast_SetNIC(TCHAR* pszLocalIP)				
{
	IN_ADDR localAddr;
	localAddr.s_addr = inet_addr(pszLocalIP);

	return setsockopt(m_Socket,IPPROTO_IP,IP_MULTICAST_IF,(char*)&localAddr,sizeof(localAddr));
}

bool CUDPConnector::Close(void)
{
	if(m_Socket != INVALID_SOCKET)
	{
		closesocket(m_Socket);
		m_Socket = INVALID_SOCKET;
	}

	if(m_olRecv.hEvent != WSA_INVALID_EVENT)
	{
		WSACloseEvent(m_olRecv.hEvent);
		m_olRecv.hEvent = WSA_INVALID_EVENT;
	}

	return true;
}


// 최근의 RecvFrom() or SendTo() 호출 이후에 호출하여 Peer 정보를 파악한다
bool CUDPConnector::GetPeerAddress(TCHAR* pszPeerIP,USHORT& usPort)
{
	char serverStr[NI_MAXSERV],hostStr[NI_MAXHOST];

	int iReturn = getnameinfo((SOCKADDR*)&m_SockAddress,m_nSockAddress,hostStr,NI_MAXHOST,serverStr,NI_MAXSERV,NI_NUMERICHOST | NI_NUMERICSERV);
	if(iReturn != 0)
	{
		assert(false && "getnameinfo failed");
		return false;
	}

	_tcscpy(pszPeerIP,hostStr);
	usPort = (USHORT)_ttoi(serverStr);

	//#ifdef _DEBUG
	//	DebugPrint("host=[%s] port=[%d]\n",hostStr,serverStr);
	//#endif

	return true;
}

// pszPeerIP는 반드시 숫자형 IP 사용
int CUDPConnector::SendTo(TCHAR* pszPeerIP,USHORT usPort,TCHAR* pszBuffer,int nLen)
{
	SOCKADDR_IN peerAddr;
	memset(&peerAddr,0,sizeof(SOCKADDR));
	peerAddr.sin_family = AF_INET;
	peerAddr.sin_port = htons ( usPort );
	if(m_bBroadcast)
	{
		peerAddr.sin_addr.s_addr = htonl (INADDR_BROADCAST );
	}
	else
	{
		if(pszPeerIP)
			peerAddr.sin_addr.s_addr = inet_addr(pszPeerIP);
		else
		{
			//peerAddr.sin_addr.s_addr =  htonl (INADDR_ANY);
			assert(false && "Invalid pszPeerIP");
			return SOCKET_ERROR;
		}

	}

	int nWrittenBytes = sendto(m_Socket, pszBuffer,nLen, 0,(SOCKADDR *) &peerAddr, (int)sizeof(peerAddr));
	if(nWrittenBytes == SOCKET_ERROR)
	{
		SC_WSAERROR("sendto() failed");
		assert(false && "sendto() failed");
		return SOCKET_ERROR;
	}

	//WSABUF  wbuf;
	//DWORD   flags,bytes;
	//int     rc;

	//wbuf.buf = pszBuffer;
	//wbuf.len = nLen;

	//bytes = flags = 0;

	//rc = WSASendTo(m_Socket,&wbuf,1,&bytes,&flags, (SOCKADDR *) &peerAddr, (int)sizeof(peerAddr),&m_olRecv,NULL);
	//if(rc == SOCKET_ERROR)
	//{
	//	if(WSAGetLastError() != WSA_IO_PENDING)
	//	{
	//		SC_WSAERROR("WSASendTo() failed");
	//		return SOCKET_ERROR;
	//	}
	//}

	return NO_ERROR;
}

int CUDPConnector::PostRecvFrom(TCHAR* pszBuffer,int nMaxLen)
{
	WSABUF  wbuf;
	DWORD   flags,bytes;
	int     rc;

	wbuf.buf = pszBuffer;
	wbuf.len = nMaxLen;

	bytes = flags = 0;

	rc = WSARecvFrom(m_Socket,&wbuf,1,&bytes,&flags,NULL,NULL,&m_olRecv,NULL);
	//rc = WSARecvFrom(m_Socket,&wbuf,1,&bytes,&flags, (SOCKADDR *)&m_From,&m_iFromLen,&m_olRecv,NULL);
	if(rc == SOCKET_ERROR)
	{
		DWORD dwError = WSAGetLastError();
		if(dwError!= WSA_IO_PENDING)
		{
			SC_WSAERROR("WSARecvFrom() failed");
			return SOCKET_ERROR;
		}
	}
	return NO_ERROR;
}

// if returnValue > 0, PostRecvFrom(). if =0 disconnected(??)
int CUDPConnector::Process(DWORD dwTimeout)
{
	int rc = 0;
	DWORD   flags,bytes;

	// Waite for a response
	rc = WaitForSingleObject((HANDLE)m_olRecv.hEvent, dwTimeout);
	if (rc == WAIT_FAILED)
	{
		SC_ERROR("WaitForSingleObject() failed\n");
		return -2;	// system error
	}
	else if(rc == WAIT_TIMEOUT)
	{
		//DebugPrint("Request timed out.\n");
		return -1;		// timeout
	}

	//{
		bytes = flags = 0;

		rc = WSAGetOverlappedResult(m_Socket,&m_olRecv,&bytes,FALSE,&flags);
		if (rc == FALSE)
		{
			SC_WSAERROR("WSAGetOverlappedResult() failed");
			return -2;
		}

		WSAResetEvent(m_olRecv.hEvent);

	//}
	return bytes;
}