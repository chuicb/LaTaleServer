// DBJobQueuethread.cpp

#include "StdAfx.h"
#include <time.h>

#include "DBJobQueueEx.h"
#include "DBJobQueueThread.h"
#include "CPacketProcManager.h"

#include "../Common/MakeDSNString.h"

extern TCHAR g_szRootPath[MAX_PATH];
extern float g_fFPS_Tdb;

CPacketProcManager<LPDBJOB_PROC> g_DBJobProcMgr;

CDBJobQueueThread* CDBJobQueueThread::m_pInstance = NULL;

CDBJobQueueThread::CDBJobQueueThread(void)
{
}

CDBJobQueueThread::~CDBJobQueueThread(void)
{
	delete GetDBJobQueueEx();
}

bool CDBJobQueueThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CDBJobQueueThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	CMakeDSNString sDSN;
	sDSN.LoadConfigureEx(g_szRootPath);

	TCHAR* pszSite = "GamePot";

	bool bOK = m_dbAuth.DriverConnect(sDSN.GetDSN(pszSite));
	if(!bOK) 
	{
		assert(false && "m_dbAuth.Connect() was failed.\n");
		return false;
	}

	bOK = m_dbBilling.DriverConnect(sDSN.GetDSN("GamePot_Billing"));
	if(!bOK) 
	{
		assert(false && "m_dbBilling.Connect() was failed.\n");
		return false;
	}

	// DBJob Processes
	REGISTER_DBJOB_PROC(AUTH_SD_LOGIN2);
	REGISTER_DBJOB_PROC(AUTH_SD_LOGOUT);

	return true;
}

bool CDBJobQueueThread::OnCleanup()
{
	// DB와의 연결 종료
	m_dbAuth.Disconnect();
	m_dbBilling.Disconnect();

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

			//g_fFPS_Tdb = CheckFPS();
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

