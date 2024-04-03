// ServerManager.cpp

#include "StdAfx.h"
#include <time.h>
#include <stdlib.h>

#include "Thread.h"
#include "IOCPThread2.h"
#include "CPacketComposer.h"

#include "ServerInfo.h"
#include "ServerManager.h"
#include "Util.h"
#include "Util_Console.h"
#ifdef _LATALE_MS
#include "IndunInManager.h"
#endif

extern TCHAR g_szRootPath[MAX_PATH];

CServerManager* CServerManager::m_pInstance = NULL;

CServerManager::CServerManager(void)
{
}

CServerManager::~CServerManager(void)
{
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		SAFE_DELETE(pInfo);

		++pos;
	}
	m_hmServerList.clear();
}


bool CServerManager::Init()
{
	return true;
}

CServerInfo* CServerManager::GetServerInfo(UINT16 serverID)
{
	CGuardLock guard(&m_LockObject);

	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.find(serverID);
	if(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
	}

	return pInfo;
}

CServerInfo* CServerManager::GetMgmtServer(UINT16 wWorldID)
{
	CGuardLock guard(&m_LockObject);

	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && !pInfo->IsDisconnected())
		{
			if(PEERTYPE_SERVER_MS == pInfo->GetServerType() && pInfo->GetWorldID() == wWorldID)
			{
				return pInfo;
			}
		}
		++pos;
	}
	return NULL;
}

CServerInfo* CServerManager::GetBestIndunServer(UINT16 wWorldID)
{
	if(0 >= wWorldID)
	{
	}
#ifdef _LATALE_MS
	CGuardLock guard(&m_LockObject);

	CServerInfo* pBestInfo = NULL; // 베스트서버인포
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && !pInfo->IsDisconnected())
		{
			// 인원수가 적은 채널을 베스트서버로 판단함.
			if(PEERTYPE_SERVER_IDS == pInfo->GetServerType() && pInfo->GetWorldID() == wWorldID)
			{
				INT32 iIndunCnt = GetIndunInMgr()->GetCount(pInfo->GetServerID(), (UINT8)INDUN_TYPE_TEAM);
#ifndef __ADD_CHATROOM
				if(NULL == pBestInfo && 50 > iIndunCnt)
				{
					pBestInfo = pInfo;
				}
				else
				{
					if(pBestInfo && (pBestInfo->GetCurUsers() > pInfo->GetCurUsers() && 50 > iIndunCnt) )
					{
						pBestInfo = pInfo;
					}
				}
#else
				INT32 iMarginMemberCnt = pInfo->GetMaxUsers() / 10;
				if(NULL == pBestInfo && 50 > iIndunCnt)
				{
					pBestInfo = pInfo;
				}
				else
				{
					// INDUN서버별 여유인원/최대인원이 틀릴수있지만 같다고 생각하고 작업합니다.
					if((pBestInfo && 50 > iIndunCnt) && (pBestInfo->GetCurUsers() > pInfo->GetCurUsers() && pInfo->GetMaxUsers() > pInfo->GetCurUsers() + iMarginMemberCnt))
					{
						pBestInfo = pInfo;
					}
				}
#endif
			}
		}
		++pos;
	}
	return pBestInfo;
#else
	return NULL;
#endif
}

UINT16 CServerManager::GetBestIndunServerID(UINT16 wWorldID)
{
	CServerInfo* pInfo = GetBestIndunServer(wWorldID);
	if(pInfo)
	{
		return pInfo->GetServerID();
	}
	return 0;
}

CServerInfo* CServerManager::GetBestPVPIndunServer()
{
#ifdef _LATALE_MS
	CGuardLock guard(&m_LockObject);

	CServerInfo* pBestInfo = NULL; // 베스트서버인포
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && !pInfo->IsDisconnected())
		{
			// 인원수가 적은 채널을 베스트서버로 판단함.
			if(PEERTYPE_SERVER_PS == pInfo->GetServerType())
			{
				INT32 iMarginMemberCnt = pInfo->GetMaxUsers() / 10;
				if(NULL == pBestInfo && pInfo->GetMaxUsers() > pInfo->GetCurUsers() + iMarginMemberCnt)
				{
					pBestInfo = pInfo;
				}
				else
				{
					// PVP서버별 여유인원/최대인원이 틀릴수있지만 같다고 생각하고 작업합니다.
					if(pBestInfo && (pBestInfo->GetCurUsers() > pInfo->GetCurUsers() && pInfo->GetMaxUsers() > pInfo->GetCurUsers() + iMarginMemberCnt))
					{
						pBestInfo = pInfo;
					}
				}
			}
		}
		++pos;
	}
	return pBestInfo;
#else
	return NULL;
#endif
}

UINT16 CServerManager::GetBestPVPIndunServerID()
{
	CServerInfo* pInfo = GetBestPVPIndunServer();
	if(pInfo)
	{
		return pInfo->GetServerID();
	}
	return 0;
}

bool CServerManager::Register(const UINT16& serverID,const SERVER_INFO& serverInfo,CSessionContext* pSessionContext)
{
	CGuardLock guard(&m_LockObject);

	bool bNew = false;
	CServerInfo* pServerInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.find(serverID);
	if(pos != m_hmServerList.end())
	{
		pServerInfo = (*pos).second;
	}
	else
	{
		pServerInfo = new CServerInfo;
		bNew = true;
	}

	if(!pServerInfo)
	{
		return false;
	}

	if(!pServerInfo->Init()) return false;
	pServerInfo->SetServerInfo((SERVER_INFO*)&serverInfo,pSessionContext);
	if(bNew)
		m_hmServerList.insert(hmServerInfo::value_type(serverID,pServerInfo));

	ServerInfoCacheFile_Write(pServerInfo);

	return true;
}

void CServerManager::ServerInfoCacheFile_MakeName(TCHAR* pszFileName)
{
	_stprintf(pszFileName,"%s%s",g_szRootPath,"ServerList_Cache.txt");
}

// 목적 : MServer가 종료되는 시점에서 재시작하게 되면 해당 ServerInfoCache.txt 상의 서버들에게 접속 시도함 (예정)
void CServerManager::ServerInfoCacheFile_Write(CServerInfo* pServerInfo)
{
	if(pServerInfo)
	{
//#ifdef _DEBUG
		DECLARE_VAR(TCHAR,szDateTime,50);
		DECLARE_VAR(TCHAR,szBuf,1024);

		time_t tms;
		time(&tms);
		FormattingDateTime(tms,szDateTime);
		_stprintf(szBuf,"[%s]   Register : SID=[%d][%s(%s):%d]\n",
			szDateTime,pServerInfo->GetServerID(),pServerInfo->GetLocalIP(),pServerInfo->GetPublicIP(),pServerInfo->GetPort());
#if 0
		_tprintf(szBuf);
		_flushall();
#else
		DebugPrint(szBuf);
#endif
//#endif

		// ServerInfoCache.txt
		// sid,ip,port,LastConnectedDate
		{
			DECLARE_VAR(TCHAR,szServerInfoFile,MAX_PATH);
			ServerInfoCacheFile_MakeName(szServerInfoFile);

			DECLARE_VAR(TCHAR,szTemp,50);
			_stprintf(szTemp,"%d,%s,%d,%s\n",pServerInfo->GetServerID(),pServerInfo->GetLocalIP(),pServerInfo->GetPort(),szDateTime);

			FILE* pStream = _tfopen(szServerInfoFile,"a+");
			if(pStream)
			{
				fputs(szTemp,pStream);
				fclose(pStream);
			}
		}
	}
}

//
//void CServerManager::ServerInfoCacheFile_Read()
//{
//	// ServerInfoCache.txt
//	// sid,ip,port,LastConnectedDate
//	{
//		DECLARE_VAR(TCHAR,szIP,LEN_IP);
//		SERVER_PORT iPort = 0;
//		SERVER_ID ServerID = 0;
//
//		DECLARE_VAR(TCHAR,szServerInfoFile,MAX_PATH);
//		ServerInfoCacheFile_MakeName(szServerInfoFile);
//
//		FILE* pStream = _tfopen(szServerInfoFile,"r");
//		if(pStream)
//		{
//			while(!feof(pStream))
//			{
//				fscanf(pStream,"%d,%s,%d",&ServerID,szIP,&iPort);
//			}
//			fclose(pStream);
//		}
//	}
//}

// 서버 실행중에 Unregister하는 경우는 지양
bool CServerManager::Unregister(const UINT16& serverID)
{
	CGuardLock guard(&m_LockObject);

	hmServerInfo::iterator pos = m_hmServerList.find(serverID);
	if(pos != m_hmServerList.end())
	{
		CServerInfo* pServerInfo = (*pos).second;
		if(pServerInfo)
		{
			pServerInfo->SetDisconnectedFlag();

#ifdef _AS_SUPPORTED

	#ifdef _LATALE_AS
			// 해당 월드의 MS가 다운되면, 해당 월드내의 모슨 서버 정보 unregister
			if(pServerInfo->GetServerType() == PEERTYPE_SERVER_MS)
			{
				pos = m_hmServerList.begin();
				while(pos != m_hmServerList.end())
				{
					CServerInfo* pServerInfo2 = (*pos).second;
					if(pServerInfo2 && pServerInfo2->GetServerID() != pServerInfo->GetServerID())		// MS 가 아니고,
					{
						if(pServerInfo2->GetWorldID() == pServerInfo->GetWorldID())					// 동일 월드내의 모든 서버를 삭제
						{
							pos = m_hmServerList.erase(pos);
							SAFE_DELETE(pServerInfo2);
							continue;
						}
					}
					++pos;
				}
			}
	#endif
#endif


//#ifdef _DEBUG
			TCHAR szDateTime[50] = {0,};
			TCHAR szBuf[1024] = {0,};

			time_t tms;
			time(&tms);
			FormattingDateTime(tms,szDateTime);
			_stprintf(szBuf,"[%s] Unregister : SID=[%d][%s(%s):%d]\n",
				szDateTime,pServerInfo->GetServerID(),pServerInfo->GetLocalIP(),pServerInfo->GetPublicIP(),pServerInfo->GetPort());
#if 0
			_tprintf(szBuf);
			_flushall();
#else
			DebugPrint(szBuf);
#endif
//#endif

		}
	}
	return true;
}

// 접속이 단절된 서버를 목록에서 제거
int CServerManager::CheckDisconnectedServer()
{
	CGuardLock guard(&m_LockObject);

	static bool bDisconnectTS = false;
	USHORT usServerID = 0;
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && pInfo->IsDisconnected())
		{
			if(PEERTYPE_SERVER_TS == pInfo->GetServerType()) bDisconnectTS = true;

			usServerID = pInfo->GetServerID();
			pInfo->Disconnect();
			SAFE_DELETE(pInfo);
			m_hmServerList.erase(usServerID);
			return usServerID;										// 한번에 하나씩만 체크
		}
		++pos;
	}

#ifdef _LATALE_AS
	// 2008.03.23 dhpark 구조를 수정하기 힘들어서 이곳에 추가합니다. ^^;
	// 툴서버인 경우 TOOL_AM_GLOBALEVENT_CLEAR 패킷을 모든 MS에 보냅니다.
	// 툴서버가 종료되고 다음번 검사시 송신됩니다.
	if(bDisconnectTS)
	{
		CPacketComposer objPacket(TOOL_AM_GLOBALEVENT_CLEAR);
		SendBufferToServerType((TCHAR*)objPacket.GetBuffer(), objPacket.GetLength(), PEERTYPE_SERVER_MS);
		bDisconnectTS = false;
	}
#endif

	return 0;
}

void CServerManager::DumpServerInfo()
{
	CGuardLock guard(&m_LockObject);

	DebugPrint("[MServer::ServerManager] : ======================================\n");
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
#ifdef _DEBUG
			pInfo->Dump();
#endif		
		}
		++pos;
	}
	DebugPrint("===================================================================\n");
}

// 등록된 서버들에 접속
void CServerManager::ConnectToServers()
{
	CGuardLock guard(&m_LockObject);

	bool bTry;
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			bTry = pInfo->Connect();		// 해당 서버들에 접속
		}
		++pos;
	}
}

// 서버에 접속
bool CServerManager::ConnectToServer(UINT16 uiServerID)
{
	CGuardLock guard(&m_LockObject);

	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.find(uiServerID);
	if(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			return pInfo->Connect();		// 해당 서버들에 접속
		}
	}
	return false;
}

void CServerManager::Process(const float& fCurTime)
{
	CGuardLock guard(&m_LockObject);

	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			pInfo->Process(fCurTime);
		}
		++pos;
	}
}

// 모든 서버 정보 얻기
void CServerManager::GetServerInfos(UINT16 worldID,SERVER_INFO* pServerInfos,int& nServers)
{
	CGuardLock guard(&m_LockObject);

	nServers = 0;
	CServerInfo* pInfo = NULL;
	SERVER_INFO* pInfoData = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			pInfoData = pInfo->GetServerInfo();
			if(worldID == 0 || pInfo->GetWorldID() == worldID)
			{
				memcpy(&pServerInfos[nServers++],pInfoData,sizeof(SERVER_INFO));
				// 2008.01.25 dhpark 월드내 최대서버수(로비,채널,인던,PVP)를 초과하는지 검사합니다.
				if(MAX_WORLDSERVERS <= nServers) break;
			}
		}
		++pos;
	}
}

void CServerManager::GetGameServerInfos(UINT16 worldID, SERVER_INFO* pServerInfos,int& nServers)
{
	CGuardLock guard(&m_LockObject);

	nServers = 0;
	CServerInfo* pInfo = NULL;
	//SERVER_INFO* pInfoData = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			if(pInfo->IsGameServer() && pInfo->GetWorldID() == worldID)// IsGameServer 체크로 수정 rowidy
			{
				memcpy(&pServerInfos[nServers],pInfo->GetServerInfo(),sizeof(SERVER_INFO));
				++nServers;
				// 2008.01.25 dhpark 월드내 최대게임서버수(로비제외)를 초과하는지 검사합니다.
				if(MAX_GAMESERVERS <= nServers) break;
			}
		}
		++pos;
	}
}

void CServerManager::GetServerStatus(UINT16 worldID,CHANNEL_INFO* pChannelInfos,UINT8& nChannels)
{
	CGuardLock guard(&m_LockObject);

	nChannels = 0;
	CServerInfo* pInfo = NULL;
	SERVER_INFO* pInfoData = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			pInfoData = pInfo->GetServerInfo();
			if(pInfoData && pInfoData->worldID == worldID && pInfoData->serverType == PEERTYPE_SERVER_GS)
			{
				pChannelInfos[nChannels].channelID = pInfoData->serverID;
				_tcsncpy(pChannelInfos[nChannels].name,pInfoData->name,LEN_NAME);

				// 2008.02.11 dhpark 운영팀 요청에 의해서 채널 혼잡도를 수정합니다.(90 -> 70)
				// 0 나누기 방지
				int maxUsers = max(1,pInfo->GetMaxUsers());
				float fStatus = (float)(pInfo->GetCurUsers()) / maxUsers;
				if(fStatus < 0.1f)			// less 10%
					pChannelInfos[nChannels].status = 0;	// 쾌적
				else if(fStatus < 0.7f)		// 10 ~ 70%
					pChannelInfos[nChannels].status = 1;	// 보통
				else if(fStatus <= 1.0f)	// 70 ~ 100%
					pChannelInfos[nChannels].status = 2;	// 혼잡
				else						// 100 ~ 110%
					pChannelInfos[nChannels].status = 3;	// 접속 불가		// 2006/6/7 10%정도 초과 접속 허용

				if(++nChannels >= MAX_CHANNELS)
					break;
			}
		}
		++pos;
	}
}

// 월드 혼잡도 요청
void CServerManager::GetUserInfo_For_World(UINT16 curUsers[MAX_WORLDS][MAX_CHANNELS],UINT16 maxUsers[MAX_WORLDS][MAX_CHANNELS])
{
	CGuardLock guard(&m_LockObject);

	CServerInfo* pInfo = NULL;
	SERVER_INFO* pInfoData = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();

	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			pInfoData = pInfo->GetServerInfo();
			if(pInfoData && pInfoData->serverType == PEERTYPE_SERVER_GS)
			{
				int worldID = max(0,pInfoData->worldID-1);
				int index = pInfoData->serverID % (pInfoData->worldID * 100) - 1;	// ServerID = 101..120

				if(worldID < MAX_WORLDS && index < MAX_CHANNELS)
				{
					curUsers[worldID][index] = (UINT16)pInfo->GetCurUsers();
					maxUsers[worldID][index] = (UINT16)pInfo->GetMaxUsers();
				}
			}
		}
		++pos;
	}
}

bool CServerManager::SendBuffer(UINT16 serverID,TCHAR* pBuffer,int nLen)
{
	CGuardLock guard(&m_LockObject);

	CServerInfo* pServerInfo = GetServerInfo(serverID);
	if(pServerInfo) 
	{
		return pServerInfo->SendBuffer(pBuffer,nLen);
	}
	return false;
}

void CServerManager::SendBufferToServers(const TCHAR* pBuffer,const int nLen,const UINT16 worldID,const UINT16 serverID)
{
	CGuardLock guard(&m_LockObject);

	//bool bSend = false;
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && !pInfo->IsDisconnected())
		{
			if(worldID == 0 || worldID == pInfo->GetWorldID())
			{
				if(serverID == 0 || serverID == pInfo->GetServerID())
				{
					CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),pBuffer,nLen);
				}
			}
		}
		++pos;
	}
}

// 2007.03.13 dhpark 서버타입별로 송신하는 함수. 아래와같이 수정됨
// 2008.03.21 dhpark 서버타입별로 송신하는 함수(월드조건추가. 단, 월드가 0이면 전체월드)
void CServerManager::SendBufferToServerType(const TCHAR* pBuffer,const int nLen, int iServerType, UINT16 wWorldID)
{
	CGuardLock guard(&m_LockObject);

	//bool bSend = false;
	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo && !pInfo->IsDisconnected())
		{
			if(0 == wWorldID || pInfo->GetWorldID() == wWorldID)
			{
				if(pInfo->GetServerType() == iServerType)
				{
					CIOCPThread2::SendPacket_PlainText(pInfo->GetSocketContext(),pBuffer,nLen);
				}
			}
		}
		++pos;
	}
}

int CServerManager::UpdateCurUsers(UINT16 serverID,int curUsers,int maxUsers)
{
	CServerInfo* pServerInfo = GetServerInfo(serverID);
	if(pServerInfo) 
	{
		pServerInfo->SetCurUsers(curUsers);
		pServerInfo->SetMaxUsers(maxUsers);
		return 1;
	}
	return -1;
}

// Console에 간단한 서버 정보(SID,curUsers,maxUsers,IP,Port) 출력
void CServerManager::PrintServerInformation(HANDLE hConsole,int x,int y)
{
	CGuardLock guard(&m_LockObject);

	TCHAR szBuf[100];

	CServerInfo* pInfo = NULL;
	hmServerInfo::iterator pos = m_hmServerList.begin();
	while(pos != m_hmServerList.end())
	{
		pInfo = (*pos).second;
		if(pInfo)
		{
			
#ifdef _LATALE_AS 
	#ifndef _DEBUG
			if(pInfo->GetServerType() == PEERTYPE_SERVER_GS)
			{
				// Debug 모드일 경우에는만, GS 연결 정보를 출력하도록 한다. (너무 많은 정보들이 console 창에 출력되는것을 방지할 목적)
			}
			else
	#endif
#endif
			{
				//_stprintf(szBuf,"SID=[%d] Users=[%d/%d] IP=[%s(%s):%d] [%s][%d]",pInfo->GetServerID(),pInfo->GetCurUsers(),
				//	pInfo->GetMaxUsers(),pInfo->GetLocalIP(),pInfo->GetPublicIP(),pInfo->GetPort(),pInfo->GetName(),pInfo->GetServerType());

			
				_stprintf(szBuf,"[%s:%d][%s][%d] [%d/%d] ",pInfo->GetLocalIP(),pInfo->GetPort(),pInfo->GetName()
					,pInfo->GetServerID(),pInfo->GetCurUsers(),pInfo->GetMaxUsers()	);
				Console_Write(hConsole,x,y++,szBuf);
			}
		}
		++pos;
	}
}