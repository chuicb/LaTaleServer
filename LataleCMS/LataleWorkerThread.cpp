// LataleWorkerThread.cpp

#include "StdAfx.h"
#include "LataleWorkerThread.h"

#include "ConnectorCMS2MS.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern TCHAR g_szRootPath[MAX_PATH];
extern CConnectorCMS2MS g_Connector2MS;

#include "CPacketComposer.h"
#include "packetID4GM.h"
#include "../Common/OnlineUserInfo.h"
#include "../common/ServerStatistics.h"

#include "Util.h"
#include "CListenSocket.h"

CLataleWorkerThread::CLataleWorkerThread(void) 
{
}

CLataleWorkerThread::~CLataleWorkerThread(void)
{
}

bool CLataleWorkerThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread::OnStartup(%d)\n",GetThreadID());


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

bool CLataleWorkerThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CLataleWorkerThread::OnCleanup(%d)\n",GetThreadID());
	return true;
}

bool CLataleWorkerThread::OnAccept(CSessionContext* pSessionContext)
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

		GetPeerInfo(socket,szIP,usPort);

		bool bAllowed = m_IPFilteringList.IsAllowed(szIP);

	//}

#ifdef _DEBUG
	DebugPrint("CLataleWorkerThread::OnAccept() : socket=[%d] IP=[%s] Port=[%d] : [%s]\n",
		socket,szIP,usPort,(bAllowed)?"ALLOWED":"DENY");
#endif		

	return bAllowed;
}

bool CLataleWorkerThread::OnDisconnect(CSessionContext* pSessionContext)
{
	//DebugPrint("CLataleWorkerThread::OnDisconnect()\n");

	if(pSessionContext)
	{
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

void CLataleWorkerThread::OnSent(CSessionContext* /*pSessionContext*/)
{
	// SendCompleted()
	//DebugPrint("CLataleWorkerThread::OnSent()\n");
}

