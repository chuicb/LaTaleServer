// Socket4UDP.cpp

#include "StdAfx.h"

#include "Socket4UDP.h"
#include "DebugPrint.h"

CSocket4UDP::CSocket4UDP(void) : m_Socket(INVALID_SOCKET),m_usPort(0),m_bBroadcast(FALSE)
{
}

CSocket4UDP::~CSocket4UDP(void)
{
}

bool CSocket4UDP::Init(void)
{
	int nReturn = WSAStartup(0x0202, &m_wsaData);		// socket library loading
	if (nReturn != 0)
	{
		return false;
	}

	m_usPort = 0;

	return true;
}

bool CSocket4UDP::Exit(void)
{
	WSACleanup();

	return true;
}

bool CSocket4UDP::Create(USHORT usPort /* = 0*/,BOOL bBroadcast  /* = FALSE*/)
{
	m_Socket = socket(AF_INET,SOCK_DGRAM,0);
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

	iReturn = bind ( m_Socket, (SOCKADDR *) &sockAddr4UDP, sizeof (SOCKADDR) );
	if(iReturn == SOCKET_ERROR)
	{
		SC_WSAERROR("bind() failed\n");
		assert(false && "bind failed");
		return false;
	}

	m_usPort = usPort;
	m_bBroadcast = bBroadcast;

	return true;
}

bool CSocket4UDP::CreateWithoutBind()
{
	m_Socket = socket(AF_INET,SOCK_DGRAM,0);
	if(m_Socket == INVALID_SOCKET)
	{
		assert(false && "socket failed");
		return false;
	}

	return true;
}

// Multicast Group에 가입
int CSocket4UDP::Multicast_Add(TCHAR* pszMulticastIP,TCHAR* pszLocalIP)
{
	ip_mreq mreq;

	mreq.imr_multiaddr.s_addr = inet_addr(pszMulticastIP);
	mreq.imr_interface.s_addr = inet_addr(pszLocalIP);

	return setsockopt(m_Socket,IPPROTO_IP,IP_ADD_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
}

// Multicast Group에서 탈퇴
int CSocket4UDP::Multicast_Drop(TCHAR* pszMulticastIP,TCHAR* pszLocalIP)
{
	ip_mreq mreq;

	mreq.imr_multiaddr.s_addr = inet_addr(pszMulticastIP);
	mreq.imr_interface.s_addr = inet_addr(pszLocalIP);

	return setsockopt(m_Socket,IPPROTO_IP,IP_DROP_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
}

// 특정 NIC를 통해 Multicast data 송신토록 설정
int CSocket4UDP::Multicast_SetNIC(TCHAR* pszLocalIP)				
{
	IN_ADDR localAddr;
	localAddr.s_addr = inet_addr(pszLocalIP);

	return setsockopt(m_Socket,IPPROTO_IP,IP_MULTICAST_IF,(char*)&localAddr,sizeof(localAddr));
}

bool CSocket4UDP::Close(void)
{
	closesocket(m_Socket);
	m_Socket = INVALID_SOCKET;
	return true;
}

int CSocket4UDP::RecvFrom(TCHAR* pszBuffer, int nMaxLen)
{
	if(!pszBuffer)
	{
		SC_TRACE("Invalid Param : pszBuffer == NULL\n");
		assert(false && "Invalid parameter");
		return 0;
	}
	if(m_Socket == INVALID_SOCKET)
	{
		SC_ERROR("CSocket4UDP : m_Socket == INVALID_SOCKET\n");
		return 0;
	}

	m_nSockAddress = sizeof(m_SockAddress);
	memset(&m_SockAddress,0,m_nSockAddress);

	int nReadBytes = recvfrom(m_Socket,pszBuffer,nMaxLen,0,(SOCKADDR*)&m_SockAddress,&m_nSockAddress);
	if(nReadBytes == SOCKET_ERROR)
	{
		// Remote host가 실행되지 않은 경우에도 WSAECONNRESET(10054) 오류 발생
		SC_WSAERROR("recvfrom() failed\n");

		DWORD dwError = WSAGetLastError();
		//assert(false && "recvfrom failed");
		return 0;
	}

	// the remote side has shut down the connection gracefully
	if(nReadBytes == 0)
	{
		if(WSAGetLastError() == WSAECONNRESET)
			SC_TRACE("CSocket4UDP : WSAECONNRESET\n");
		else
		{
			assert(false && "recvfrom() returned 0");
			SC_WSAERROR("recvfrom() returned 0\n");
		}
		return 0;
	}

	if(nReadBytes < nMaxLen)
	{
		pszBuffer[nReadBytes] = '\0';
	}

//#ifdef _DEBUG
//	DebugPrint("ReveivedMsg=[%s]\n",pszBuffer);
//	GetPeerAddress();
//#endif

	return nReadBytes;
}

// 최근의 RecvFrom() or SendTo() 호출 이후에 호출하여 Peer 정보를 파악한다
bool CSocket4UDP::GetPeerAddress(TCHAR* pszPeerIP,USHORT& usPort)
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
int CSocket4UDP::SendTo(TCHAR* pszPeerIP,USHORT usPort,TCHAR* pszBuffer,int nLen)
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
			return 0;
		}

	}

	int nWrittenBytes = sendto(m_Socket, pszBuffer,nLen, 0,(SOCKADDR *) &peerAddr, (int)sizeof(peerAddr));
	if(nWrittenBytes == SOCKET_ERROR)
	{
		SC_WSAERROR("sendto() failed\n");
		assert(false && "sendto() failed");
		return 0;
	}

//#ifdef _DEBUG
//	DebugPrint("CSocket4UDP::SendTo : [%s][%d][%d]\n",pszBuffer,nLen,nWrittenBytes);
//#endif

	return nWrittenBytes;
}
