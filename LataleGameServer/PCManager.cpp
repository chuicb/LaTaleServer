#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "../LataleGameLogic/SystemManager.h"
#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CPCManager g_PCManager;
extern CConnectorGS2MS g_Connector2MS;

extern WORLD_ID	g_WorldID;

CPCManager::CPCManager(void)
{
}

CPCManager::~CPCManager(void)
{
	CPC* pPC = NULL;
	if(!m_queueDirtyList.empty())
	{
		pPC = m_queueDirtyList.front();

		while(!m_queueDirtyList.empty())
		{
			SAFE_DELETE(pPC);
			m_queueDirtyList.pop();
			pPC = m_queueDirtyList.front();
		}
	}

	hmPCList::iterator pos = m_hmPCList.begin();
	while(pos!=m_hmPCList.end())
	{
		pPC = (*pos).second;
		SAFE_DELETE(pPC);
		++pos;
	}
	m_hmPCList.clear();

	pos = m_hmLogoutPCs.begin();
	while(pos!=m_hmLogoutPCs.end())
	{
		pPC = (*pos).second;
		SAFE_DELETE(pPC);
		++pos;
	}
	m_hmLogoutPCs.clear();


}

bool CPCManager::Init(int nDefaultQueueSize)
{
	CGuardLock lock(&m_LockObject);
	CPC* pPC = NULL;
	for(int i=0;i<nDefaultQueueSize;++i)
	{
		pPC = new CPC;
		m_queueDirtyList.push(pPC);
	}

	assert(nDefaultQueueSize == (int)m_queueDirtyList.size());

	return true;
}

CPC* CPCManager::New()
{
	CGuardLock lock(&m_LockObject);

	UINT32 id = 0;

	CPC* pNewPC = NULL;
	if(m_queueDirtyList.size() > 0)
	{
		pNewPC = m_queueDirtyList.front();
		m_queueDirtyList.pop();
		if(!pNewPC)
		{
			assert(false && "CPCManager::New() : FAILED");
			return NULL;
		}
	}
	else
	{
		pNewPC = new CPC;
		if(!pNewPC)
		{
			assert(false && "CPCManager::New() : pNewPC == NULL");
			return NULL;
		}
	}

	if(pNewPC)
	{
		pNewPC->Init();
		pNewPC->ResetRef(1);
		
		id = GetSystemManager()->GetNextID();

//#ifdef _XXX_NEW_INSTANCEID
		hmPCList::const_iterator pos = m_hmPCList.find(id);
		
		while(pos != m_hmPCList.end())
		{
			id = GetSystemManager()->GetNextID();
			pos = m_hmPCList.find(id);
		}
//#endif
		pNewPC->SetID(id);
		m_hmPCList.insert(hmPCList::value_type(id,pNewPC));
	}
	return pNewPC;
}

#ifdef _DEBUG
void CPCManager::Dump()
{
	_RPT1(_CRT_WARN,"CPCManager::Dump() : %d : ",m_hmPCList.size());
	hmPCList::iterator pos = m_hmPCList.begin();
	while(pos != m_hmPCList.end())
	{
		_RPT1(_CRT_WARN,"%d,",(*pos).first);
		++pos;
	}
	_RPT0(_CRT_WARN,"\n");
}
#endif

CPC* CPCManager::Find(UINT32 instanceID)
{
	if(m_hmPCList.empty())
		return NULL;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.find(instanceID);
	if(pos != m_hmPCList.end())
	{
		return (*pos).second;
	}

	return NULL;
}

CPC* CPCManager::Find(TCHAR* pszCharName)
{
	if(m_hmPCList.empty() || !pszCharName)
		return NULL;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC && _tcsicmp(pPC->GetName(),pszCharName) == 0)
			return pPC;
		++pos;
	}
	return NULL;
}


CPC* CPCManager::FindByUserID(USERID userID)
{
	if(m_hmPCList.empty())
		return NULL;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC && pPC->GetUserID() == userID)
			return pPC;
		++pos;
	}
	return NULL;
}

CPC* CPCManager::FindByCharID(UINT32 charID)
{
	if(m_hmPCList.empty())
		return NULL;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC && pPC->GetCharID() == charID)
			return pPC;
		++pos;
	}
	return NULL;
}

int CPCManager::GetSessionList(SESSION_INFO sessionInfos[],const int& nMaxSessions)
{
	CGuardLock lock(&m_LockObject);
	int nSessions = 0;
	memset(sessionInfos,0,sizeof(SESSION_INFO)*nMaxSessions);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC && pPC->GetSocketContext())
		{
			sessionInfos[nSessions].charID = pPC->GetID();
			sessionInfos[nSessions].userID = pPC->GetUserID();
			_tcsncpy(sessionInfos[nSessions].name,pPC->GetName(),LEN_NAME);
			//_tcsncpy(sessionInfos[nSessions].ip,pPC->GetPeerIP(),LEN_IP);
			//sessionInfos[nSessions].port= pPC->GetPeerPort();

			sessionInfos[nSessions].sock = pPC->GetSocketContext()->GetSocketHandle();

			if(++nSessions >= nMaxSessions) break;
		}
		++pos;
	}

	return nSessions;
}

//모든 PC들에게 packet 전송
void CPCManager::BroadcastPacket(CPacketComposer& packet)
{
	if(m_hmPCList.empty())
		return;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC2 = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC2 = (*pos).second;
		if(pPC2)
			SENDPACKET2(pPC2,packet);
		++pos;
	}
}

//모든 PC들에게 packet 전송
void CPCManager::GoOutCashShop()
{
	if(m_hmPCList.empty())
		return;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC2 = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC2 = (*pos).second;
		if(pPC2 && pPC2->CheckDoing(DOING_CASHSHOP))
		{
			pPC2->SetDoing(DOING_CASHSHOP_OUT);

			CPacketComposer packet(CASHSHOP_SC_OUT_READY);
			packet << (GLOBAL_STRING_ID)9009006;
			packet << pPC2->GetGUID();
			SENDPACKET2(pPC2,packet);
		}
		++pos;
	}
}

void CPCManager::Process(const float& fElapsedTime)
{
	//DebugPrint("CPCManager::Process(%0.2f)\n",fElapsedTime);

	if(m_hmPCList.empty())
		return;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC && pPC->GetState() != GOB_STATE_NULL)
			pPC->Process(fElapsedTime);
		++pos;
	}
}

void CPCManager::Logout(UINT32 instanceID)
{
	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.find(instanceID);
	CPC* pPC = NULL;
	if(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		m_hmPCList.erase(pos);
		m_hmLogoutPCs.insert(hmPCList::value_type(instanceID,pPC));
	}
}

void CPCManager::LogoutPCs()
{
	if(m_hmLogoutPCs.empty())
		return ;

	CGuardLock lock(&m_LockObject);

	hmPCList::iterator pos= m_hmLogoutPCs.begin();
	CPC* pPC = NULL;
	while(pos != m_hmLogoutPCs.end())
	{
		pPC = (*pos).second;
		if(pPC)	
		{
			// 현 시점에서 pPC에 대한 모든 접근이 완료되었다고 봄.
			//if(pPC->Release() < 1)
			{
				pos = m_hmLogoutPCs.erase(pos);
				m_queueDirtyList.push(pPC);
	
				continue;
			}
		}
		++pos;
	}
}

#if 0
//void CPCManager::SaveDBAll(CODBC4GameDB* pGameDB)
//{
//	if(m_hmPCList.empty() || !pGameDB)
//		return;
//
//	CGuardLock lock(&m_LockObject);
//	hmPCList::iterator pos = m_hmPCList.begin();
//	CPC* pPC = NULL;
//	while(pos != m_hmPCList.end())
//	{
//		pPC = (*pos).second;
//		if(pPC )
//		{
//			pPC->SaveDB(pGameDB);
//		}
//		++pos;
//	}
//	pos= m_hmLogoutPCs.begin();
//	pPC = NULL;
//	while(pos != m_hmLogoutPCs.end())
//	{
//		pPC = (*pos).second;
//		if(pPC)	
//		{
//			pPC->SaveDB(pGameDB);
//		}
//		++pos;
//	}
//}

#else
void CPCManager::SaveDBAll()
{
	if(m_hmPCList.empty())
		return;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC )
		{
			pPC->SaveDB();
		}
		++pos;
	}

	// 이미 DB 저장 끝난것으로 가정됨
	//pos= m_hmLogoutPCs.begin();
	//pPC = NULL;
	//while(pos != m_hmLogoutPCs.end())
	//{
	//	pPC = (*pos).second;
	//	if(pPC)	
	//	{
	//		pPC->SaveDB();
	//	}
	//	++pos;
	//}
}

#endif
//모든 PC들을 강제로 채널 이동 시킴
void CPCManager::ForceChannelChange(TCHAR* pszIP,USHORT usPort,TCHAR* pszExceptCharName/* = NULL*/)
{
	if(m_hmPCList.empty())
		return;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC2 = NULL;

	GLOBAL_STRING_ID	itemID = 0;
	while(pos != m_hmPCList.end())
	{
		pPC2 = (*pos).second;
		if(pPC2)
		{
			if(pszExceptCharName && _tcscmp(pPC2->GetName(),pszExceptCharName) == 0)
			{
				++pos;
				continue;
			}

			CPacketComposer packet(GAME_SC_CHANGE_CHANNEL);
			packet << (GLOBAL_STRING_ID)itemID;

			DECLARE_VAR(TCHAR,szPublicIP,LEN_IP);
			int nLen = min(LEN_IP-1,_tcslen(pszIP));
			_tcsncpy(szPublicIP,pszIP,nLen);

			packet.PushBack(szPublicIP,LEN_IP);
			packet << usPort;

			USERID userID = pPC2->GetUserID();
			PASSPORT passport2 = pPC2->GetPassport();
			packet << userID << passport2;

			SENDPACKET2(pPC2,packet);
		}
		++pos;
	}
}


//세션메니저에서 삭제되었지만, PCMgr에서는 남아있는  PC를 삭제 함.
void CPCManager::CheckZombie()
{
	if(m_hmPCList.empty())
		return;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;

	CSessionContext* pSocketContext = NULL;

	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC)
		{
			// 2006/2/23 hoshim
			// SessionManager에서는 삭제되었지만, PCManager에 존재하는 좀비 PC 강제 삭제

			pSocketContext = pPC->GetSocketContext();

			if(pSocketContext == NULL && pPC->GetLoginTime() > 0)			// 중복검사 통과(USER_*_IN)와 worldEnter 이후
			{
				//DebugPrint(">>>>>>>>>>>>Ghost로 의심감...\n");

				DECLARE_VAR(TCHAR,szBuf,MAX_PATH);
				_stprintf(szBuf,"PCManager::CheckZombie : charName=[%s] UID = [%d] sessionID=[%d] charID=[%d]\n",
					pPC->GetName(),pPC->GetUserID(),pPC->GetSessionID(),pPC->GetCharID());
				SC_ERROR(szBuf);

				// PC를 종료시킵니다.
				CPacketComposer packet(WORLD_SS_LEAVE);
				packet << pPC->GetID();
				packet << (UINT32)0;
				GetPacketMsgQueue()->AddTail_PlainText(0,(BYTE*)packet.GetBuffer(),packet.GetLength());
				continue;
			}

//			else if(pSocketContext->uiSessionID > 0)
//			{
//				// SessionMgr()에서 검색 : 세션의 유효성 확인후, MServer에 USER_GM_OUT를 전송
//				pSocketContext = GetSessionMgr()->Find(pSocketContext->uiSessionID);
//				if(!pSocketContext)
//				{
//					// MServer에 USER_GM_OUT를 전송후, 삭제
//					//1 전송
//					CPacketComposer packet(USER_GM_OUT);
//					packet << pPC->GetUserID();
//					packet << g_ServerID;
//					packet << pSocketContext->uiSessionID;
//					g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
//
//					//2 삭제
//					pos = m_hmPCList.erase(pos);
//					m_hmLogoutPCs.insert(hmPCList::value_type(pPC->GetID(),pPC));
//					continue;
//				}
//			}

		}
		++pos;
	}
}

void CPCManager::GetUserList(STL_UserList &stlUserList)
{
	if(m_hmPCList.empty()) return;

	CGuardLock lock(&m_LockObject);

	CPC* pPC = NULL;
	ONLINE_USER_INFO stUser = {0,};
	hmPCList::iterator pos = m_hmPCList.begin();
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC)
		{
			pPC->UpdateUserInfo(); // 최신정보취합
			stUser = *(pPC->GetUser());
			stlUserList.push_back(stUser);
		}
		++pos;
	}
}

void CPCManager::MakePCBasicInfo(CPC *pPC, CHARACTER_BASICINFO &charBasicInfo)
{
#ifdef __ADD_CHATROOM
	if(!pPC) return;

	charBasicInfo.wWorldID = g_WorldID;
	charBasicInfo.wServerID = g_ServerID;
	charBasicInfo.uiCharID = pPC->GetCharID();
	_tcscpy(charBasicInfo.szName, pPC->GetName());
	charBasicInfo.uiClassType = (UINT8)pPC->GetClass();
	charBasicInfo.uiLevel = pPC->GetLevel();
	charBasicInfo.uiSex = (UINT8)pPC->GetGender();
	memcpy(&charBasicInfo.stStyle, pPC->GetStyle(), sizeof(PCSTATUS_STYLE));
	charBasicInfo.iGameOptions = pPC->GetGameOptions();
#endif
}

void CPCManager::GetPCBasicInfoList(STL_PCBasicInfoList &stlPCBasicInfoList)
{
	if(m_hmPCList.empty()) return;

	CGuardLock lock(&m_LockObject);

	CPC* pPC = NULL;
	CHARACTER_BASICINFO stPCBasicInfo = {0, };
	hmPCList::iterator pos = m_hmPCList.begin();
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC)
		{
			pPC->UpdateUserInfo(); // 최신정보취합
			MakePCBasicInfo(pPC, stPCBasicInfo);
			stlPCBasicInfoList.push_back(stPCBasicInfo);
		}
		++pos;
	}
}

CPC* CPCManager::FindBySessionID(UINT32 uiSessionID)
{
	if(m_hmPCList.empty())
		return NULL;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC && pPC->GetSessionID() == uiSessionID)
			return pPC;
		++pos;
	}
	return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.12.14 dhpark
// Note		: 프로바이더별 PC수
///////////////////////////////////////////////////////////////////////////////
int CPCManager::GetCount(INT32 iProviderNo)
{
	if(m_hmPCList.empty()) return 0;

	CGuardLock lock(&m_LockObject);

	int iCnt = 0;
	CPC* pPC = NULL;
	for(hmPCList::iterator pos = m_hmPCList.begin(); pos != m_hmPCList.end(); ++pos)
	{
		pPC = (*pos).second;
		if(pPC)
		{
			if(pPC->GetProviderNo() == iProviderNo) ++iCnt;
		}
	}
	
	return iCnt;
}


int CPCManager::Foreach(CALLBACK_PCMANAGER_FOREACH pfnForeach,LPVOID pData/* = NULL*/)
{
	int iRunCount = 0;

	if(m_hmPCList.empty() || !pfnForeach) return iRunCount;

	CGuardLock lock(&m_LockObject);

	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;
	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pfnForeach)
		{
			if(!pfnForeach(pPC,pData))
			{
				return iRunCount;
			}
			++iRunCount;
		}
			
		++pos;
	}

	return iRunCount;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.06.02 dhpark
// Note		: Disconnect해야하는 PC를 Kickout합니다.
//			: 주기는 1분으로 설정합니다.
///////////////////////////////////////////////////////////////////////////////
void CPCManager::CheckWillBeDisconnect()
{
	static DWORD s_dwTick = GetTickCount();
	if(60*1000 > GetTickCount() - s_dwTick) return;
	s_dwTick = GetTickCount();

	if(m_hmPCList.empty())
		return;

	CGuardLock lock(&m_LockObject);
	hmPCList::iterator pos = m_hmPCList.begin();
	CPC* pPC = NULL;

	while(pos != m_hmPCList.end())
	{
		pPC = (*pos).second;
		if(pPC)
		{
			if(pPC->IsWillBeDisconnect())
			{
				GetSessionMgr2()->Kickout(pPC->GetSocketContext());
				pPC->SetWillBeDisconnect(false);
			}
		}
		++pos;
	}
}
