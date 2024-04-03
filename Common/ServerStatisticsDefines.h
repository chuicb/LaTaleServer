// ServerStatisticsDefines.h

#pragma once

#define MAX_PACKETS				1024

#ifndef LEN_IP
	#define LEN_IP	16
#endif
#ifndef LEN_SERVERNAME
	#define LEN_SERVERNAME	20
#endif

#pragma pack(push,1)

// User 통계 정보
typedef struct _USER_STATISTICS_INFO
{
	UINT	uiKey;		// uiCharID
	time_t	tmConnectTime;
	TCHAR	szPeerIPAddress[16];
	USHORT	usPeerPort;
	DWORD	dwTotalSentBytes;
	DWORD	dwTotalRecvBytes;
	DWORD	dwTotalSentPackets;
	DWORD	dwTotalRecvPackets;

}USER_STATISTICS_INFO,*PUSER_STATISTICS_INFO;


// 서버 통계 정보
typedef struct _SERVER_STATISTICS_INFO
{
	USHORT	m_usWorldID;				// 현 서버의 월드 ID
	USHORT	m_usServerID;				// 현 서버의 서버 ID
	TCHAR	m_szIPAddress[16];			// 현 서버의 IP
	USHORT	m_usPort;					// 현 서버의 Port
	time_t	m_tmStartTime;				// 현 서버의 시작 시각

	DWORD	m_dwPeekUserCounts;			// Peek 동접수
	time_t	m_tmPeekUserTime;			// Peek 동접시 시각

	DWORD	m_dwCurUserCounts;			// 현 시점의 동접수
	DWORD	m_dwTotalSentBytes;			// 현 시점의 송신 패킷량
	DWORD	m_dwTotalRecvBytes;			// 현 시점의 수신 패킷량
	DWORD	m_dwTotalSentCounts;		// 현 시점의 총 송신 횟수
	DWORD	m_dwTotalRecvCounts;		// 현 시점의 총 수신 횟수

	USHORT	m_usCPU;					// CPU 사용량		(%)
	USHORT	m_usMemoryLoad;				// 메모리 사용량	(%)
	USHORT	m_usFreeDisk;				// 사용가능 하드용량
	USHORT	m_usMsgQueueEntryCount;		// 처리 되기중인 Packet 수

	//DWORD	m_dwTotalCountPerPacket[MAX_PACKETS];	// 현 시점의 패킷별 처리(송/수신) 횟수
}SERVER_STATISTICS_INFO,*PSERVER_STATISTICS_INFO;

#define ISVALID_PACKETID(ID)	(ID>=0 && ID<MAX_PACKETS)

typedef struct _SERVER_INFO
{
	UINT16	worldID;
	UINT16	serverID;
	UINT16	port;
	int		serverType;					// PEERTYPE_SERVER_*
	int		maxUsers;
	int		curUsers;
	UINT32	optionFlags;
	DWORD	lastTime;					// 가장 최근 패킷 수신 시각
	int		missCount;					// 수신 오류 횟수
	TCHAR	localIP[LEN_IP];
	TCHAR	publicIP[LEN_IP];
	TCHAR	name[LEN_SERVERNAME];

}SERVER_INFO;

typedef struct _MAP_POSITION_ID
{
	union {
		UINT32 posID32;
		struct 
		{
			UINT8 dummy;
			UINT8 stageID;
			UINT8 mapGroupID;
			UINT8 mapID;
		}posID8s;
	};
}MAP_POSITION_ID;

#pragma pack(pop)
