// // LataleWorkerThread4MGMT_Stat.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "LogFile.h"

#include "CPacketComposer.h"

extern int g_iStatisticsLoggingMode;

static void LogStatInfo(SERVER_STATISTICS_INFO* pStatInfo)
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

		if(g_iStatisticsLoggingMode == 1)
		{
			CLogFile statLog;

			if(statLog.Create2("_StatInfo",STRING_DIR_LOGFILE))
			{
				statLog.WriteString(szBuf);
				statLog.Flush();
				statLog.Close();
			}
		}
		else if(g_iStatisticsLoggingMode == 2)
		{
			OutputDebugString(szBuf);
		}
		else if(g_iStatisticsLoggingMode == 3)
		{
			// dbLog
		}
	}
}

DEFINE_PACKET_PROC(GM_SERVER_STATISTICS_INFO)
{
	UNREFERENCED_PARAMETER(pSessionContext);

	SERVER_STATISTICS_INFO serverStatInfo;
	GETDATA(&serverStatInfo,sizeof(SERVER_STATISTICS_INFO));

	if(g_iStatisticsLoggingMode > 0)
	{
		LogStatInfo(&serverStatInfo);
	}
}
DEFINE_PACKET_END()