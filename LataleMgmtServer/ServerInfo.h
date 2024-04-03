#pragma once


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace std;
using namespace stdext;

class CConnector4Server;

#include "../Common/ServerStatisticsDefines.h"

class CServerInfo
{
public:
	CServerInfo(void);
	virtual ~CServerInfo(void);

	bool Init();
	bool Connect();
	void Disconnect();

	void Process(const float& fCurTime);

	void SetServerInfo(SERVER_INFO* pInfo,CSessionContext* pSessionContext)
	{
		assert(pInfo);
		memcpy(&m_ServerInfo,pInfo,sizeof(SERVER_INFO));
		m_pSessionContext = pSessionContext;
	}
	CSessionContext* GetSocketContext(){return m_pSessionContext;}
	
	static UINT32 PosID(UINT8 stageID, UINT8 mapGroupID, UINT8 mapID);

	// returnValue : 1(updated),0(inserted)
	int UpdateCurUsers(UINT32 posID,int curUsers);
	int GetCurUsers(UINT32 posID);
	
	void SetMaxUsers(int maxUsers){m_iMaxUsers = maxUsers;}
	int GetMaxUsers(){return m_iMaxUsers;}
	void SetCurUsers(int curUsers){m_iCurUsers = curUsers;}
	int GetCurUsers(){return m_iCurUsers;}

	bool SendBuffer(TCHAR* pBuffer,int nLen);

#ifdef _DEBUG
	void Dump();
#endif

	void RequestServerStatus();

	TCHAR* GetLocalIP(){return m_ServerInfo.localIP;}
	TCHAR* GetPublicIP(){return m_ServerInfo.publicIP;}
	UINT16 GetPort(){return m_ServerInfo.port;}
	
	SERVER_INFO* GetServerInfo(){return &m_ServerInfo;}

	void SetDisconnectedFlag(){m_bDisconnected = true;}
	bool IsDisconnected(){return m_bDisconnected;}
	USHORT GetServerID(){return m_ServerInfo.serverID;}
	USHORT GetWorldID(){return m_ServerInfo.worldID;}

	int GetServerType(){return m_ServerInfo.serverType;}
	bool IsGameServer();
	TCHAR*	GetName(){return m_ServerInfo.name;}

private:
	int			m_iCurUsers;
	int			m_iMaxUsers;
	bool		m_bDisconnected;
	DWORD		m_dwCheckPeriod;		
	DWORD		m_dwLastTime;

	SERVER_INFO m_ServerInfo;
	SOCKET		m_Socket;
	CSessionContext* m_pSessionContext;

	typedef hash_map<UINT32,int>	hmConcurrentInfo;		// <mapPositionID,curUsers>
	hmConcurrentInfo	m_hmConcurrentInfo;

	CConnector4Server* m_pConnector;
};
