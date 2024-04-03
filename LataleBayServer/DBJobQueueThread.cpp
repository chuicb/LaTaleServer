// DBJobQueuethread.cpp

#include "StdAfx.h"
#include <time.h>

#include "DBJobQueueThread.h"
#include "DBJobQueueEx.h"
#include "DBJobMsg.h"
#include "../Common/MakeDSNString.h"
#include "CPacketProcManager.h"

extern TCHAR g_szRootPath[MAX_PATH];
extern float g_fFPS_Tdb;

CPacketProcManager<LPDBJOB_PROC> g_DBJobProcMgr;

CDBJobQueueThread* CDBJobQueueThread::m_pInstance = NULL;

CDBJobQueueThread::CDBJobQueueThread(void)
{
	SetGameDB(NULL);
}

CDBJobQueueThread::~CDBJobQueueThread(void)
{
}

bool CDBJobQueueThread::OnStartup()
{
	SetThreadName(-1,"DB_T");

	Log_WriteToFile(CLogManager2::LOG_START,"CDBJobQueueThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	RegistFunction();

	//// Loading Packet 보내기

	//CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	//if(!pMsg) return DEFAULT_ERROR_ID;

	//pMsg->Init(AUCTION_SD_START);
	//if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	//{
	//	GetDBJobQueueEx()->Free(pMsg);
	//	return DEFAULT_ERROR_ID;
	//}

	return true;
}


bool CDBJobQueueThread::OnCleanup()
{
	// 로그 출력
	Log_WriteToFile(CLogManager2::LOG_START,"CDBJobQueueThread::OnCleanup(%d)\n",GetThreadID());

	return true;
}

DWORD WINAPI DBJobQueueThreadProc_(LPVOID lpData)
{
	CDBJobQueueThread* pThis = (CDBJobQueueThread*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CDBJobQueueThread::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		while(true)
		{
			if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopEvent,1)) break;

			GetDBJobQueueEx()->Process();

			g_fFPS_Tdb = GetFPS();
		}
	}

	GetDBJobQueueEx()->ProcessAll();

	OnCleanup();

	return 0L;
}


void CDBJobQueueThread::OnReceived(SOCKET s,const TCHAR* pBuffer,const DWORD& /*dwSize*/)
{
	// pBuffer = <len:2><key:2><msgID:4><msgData>

	UINT16 len,key;
	int		msgID;
	int offset = 0;

	memcpy(&len,pBuffer,sizeof(len));					offset = sizeof(len);
	memcpy(&key,pBuffer+offset,sizeof(key));			offset += sizeof(key);
	memcpy(&msgID,pBuffer+offset,sizeof(msgID));		offset +=sizeof(msgID);

	//DebugPrint("CDBJobQueueThread::OnReceived=[%d][%d][%d]\n",len,key,msgID);

	LPDBJOB_PROC pDBJobProc = g_DBJobProcMgr.FindProc(msgID);
	if(pDBJobProc)
		pDBJobProc(s,pBuffer+offset,len-offset);
}

void CDBJobQueueThread::RegistFunction()
{
	REGISTER_DBJOB_PROC(AUCTION_SD_START);
	REGISTER_DBJOB_PROC(AUCTION_SD_CANCEL);
	REGISTER_DBJOB_PROC(AUCTION_SD_FINISH_SELL);
	REGISTER_DBJOB_PROC(AUCTION_SD_FINISH_CANCEL);
}

