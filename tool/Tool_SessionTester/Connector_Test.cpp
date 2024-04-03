#include "StdAfx.h"
#include ".\connector_test.h"

CConnector_Test::CConnector_Test(void) : m_dwSessionID(0)
{
}

CConnector_Test::~CConnector_Test(void)
{
}

bool CConnector_Test::OnConnect()
{
	if(!CConnectOnly::OnConnect())
		return false;

	DebugPrint("CConnector_Test::OnConnect() : SessionID=[%u] \n",GetSessionID());

	return true;
}

bool CConnector_Test::OnClose()
{
	if(!CConnectOnly::OnClose())
		return false;

	return true;
}


void CConnector_Test::SendPacket_Test(CSessionContext* pSessionContext)
{
	//SENDPACKET2MW_BEGIN(AUTH_SMW_LOGOUT)
	//	packet.PushBack(pSessionContext->GetID(),g_LEN_ID+1);
	//	packet.PushBack(pSessionContext->GetIP(),LEN_IP+1);
	//	packet << iCafeID << uiServerID;
	//	packet.PushBack((BYTE*)&tmLogin,sizeof(tmLogin));
	//	packet << iPlayMinute;
	//SENDPACKET2MW_END()
}
