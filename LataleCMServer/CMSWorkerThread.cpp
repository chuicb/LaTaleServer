// CMSWorkerThread.cpp

#include "StdAfx.h"
#include "CMSWorkerThread.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern TCHAR g_szRootPath[MAX_PATH];

#include "CPacketComposer.h"
#include "packetID4GM.h"

#include "../Common/ServerLog.h"

#include "Util.h"

#include "CListenSocket.h"

CCMSWorkerThread::CCMSWorkerThread(void) 
{
}

CCMSWorkerThread::~CCMSWorkerThread(void)
{
}

bool CCMSWorkerThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CCMSWorkerThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_HIGHEST);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	return true;
}

bool CCMSWorkerThread::OnCleanup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CCMSWorkerThread::OnCleanup(%d)\n",GetThreadID());

	return true;
}

bool CCMSWorkerThread::OnAccept(CSessionContext* /*pSessionContext*/)
{
	DebugPrint("CCMSWorkerThread::OnAccept()\n");

	if(!CListenSocket::IsConnectable())
	{
		DebugPrint("Server(AcceptSocket) is not ready\n");
		return false;
	}

	return true;
}

bool CCMSWorkerThread::OnDisconnect(CSessionContext* /*pSessionContext*/)
{
	DebugPrint("CCMSWorkerThread::OnDisconnect()\n");

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CCMSWorkerThread::OnReceived(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwSize)
{
	assert(pSessionContext != NULL);

	if(pSessionContext)
	{
		// CheckValidation
		//{
			UINT16 uiKey = 0;
			memcpy(&uiKey,pBuffer+2,sizeof(uiKey));
			if(uiKey != PACKET_MAGIC_NUMBER)
			{
				ErrorLog("INVALID PACKET(Mismatch Key value) : PACKET_MAGIC_NUMBER=[%d] uiKey=[%d]\n",PACKET_MAGIC_NUMBER,uiKey);
				return;			// Çö ÆÐÅ¶Àº Æó±âµÊ
			}
		//}

		GetMsgQueue()->PushBack(pSessionContext->GetSessionID(),(BYTE*)pBuffer,dwSize);
	}
}

void CCMSWorkerThread::OnSent(CSessionContext* /*pSessionContext*/)
{
	//DebugPrint("CCMSWorkerThread::OnSent()\n");
}

