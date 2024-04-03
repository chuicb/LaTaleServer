#include "StdAfx.h"
#include "LTPing2.h"

//#define _TT

#define MIN_ICMP_PACKET_SIZE 8    //minimum 8 byte icmp packet (just header)
#define MAX_ICMP_PACKET_SIZE 1024 //Maximum icmp packet size


void DebugPrint(const TCHAR* lpOutputString, ...)
{
	va_list args;
	char tmp[1000];

	va_start(args, lpOutputString);
	vsprintf(tmp, lpOutputString, args);
	va_end(args);

	OutputDebugString(tmp);
}

CLTPing2::CLTPing2(void) : 
m_s(INVALID_SOCKET)
{
	m_TimerFrequency = 0;
	m_dwLastError = 0;
}

CLTPing2::~CLTPing2(void)
{
}

bool CLTPing2::Init()
{
	WSADATA wsa;
	int rc = 0;

	if((rc = WSAStartup(MAKEWORD(2,2), &wsa)) != 0)
	{
		return false;
	}

	//Use the High performace counter to get an accurate RTT
	LARGE_INTEGER Frequency;
	Frequency.QuadPart = 0;
	if (QueryPerformanceFrequency(&Frequency))
		m_TimerFrequency = Frequency.QuadPart;
	else 
		return false;

	m_dwLastError = 0;

	return true;
}

void CLTPing2::Exit(void)
{
	WSACleanup();
}

void CLTPing2::Close()
{
	if(m_s != INVALID_SOCKET) 
	{
		closesocket(m_s);
		m_s = INVALID_SOCKET;
	}
}

// -1(timeout), -2(system error)
int CLTPing2::Ping2(TCHAR* pszHostName, CPingReply& pr, DWORD dwTimeout, UCHAR /*nTTL*/, UCHAR nPacketSize) 
{
	int iRet = -2;
	char* pICMP = NULL;
	char* pRecvBuf = NULL;

	//Parameter validation
	if (nPacketSize > MAX_ICMP_PACKET_SIZE || nPacketSize < MIN_ICMP_PACKET_SIZE)
	{
		m_dwLastError = WSAENOBUFS;
		return -2;
	}

	m_s = WSASocket(AF_INET, SOCK_RAW, IPPROTO_ICMP, NULL, 0, 0);
	if(m_s == INVALID_SOCKET) 
	{
		DebugPrint("socket() failed\n");
		m_dwLastError = GetLastError();
		return -2;
	}

	//Resolve the address of the host to connect to
	sockaddr_in dest;
	memset(&dest,0,sizeof(dest));
	unsigned long addr = inet_addr(pszHostName);
	if (addr == INADDR_NONE)
	{
		//Not a dotted address, then do a lookup of the name
		hostent* hp = gethostbyname(pszHostName);
		if (hp)
		{
			memcpy(&(dest.sin_addr),hp->h_addr,hp->h_length);
			dest.sin_family = hp->h_addrtype;
		}
		else
		{
			m_dwLastError = GetLastError();
			DebugPrint("CPing::Ping2, Could not resolve the host name %s\n", pszHostName);
			goto ret_pos;
		}
	}
	else
	{
		dest.sin_addr.s_addr = addr;
		dest.sin_family = AF_INET;
	}

	//Allocate the ICMP packet
	int nBufSize = nPacketSize + sizeof(ICMP_HEADER);
	pICMP = new char[nBufSize];
	FillIcmpData((LPICMP_HEADER) pICMP, nBufSize);

#ifdef _TT
	//Get the tick count prior to sending the packet
	LARGE_INTEGER TimerTick;
	QueryPerformanceCounter(&TimerTick);
	__int64 nStartTick = TimerTick.QuadPart;
#else
	m_dwTime = GetTickCount();
#endif
	//Send of the packet
	int nWrote = sendto(m_s, pICMP, nBufSize, 0, (sockaddr*)&dest, sizeof(dest));
	if (nWrote == SOCKET_ERROR)
	{
		m_dwLastError = GetLastError();

		DebugPrint(_T("CPing::Ping2, sendto failed\n"));
		goto ret_pos;
	}

	//Sleep(1);

	//allocate the recv buffer
	pRecvBuf = new char[MAX_ICMP_PACKET_SIZE];
	BOOL bReadable;
	sockaddr_in from;
	int nFromlen = sizeof(from);
	int nRead = 0;

	//Allow the specified timeout
	if (IsSocketReadible(m_s, dwTimeout, bReadable))
	{
		if (bReadable)
		{
			//Receive the response
			nRead = recvfrom(m_s, pRecvBuf, MAX_ICMP_PACKET_SIZE, 0, (sockaddr*)&from, &nFromlen);
		}
		else
		{
			DebugPrint("CPing::Ping2, timeout occured while awaiting recvfrom\n");
			m_dwLastError = WSAETIMEDOUT;
			iRet = -1;
			goto ret_pos;
		}
	}
	else
	{
		DebugPrint("CPing::Ping2, IsReadible call failed\n");
		goto ret_pos;
	}

#ifdef _TT
	//Get the current tick count
	QueryPerformanceCounter(&TimerTick);
#else
	m_dwTime = GetTickCount() - m_dwTime;
#endif

	//Now check the return response from recvfrom
	if (nRead == SOCKET_ERROR)
	{
		DebugPrint(_T("CPing::Ping2, recvfrom call failed\n"));
		goto ret_pos;
	}

	//Decode the response we got back
	BOOL bSuccess = DecodeResponse(pRecvBuf, nRead, &from);

	//If we successfully decoded the response, then return the
	//values in the CPingReply instance
	if (bSuccess)
	{
		pr.Address = from.sin_addr;
#ifdef _TT
		pr.RTT = (ULONG) ((TimerTick.QuadPart - nStartTick) * 1000 / m_TimerFrequency);
#else
		pr.RTT = m_dwTime;
#endif
		iRet = pr.RTT;
	}
	else
		iRet = -2;

ret_pos:

	if(pRecvBuf)
		delete [] pRecvBuf;

	if(pICMP)
		delete [] pICMP;

	Close();

	return iRet;
}

BOOL CLTPing2::IsSocketReadible(SOCKET socket, DWORD dwTimeout, BOOL& bReadible)
{
	timeval timeout = {dwTimeout/1000, dwTimeout % 1000};
	fd_set fds;
	FD_ZERO(&fds);
	FD_SET(socket, &fds);
	int nStatus = select(0, &fds, NULL, NULL, &timeout);
	if (nStatus == SOCKET_ERROR)
	{
		return FALSE;
	}
	else
	{
		bReadible = !(nStatus == 0);
		return TRUE;
	}
}


//Decode the raw Ip packet we get back
BOOL CLTPing2::DecodeResponse(char* pBuf, int nBytes, sockaddr_in* from) 
{
#ifdef _TT
	//Get the current tick count
	LARGE_INTEGER TimerTick;
	QueryPerformanceCounter(&TimerTick);
#endif

	LPIP_HEADER pIpHdr = (LPIP_HEADER) pBuf;
	int nIpHdrlen = pIpHdr->h_len * 4; //Number of 32-bit words*4 = bytes

	//Not enough data recieved
	if (nBytes < nIpHdrlen + MIN_ICMP_PACKET_SIZE) 
	{
		DebugPrint(_T("Received too few bytes from %s\n"), inet_ntoa(from->sin_addr));
		SetLastError(ERROR_UNEXP_NET_ERR);
		return FALSE;
	}

	//Check it is an ICMP_ECHOREPLY packet
	LPICMP_HEADER pIcmpHdr = (LPICMP_HEADER) (pBuf + nIpHdrlen);
	if (pIcmpHdr->i_type != 0) //type ICMP_ECHOREPLY is 0
	{
		DebugPrint(_T("non-echo type %d recvd\n"), pIcmpHdr->i_type);
		SetLastError(ERROR_UNEXP_NET_ERR);
		return FALSE;
	}

	//Check it is the same id as we sent
	if (pIcmpHdr->i_id != (USHORT)GetCurrentProcessId()) 
	{
		//DebugPrint(_T("Received someone else's packet!\n"));
		SetLastError(ERROR_UNEXP_NET_ERR);
		return FALSE;
	}

	return TRUE;
}

//generate an IP checksum based on a given data buffer
USHORT CLTPing2::GenerateIPChecksum(USHORT* pBuffer, int nSize) 
{
	unsigned long cksum = 0;

	while (nSize > 1) 
	{
		cksum += *pBuffer++;
		nSize -= sizeof(USHORT);
	}

	if (nSize) 
		cksum += *(UCHAR*)pBuffer;

	cksum = (cksum >> 16) + (cksum & 0xffff);
	cksum += (cksum >>16);
	return (USHORT)(~cksum);
}

//Fill up the ICMP packet with defined values
void CLTPing2::FillIcmpData(LPICMP_HEADER pIcmp, int nData)
{
	pIcmp->i_type    = 8; //ICMP_ECHO type
	pIcmp->i_code    = 0;
	pIcmp->i_id      = (USHORT) GetCurrentProcessId();
	pIcmp->i_seq     = 0;
	pIcmp->i_cksum   = 0;
	pIcmp->timestamp = GetTickCount();

	//Set up the data which will be sent
	int nHdrSize = sizeof(ICMP_HEADER);
	char* pData = ((char*)pIcmp) + nHdrSize;
	memset(pData, 'E', nData - nHdrSize);

	//Generate the checksum
	pIcmp->i_cksum = GenerateIPChecksum((USHORT*)pIcmp, nData);
}

