// Connector2GS.cpp

#include "StdAfx.h"
#include "Connector2GS.h"

#include "CPacketComposer.h"
#include "LT_Error.h"

#include "PacketMsg.h"

#include "packetID.h"

CConnector2GS::CConnector2GS(void) 
{
	m_nTest = 0x1234;
}

CConnector2GS::~CConnector2GS(void)
{
}

bool CConnector2GS::Init()
{
	SetDispathFunc(DispatchPacketChunk);
	return CConnector::Init();
}

bool CConnector2GS::Exit()
{
	CConnector::Exit();
	return true;
}

int CConnector2GS::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;

	return 0;
}

int CConnector2GS::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnector2GS::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	CConnector2GS* pSelf = (CConnector2GS*) pThis;

	CPacketMsg msg = *pPacketMsg;

	TCHAR* pBuffer = (TCHAR*)msg.GetReadPoint();

	switch(msg.GetPacketID())
	{
		case AUTH_SC_LOGIN :
			{
				RESULTCODE		resultCode = 0;
				USERID			uid = 0;
				PASSPORT		passport = 0;
				UINT16			uiServerID = 0;
				TCHAR			ID[LEN_ID+1] ={0,};

				GETVALUE(resultCode);
				if(resultCode == 0)
				{
					GETVALUE(uid);
					GETVALUE(passport);
					GETVALUE(uiServerID);
					GETDATA(ID,LEN_ID+1);
				}

				DebugPrint(">>>[%d][%d][%d][%d][%s] \n",resultCode,uid,passport,uiServerID,ID);

			}
			break;
		default:
			DebugPrint(">>>[%d][%d][%d] \n",msg.GetLength(),msg.GetKey(),msg.GetPacketID());
			break;
	}
}
