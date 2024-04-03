// ICMPEcho.cpp
#include "StdAfx.h"
#include <stdio.h>

#include ".\icmpecho.h"

#pragma comment(lib,"iphlpapi.lib")

CICMPEcho::CICMPEcho(void) : m_hICMP(INVALID_HANDLE_VALUE),m_ulIPAddr_NetworkOrder(INADDR_NONE),m_dwLastError(0)
{
}

CICMPEcho::~CICMPEcho(void)
{
}

bool CICMPEcho::Init()
{
	WSADATA wsd;
	int rc = 0;

	m_dwLastError = 0;

	if((rc = WSAStartup(MAKEWORD(2,2), &wsd)) != 0)
	{
		return false;
	}

	if(m_hICMP != INVALID_HANDLE_VALUE)
		Exit();

	m_hICMP = IcmpCreateFile();
	if(m_hICMP == INVALID_HANDLE_VALUE)
	{
		m_dwLastError = GetLastError();
		return false;
	}

	m_ulIPAddr_NetworkOrder = 0;

	return true;
}


void CICMPEcho::Exit()
{
	if(m_hICMP != INVALID_HANDLE_VALUE)
	{
		IcmpCloseHandle(m_hICMP);
		m_hICMP = INVALID_HANDLE_VALUE;
	}

	WSACleanup();
}

// "1.2.3.4" --> Network byte ordered address
unsigned long CICMPEcho::ResolveIP(TCHAR* pszIP)
{
	m_ulIPAddr_NetworkOrder =(IPAddr)inet_addr(pszIP);
	return m_ulIPAddr_NetworkOrder;
}

// HostName (through DNS or WINS, whichever appropriate) --> network byte ordered address
unsigned long CICMPEcho::ResolveName(TCHAR* pszHostName)
{
	hostent* phostent;
	phostent = gethostbyname(pszHostName);
	if (phostent == NULL)
	{
		m_ulIPAddr_NetworkOrder = 0;
	}
	else
		m_ulIPAddr_NetworkOrder = *(DWORD*)(*phostent->h_addr_list);

	return m_ulIPAddr_NetworkOrder;
}


// return value : >=0 (success),-1(timeout), -2(resolve error), -3(system error)
//
int CICMPEcho::Ping(TCHAR* pszRemoteAddress, int iPingTimeout)
{
	if(m_hICMP == INVALID_HANDLE_VALUE)
	{
		return -3;
	}

	unsigned long ulIP = ResolveIP(pszRemoteAddress);
	if(ulIP == INADDR_NONE)
	{
		ulIP = ResolveName(pszRemoteAddress);
		if(ulIP == 0)
		{
			return -2;
		}
	}

	char reply[sizeof(icmp_echo_reply)+8];
	icmp_echo_reply* iep=(icmp_echo_reply*)&reply;
	iep->RoundTripTime = 0xffffffff;

#if 1
	DWORD dwRetVal = IcmpSendEcho(m_hICMP,m_ulIPAddr_NetworkOrder,0,0,NULL,reply,sizeof(icmp_echo_reply)+8,iPingTimeout);
	if(dwRetVal == 0) 
	{
		m_dwLastError = GetLastError();
		return -1;
	}
	else
	{
#ifdef _DEBUG
		if(dwRetVal != 0) 
			printf("\tReceived %ld icmp message responses from %s : [%d]\n", dwRetVal, pszRemoteAddress,iep->RoundTripTime);
#endif
	}

#else
	//TCHAR szSendData[20] = {0,};
	//LPVOID lpReplyBuffer = NULL;
	//int nReplyLen = sizeof(ICMP_ECHO_REPLY) + sizeof(szSendData);

	//lpReplyBuffer = (VOID*) new TCHAR[nReplyLen];

	//DWORD dwRetVal = IcmpSendEcho(m_hICMP,m_ulIPAddr_NetworkOrder,szSendData,sizeof(szSendData),NULL,lpReplyBuffer,nReplyLen,iPingTimeout);
	//if(dwRetVal == 0) 
	//{
	//	m_dwLastError = GetLastError();
	//	return -3;
	//}
	//else
	//{
	//	PICMP_ECHO_REPLY pEchoReply = (PICMP_ECHO_REPLY)lpReplyBuffer;

	//	printf("\tReceived %ld icmp message responses from %s : [%d]\n", dwRetVal, pszRemoteAddress,iep->RoundTripTime);
	//	printf("\tMessage: %s\n", pEchoReply->Data);
	//}
#endif

	return iep->RoundTripTime;
}

//// ulIP_HostOrder (host order ip address) --> "xxx.xxx.xxx.xxx"
//TCHAR* CICMPEcho::GetIP(unsigned long ulIP_HostOrder)
//{
//	struct in_addr inetAddr;
//	inetAddr.s_addr = (IPAddr)ulIP_HostOrder;
//	_tcsncpy(m_szIP,inet_ntoa(inetAddr),49);
//
//	return m_szIP;
//}

