

// OSPEventLogConnector.cpp

#include "StdAfx.h"
#include "OSPEventLogConnector.h"
#include "../OSPAPI/OSPPacket.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//---------------------------------------------------------------------
COSPEventLogConnector* COSPEventLogConnector::m_pInstance = NULL;

COSPEventLogConnector::COSPEventLogConnector(void) 
{
	SetLogginMode(1);
	SetLoggingFileName("OSPEventLog");
}

COSPEventLogConnector::~COSPEventLogConnector(void)
{
}

bool COSPEventLogConnector::Init(TCHAR* pszIPAddress,u_short usPort,int iLoggingMode)
{
	SetCallbackFunc(COSPEventLogConnector::OnReceivedPacket);
	return  COSPLogConnector::Init(pszIPAddress, usPort,iLoggingMode);
}

int COSPEventLogConnector::OnReceivedPacket(BYTE* pszBuf,int nReceived,LPVOID /*pThis*/)
{
	TCHAR szBuf[LEN_COMMAND+1] = {0,};
	memcpy(&szBuf,pszBuf,nReceived);

	DebugPrint("OSPEventLog return = [%s]\n",szBuf);

	return nReceived;
}

