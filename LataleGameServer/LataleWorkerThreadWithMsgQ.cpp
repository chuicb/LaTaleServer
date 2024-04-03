// LataleWorkerThreadWithMsgQ.cpp

#include "StdAfx.h"

#include "LataleWorkerThreadWithMsgQ.h"
#include "PCMain.h"
#include "../Common/ServerLog.h"
#include "PacketHeader.h"

#include "PCManager.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;

#include "../Common/OnlineUserInfo.h"
#include "../Common/ServerStatistics.h"

#include "../LataleMapLoader/LataleVersionDef.h"

#ifdef _USING_NPROTECT
	extern int g_iCheckNProtectAuthAnswer;
#endif

#include "../common/Connector2MW.h"

#include "../LataleCipher/LataleCipher.h"
#include "LataleCipherDefines.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CLataleWorkerThreadWithMsgQ::CLataleWorkerThreadWithMsgQ(void) 
{
}

CLataleWorkerThreadWithMsgQ::~CLataleWorkerThreadWithMsgQ(void)
{
}

bool CLataleWorkerThreadWithMsgQ::OnStartup()
{
	SetThreadName(-1,"WORK_T");

	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThreadWithMsgQ::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority

	// NORMAL로 설정시, 게임 로직 쓰레드의 독점으로, 클라이언트 패킷 처리  못함. ==> 서버 글로발 락(PC들만 멈춘후 잠시후 워프 없이 처리됨)으로 보여지는 현상 발생.
	//          WorkerThread의 우선 순위 낮음으로 IOCP단의 이벤트가 재시간에 즉시 처리 되지 못함.
	//SetThreadPriority(THREAD_PRIORITY_HIGHEST);			

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	return true;
}

bool CLataleWorkerThreadWithMsgQ::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThreadWithMsgQ::OnCleanup(%d)\n",GetThreadID());

	return true;
}

bool CLataleWorkerThreadWithMsgQ::OnAccept(CSessionContext* pSessionContext)
{
	//SC_TRACE("CLataleWorkerThreadWithMsgQ::OnAccept()\n");

	if(!pSessionContext)
	{
		return false;
	}

	// peer information
	//{
		SOCKET socket = 0;
		socket = pSessionContext->GetSocketHandle();

		TCHAR szIP[LEN_IP] = {0,};
		USHORT usPort = 0;

		if(!GetPeerInfo(socket,szIP,usPort))
		{
			return false;
		}

		time_t tms;
		time(&tms);
		pSessionContext->SetConnectTime(tms);
		pSessionContext->SetIP(szIP);
		pSessionContext->SetCafeID(0);
	//}



	if(CIPHER_LIB_SNDC == Cipher_GetMode()) 
	{
		BYTE* pCode = NULL;
		int nCodeIndex;
		int nCodeLen = 0;

		int nStep1 = 0, nStep2 = 0;

		Cipher_GetClientDynCode(nCodeIndex,&pCode,nCodeLen);

		if(nCodeLen < 5000)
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




#ifdef _USING_NPROTECT
	if(g_iCheckNProtectAuthAnswer)
	{
#if 0
		//if(pSessionContext && pSessionContext->pCSA)
		//{
		//	SAFE_DELETE(pSessionContext->pCSA);
		//}
		//pSessionContext->pCSA = new CCSAuth2();
		//if(!pSessionContext->pCSA)
		//{
		//	SC_ERROR("new CCSAuth2() : failed.\n");
		//	return false;
		//}
		//pSessionContext->pCSA->Init();
		//if(pSessionContext->pCSA->GetAuthQuery() != 0)
		//{
		//	SAFE_DELETE(pSessionContext->pCSA);
		//	SC_ERROR("pCSA->GetAuthQuery() != 0 : failed.\n");
		//	return false;
		//}
#else
		if(pSessionContext)
		{
			pSessionContext->csa.Init();

			if(pSessionContext->csa.GetAuthQuery() != 0)
			{
				SC_ERROR("csa.GetAuthQuery() failed.\n");
				return false;
			}
		}
		else return false;
#endif
	}
#endif

	// PROTOCOL_SC_START_REQ 전송 : 아직 PROTOCOL_SC_START를 전송전 이기 때문에 클라이언트로 부터의 패킷 수신은 없다.
	CPacketComposer packet(PROTOCOL_SC_START_REQ);
	UINT8 uiStartDataLen = 0;

#ifdef _USING_NPROTECT
	if(g_iCheckNProtectAuthAnswer)
	{
		uiStartDataLen = sizeof(GG_AUTH_DATA);
	}
	else
		uiStartDataLen = 0;
#endif

	packet << uiStartDataLen;
	if(uiStartDataLen > 0)
	{
#ifdef _USING_NPROTECT
		if(g_iCheckNProtectAuthAnswer)
		{
			GG_AUTH_DATA authData = {0,};
			packet.PushBack(&authData,uiStartDataLen);
		}
#endif
	}
	packet << (UINT8)Cipher_GetMode();

	packet.SetKey(CIPHER_LIB_NONE);

	//SENDPACKET_GS(packet.GetBuffer(),packet.GetLength());
	CIOCPThread2::SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());

	return true;
}

bool CLataleWorkerThreadWithMsgQ::OnDisconnect(CSessionContext* pSessionContext)
{
	if(!pSessionContext)
	{
		assert(false && "pSessionContext == NULL");
		return false;
	}

	if(pSessionContext->GetPeerType() > PEERTYPE_SERVER_BASE)
	{
#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
		if(pSessionContext->GetPeerType() == PEERTYPE_SERVER_MW)
			return g_Connector2MW.OnClose();
#endif
		return true;
	}

#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
	g_Connector2MW.SendLogout(pSessionContext,g_ServerID,g_Connector2MW.GetMode());
#endif

#ifdef _USING_NPROTECT
	if(g_iCheckNProtectAuthAnswer)
	{
		//if(pSessionContext->pCSA)
		//{
		//	SAFE_DELETE(pSessionContext->pCSA);
		//}
	}
#endif

	//SC_TRACE("CLataleWorkerThreadWithMsgQ::OnDisconnect()\n");

	if(GET_PLAYSTEP(pSessionContext) >= PLAYSTEP_LOGOUT)
	{
		ErrorLog("OnDisconnect() -- if(GET_PLAYSTEP(pSessionContext) >= PLAYSTEP_LOGOUT)");
		ErrorLog("    uiSessionID=[%u], PlayStep = %d\n",pSessionContext->GetSessionID(), GET_PLAYSTEP(pSessionContext));
		DebugPrint(">>>>>>>>>>.. CLataleWorkerThreadWithMsgQ::OnDisconnect() : uiSessionID=[%d] \n",pSessionContext->GetSessionID());
		return false;
	}

	SET_PLAYSTEP(pSessionContext,PLAYSTEP_LOGOUT);

	// MsgQueueEx에 Logout 메세지 추가
	CPacketComposer packet(WORLD_SS_LEAVE);
	packet << pSessionContext->GetInstanceID();
	packet << pSessionContext->GetSessionID();
	GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());

	if(0 == pSessionContext->GetInstanceID())
	{
		//ErrorLog("***** OnDisconnect() -- if(0 == pSessionContext->GetInstanceID()) uiSessionID=[%u] [%x]\n",pSessionContext->GetSessionID(),
		//	pSessionContext->GetioContextForRecv.lpData);
		if(pSessionContext->GetSessionID())
		{
			CPC* pPC = GetPCMgr()->FindBySessionID(pSessionContext->GetSessionID());
			if(pPC)
			{
				ErrorLog("***** OnDisconnect() -- if(pPC) uiSessionID=[%u], InstanceID = %u, uiUserID = %u\n",pSessionContext->GetSessionID(),
					pPC->GetID(), pPC->GetUserID());
			}
		}
	}

	CPC* pPC = GETPC();
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->SetSocketContext(NULL);
	}

	return true;
}

void CLataleWorkerThreadWithMsgQ::OnSent(CSessionContext* pSessionContext)		
{
#ifndef __USE_JP_AUTHOSP // AUTHOSP를 사용하지 않을경우
	if(pSessionContext->GetPeerType() > PEERTYPE_SERVER_BASE)
	{
		g_Connector2MW.SetWriableFlag(TRUE);
	}
#endif
}