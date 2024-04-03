// LataleLoginWorkerThreadWithMQ.cpp

#include "StdAfx.h"
#include "LataleLoginWorkerThreadWithMQ.h"

#include "ConnectorLS2MS.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern TCHAR g_szRootPath[MAX_PATH];
extern CConnectorLS2MS g_Connector2MS;

#include "CListenSocket.h"

#include "../Common/Connector2MW.h"

#include "../LataleCipher/LataleCipher.h"
#include "LataleCipherDefines.h"

CLataleLoginWorkerThreadWithMQ::CLataleLoginWorkerThreadWithMQ(void) 
{
}

CLataleLoginWorkerThreadWithMQ::~CLataleLoginWorkerThreadWithMQ(void)
{
}

bool CLataleLoginWorkerThreadWithMQ::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleLoginWorkerThreadWithMQ::OnStartup(%d)\n",GetThreadID());


	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	// IPFiltering : IPFiltering 파일의 내용에 따라 해당  Client block함
	//{
		TCHAR szIPFilteringFile[MAX_PATH];
		_stprintf(szIPFilteringFile,"%s%s",g_szRootPath,"IPFiltering.ini");

		if(!m_IPFilteringList.Init(szIPFilteringFile))
		{
			// 필터링 파일 초기화 실패
			return false;
		}
	//}

	return true;
}

bool CLataleLoginWorkerThreadWithMQ::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleLoginWorkerThreadWithMQ::OnCleanup(%d)\n",GetThreadID());
	return true;
}

bool CLataleLoginWorkerThreadWithMQ::OnAccept(CSessionContext* pSessionContext)
{
	if(!pSessionContext)
	{
		return false;
	}

	if(!CListenSocket::IsConnectable())
	{
		DebugPrint("Server(AcceptSocket) is not ready\n");
		return false;
	}

	// IPFiltering : IPFiltering 파일의 내용에 따라 해당  Client block함
	//{
		SOCKET socket = 0;
		socket = pSessionContext->GetSocketHandle();

		TCHAR szIP[LEN_IP] = {0,};
		USHORT usPort = 0;

		if(!GetPeerInfo(socket,szIP,usPort))
			return false;

		bool bAllowed = m_IPFilteringList.IsAllowed(szIP);

	//}

#ifdef _DEBUG
		DebugPrint("CLataleLoginWorkerThreadWithMQ::OnAccept() : socket=[%d] IP=[%s] Port=[%d] : [%s]\n",
			socket,szIP,usPort,(bAllowed)?"ALLOWED":"DENY");
#endif		

	// peer information
	time_t tms;
	time(&tms);
	pSessionContext->SetConnectTime(tms);
	pSessionContext->SetIP(szIP);
	pSessionContext->SetCafeID(0);

	if(CIPHER_LIB_SNDC == Cipher_GetMode()) 
	{
		BYTE* pCode = NULL;
		int nCodeIndex;
		int nCodeLen = 0;

		int nStep1 = 0, nStep2 = 0;

		Cipher_GetClientDynCode(nCodeIndex,&pCode,nCodeLen);

		if (nCodeLen < 0)
		{
			Log_WriteToFile(CLogManager2::LOG_ERROR, "CLataleLoginWorkerThreadWithMQ::OnAccept : Cipher_GetClientDynCode return nCodeLen=-1\n");
			return false;
		}
		else if(nCodeLen < 5000)
		{
			CPacketComposer packet(PROTOCOL_SC_START_DYNCODE_2);
			packet << (UINT32)nCodeLen;
			packet.PushBack(pCode,nCodeLen);

			packet.SetKey(CIPHER_LIB_NONE);

			CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());
		}
		else
		{
			nStep1 = min(5000,nCodeLen);
			nStep2 = nCodeLen - 5000;

			CPacketComposer packet(PROTOCOL_SC_START_DYNCODE_1);
			packet << (UINT32)nStep1;
			packet.PushBack(pCode,nStep1);

			packet.SetKey(CIPHER_LIB_NONE);

			CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());

			packet.Init(PROTOCOL_SC_START_DYNCODE_2);
			packet << (UINT32)nStep2;
			packet.PushBack(pCode+nStep1,nStep2);

			packet.SetKey(CIPHER_LIB_NONE);

			CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());
		}

		pSessionContext->SetKeyValue(nCodeIndex);
	}


	// PROTOCOL_SC_START_REQ 전송 : 아직 PROTOCOL_SC_START를 전송전 이기 때문에 클라이언트로 부터의 패킷 수신은 없다.
	CPacketComposer packet(PROTOCOL_SC_START_REQ);
	UINT8 uiStartDataLen = 0;

	//#ifdef _USING_NPROTECT
	//	if(g_iCheckNProtectAuthAnswer)
	//	{
	//		uiStartDataLen = sizeof(GG_AUTH_DATA);
	//	}
	//	else
	//		uiStartDataLen = 0;
	//#endif

	packet << uiStartDataLen;
	if(uiStartDataLen > 0)
	{
		//#ifdef _USING_NPROTECT
		//		if(g_iCheckNProtectAuthAnswer)
		//		{
		//			GG_AUTH_DATA authData = {0,};
		//			packet.PushBack(&authData,uiStartDataLen);
		//		}
		//#endif
	}
	packet << (UINT8)Cipher_GetMode();

	packet.SetKey(CIPHER_LIB_NONE);
	CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());

	return bAllowed;
}

bool CLataleLoginWorkerThreadWithMQ::OnDisconnect(CSessionContext* pSessionContext)
{
	//DebugPrint("CLataleLoginWorkerThreadWithMQ::OnDisconnect()\n");

	if(pSessionContext->GetPeerType() > PEERTYPE_SERVER_BASE)
	{
#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
		if(pSessionContext->GetPeerType() == PEERTYPE_SERVER_MW)
			return g_Connector2MW.OnClose();
#endif
		return true;
	}

	if(pSessionContext)
	{
#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
		g_Connector2MW.SendLogout(pSessionContext,g_ServerID,g_Connector2MW.GetMode());
#endif
		CPacketComposer packet(WORLD_SS_LEAVE);
		packet << pSessionContext->GetInstanceID();
		packet << pSessionContext->GetSessionID();

		if(!GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength()))
		{
			// error 
		}
	}
	else
	{
		DebugPrint("pSessionContext && pSessionContext->GetProcessStep() > 0 \n");
	}

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CLataleLoginWorkerThreadWithMQ::OnSent(CSessionContext* pSessionContext)
{
#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
	if(pSessionContext->GetPeerType() > PEERTYPE_SERVER_BASE)
	{
		g_Connector2MW.SetWriableFlag(TRUE);
	}
#endif
}
