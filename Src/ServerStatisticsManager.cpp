// ServerStatisticsManager.cpp

#include "StdAfx.h"
#include "LockObject.h"
#include "GuardLock.h"

#include "Util.h"

#include "ServerStatisticsManager.h"

CServerStatisticsManager* CServerStatisticsManager::m_pInstance = NULL;


CServerStatisticsManager::CServerStatisticsManager(void)
{
}

CServerStatisticsManager::~CServerStatisticsManager(void)
{
	CGuardLock lock(&m_LockObject);

	USER_STATISTICS_INFO* pUserInfo = NULL;
	if(!m_queueDirtyList.empty())
	{
		pUserInfo = m_queueDirtyList.front();

		while(!m_queueDirtyList.empty())
		{
			SAFE_DELETE(pUserInfo);
			m_queueDirtyList.pop();
			pUserInfo = m_queueDirtyList.front();
		}
	}

	hmUsedList::iterator pos = m_hmUsedList.begin();
	while(pos!=m_hmUsedList.end())
	{
		pUserInfo = (*pos).second;
		SAFE_DELETE(pUserInfo);
		++pos;
	}
	m_hmUsedList.clear();
}

bool CServerStatisticsManager::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);

	USER_STATISTICS_INFO* pUserInfo = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pUserInfo = new USER_STATISTICS_INFO;
		m_queueDirtyList.push(pUserInfo);
	}

	assert(nDefaultQueueSize == (int)m_queueDirtyList.size());

	memset(&m_ServerStatInfo,0,sizeof(m_ServerStatInfo));

	return true;
}

// 메모리 풀에서 UserInformation 하나 할당 받음
USER_STATISTICS_INFO* CServerStatisticsManager::New(UINT uiKey)
{
	CGuardLock lock(&m_LockObject);

	USER_STATISTICS_INFO* pUserInfo = NULL;

	if(m_queueDirtyList.size() > 0)
	{
		pUserInfo = m_queueDirtyList.front();
		m_queueDirtyList.pop();
	}
	else
	{
		pUserInfo = new USER_STATISTICS_INFO;
		if(!pUserInfo)
		{
			assert(false && "pUserInfo == NULL");
			return NULL;
		}
	}

	if(pUserInfo)
	{
		memset(pUserInfo,0,sizeof(USER_STATISTICS_INFO));
		m_hmUsedList.insert(hmUsedList::value_type(uiKey,pUserInfo));
	}

	return pUserInfo;
}

// 메모리 풀로 UserInformation 되돌림
void CServerStatisticsManager::Release(UINT uiKey)
{
	CGuardLock lock(&m_LockObject);

	USER_STATISTICS_INFO* pUserInfo = NULL;

	if(pUserInfo)
	{
		hmUsedList::iterator pos = m_hmUsedList.find(uiKey);
		if(pos != m_hmUsedList.end())
		{
			pos = m_hmUsedList.erase(pos);
		}
		m_queueDirtyList.push(pUserInfo);
	}
}

//새로운 유저 정보(IP,Port,ConnectTime) 추가(유저의 로긴시)
bool CServerStatisticsManager::User_Add(UINT uiKey,TCHAR* pszPeerIPAddress,USHORT usPeerPort,time_t tmConnectTime)			// uiKey == uiCharID
{
	CGuardLock lock(&m_LockObject);

	USER_STATISTICS_INFO* pUserInfo = New(uiKey);
	if(!pUserInfo)
		return false;

	pUserInfo->uiKey = uiKey;
	_tcsncpy(pUserInfo->szPeerIPAddress,pszPeerIPAddress,16);
	pUserInfo->usPeerPort = usPeerPort;
	pUserInfo->tmConnectTime = tmConnectTime;

	return true;
}

// 해당 유저 정보 삭제 (유저의 로그아웃시)
bool CServerStatisticsManager::User_Delete(UINT uiKey)
{
	CGuardLock lock(&m_LockObject);

	Release(uiKey);
	return true;
}

//// 서버 상태 정보를 로그 파일로 출력
//bool CServerStatisticsManager::WriteLog(TCHAR* pszLogFile,TCHAR* pszLogHeader)
//{
//	TCHAR szDateTime[MAX_PATH];
//	TCHAR szBuf[1024];
//
//	DWORD dwTotalPacketCounts = 0;
//
//	FormattingDateTime(m_ServerStatInfo.m_tmStartTime,szDateTime);
//	//for(int i=0;i<MAX_PACKETS;++i)
//	//	dwTotalPacketCounts += m_ServerStatInfo.m_dwTotalCountPerPacket[i];
//
//	// Global Information
//	_stprintf(szBuf,"=======ServerStatistics : %s============================================\n",(pszLogHeader)?pszLogHeader:"");
//	OutputDebugString(szBuf);
//	_stprintf(szBuf,"\t[W%02dS%02d] IP=[%s][%d] StartTime=[%s]\n",m_ServerStatInfo.m_usWorldID,m_ServerStatInfo.m_usServerID,
//		m_ServerStatInfo.m_szIPAddress,m_ServerStatInfo.m_usPort,szDateTime);
//	OutputDebugString(szBuf);
//	_stprintf(szBuf,"\tcurUserCounts=[%ld] totalSent=[%ld][%ld] totalRecv=[%ld][%ld] totalPacketCounts=[%ld]\n",
//		m_ServerStatInfo.m_dwCurUserCounts,m_ServerStatInfo.m_dwTotalSentBytes,m_ServerStatInfo.m_dwTotalSentCounts,
//		m_ServerStatInfo.m_dwTotalRecvBytes,m_ServerStatInfo.m_dwTotalRecvCounts,dwTotalPacketCounts);
//	OutputDebugString(szBuf);
//
//	FormattingDateTime(m_ServerStatInfo.m_tmPeekUserTime,szDateTime);
//	_stprintf(szBuf,"\tpeekUserCounts=[%ld] peekUserCountTime=[%s] cpu=[%d]%% useMem=[%d]%% freeDisk=[%d]MB\n",m_ServerStatInfo.m_dwPeekUserCounts,szDateTime,
//		m_ServerStatInfo.m_usCPU,m_ServerStatInfo.m_usMemoryLoad,m_ServerStatInfo.m_usFreeDisk);
//	OutputDebugString(szBuf);
//
//	return true;
//}


//// 서버 상태 정보를 로그 파일로 출력
//bool CServerStatisticsManager::WriteLogPerPacketID(TCHAR* pszLogFile,TCHAR* pszLogHeader)
//{
//	TCHAR szBuf[1024];
//
//	// 패킷별 통계
//	for(int i=0;i<MAX_PACKETS;++i)
//	{
//		if(m_ServerStatInfo.m_dwTotalCountPerPacket[i] > 0)
//		{
//			_stprintf(szBuf,"packetID=[%d] count=[%d]\n",i,m_ServerStatInfo.m_dwTotalCountPerPacket[i]);
//			OutputDebugString(szBuf);
//		}
//	}
//
//	return true;
//}

// 현 서버정보 설정
void CServerStatisticsManager::Global_SetServerInfo(USHORT usWordlID,USHORT usServerID,TCHAR* pszIPAddress,USHORT usPort,time_t tmStartTime)
{
	CGuardLock lock(&m_LockObject);

	m_ServerStatInfo.m_usWorldID = usWordlID;
	m_ServerStatInfo.m_usServerID = usServerID;
	_tcsncpy(m_ServerStatInfo.m_szIPAddress,pszIPAddress,16);
	m_ServerStatInfo.m_usPort = usPort;
	m_ServerStatInfo.m_tmStartTime = tmStartTime;

}

// 현 서버상의 전체 동접수 갱신
void CServerStatisticsManager::Global_SetCurUserCounts(DWORD dwCurUsers)
{
	CGuardLock lock(&m_LockObject);
	m_ServerStatInfo.m_dwCurUserCounts = dwCurUsers;
	if(m_ServerStatInfo.m_dwCurUserCounts > m_ServerStatInfo.m_dwPeekUserCounts)
	{
		m_ServerStatInfo.m_dwPeekUserCounts = m_ServerStatInfo.m_dwCurUserCounts;
		time(&m_ServerStatInfo.m_tmPeekUserTime);
	}
}

// 현 서버상의 동접수 증가
void CServerStatisticsManager::Global_IncreaseCurUserCounts()
{
	CGuardLock lock(&m_LockObject);
	++m_ServerStatInfo.m_dwCurUserCounts;
	if(m_ServerStatInfo.m_dwCurUserCounts > m_ServerStatInfo.m_dwPeekUserCounts)
	{
		m_ServerStatInfo.m_dwPeekUserCounts = m_ServerStatInfo.m_dwCurUserCounts;
		time(&m_ServerStatInfo.m_tmPeekUserTime);
	}
}
// 현 서버상의 동접수 감소
void CServerStatisticsManager::Global_DecreaseCurUserCounts()
{
	CGuardLock lock(&m_LockObject);
	if(m_ServerStatInfo.m_dwCurUserCounts > 0)
		--m_ServerStatInfo.m_dwCurUserCounts;
}

// 현 서버의 전체 송신 패킷량 갱신
void CServerStatisticsManager::Global_AddTotalSentBytes(DWORD dwSentBytes)
{
	CGuardLock lock(&m_LockObject);

	m_ServerStatInfo.m_dwTotalSentBytes += dwSentBytes;
}

// 현 서버의 전체 수신 패킷량 갱신
void CServerStatisticsManager::Global_AddTotalRecvBytes(DWORD dwRecvBytes)
{
	CGuardLock lock(&m_LockObject);

	m_ServerStatInfo.m_dwTotalRecvBytes += dwRecvBytes;
}

//// 현 서버의 특정 패킷의 송(수)신 패킷량 갱신
//bool CServerStatisticsManager::Global_UpdatePacketStatistics(int iPacketID,DWORD dwTransmittedBytes)
//{
//	CGuardLock lock(&m_LockObject);
//
//	if(ISVALID_PACKETID(iPacketID))
//		m_ServerStatInfo.m_dwTotalCountPerPacket[iPacketID] += dwTransmittedBytes;
//	else
//		return false;
//	return true;
//}

// 특정 유저의 (특정 패킷) 송신량/횟수 갱신
bool CServerStatisticsManager::User_AddTotalSentBytes(UINT uiKey,int /*iPacketID*/,DWORD dwSentBytes)
{
	CGuardLock lock(&m_LockObject);

	USER_STATISTICS_INFO* pUserInfo = NULL;
	hmUsedList::iterator pos = m_hmUsedList.find(uiKey);
	if(pos != m_hmUsedList.end())
	{
		pUserInfo = (*pos).second;
		if(pUserInfo)
		{
			pUserInfo->dwTotalSentBytes += dwSentBytes;
			pUserInfo->dwTotalSentPackets++;
			return true;
		}
	}
	return false;
}

// 특정 유저의 (특정 패킷) 수신량/횟수 갱신
bool CServerStatisticsManager::User_AddTotalRecvBytes(UINT uiKey,int /*iPacketID*/,DWORD dwRecvByates)
{
	CGuardLock lock(&m_LockObject);

	USER_STATISTICS_INFO* pUserInfo = NULL;
	hmUsedList::iterator pos = m_hmUsedList.find(uiKey);
	if(pos != m_hmUsedList.end())
	{
		pUserInfo = (*pos).second;
		if(pUserInfo)
		{
			pUserInfo->dwTotalRecvBytes += dwRecvByates;
			pUserInfo->dwTotalRecvPackets++;
			return true;
		}
	}
	return false;
}

// 현 서버의 총 송신 패킷 횟수 갱신
void CServerStatisticsManager::Global_IncreaseTotalSentCounts()
{
	CGuardLock lock(&m_LockObject);
	++m_ServerStatInfo.m_dwTotalSentCounts;
}

// 현 서버의 총 수신 패킷 횟수 갱신
void CServerStatisticsManager::Global_IncreaseTotalRecvCounts()
{
	CGuardLock lock(&m_LockObject);
	++m_ServerStatInfo.m_dwTotalRecvCounts;
}


// 현재 처리 대기중인 패킷 수
void CServerStatisticsManager::MsgQueueInfo_SetMsgEntryCount(USHORT usCount)
{
	CGuardLock lock(&m_LockObject);
	m_ServerStatInfo.m_usMsgQueueEntryCount = usCount;
}