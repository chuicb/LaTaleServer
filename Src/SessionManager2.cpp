// SessionManager2.cpp

#include "StdAfx.h"
#include "SessionManager2.h"
#include "SessionContext.h"

// for CheckZombie
//{
	#include "PacketID.h"
	#include "IOCPThread2.h"
	#include "CPacketComposer.h"
	#include "CIOCP.h"
//}

// #define new new(_NORMAL_BLOCK,__FILE__, __LINE__)	

CSessionManager2* CSessionManager2::m_pInstance = NULL;

CSessionManager2::CSessionManager2(void) : 
m_uiNextSessionID(0)
,m_nMaxSessions(MAX_CLIENT_SESSION)
,m_iKeepAliveCheckMode(0)
,m_dwKeepAliveTimeout(30000)
,m_nDefaultContextCount(0)
,m_dwProfileData_NewCount(0)
{
}

CSessionManager2::~CSessionManager2(void)
{
	CSessionContext* pSessionContext = NULL;
	if(!m_queueDirtyList.empty())
	{
		pSessionContext = m_queueDirtyList.front();

		while(!m_queueDirtyList.empty())
		{
			SAFE_DELETE(pSessionContext);
			m_queueDirtyList.pop();
			pSessionContext = m_queueDirtyList.front();
		}
	}
	
	if(!m_hmSessionContextList.empty())
	{
		CSessionContext* pSessionContext = NULL;
		hmSocketContext::iterator pos = m_hmSessionContextList.begin();
		while(pos != m_hmSessionContextList.end())
		{
			pSessionContext = (*pos).second;
			SAFE_DELETE(pSessionContext);
			++pos;
		}
		m_hmSessionContextList.clear();
	}

	IO_CONTEXT2* pIOContext = NULL;
	if(!m_queueDirtyList4IOContext.empty())
	{
		pIOContext = m_queueDirtyList4IOContext.front();

		while(!m_queueDirtyList4IOContext.empty())
		{
			SAFE_DELETE(pIOContext);
			m_queueDirtyList4IOContext.pop();
			pIOContext = m_queueDirtyList4IOContext.front();
		}
	}
}

bool CSessionManager2::Init(int nInitialSessionCount /*= MAX_CLIENT_SESSION*/,int nMaxSession/* = MAX_CLIENT_SESSION*/,int nInitialIOContextQueueCount/* = MAX_CLIENT_SESSION*/)
{
	m_nMaxSessions = nMaxSession;

	if(nInitialIOContextQueueCount <= 0)
	{
		m_nDefaultContextCount = nInitialSessionCount * 100;					// IO_CONTEXT 수량은 Session 수의 100배수 정도 준비한다.
	}
	else
		m_nDefaultContextCount = nInitialIOContextQueueCount;					// 설정값 사용

	CGuardLock lock(&m_Lock);
	CSessionContext* pSessionContext = NULL;

	int i = 0;
	for(i=0;i<nInitialSessionCount;++i)
	{
		pSessionContext = new CSessionContext;
		m_queueDirtyList.push(pSessionContext);
	}
	assert(nInitialSessionCount == (int)m_queueDirtyList.size());

	IO_CONTEXT2* pIOContext = NULL;
	for(i=0;i<m_nDefaultContextCount;++i)
	{
		pIOContext = new IO_CONTEXT2;
		m_queueDirtyList4IOContext.push(pIOContext);
	}
	assert(m_nDefaultContextCount == (int)m_queueDirtyList4IOContext.size());

	m_dwProfileData_NewCount = 0;

	return true;
}

CSessionContext* CSessionManager2::Find(UINT uiSessionID)
{
	CGuardLock guard(&m_Lock);

	if(m_hmSessionContextList.size() == 0) return NULL;

	CSessionContext* pSessionContext = NULL;
	hmSocketContext::iterator pos = m_hmSessionContextList.find(uiSessionID);
	if(pos != m_hmSessionContextList.end())
	{
		pSessionContext = (*pos).second;
	}
	return pSessionContext;
}

CSessionContext* CSessionManager2::FindBySocketHandle(const SOCKET sock)
{
	if(sock == INVALID_SOCKET || sock == NULL) return NULL;

	CGuardLock guard(&m_Lock);

	if(m_hmSessionContextList.size() == 0) return NULL;

	CSessionContext* pSessionContext = NULL;
	hmSocketContext::iterator pos = m_hmSessionContextList.begin();
	while(pos != m_hmSessionContextList.end())
	{
		pSessionContext = (*pos).second;
		if(pSessionContext && pSessionContext->GetSocketHandle() == sock)
		{
			return pSessionContext;
		}
		++pos;
	}
	return NULL;
}
//
//CSessionContext* CSessionManager2::FindByUserData(TCHAR* pszData, CALLBACK_FOR_COMPARE_USERDATA pfn,int iDataType)
//{
//	if(pszData == NULL) return NULL;
//
//	CGuardLock guard(&m_Lock);
//
//	if(m_hmSessionContextList.size() == 0) return NULL;
//
//	CSessionContext* pSessionContext = NULL;
//	hmSocketContext::iterator pos = m_hmSessionContextList.begin();
//	while(pos != m_hmSessionContextList.end())
//	{
//		pSessionContext = (*pos).second;
//		if(pSessionContext)
//		{
//			if(pfn)
//			{
//				if(pfn(pSessionContext->GetUserData(),(LPVOID)pszData,iDataType))
//					return pSessionContext;
//			}
//			else	// pfn == NULL이면, UserData가 TCHAR* 데이터라고 가정
//			{
//				TCHAR* pszUserData = (TCHAR*)pSessionContext->GetUserData();
//				if(pszUserData && _tcscmp(pszData,pszUserData) == 0)
//					return pSessionContext;
//			}
//		}
//		++pos;
//	}
//	return NULL;
//}

CSessionContext* CSessionManager2::NewSession(SOCKET sock,UINT uiInstanceID)
{
	CGuardLock guard(&m_Lock);

	// deleted by hoshim at 2007/4/25 : BOOKING 과정중에서 10% 정도의 초과를 수용하기 때문에 이 코드를 주석처리함.(북킹10%초과를 용인함)
	//
	//// 최대 접속 인원 제한
	//if((int)m_hmSessionContextList.size() >= m_nMaxSessions) 
	//{
	//	ErrorLog("MAX_CLIENT_SESSIONS was exceed. Max=[%d] Cur=[%d]\n",m_nMaxSessions,m_hmSessionContextList.size());
	//	return NULL;
	//}

	CSessionContext* pSessionContext = NULL;

	if(m_queueDirtyList.size() > 0)
	{
		pSessionContext = m_queueDirtyList.front();
		m_queueDirtyList.pop();

		if(!pSessionContext)
		{
			assert(false && "m_queueDirtyList.front()");
			return NULL;
		}
	}
	else
	{
		pSessionContext = new CSessionContext;
		if(!pSessionContext)
		{
			assert(false && "pSessionContext == NULL");
			return NULL;
		}
	}

	if(pSessionContext) 
	{
		UINT uiSessionID = 0;
		hmSocketContext::iterator pos;
		do 
		{
			uiSessionID = GetNextSessionID();
			if(uiSessionID == 0)
				uiSessionID = GetNextSessionID();
			pos = m_hmSessionContextList.find(uiSessionID);

		} while(pos != m_hmSessionContextList.end());

		pSessionContext->Init(sock,uiSessionID,uiInstanceID);
		pSessionContext->m_dwLatestRecvTime = GetTickCount();

		IO_CONTEXT2* pIOContext = &(pSessionContext->m_ioContextForRecv);

		pIOContext->overlapped.Internal = 0;
		pIOContext->overlapped.InternalHigh = 0;
		pIOContext->overlapped.Offset = 0;
		pIOContext->overlapped.OffsetHigh = 0;
		pIOContext->overlapped.hEvent = NULL;
		pIOContext->ioOperation = IO_READ;
		pIOContext->nTotalBytes = 0;
		pIOContext->nSentBytes = 0;
		pIOContext->wsaBuffer.buf = (TCHAR*)pIOContext->buffer;
		pIOContext->wsaBuffer.len = sizeof(pIOContext->buffer);
		pIOContext->lpData = NULL;

		m_hmSessionContextList.insert(hmSocketContext::value_type(uiSessionID,pSessionContext));
	}

	return pSessionContext;
}


IO_CONTEXT2* CSessionManager2::NewIOContext(IO_OPERATION ioOperation)
{
	CGuardLock guard(&m_Lock4IOContext);

	IO_CONTEXT2* pIOContext = NULL;

	if(m_queueDirtyList4IOContext.size() > 0)
	{
		pIOContext = m_queueDirtyList4IOContext.front();
		m_queueDirtyList4IOContext.pop();
		if(!pIOContext)
		{
			assert(false && "m_queueDirtyList4IOContext.front() == NULL");
			return NULL;
		}
	}
	else
	{
		++m_dwProfileData_NewCount;

		pIOContext = new IO_CONTEXT2;
		if(!pIOContext)
		{
			assert(false && "pIOContext == NULL");
			return NULL;
		}
	}

	if(pIOContext)
	{
		memset(pIOContext,0,sizeof(IO_CONTEXT2));
		pIOContext->ioOperation = ioOperation;
		pIOContext->wsaBuffer.buf = (char*)pIOContext->buffer;
		pIOContext->wsaBuffer.len = sizeof(pIOContext->buffer);
	}
	return pIOContext;
}
void CSessionManager2::DeleteIOContext(IO_CONTEXT2* pIOContext)
{
	CGuardLock guard(&m_Lock4IOContext);

	if((int)m_queueDirtyList4IOContext.size() < m_nDefaultContextCount)
		m_queueDirtyList4IOContext.push(pIOContext);
	else 
	{
		if(pIOContext)
			delete pIOContext;
	}
}

void CSessionManager2::DeleteSession(UINT uiSessionID)
{
	CGuardLock guard(&m_Lock);

	//try{

		CSessionContext* pSessionContext = NULL;
		hmSocketContext::iterator pos = m_hmSessionContextList.find(uiSessionID);
		if(pos != m_hmSessionContextList.end())
		{
			pSessionContext = (*pos).second;
		}

		if(pSessionContext)
		{
			size_t nRemoved = m_hmSessionContextList.erase(uiSessionID);
			if(nRemoved == 0)
				return;
			
			pSessionContext->Init(INVALID_SOCKET);
			//pSessionContext->Release();
			if((int)m_queueDirtyList.size() < m_nDefaultContextCount)
				m_queueDirtyList.push(pSessionContext);
			else
			{
				delete pSessionContext;
			}
		}
	//}
	//catch (...) 
	//{
	//	SC_ERROR(">>>> CSessionManager2::DeleteIOContext : try-catch block\n");
	//}
}

// 모든 세션에게 패킷 전송
void CSessionManager2::BroadcastPacket_Callback(CALLBACK_FOR_BROADCAST_PACKET pfnCallback,LPVOID lpData)
{
	if(!pfnCallback) 
		return;

	CGuardLock guard(&m_Lock);

	if(m_hmSessionContextList.size() > 0)
	{
		CSessionContext* pSessionContext = NULL;
		hmSocketContext::iterator pos = m_hmSessionContextList.begin();
		while(pos != m_hmSessionContextList.end())
		{
			pSessionContext = (*pos).second;
			if(pSessionContext)
			{
				pfnCallback(pSessionContext,lpData);
			}
			++pos;
		}
	}
}

// 모든 세션에게 패킷 전송
void CSessionManager2::BroadcastPacket(TCHAR* pBuffer,int nLen)
{
	CGuardLock guard(&m_Lock);

	if(m_hmSessionContextList.size() > 0)
	{
		CSessionContext* pSessionContext = NULL;
		hmSocketContext::iterator pos = m_hmSessionContextList.begin();
		while(pos != m_hmSessionContextList.end())
		{
			pSessionContext = (*pos).second;
			if(pSessionContext)
			{
				if(pSessionContext->GetPeerType() < PEERTYPE_SERVER_BASE)
				{
#ifdef _USING_SENDQUEUE_2
					SENDPACKET_3(pSessionContext,pBuffer,nLen);
#else
					CIOCPThread2::SendPacket(pSessionContext,pBuffer,nLen);
#endif
				}
				else
				{
					CIOCPThread2::SendPacket_PlainText(pSessionContext,pBuffer,nLen);
				}
			}
			++pos;
		}
	}
}

void CSessionManager2::CloseSession(CSessionContext* pSessionContext,bool /*bGraceful*/ /*= true*/)
{
	if(pSessionContext == NULL) 
	{
		SC_ASSERT("Invalid parameters");
		return;
	}

#ifdef _USING_SENDQUEUE_2 
	pSessionContext->SendQueue_Clear();
#endif

	SOCKET sock = pSessionContext->GetSocketHandle();
	if(!pSessionContext->IsValidSocketHandle()) 
	{
		SC_ASSERT("Invalid Socket Handle");
		return;
	}

// 항시 Graceful close socket
#if 0
	//if(!bGraceful)
	{
		// force the subsequent closesocket to be abortative.

		// ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1042/winsock/winsock/closesocket_2.htm
		//
		//Here is a summary of closesocket behavior:
		//If SO_DONTLINGER is enabled (the default setting) it always returns immediately?connection is gracefully closed in the background. 
		//If SO_LINGER is enabled with a zero time-out: it always returns immediately ?connection is reset/terminated. 
		//If SO_LINGER is enabled with a nonzero time-out: 
		//	- with a blocking socket, it blocks until all data sent or time-out expires.
		//	- with a nonblocking socket, it returns immediately indicating failure.

		// ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1042/winsock/winsock/using_so_exclusiveaddruse.htm
		/*
		다음 옵션은 CLOSE_WAIT(Server) <--> FIN_WAIT_2(client) 상태를 만든다
		LINGER linger;
		linger.l_onoff = 1;
		linger.l_linger = 0;
		::setsockopt(sock,SOL_SOCKET,SO_LINGER,(char*)&linger,sizeof(linger));
		*/

		LINGER linger;
		linger.l_onoff = 0;
		linger.l_linger = 0;
		::setsockopt(sock,SOL_SOCKET,SO_LINGER,(char*)&linger,sizeof(linger));
	}
#endif

	::shutdown(sock,SD_SEND);

	::closesocket(sock);

	pSessionContext->SetSocketHandle(INVALID_SOCKET);

}

void CSessionManager2::CloseAllSessions(bool bGraceful /* = false */)
{
	CGuardLock guard(&m_Lock);

	if(m_hmSessionContextList.size() == 0) return;

	CSessionContext* pSessionContext = NULL;
	hmSocketContext::iterator pos = m_hmSessionContextList.begin();
	if(pos != m_hmSessionContextList.end())
	{
		pSessionContext = (*pos).second;

		if(pSessionContext)
			CloseSession(pSessionContext,bGraceful);

		++pos;
	}
}

// 강제 퇴출(좀비,GM에 의해서 특정 유저 강제 퇴출)
void CSessionManager2::Kickout(CSessionContext* pSessionContext)
{
	if(pSessionContext)
	{
		IO_CONTEXT2* pIOContext = &pSessionContext->m_ioContextForRecv;
		pIOContext->ioOperation = IO_DISCONNECT;
		
		GetIOCPMgr().PostStatus(0,pSessionContext->GetSessionID(),pSessionContext->GetOverlapped());		// 2번의 종료 루틴 호출됨 (호출 금지)

		// 중국 오베때... 좀비 출현 : 이부분으로 의심됨
		//::shutdown(pSessionContext->GetSocketHandle(),SD_SEND);												// 해결책(OK)
	}
	else
	{
		assert(false && "OnDisconnect()가 안올라오는 경우도 발생하는 것 같음.");
		//CloseSession(pSessionContext->GetSocketHandle());		// OnDisconnect()가 안올라오는 경우도 발생하는 것같음.
	}
}

// 모두 퇴출 시킴
void CSessionManager2::KickoutAllSessions()
{
	if(m_hmSessionContextList.size() == 0) return;

	CGuardLock guard(&m_Lock);
	CSessionContext* pSessionContext = NULL;
	hmSocketContext::iterator pos = m_hmSessionContextList.begin();

	while(pos != m_hmSessionContextList.end())
	{
		pSessionContext = (*pos).second;
		if(pSessionContext)	
		{
			// LS,LBS,MS들에 대해서는 bypass
			if(pSessionContext->GetPeerType() < PEERTYPE_SERVER_BASE)
			{
				Kickout(pSessionContext);
			}
		}
		++pos;
	}
}

void CSessionManager2::CheckZombieConnection()
{
	if(m_hmSessionContextList.size() == 0) return;

	CGuardLock guard(&m_Lock);

	CSessionContext* pSessionContext = NULL;
	hmSocketContext::iterator pos = m_hmSessionContextList.begin();

	DWORD dwKeepAliveTime = GetTickCount() - m_dwKeepAliveTimeout;

	while(pos != m_hmSessionContextList.end())
	{
		pSessionContext = (*pos).second;
		if(pSessionContext)
		{
#ifdef _DEBUG
			if(!pSessionContext->IsValidSocketHandle())
			{
				pos = m_hmSessionContextList.erase(pos);
				//pSessionContext->Release();
				m_queueDirtyList.push(pSessionContext);
				DebugPrint("pSessionContext->GetSocketHandle() == INVALID_SOCKET || pSessionContext->GetSocketHandle() == 0\n");
				continue;
			}
			else 
#endif
				if(IsKeepAliveCheck() && pSessionContext->m_dwLatestRecvTime < dwKeepAliveTime)
				{
					if(pSessionContext->m_dwLatestRecvTime == 0)
					{
						// 초기화 중
						DebugPrint("pSessionContext->m_dwLatestRecvTime == 0\n");
						++pos;
						continue;
					}

					// LS,LBS,MS들에 대해서는 bypass
					if(pSessionContext->GetPeerType() < PEERTYPE_SERVER_BASE)
					{
						ErrorLog("DCN_Z(sock=[%d],instanceID=[%u],sessionID=[%u]) [%u][%u][%u]\n",
							pSessionContext->GetSocketHandle(),pSessionContext->GetInstanceID(),pSessionContext->GetSessionID(),
							pSessionContext->m_dwLatestRecvTime,dwKeepAliveTime,GetTickCount());

						// KEEP_ALIVE_TIMEOUT 이내 패킷 수신 없었던 경우, 해당 세션 강제 종료
						//{
							pSessionContext->m_dwLatestRecvTime = GetTickCount();

							Kickout(pSessionContext);
						//}
					}
				}
		}
		++pos;
	}
}


#ifdef _USING_SENDQUEUE_2 
void CSessionManager2::SendQueue_Process()
{
	if(m_hmSessionContextList.size() == 0) return;

	CGuardLock guard(&m_Lock);
	CSessionContext* pSessionContext = NULL;
	hmSocketContext::iterator pos = m_hmSessionContextList.begin();

	while(pos != m_hmSessionContextList.end())
	{
		pSessionContext = (*pos).second;
		if(pSessionContext)	
		{
			///add by chenhao
			pSessionContext->Send(NULL, 0, true);
			/*
			if(pSessionContext->SendQueue_IsSendable())
			{
			if(pSessionContext->SendQueue_GetCount() > 0)
			{
			CIOCPThread2::SendQueue_SendNext(pSessionContext);
			}
			}
			*/
		}
		++pos;
	}
}
#endif