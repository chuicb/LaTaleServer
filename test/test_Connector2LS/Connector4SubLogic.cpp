// Connector4SubLogic.cpp

#include "stdafx.h"
#include "PacketMsg.h"
#include "Connector4SubLogic.h"

#include "Util.h"
#include "PacketProcDefines.h"
#include "LT_Error.h"

#define LEN_ID	12

extern CConnector4SubLogic g_connector;
extern TCHAR g_szEKey[];

CConnector4SubLogic::CConnector4SubLogic(void) : m_usPort(0)
{
}

CConnector4SubLogic::~CConnector4SubLogic(void)
{
}

bool CConnector4SubLogic::Init()
{
	m_sIP.empty();
	m_usPort = 0;

	SetDispathFunc(CConnector4SubLogic::DispatchPacketChunk);

	return CConnector::Init();
}

bool CConnector4SubLogic::Exit()
{
	return CConnector::Exit();
}


void CConnector4SubLogic::SetServerInfo(TCHAR* pszIP,USHORT uiPort)
{
	m_sIP = pszIP;
	m_usPort = uiPort;
}

int CConnector4SubLogic::OnConnect(DWORD Event)
{
	if(CConnector::OnConnect(Event) <0)
		return -1;

	TCHAR szIP[20] = {0,};
	USHORT usPort;

	SOCKET sock = GetSocketHandle();
	//GetPeerInfo(sock,szIP,usPort);
	//{
		struct sockaddr_in* pLocal;
		struct sockaddr localName;
		int lenLocalName = sizeof(localName);
		getpeername(sock,&localName,&lenLocalName);
		pLocal = (struct sockaddr_in*) &localName;
		usPort = pLocal->sin_port;
	//}

	CPacketComposer packet(ECHO_XX_PACKET);
	packet << (BYTE) pLocal->sin_addr.S_un.S_un_b.s_b1;
	packet << (BYTE) pLocal->sin_addr.S_un.S_un_b.s_b2;
	packet << (BYTE) pLocal->sin_addr.S_un.S_un_b.s_b3;
	packet << (BYTE) pLocal->sin_addr.S_un.S_un_b.s_b4;
	packet << (USHORT) usPort;

	if(!SendBufferEx(packet.GetBuffer(),packet.GetLength()))
	{
		return -1;
	}

	return 0;
}

int CConnector4SubLogic::OnClose(DWORD dwEvent)
{
	return CConnector::OnClose(dwEvent);
}

void CConnector4SubLogic::DispatchPacketChunk(CPacketMsg* pPacketMsg,LPVOID pThis)
{
	if(!pPacketMsg)
	{
		assert(pPacketMsg);
		return;
	}

	CConnector4SubLogic* pConnector = (CConnector4SubLogic*) pThis;

	switch(pPacketMsg->GetPacketID())
	{
		case SYSTEM_SC_ERROR:
		{
			GLOBAL_STRING_ID	itemID;	
			UINT16	uiPacketLen;			// 오류발생 시점의 패킷 정보
			UINT16	uiPacketKey;
			UINT32	uiPacketID;

			//GETVALUE(itemID);
			//GETVALUE(uiPacketLen);
			//GETVALUE(uiPacketKey);
			//GETVALUE(uiPacketID);
		}
		break;
		case AUTH_SC_LOGIN:
		{
			RESULTCODE		resultCode = 0;
			USERID			uid = 0;
			PASSPORT		passport = 0;
			UINT16			uiServerID = 0;
			TCHAR			ID[LEN_ID+1] = {0,};

			GETVALUE(resultCode);
			if(resultCode == LT_NO_ERROR)
			{
				GETVALUE(uid);
				GETVALUE(passport);
				GETVALUE(uiServerID);
				GETDATA(ID,LEN_ID+1);
				DebugPrint("AUTH_SC_LOGIN : [%d][%d][%d][%d][%s] \n",resultCode,uid,passport,uiServerID,ID);
			}
			else
				DebugPrint("AUTH_SC_LOGIN : [%d] \n",resultCode);
		}
		break;
		case AUTH_SC_EKEY:
		{
			UINT8 mode = 0;					// 1(EKEY_REQUEST),2(EKEY_ERROR)
			int	  errorValue = 0;

			GETVALUE(mode);
			GETVALUE(errorValue);

			if(mode != 1)
			{
				DebugPrint("AUTH_SC_EKEY : mode=[EKEY_ERROR] err=[%d] \n",errorValue);
				break;
			}

			UINT8 EKeyType = 0;				// 1(6,old ekey with challenge),2(8,old ekey without challenge),3(8,new ekey with challenge)
			UINT8 lenChallenge = 0;			// include NULL
			TCHAR szChallenge[100] = {0,};			

			GETVALUE(EKeyType);
			GETVALUE(lenChallenge);
			if(lenChallenge > 0)
				GETDATA(szChallenge,lenChallenge);

			DebugPrint("AUTH_SC_EKEY : [%d][%d] EKeyType=[%d] Challenge=[%s] \n",mode,errorValue,EKeyType,szChallenge);


			CPacketComposer packet(AUTH_CS_EKEY);

			UINT8 lenEKey;	

			lenChallenge = _tcslen(szChallenge) +1;
			lenEKey = _tcslen(g_szEKey) +1;	

			// ID,PW
			packet <<lenChallenge;
			packet.PushBack(szChallenge,lenChallenge);	
			packet << lenEKey;
			packet.PushBack(g_szEKey,lenEKey);		

			g_connector.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
		break;
		default:
			DebugPrint(">>>[%d][%d][%d] \n",pPacketMsg->GetLength(),pPacketMsg->GetKey(),pPacketMsg->GetPacketID());
			break;
	}
}