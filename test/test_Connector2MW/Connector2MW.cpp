// Connector2MW.cpp

#include "StdAfx.h"
#include "Connector2MW.h"
#include "SessionManager2.h"

#include "CIOCP.h"

CConnector2MW::CConnector2MW(void) 
{
}

CConnector2MW::~CConnector2MW(void)
{
}

bool CConnector2MW::Init()
{
	return CConnectOnly::Init();
}

bool CConnector2MW::Exit()
{
	CConnectOnly::Exit();
	return true;
}

int CConnector2MW::OnConnect(DWORD Event)
{
	if(CConnectOnly::OnConnect(Event) <0)
		return -1;


	// 


	return 0;
}

int CConnector2MW::OnClose(DWORD dwEvent)
{
	return CConnectOnly::OnClose(dwEvent);
}

CSessionContext* CConnector2MW::Associate(SOCKET sock)
{
	UINT uiInstanceID = 0;
	UINT uiSessionID = 0;
//	CSessionContext* pSessionContext =  GetSessionMgr2()->NewSession(sock,uiInstanceID);
//	if(!pSessionContext)
//	{
//		return NULL;
//	}
//	uiSessionID = pSessionContext->GetSessionID();
//
	//if(!GetIOCPMgr().Associate((HANDLE)sock,(DWORD)uiSessionID))
	//{
	//	GetSessionMgr2()->DeleteSession(uiSessionID);
	//	return NULL;
	//}
	//return pSessionContext;

	return NULL;
}