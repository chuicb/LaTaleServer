//UDPSocket2MServer.cpp

#include "StdAfx.h"

#include "UDPSocket2MServer.h"

CUDPSocket2MServer::CUDPSocket2MServer(void) : m_dwSendPeriod(10000L)
{
	memset(&m_szPeerIPAddress,0,sizeof(m_szPeerIPAddress));
	m_usPeerPort = 0;
}

CUDPSocket2MServer::~CUDPSocket2MServer(void)
{
}

void CUDPSocket2MServer::SetPeerInfo(TCHAR* pszPeerIP,USHORT usPeerPort)
{
	if(pszPeerIP)
		_tcsncpy(m_szPeerIPAddress,pszPeerIP,20);
	m_usPeerPort = usPeerPort;
}

// 데이타를 MServer로 전송(UDP)
int CUDPSocket2MServer::SendData(TCHAR* pszData,int nLen)
{
	if(!pszData)
	{
		assert(false && "pszData == NULL");
		return false;
	}

	int nSent = 0;
	nSent = SendTo(m_szPeerIPAddress,m_usPeerPort,pszData,nLen);
	if(nSent != nLen)
	{
		assert(false && "nSent != nLen");
		return nSent;
	}
	return nSent;
}


// 현 서버 통계 정보를 MServer로 전송
int CUDPSocket2MServer::Send_G2M_ServerStatisticsInfo(SERVER_STATISTICS_INFO* pServerStatInfo)
{
	if(!pServerStatInfo)
	{
		assert(false && "pServerStatInfo == NULL");
		return false;
	}

	int nLen = sizeof(SERVER_STATISTICS_INFO);
	int nSent = 0;
	nSent = SendTo(m_szPeerIPAddress,m_usPeerPort,(TCHAR*)pServerStatInfo,nLen);
	if(nSent != nLen)
	{
		assert(false && "nSent != nLen");
		return nSent;
	}
	return nSent;
}


// 현 서버 정보를 MServer로 전송
int CUDPSocket2MServer::Send_G2M_ServerInfo(SERVER_INFO* pServerInfo)
{
	if(!pServerInfo)
	{
		assert(false && "pServerInfo == NULL");
		return false;
	}

	int nLen = sizeof(SERVER_INFO);
	int nSent = 0;
	nSent = SendTo(m_szPeerIPAddress,m_usPeerPort,(TCHAR*)pServerInfo,nLen);
	if(nSent != nLen)
	{
		assert(false && "nSent != nLen");
		return nSent;
	}
	return nSent;
}
