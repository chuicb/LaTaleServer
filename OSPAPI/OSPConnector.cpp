// OSPConnector.cpp

#include "StdAfx.h"

#include "OSPAPI.h"
#include "Connector.h"
#include "OSPConnector.h"

#include "OSPPacket.h"

COSPConnector* COSPConnector::m_pInstance = NULL;

COSPConnector::COSPConnector(void) : m_uiNextSequenceID(0),m_bAuthenticated(false)
{
	m_iMode = 0;
}

COSPConnector::~COSPConnector(void)
{
}

bool COSPConnector::Init(TCHAR* pszIPAddress,u_short usPort)
{
	if(pszIPAddress[0] == '\0' || usPort == 0)
	{
#ifdef _DEBUG
		_ASSERTE(pszIPAddress[0] != '\0' || usPort != 0);
#endif
		return false;
	}

	m_bAuthenticated = false;

	if(IsConnected())
	{
		Exit();
	}

	if(!CmyAsynchSocket4Client::Init())
		return false;

	SetCallbackFunc(COSPConnector::OnReceivedPacket);

	return Connect(pszIPAddress,usPort);
}


int COSPConnector::OnConnect(DWORD Event)
{
	if(CmyAsynchSocket4Client::OnConnect(Event) < 0)
		return -1;

	SetAuthenicated(false);

	if(!CMD_G2O_AUTHENTICATION(OSP_GAMESERCIVEID_LATALE,OSP_PROTOCOL_VERSION))
	{
		return -1;
	}

	return 0;
}
