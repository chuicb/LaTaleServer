//ServerStatistics.cpp

#include "StdAfx.h"
#include "ServerStatistics.h"

#include "Util.h"
#include "packetID4GM.h"
#include "CPacketComposer.h"

VOID CALLBACK TimerRoutine_SendStatistics(PVOID lpParam, BOOL TimerOrWaitFired);

CServerStatistics* CServerStatistics::m_pInstance = NULL;

CServerStatistics::CServerStatistics(void) : m_pConnector(NULL)
{
	memset(&m_TQParam,0,sizeof(m_TQParam));
}

CServerStatistics::~CServerStatistics(void)
{
	m_CallbackTimer.Cancel();

	CloseHandle(m_TQParam.hDoneEvent);

	m_PerfMon.Uninitialize();
}

void CServerStatistics::LoadConfig(TCHAR* pszIniFile)
{
	if(!pszIniFile)
	{
		return;
	}

	TCHAR* pszSection = _T("ServerStatistics");

	m_iMode = GetPrivateProfileInt(pszSection,"Mode",0,pszIniFile);
	m_dwSendPeriod = GetPrivateProfileInt(pszSection,"SendPeriod",0,pszIniFile);

	// MS에서 통계 수집을 별도의 서버로 분리하기 위해 별도 서버 설정 가능케 함
	//pszSection = _T("MS");

	GetPrivateProfileString(pszSection,"IP","",m_szMServerIP,20,pszIniFile);
	m_usMServerPort = (USHORT)GetPrivateProfileInt(pszSection,"Port",0,pszIniFile);

}

bool CServerStatistics::Init(TCHAR* pszIniFile)
{
	m_iMode = 0;
	m_dwSendPeriod = 0;
	m_usMServerPort = 0;
	memset(&m_szMServerIP,0,sizeof(m_szMServerIP));

	LoadConfig(pszIniFile);

	m_PerfMon.Initialize();

	m_nCpuIndex = m_PerfMon.AddCounter(CNTR_CPU);
	m_nMemIndex = m_PerfMon.AddCounter(CNTR_MEMINUSE_PERCENT);


	// TimerQueue를 생성하고 3초간 대기하다고 나서 서버를 시작한다.
	if(!m_CallbackTimer.Create()) 
	{
		return false;
	}

	if(!m_CallbackTimer.Start((WAITORTIMERCALLBACK)TimerRoutine_SendStatistics,&m_TQParam,3000,m_dwSendPeriod))			// 3초 대기후, 10마다 전송
	{
		return false;
	}

	return true;
}

void CServerStatistics::SendStatistics(SERVER_STATISTICS_INFO* pStatInfo)
{
	if (!m_PerfMon.CollectQueryData())
	{
		return;
	}

	// grab the current value for our counters
	long lCpu = m_PerfMon.GetCounterValue(m_nCpuIndex);
	long lMem = m_PerfMon.GetCounterValue(m_nMemIndex);

	// -999 is returned on error (hacky I know. Sorry.) ;)
	if(lCpu == -999L || lMem == -999L)
	{
		//assert(lCpu != -999L && lMem != -999L);
		return;
	}

	//MEMORYSTATUS memStatus;
	//GlobalMemoryStatus(&memStatus);

	// CPU
	pStatInfo->m_usCPU = (USHORT)lCpu;		

	// FreeMemory
	pStatInfo->m_usMemoryLoad = (USHORT)lMem;//memStatus.dwMemoryLoad;		// percent of memory in use

	// Free Disk
	LPCTSTR lpszPath = TEXT("d:\\");
	DWORDLONG nFree = 0;
	BOOL bOK = GetDiscFreeSpace(lpszPath,&nFree);
	if(bOK)
	{
		nFree /= 1024*1024;											// MB bytes
		pStatInfo->m_usFreeDisk = (USHORT)nFree;
	}
	else
		pStatInfo->m_usFreeDisk = 0;

	if(m_iMode > 0)
	{
		CPacketComposer packet(GM_SERVER_STATISTICS_INFO);
		packet.PushBack(pStatInfo,sizeof(SERVER_STATISTICS_INFO));
		SendDataToMS(packet.GetBuffer(),packet.GetLength());
	}
}

VOID CALLBACK TimerRoutine_SendStatistics(PVOID lpParam, BOOL /*TimerOrWaitFired*/)
{
	PTIMERQUEUE_PARAM pTQParam = (PTIMERQUEUE_PARAM) lpParam;
	if(!pTQParam )
	{
		SC_ERROR("TimerRoutine_SendStatistics() was called.\n");
		assert(false && "pTQParam == NULL");
		return;
	}

	SERVER_STATISTICS_INFO* pServerStatInfo = GetServerStatisticsManager()->GetServerStatInfo();
	if(pServerStatInfo)
	{
		GetServerStatistics()->SendStatistics(pServerStatInfo);
	}
}

bool CServerStatistics::SendDataToMS(const TCHAR* pszData,int nLen)
{
	if(m_pConnector)
		return m_pConnector->SendBufferEx(pszData,nLen);
	return false;
}