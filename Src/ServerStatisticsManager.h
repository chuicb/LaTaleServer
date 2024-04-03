// ServerStatisticsManager.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CServerStatisticsManager
// Comment     : 서버상의 동접수/송수신 패킷 통계치 수집용도
//
// Creation    : hoshim 2005-09-28 오후 03:20:00
//***************************************************************************


/*
 *	
	Global Information : 해당 서버 정보 관리
		서버 정보 : ip , port, worldId, serverID, startTime
		동접수
		전체 송신 패킷
		전체 수신 패킷
		패킷별 처리 횟수

	User Information : 서버상에 연결된 유저 정보 관리
		유저 정보 : ip, port, charID, connectTime
		전체 송신 패킷량
		전체 수신 패킷량
		전체 송신 횟수
		전체 수신 횟수


 */

#pragma once

#include <queue>

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

#include "LockObject.h"
#include "../Common/ServerStatisticsDefines.h"

#define MAX_DEFAULE_DYNAMIC_OBJECTS		0

using namespace std;
using namespace stdext;

class CLockObject;

class CServerStatisticsManager
{
public:
	CServerStatisticsManager(void);
	virtual ~CServerStatisticsManager(void);

	bool Init(int nDefaultQueueSize = MAX_PACKETS);

	bool User_Add(UINT uiKey,TCHAR* pszPeerIPAddress,USHORT usPeerPort,time_t tmConnectTime);			// uiKey == uiCharID
	bool User_Delete(UINT uiKey);

	//bool WriteLog(TCHAR* pszLogFile,TCHAR* pszLogHeader = NULL);
	//bool WriteLogPerPacketID(TCHAR* pszLogFile,TCHAR* pszLogHeader = NULL);

	void Global_SetServerInfo(USHORT usWordlID,USHORT usServerID,TCHAR* pszIPAddress,USHORT usPort,time_t tmStartTime);
	
	void Global_SetCurUserCounts(DWORD dwCurUsers);										// 현 서버상의 전체 동접수 갱신
	void Global_IncreaseCurUserCounts();												// 현 서버상의 동접수 증가
	void Global_DecreaseCurUserCounts();												// 현 서버상의 동접수 감소

	void Global_AddTotalSentBytes(DWORD dwSentBytes);									// 현 서버의 전체 송신 패킷량 갱신						
	void Global_AddTotalRecvBytes(DWORD dwRecvBytes);									// 현 서버의 전체 수신 패킷량 갱신							
	void Global_IncreaseTotalSentCounts();												// 현 서버의 총 송신 패킷 횟수 갱신
	void Global_IncreaseTotalRecvCounts();												// 현 서버의 총 수신 패킷 횟수 갱신
	//bool Global_UpdatePacketStatistics(int iPacketID,DWORD dwTransmittedBytes);			// 현 서버의 특정 패킷의 송(수)신 패킷량 갱신

	bool User_AddTotalSentBytes(UINT uiKey,int /*iPacketID*/,DWORD dwSentBytes);		// 특정 유저의 (특정 패킷) 송신량/횟수 갱신
	bool User_AddTotalRecvBytes(UINT uiKey,int /*iPacketID*/,DWORD dwRecvByates);		// 특정 유저의 (특정 패킷) 수신량/횟수 갱신

	void MsgQueueInfo_SetMsgEntryCount(USHORT usCount);							// 현재 처리 대기중인 패킷 수

	// SERVER_STATISTICS_INFO 통채로 M_Server로 전송시 사용
	SERVER_STATISTICS_INFO* GetServerStatInfo(){return &m_ServerStatInfo;}

private:

	// Global Server Information
	SERVER_STATISTICS_INFO m_ServerStatInfo;

	// User Information
	//{
		typedef queue<USER_STATISTICS_INFO*>	queueItem;
		queueItem m_queueDirtyList;

		typedef hash_map<UINT,USER_STATISTICS_INFO*> hmUsedList; 
		hmUsedList m_hmUsedList;
		hmUsedList::iterator m_Pos;
	//}

	CLockObject m_LockObject;


	USER_STATISTICS_INFO* New(UINT uiKey);
	void Release(UINT uiKey);


	static CServerStatisticsManager* m_pInstance;

	CServerStatisticsManager(const CServerStatisticsManager&);						// 복사본 생성 방지
	CServerStatisticsManager& operator=(const CServerStatisticsManager&);			// 대입에 의한 생성 방지

public:
	static CServerStatisticsManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CServerStatisticsManager;
		}
		return m_pInstance;
	}

};

#define GetServerStatisticsManager() (CServerStatisticsManager::GetInstance())


