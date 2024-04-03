// OnlineUserInfo.h

#pragma once

#include "GlobalDefines_Share.h"

class CSessionContext;

enum{ONLINEUSER_STATUS_NONE,ONLINEUSER_STATUS_LOGIN,ONLINEUSER_STATUS_LOGOUT,ONLINEUSER_STATUS_CHECK_DUPLICATION,MAX_ONLINEUSER_STATUS};

// 중복로그인검사 타입
enum { USERIN_TYPE_CREATE, USERIN_TYPE_UPDATE };

// 상태 분류
enum { USERIN_STATUS_IN, USERIN_STATUS_MOVE, USERIN_STATUS_OUT };

// 게임서버에서 유저의 상태 0:없는경우, 1:PC정보만 있는경우, 2:세션정보도 있는경우(정상적인경우)
enum { VALID_STATUS_NOTFOUND, VALID_STATUS_PC, VALID_STATUS_GOOD };

// MgmtServer에 접속시 유저정보등록을 위해서 보내는 패킷당 유저의 최대수
#define USER_MAX_PERPACKET	20

#pragma pack(push,1)

typedef struct _ONLINE_USER_INFO
{
	UINT16				uiWorldID;
	UINT16				uiServerID;
	UINT16				uiStageID;
	UINT16				uiMapGroupID;
	UINT32				uiSessionID;			// MGMT 서버와의 연동시 key로 사용
	UINT32				uiSequenceID;			// OSP로의 요청 전송후, 반송시 key로 사용 목적
	UINT32				uiUserID;
	UINT32				uiCharID;
	TCHAR				szID[MAX_LEN_ID];		
	TCHAR				szPW[MAX_LEN_PW];
	TCHAR				szCharName[MAX_LEN_NAME];		
	TCHAR				szPeerIPAddress[LEN_IP+4];
	USHORT				usPeerPort;
	UINT8				uiStatus;					// 0(None Action), 1(Login) --> RegisterUser , 2(Logout) --> UnregisterUser
	time_t				tmConnectDateTime;			// 로긴 시각
	time_t				tmLatestLogoutDateTime;		// 가장 최근 로그아웃 시간
	CSessionContext*	pSessionContext;
	UINT16				wDstServerID;				// 이동할 서버아이디
	PASSPORT			uiPassport;					// 인증키
	UINT16				wPCLv;
	UINT8				byPCClass;
	INT32				iGNum;						// 길드DBNum
	UINT32				uiPCInstanceID;				// 캐릭터 인스턴스아이디(MS를 통한 패킷송수신시 사용)
	UINT32				uiTeamID;					// 팀아이디
	UINT32				uiIndunID;					// 인던 아이디

}ONLINE_USER_INFO;

/*
 *	
 UINT16				uiWorldID;					LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 UINT16				uiServerID;					LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 UINT32				uiSessionID;				LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 UINT32				uiUserID;					LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 TCHAR				szPeerIPAddress[LEN_IP+4];	LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 USHORT				usPeerPort;					LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 time_t				tmConnectDateTime;			LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 CSessionContext*	pSessionContext;			LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)
 PASSPORT			uiPassport;					LS_IN(CREATE,UPDATE),	LBS_IN(UPDATE),	GS_IN(UPDATE)

 UINT32				uiSequenceID;				
 UINT16				wDstServerID;				
 time_t				tmLatestLogoutDateTime;		

 UINT8				uiStatus;					

 UINT16				uiStageID;
 UINT16				uiMapGroupID;

 UINT32				uiCharID;
 TCHAR				szID[MAX_LEN_ID];		
 TCHAR				szPW[MAX_LEN_PW];
 TCHAR				szCharName[MAX_LEN_NAME];		


 UINT16				wPCLv;
 UINT8				byPCClass;


 */


#pragma pack(pop)

class COnlineUserInfo 
{
public:
	COnlineUserInfo(void);
	virtual ~COnlineUserInfo(void);

	void Init() 
	{ 
		memset(&m_OnlineUserInfo,0,sizeof(ONLINE_USER_INFO)); 
		memset(&m_szMemberID,0,sizeof(m_szMemberID)); 
		m_bOnline_FDS = false;
	}

	void Set(ONLINE_USER_INFO* pInfo) 
	{ 
		memcpy(&m_OnlineUserInfo,pInfo,sizeof(ONLINE_USER_INFO)); 
	}

	ONLINE_USER_INFO*	GetUserInfoData() 
	{ 
		return &m_OnlineUserInfo; 
	}

	bool FDS_IsOnline()
	{
		return m_bOnline_FDS;
	}

	void FDS_SetOnline(bool bValue)
	{
		m_bOnline_FDS = bValue;
	}

	void				SetUserID(UINT32 uiUserID) { m_OnlineUserInfo.uiUserID = uiUserID; }
	UINT32				GetUserID() { return m_OnlineUserInfo.uiUserID; }
	void				SetWorldID(UINT16 uiWorldID) { m_OnlineUserInfo.uiWorldID = uiWorldID; }
	UINT16				GetWorldID() { return m_OnlineUserInfo.uiWorldID; }
	void				SetServerID(UINT16 uiServerID) { m_OnlineUserInfo.uiServerID = uiServerID; }
	UINT16				GetServerID() { return m_OnlineUserInfo.uiServerID; }
	void				SetID(TCHAR* pszID) { _tcsncpy(m_OnlineUserInfo.szID, pszID, MAX_LEN_ID); }
	TCHAR*				GetID() { return m_OnlineUserInfo.szID; }
	void				SetCharName(TCHAR* pszCharName) { _tcsncpy(m_OnlineUserInfo.szCharName, pszCharName, MAX_LEN_NAME); }
	TCHAR*				GetCharName() { return m_OnlineUserInfo.szCharName; }
	void				SetIPAddress(TCHAR* pszPeerIPAddress) { _tcsncpy(m_OnlineUserInfo.szPeerIPAddress, pszPeerIPAddress, LEN_IP+4); }
	TCHAR*				GetIPAddress() { return m_OnlineUserInfo.szPeerIPAddress; }
	void				SetCharID(UINT32 uiCharID) { m_OnlineUserInfo.uiCharID = uiCharID; }
	UINT32				GetCharID() { return m_OnlineUserInfo.uiCharID; }
	void				UpdateLatestLogoutTime(time_t tmLatestLogoutTime) { m_OnlineUserInfo.tmLatestLogoutDateTime = tmLatestLogoutTime; }
	time_t				GetLatestLogoutTime() { return m_OnlineUserInfo.tmLatestLogoutDateTime; }
	void				UpdateConnectTime(time_t tmConnectTime) { m_OnlineUserInfo.tmConnectDateTime = tmConnectTime; }
	time_t				GetConnectTime() { return m_OnlineUserInfo.tmConnectDateTime; }
	void				SetStatus(UINT8 uiStatus){m_OnlineUserInfo.uiStatus = uiStatus; }
	UINT8				GetStatus() { return m_OnlineUserInfo.uiStatus; }
	PASSPORT			GetPassport() { return m_OnlineUserInfo.uiPassport; }
	void				SetPassport(PASSPORT uiPassport){ m_OnlineUserInfo.uiPassport = uiPassport; }
	UINT16				GetDstServerID() { return m_OnlineUserInfo.wDstServerID; }
	void				SetDstServerID(UINT16 wDstServerID){ m_OnlineUserInfo.wDstServerID = wDstServerID; }
	void				SetLevel(UINT16 wPCLv) { m_OnlineUserInfo.wPCLv = wPCLv; }
	UINT16				GetLevel() { return m_OnlineUserInfo.wPCLv; }
	void				SetClassType(UINT8 byPCClass) { m_OnlineUserInfo.byPCClass = byPCClass; }
	UINT8				GetClassType() { return m_OnlineUserInfo.byPCClass; }
	void				SetGNum(INT32 iGNum){ m_OnlineUserInfo.iGNum = iGNum; }
	INT32				GetGNum() { return m_OnlineUserInfo.iGNum; }
	void				SetPCInstanceID(UINT32 uiPCInstanceID) { m_OnlineUserInfo.uiPCInstanceID = uiPCInstanceID; }
	UINT32				GetPCInstanceID() { return m_OnlineUserInfo.uiPCInstanceID; }
	void				SetTeamID(UINT32 uiTeamID){ m_OnlineUserInfo.uiTeamID = uiTeamID; }
	UINT32				GetTeamID() { return m_OnlineUserInfo.uiTeamID; }
	void				SetStageID(UINT16 uiStageID){ m_OnlineUserInfo.uiStageID = uiStageID; }
	UINT16				GetStageID() { return m_OnlineUserInfo.uiStageID; }
	void				SetMapGroupID(UINT16 uiMapGroupID){ m_OnlineUserInfo.uiMapGroupID = uiMapGroupID; }
	UINT16				GetMapGroupID() { return m_OnlineUserInfo.uiMapGroupID; }
	void				SetSessionID(UINT32 uiSessionID) { m_OnlineUserInfo.uiSessionID = uiSessionID; }
	UINT32				GetSessionID() { return m_OnlineUserInfo.uiSessionID; }

	TCHAR*				GetMemberID(){return m_szMemberID;}
	void				SetMemberID(TCHAR* pszID){_tcsncpy(m_szMemberID,pszID,MAX_LEN_ID);}

	void				SetIndunID(UINT32 uiIndunID) { m_OnlineUserInfo.uiIndunID = uiIndunID; }
	UINT32				GetIndunID() { return m_OnlineUserInfo.uiIndunID; }

private:
	ONLINE_USER_INFO	m_OnlineUserInfo;
	TCHAR				m_szMemberID[MAX_LEN_ID];		

	// for FDS
	bool				m_bOnline_FDS;
};
