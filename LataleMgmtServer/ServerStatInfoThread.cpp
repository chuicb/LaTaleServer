// ServerStatInfoThread.cpp

/*
	서버들의 통계 정보 UDP 패킷을 수신하는 쓰레드
*/

#include "StdAfx.h"
#include <time.h>

#include "ServerStatInfoThread.h"
#include "Util.h"
#include "LogFile.h"
#include "ServerManager.h"

#include "PacketMsg.h"

extern int g_iCheckDuplicationMode;

CServerStatInfoThread::CServerStatInfoThread(void) : m_usUDPPort(0)
{
}

CServerStatInfoThread::~CServerStatInfoThread(void)
{
}

void CServerStatInfoThread::LoadConfig(TCHAR* pszIniFile)
{
	if(!pszIniFile)
	{
		return;
	}

	TCHAR* pszSection = _T("ServerStatistics");

	m_usUDPPort = (USHORT)GetPrivateProfileInt(pszSection,"Port",0,pszIniFile);
}

bool CServerStatInfoThread::OnStartup()
{
	Log_WriteToFile(CLogManager2::LOG_START,"CServerStatInfoThread::OnStartup(%d)\n",GetThreadID());

	//Set PriorityClass & ThreadPriority
	SetThreadPriority(THREAD_PRIORITY_NORMAL);

	time_t tms;
	time(&tms);
	srand((unsigned int)tms);

	if(!m_UDPSocket.Create(m_usUDPPort))
	{
		return false;
	}

	return true;
}

bool CServerStatInfoThread::OnCleanup()
{
	m_UDPSocket.Close();

	Log_WriteToFile(CLogManager2::LOG_START,"CServerStatInfoThread::OnCleanup(%d)\n",GetThreadID());

	return true;
}

void CServerStatInfoThread::Stop()
{
	m_UDPSocket.Close();

	CThread::Stop();
}

DWORD WINAPI ServerStatInfoThreadProc_(LPVOID lpData)
{
	CServerStatInfoThread* pThis = (CServerStatInfoThread*)lpData;
	return pThis->ThreadProc(lpData);
}

#pragma warning (disable : 4127)

DWORD WINAPI CServerStatInfoThread::ThreadProc(LPVOID /*lpData*/)
{
	if(OnStartup())
	{
		while(true)
		{
			if(WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopEvent,10)) break;

			RecvServerStatistics();
		}
	}

	OnCleanup();

	return 0L;
}

void CServerStatInfoThread::RecvServerStatistics()
{
	TCHAR szBuf[MAX_PACKET_SIZE+1] = {0,};

	int nRecv = m_UDPSocket.RecvFrom((TCHAR*)&szBuf,sizeof(szBuf));
	//{

		unsigned __int16 len = 0;
		unsigned __int16 magicNo = 0;

		memcpy(&len,szBuf,2);
		len = min(len,(UINT16)nRecv);

		CPacketMsg msg;
		USHORT usOriginLen = 0;

		memcpy(&magicNo,szBuf+2,2);
		msg.SetEncryptMode((magicNo == 0)?false:true);	// MAGIC# == 0(plain text)

		usOriginLen = msg.Set(0,(BYTE*)szBuf,len);
		if(usOriginLen == 0)
		{
#ifdef USING_LATALE_CIPHER
			DWORD dwError = Cipher_GetLastError();
			ErrorLog("Cipher_Decrypt() failed. dwError=[%d]\n",dwError);
#endif
			return;
		}

		CPacketMsg* pPacketMsg = &msg;

		switch(pPacketMsg->GetPacketID()) 
		{
			case GM_SERVER_STATISTICS_INFO:
				{
					SERVER_STATISTICS_INFO serverStatInfo;
					GETDATA(&serverStatInfo,sizeof(SERVER_STATISTICS_INFO));
					LogStatInfo(&serverStatInfo);
				}
				break;
			default:
				break;
		}
	//}
}

#ifdef _DEBUG
void CServerStatInfoThread::DumpStatInfo(SERVER_STATISTICS_INFO* pStatInfo)
{
	if(pStatInfo)
	{
		TCHAR szDateTime[MAX_PATH];
		TCHAR szBuf[1024];
		DWORD dwTotalPacketCounts = 0;

		time_t tms;
		time(&tms);

		FormattingDateTime(tms,szDateTime);

		_stprintf(szBuf,"=======ServerStatistics : %s [%s] =================================\n",STRING_SERVERNAME,szDateTime);
		OutputDebugString(szBuf);

		FormattingDateTime(pStatInfo->m_tmStartTime,szDateTime);

		_stprintf(szBuf,"\t[W%02dS%02d] IP=[%s][%d] StartTime=[%s]\n",pStatInfo->m_usWorldID,pStatInfo->m_usServerID,
			pStatInfo->m_szIPAddress,pStatInfo->m_usPort,szDateTime);
		OutputDebugString(szBuf);
		_stprintf(szBuf,"\tcurUserCounts=[%ld] totalSent=[%ld][%ld] totalRecv=[%ld][%ld] totalPacketCounts=[%ld]\n",
			pStatInfo->m_dwCurUserCounts,pStatInfo->m_dwTotalSentBytes,pStatInfo->m_dwTotalSentCounts,
			pStatInfo->m_dwTotalRecvBytes,pStatInfo->m_dwTotalRecvCounts,dwTotalPacketCounts);
		OutputDebugString(szBuf);

		FormattingDateTime(pStatInfo->m_tmPeekUserTime,szDateTime);
		_stprintf(szBuf,"\tpeekUserCounts=[%ld] peekUserCountTime=[%s] CPU=[%d]%% MemoryLoad=[%d]%% freeDisk=[%d]MB\n",pStatInfo->m_dwPeekUserCounts,szDateTime,
		pStatInfo->m_usCPU,pStatInfo->m_usMemoryLoad,pStatInfo->m_usFreeDisk);

		OutputDebugString(szBuf);

	}
}
#endif

void CServerStatInfoThread::LogStatInfo(SERVER_STATISTICS_INFO* pStatInfo)
{
	if(pStatInfo)
	{
		TCHAR szPeekTime[50] = {0,};
		TCHAR szRecvTime[50] = {0,};
		TCHAR szBuf[1024] = {0,};
		DWORD dwTotalPacketCounts = 0;

		time_t tms;
		time(&tms);

		FormattingDateTime(tms,szRecvTime);

		FormattingDateTime(pStatInfo->m_tmPeekUserTime,szPeekTime);

		// time,wid,sid,curUser,peekUser,peekTime,CPU_percent,MemoryLoad_percent,freeDisk,sentBytes,sentCounts,recvBytes,recvCounts,totalPacketCounts,msgEnteryCount

		_stprintf(szBuf,"%s,W%03d,S%03d,%d,%d,%s,%d,%d,%u,%u,%u,%u,%u,%d,%d\n",szRecvTime,pStatInfo->m_usWorldID,pStatInfo->m_usServerID,
			pStatInfo->m_dwCurUserCounts,pStatInfo->m_dwPeekUserCounts,szPeekTime,pStatInfo->m_usCPU,pStatInfo->m_usMemoryLoad,pStatInfo->m_usFreeDisk,
			pStatInfo->m_dwTotalSentBytes,pStatInfo->m_dwTotalSentCounts,pStatInfo->m_dwTotalRecvBytes,pStatInfo->m_dwTotalRecvCounts,
			dwTotalPacketCounts,pStatInfo->m_usMsgQueueEntryCount);

#ifdef _DEBUG
		OutputDebugString(szBuf);
#endif
		CLogFile statLog;

		if(statLog.Create2("_StatInfo",STRING_DIR_LOGFILE))
		{
			statLog.WriteString(szBuf);
			statLog.Flush();
			statLog.Close();
		}
	}
}
