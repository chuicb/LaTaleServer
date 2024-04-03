// OSPGameLogConnector.cpp

#include "StdAfx.h"
#include "OSPGameLogConnector.h"
#include "OSPAPI.h"
#include "Connector.h"
#include "OSPPacket.h"
#include "LogFile.h"

//---------------------------------------------------------------------
COSPGameLogConnector* COSPGameLogConnector::m_pInstance = NULL;

COSPGameLogConnector::COSPGameLogConnector(void) 
{
	SetLogginMode(0);
	SetLoggingFileName("OSPLog");
}

COSPGameLogConnector::~COSPGameLogConnector(void)
{
}

bool COSPGameLogConnector::Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode)
{
	SetCallbackFunc(COSPGameLogConnector::OnReceivedPacket);
	return  COSPLogConnector::Init(pszIPAddress, usPort,iLoggingMode);
}

int COSPGameLogConnector::OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID /*pThis*/)
{
	TCHAR szBuf[LEN_COMMAND+1] = {0,};
	memcpy(&szBuf,pszBuf,nReceived);

	DebugPrint("OSPLog return = [%s]\n",szBuf);

	return nReceived;
}

