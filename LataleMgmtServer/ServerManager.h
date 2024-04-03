#pragma once

#include "LockObject.h"
#include "GuardLock.h"


#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>

using namespace std;
using namespace stdext;

#define MAX_SERVERS		100

class CPacketComposer;

#include "ServerInfo.h"

class CServerManager
{
public:
	CServerManager(void);
	virtual ~CServerManager(void);

	bool Init();

	//1. 등록된 서버 관리 : Keep-alive
	//{
		bool Register(const UINT16& serverID,const SERVER_INFO& serverInfo,CSessionContext* pSessionContext);
		bool Unregister(const UINT16& serverID);
		CServerInfo* GetServerInfo(UINT16 serverID);
		CServerInfo* GetMgmtServer(UINT16 wWorldID);
		CServerInfo* GetBestIndunServer(UINT16 wWorldID);
		UINT16 GetBestIndunServerID(UINT16 wWorldID);
		CServerInfo* GetBestPVPIndunServer();
		UINT16 GetBestPVPIndunServerID();

	//}

	// 등록된 서버에 접속
	void ConnectToServers();
	bool ConnectToServer(UINT16 uiServerID);

	// Console에 간단한 서버 정보(SID,curUsers,maxUsers,IP,Port) 출력
	void PrintServerInformation(HANDLE hConsole,int x,int y);

	void DumpServerInfo();
	void Process(const float& fCurTime);
	int CheckDisconnectedServer();
	
	void GetServerInfos(UINT16 worldID,SERVER_INFO* pServerInfos,int& nServers);
	void GetGameServerInfos(UINT16 worldID, SERVER_INFO* pServerInfos,int& nServers);
	void GetServerStatus(UINT16 worldID,CHANNEL_INFO* pChannelInfos,UINT8& nChannels);
	bool SendBuffer(UINT16 serverID,TCHAR* pBuffer,int nLen);
	void SendBufferToServers(const TCHAR* pBuffer,const int nLen,const UINT16 worldID = 0,const UINT16 serverID = 0);
	void SendBufferToServerType(const TCHAR* pBuffer,const int nLen, int iServerType, UINT16 wWorldID = 0);

	void ServerInfoCacheFile_MakeName(TCHAR* pszFileName);
	void ServerInfoCacheFile_Write(CServerInfo* pServerInfo);
	//void ServerInfoCacheFile_Read();

	int UpdateCurUsers(UINT16 serverID,int curUsers,int maxUsers);

	void GetUserInfo_For_World(UINT16 curUsers[MAX_WORLDS][MAX_CHANNELS],UINT16 maxUsers[MAX_WORLDS][MAX_CHANNELS]);

private:

	CLockObject	m_LockObject;

	typedef hash_map<UINT16,CServerInfo*> hmServerInfo;				// hash_map<ServerID,CServerInfo*>
	hmServerInfo m_hmServerList;

	static CServerManager* m_pInstance;

	CServerManager(const CServerManager&);				// 복사본 생성 방지
	CServerManager& operator=(const CServerManager&);		// 대입에 의한 생성 방지

public:
	static CServerManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CServerManager;
		}
		return m_pInstance;
	}

};

#define GetServerManager() (CServerManager::GetInstance())
