// CListenSocket.cpp: implementation of the CListenSocket class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CListenSocket.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

bool CListenSocket::m_bConnecable = false;

CListenSocket::CListenSocket() : m_Socket(INVALID_SOCKET)
{

}

CListenSocket::~CListenSocket()
{
	Close();
}

void CListenSocket::Close()
{
	if(m_Socket != INVALID_SOCKET)
	{
		::closesocket(m_Socket);
		m_Socket = INVALID_SOCKET;
	}
}

bool CListenSocket::Create(UINT16 serverPort)
{
	m_Socket = WSASocket(AF_INET,SOCK_STREAM,IPPROTO_IP,NULL,0,WSA_FLAG_OVERLAPPED);
	if(INVALID_SOCKET == m_Socket)
	{
		SC_WSAERROR(WSASocket);
		return false;
	}


	// Disable send/recv buffering on the socket. winsock send/recv directly from/to our buffers, thereby reducing CPU usage.
	int nZero = 0;
	// 퍼포먼스 관련한 버퍼 크기 조절은 지양한다
	// http://msdn.microsoft.com/msdnmag/issues/1000/winsock/ (Write Scalable Winsock Apps Using Completion Ports)
	//if(ERRORCHECK(::setsockopt(m_Socket,SOL_SOCKET,SO_SNDBUF,(char*)&nZero,sizeof(nZero))) )
	//{
	//	SC_WSAERROR(setsockopt_sndbuf);
	//	return false;
	//}
	//nZero = 0;
	//if(ERRORCHECK(::setsockopt(m_Socket,SOL_SOCKET,SO_RCVBUF,(char*)&nZero,sizeof(nZero))) )
	//{
	//	SC_WSAERROR(setsocket_rcvbuf);
	//	return false;
	//}

#if 0
	nZero = sizeof(nZero);
	if(ERRORCHECK(::getsockopt(m_Socket,SOL_SOCKET,SO_RCVBUF,(char*)&nZero,&nZero)) )
	{
		SC_WSAERROR(setsocket_rcvbuf);
		return false;
	}
	if(ERRORCHECK(::getsockopt(m_Socket,SOL_SOCKET,SO_SNDBUF,(char*)&nZero,&nZero)) )
	{
		SC_WSAERROR(setsocket_rcvbuf);
		return false;
	}
#endif


	const int on= 1;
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
#if 0
	if(ERRORCHECK(::getsockopt(m_Socket,IPPROTO_TCP,TCP_NODELAY,(char*)&nZero,&len)) )
	{
		SC_WSAERROR(getsocket_nodelay);
		return false;
	}
#endif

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


	//LINGER linger;
	//linger.l_onoff = 1;
	//linger.l_linger = 0;
	//if(ERRORCHECK(::setsockopt(m_Socket,SOL_SOCKET,SO_LINGER,(char*)&linger,sizeof(linger))) )
	//{
	//	SC_WSAERROR(setsockpot_liger);
	//	return false;
	//}

	// condition function이 호출된 이후에 connection accept되어지도록 한다. SYN attack 방지책
	//if(ERRORCHECK(::setsockopt(m_Socket,SOL_SOCKET,SO_CONDITIONAL_ACCEPT,(char*)&on,sizeof(on))) )
	//{
	//	SC_WSAERROR(setsockopt_conditional_accept);
	//	return false;
	//}
	//int value = -1;
	//if(ERRORCHECK(::getsockopt(m_Socket,SOL_SOCKET,SO_CONDITIONAL_ACCEPT,(char*)&value,&len)) )
	//{
	//	SC_WSAERROR(getsockopt_conditional_accept);
	//	return false;
	//}

	SOCKADDR_IN localAddr;
	memset(&localAddr,0,sizeof(SOCKADDR_IN));
	localAddr.sin_family = AF_INET;
	localAddr.sin_port = htons(serverPort);
	localAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	if(ERRORCHECK(::bind(m_Socket,(struct sockaddr*)&localAddr,sizeof(localAddr))) )
	{
		SC_WSAERROR(bind);
		return false;
	}

	//if(ERRORCHECK(::listen(m_Socket,SOMAXCONN)))
	if(ERRORCHECK(::listen(m_Socket,50)))
	{
		SC_WSAERROR(listen);
		return false;
	}

	return true;
}

int CALLBACK ConditionFunc(
	LPWSABUF lpCallerId,		// IN
	LPWSABUF lpCallerData,		// IN
	LPQOS lpSQOS,				// IN OUT
	LPQOS lpGQOS,				// IN OUT	(reserved for socket group)
	LPWSABUF lpCalleeId,		// IN
	LPWSABUF lpCalleeData,		// OUT
	GROUP FAR *g,				// OUT
	DWORD_PTR dwCallbackData	// IN
)
{
	int ret = CF_ACCEPT;	// CF_REJECT , CF_DEFER
	struct sockaddr_in* pRemote;
	if(lpCallerId)
		pRemote = (struct sockaddr_in*)lpCallerId->buf;
	else
	{
		SC_ERROR("Invalid CallerID\n");
		return CF_REJECT;
	}

	if(!CListenSocket::IsConnectable())
	{
		SC_ERROR("Server is not ready\n");
		return CF_REJECT;
	}

	lpGQOS = NULL;
	g = 0;
	lpCalleeData = NULL;

	dwCallbackData;
	lpCalleeData;
	lpCalleeId;
	lpCallerData;
	lpSQOS;

	struct  in_addr* pPeer = (struct  in_addr*)&(pRemote->sin_addr);

	DebugPrint("Peer=[%d.%d.%d.%d:%d]\n",pPeer->S_un.S_un_b.s_b1
		,pPeer->S_un.S_un_b.s_b2
		,pPeer->S_un.S_un_b.s_b3
		,pPeer->S_un.S_un_b.s_b4
		,pRemote->sin_port);


	// IP filtering 제공
	// reject ip list(Black List)에 들어있는 모든 peer의 연결은 reject함
	// reject ip list(Black List)에 들지않는 모든 peer의 연결은 accept됨


	// IP filtering strategy
	//		1. 해당 목록을 서버의 restart없이 동적으로 갱신가능해야 한다.		(서버의 필터링 관련 refresh 패킷)
	//		2. 게임 로직과 분리된 모듈로 제공되어 차후 patch가 가능해야 한다.	(별도의 ipFilteringList.dll 로 제공)
	//		3. 목록에 대한 수정이 용이해야 한다.								(formatted-text 파일로 구성)

	return ret;
}

SOCKET CListenSocket::Accept()
{
	//return ::WSAAccept(m_Socket,NULL,NULL,ConditionFunc,0);
	return ::WSAAccept(m_Socket,NULL,NULL,NULL,0);
}
