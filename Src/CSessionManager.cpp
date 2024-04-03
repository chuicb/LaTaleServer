// CSessionManager.cpp: implementation of the CSessionManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CSessionManager.h"

// for CheckZombie
//{
	#include "basetypes.h"
	#include "PacketID.h"
	#include "Thread.h"
	#include "CIOCPThread.h"
	#include "CPacketComposer.h"
	#include "CIOCP.h"
//}

#ifdef _USING_SENDQUEUE
	#include "SendPacketQueue.h"
#endif

CSessionManager g_SessionManager;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSessionManager::CSessionManager() : 
m_uiNextSessionID(0)
,m_nMaxSessions(MAX_CLIENT_SESSION)
,m_iKeepAliveCheckMode(0)
,m_dwKeepAliveTimeout(30000)
,m_nDefaultContextCount(0)

{
}

CSessionManager::~CSessionManager()
{
	LPSOCKET_CONTEXT pSocketContext = NULL;
	if(!m_queueDirtyList4SocketContext.empty())
	{
		pSocketContext = m_queueDirtyList4SocketContext.front();

		while(!m_queueDirtyList4SocketContext.empty())
		{
			SAFE_DELETE(pSocketContext);
			m_queueDirtyList4SocketContext.pop();
			pSocketContext = m_queueDirtyList4SocketContext.front();
		}
	}

	if(!m_hashmapSocketContextList.empty())
		m_hashmapSocketContextList.clear();

	LPIO_CONTEXT pIOContext = NULL;
	for(int i=0;i<MAX_LOCK_IOCONTEXT;++i)
	{
		if(!m_queueDirtyList4IOContext[i].empty())
		{
			pIOContext = m_queueDirtyList4IOContext[i].front();

			while(!m_queueDirtyList4IOContext[i].empty())
			{
				SAFE_DELETE(pIOContext);
				m_queueDirtyList4IOContext[i].pop();
				pIOContext = m_queueDirtyList4IOContext[i].front();
			}
		}
	}
}

bool CSessionManager::Init(int nDefaultQueueSize,int nMaxSession)
{
	m_nMaxSessions = nMaxSession;				// 최대 접속 인원 제한값

	m_nDefaultContextCount = nDefaultQueueSize;

	{
		CGuardLock guard(&m_Lock);
		LPSOCKET_CONTEXT pSocketContext = NULL;
		for(int i=0;i<nDefaultQueueSize;++i)
		{
			pSocketContext = new SOCKET_CONTEXT;
			m_queueDirtyList4SocketContext.push(pSocketContext);
		}
		assert(nDefaultQueueSize == (int)m_queueDirtyList4SocketContext.size());
	}

	{
		LPIO_CONTEXT pIOContext = NULL;
		for(int k=0;k<MAX_LOCK_IOCONTEXT;++k)
		{
			CGuardLock guard(&m_Lock4IOContext[k]);
			for(int i=0;i<nDefaultQueueSize;++i)
			{
				pIOContext = new IO_CONTEXT;
				m_queueDirtyList4IOContext[k].push(pIOContext);
			}
			assert(nDefaultQueueSize == (int)m_queueDirtyList4IOContext[k].size());
		}
	}

	return true;
}

LPSOCKET_CONTEXT CSessionManager::Find(UINT uiSessionID)
{
	CGuardLock guard(&m_Lock);

	LPSOCKET_CONTEXT pSocketContext = NULL;
	hashmapSocketContext::iterator pos = m_hashmapSocketContextList.find(uiSessionID);
	if(pos != m_hashmapSocketContextList.end())
	{
		pSocketContext = (*pos).second;
	}
	return pSocketContext;
}

LPSOCKET_CONTEXT CSessionManager::FindBySocketHandle(const SOCKET sock)
{
	if(sock == INVALID_SOCKET || sock == NULL) return NULL;

	CGuardLock guard(&m_Lock);

	LPSOCKET_CONTEXT pSocketContext = NULL;
	hashmapSocketContext::iterator pos = m_hashmapSocketContextList.begin();
	while(pos != m_hashmapSocketContextList.end())
	{
		pSocketContext = (*pos).second;
		if(pSocketContext && pSocketContext->socket == sock)
		{
			return pSocketContext;
		}
		++pos;
	}
	return NULL;
}


LPSOCKET_CONTEXT CSessionManager::AddSession(SOCKET newSocket,IO_OPERATION ioOperation)
{
	CGuardLock guard(&m_Lock);

	// 최대 접속 인원 제한
	if(m_hashmapSocketContextList.size() >= m_nMaxSessions)
	{
		ErrorLog("MAX_CLIENT_SESSIONS was exceed. Max=[%d] Cur=[%d]\n",m_nMaxSessions,m_hashmapSocketContextList.size());
		return NULL;
	}
	
	LPSOCKET_CONTEXT lpSocketContext = NULL;
	LPSOCKET_CONTEXT pTemp = NULL;

	if(m_queueDirtyList4SocketContext.size() > 0)
	{
		lpSocketContext = m_queueDirtyList4SocketContext.front();
		pTemp = lpSocketContext;
		m_queueDirtyList4SocketContext.pop();
		if(!lpSocketContext)
		{
			assert(false && "CPCManager::AddSession() : FAILED");
			return NULL;
		}
	}
	else
	{
		lpSocketContext = new SOCKET_CONTEXT;
		if(!lpSocketContext)
		{
			assert(false && "CPCManager::New() : pSocketContext == NULL");
			return NULL;
		}
		pTemp = lpSocketContext;
	}

	if(lpSocketContext) 
	{
		if(lpSocketContext != pTemp) DebugPrint("[%d] memset : Old[%x], New[%x]\n",GetTickCount(),pTemp,lpSocketContext);

		memset(lpSocketContext,0,sizeof(SOCKET_CONTEXT));

		SET_PLAYSTEP(lpSocketContext,PLAYSTEP_INIT);
		lpSocketContext->dwLatestRecvTime = GetTickCount();

		// SessionID를 부여하여 관리( 1 --> MAX_VALUE --> 0)
		hashmapSocketContext::iterator pos;
		do 
		{
			lpSocketContext->uiSessionID = GetNextSessionID();
			if(lpSocketContext->uiSessionID == 0)
				lpSocketContext->uiSessionID = GetNextSessionID();
			pos = m_hashmapSocketContextList.find(lpSocketContext->uiSessionID);
			
		} while(pos != m_hashmapSocketContextList.end());

		m_hashmapSocketContextList.insert(hashmapSocketContext::value_type(lpSocketContext->uiSessionID,lpSocketContext));

		lpSocketContext->socket = newSocket;
		lpSocketContext->iPeerType = PEERTYPE_USER;

		IO_CONTEXT* pIOContext = &(lpSocketContext->ioContextForRecv);

		pIOContext->overlapped.Internal = 0;
		pIOContext->overlapped.InternalHigh = 0;
		pIOContext->overlapped.Offset = 0;
		pIOContext->overlapped.OffsetHigh = 0;
		pIOContext->overlapped.hEvent = NULL;
		pIOContext->ioOperation = ioOperation;
		pIOContext->nTotalBytes = 0;
		pIOContext->nSentBytes = 0;
		pIOContext->wsaBuffer.buf = pIOContext->Buffer;
		pIOContext->wsaBuffer.len = sizeof(pIOContext->Buffer);
		pIOContext->clientSock = newSocket;
		pIOContext->lpData = NULL;

#ifdef _USING_SENDQUEUE
		lpSocketContext->pqSendQueue = new CSendPacketQueue;
#endif
	}

	return lpSocketContext;
}

LPIO_CONTEXT CSessionManager::NewIOContext(SOCKET newSocket,IO_OPERATION ioOperation,UINT uiSessionID)
{
	int i = uiSessionID % MAX_LOCK_IOCONTEXT;	
	//i = BETWEEN(0,i,MAX_LOCK_IOCONTEXT-1);									//0..9

	CGuardLock guard(&m_Lock4IOContext[i]);

	LPIO_CONTEXT pIOContext = NULL;
	if(m_queueDirtyList4IOContext[i].size() > 0)
	{
		pIOContext = m_queueDirtyList4IOContext[i].front();
		m_queueDirtyList4IOContext[i].pop();
		if(!pIOContext)
		{
			assert(false && "CPCManager::New() : FAILED");
			return NULL;
		}
	}
	else
	{
		pIOContext = new IO_CONTEXT;
		if(!pIOContext)
		{
			assert(false && "CPCManager::New() : pIOContext == NULL");
			return NULL;
		}
	}

	pIOContext->overlapped.Internal = 0;
	pIOContext->overlapped.InternalHigh = 0;
	pIOContext->overlapped.Offset = 0;
	pIOContext->overlapped.OffsetHigh = 0;
	pIOContext->overlapped.hEvent = NULL;
	pIOContext->ioOperation = ioOperation;
	pIOContext->nTotalBytes = 0;
	pIOContext->nSentBytes = 0;
	pIOContext->wsaBuffer.buf = pIOContext->Buffer;
	pIOContext->wsaBuffer.len = sizeof(pIOContext->Buffer);
	pIOContext->clientSock = newSocket;
	pIOContext->iIndexLockList = i;

	return pIOContext;
}

void CSessionManager::DeleteIOContext(LPIO_CONTEXT pIOContext)
{
	if(!pIOContext)
	{
		SC_ERROR("Invalid parameters\n");
	}
	else if(pIOContext->iIndexLockList < 0 || pIOContext->iIndexLockList > MAX_LOCK_IOCONTEXT-1)
	{
		ErrorLog("CSessionManager::DeleteIOContext() : pIOContext->iIndexLockList=[%d][%d]\n",
			pIOContext->iIndexLockList,pIOContext->ioOperation);
		
		delete pIOContext;
	}
	else if(pIOContext->ioOperation == IO_WRITE)
	{
		int i = pIOContext->iIndexLockList;

		CGuardLock guard(&m_Lock4IOContext[i]);

		if(m_queueDirtyList4IOContext[i].size() < m_nDefaultContextCount)
			m_queueDirtyList4IOContext[i].push(pIOContext);
		else
		{
			if(pIOContext)
				delete pIOContext;
		}
	}
	else
	{
		ErrorLog("CSessionManager::DeleteIOContext() : pIOContext->iIndexLockList=[%d], ioOperation[%d]!=IO_WRITE\n",
			pIOContext->iIndexLockList,pIOContext->ioOperation);
		
		// pIOContext가 깨졌다고 추측되므로 Delete 하지 않고 오류 로그를 남김. ==> Memory leak 가능성 있슴.
		//delete pIOContext;
	}
}

void CSessionManager::CloseAllSessions(bool bGraceful /* = false */)
{
	CGuardLock guard(&m_Lock);

	if(m_hashmapSocketContextList.size() == 0) return;

	LPSOCKET_CONTEXT pSocketContext = NULL;
	hashmapSocketContext::iterator pos = m_hashmapSocketContextList.begin();
	if(pos != m_hashmapSocketContextList.end())
	{
		pSocketContext = (*pos).second;
		
		if(pSocketContext)
			CloseSession(pSocketContext,bGraceful);

		++pos;
	}
}

void CSessionManager::DeleteSession(LPSOCKET_CONTEXT lpSocketContext)
{
	CGuardLock guard(&m_Lock);

	if(lpSocketContext)
	{
#ifdef _USING_SENDQUEUE
		if(lpSocketContext->pqSendQueue)
			SAFE_DELETE(lpSocketContext->pqSendQueue);
#endif
		int nRemoved = m_hashmapSocketContextList.erase(lpSocketContext->uiSessionID);
		if(nRemoved == 0) 
			return;

		lpSocketContext->socket = INVALID_SOCKET;
		if(m_hashmapSocketContextList.size() < m_nDefaultContextCount)
			m_queueDirtyList4SocketContext.push(lpSocketContext);
		else
		{
			delete lpSocketContext;
		}
		lpSocketContext = NULL;
	}
}

void CSessionManager::CloseSession(LPSOCKET_CONTEXT lpSocketContext,bool bGraceful /*= true*/)
{
	if(lpSocketContext == NULL) 
	{
		SC_ASSERT("Invalid parameters");
		return;
	}

	SOCKET sock = lpSocketContext->socket;
	if(sock == INVALID_SOCKET || sock == 0) 
	{
		//SC_ASSERT("Invalid Socket Handle");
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

	lpSocketContext->socket = INVALID_SOCKET;
}


// 강제 퇴출(좀비,GM에 의해서 특정 유저 강제 퇴출)
void CSessionManager::Kickout(LPSOCKET_CONTEXT lpSocketContext)
{
	if(lpSocketContext)
	{
		lpSocketContext->ioContextForRecv.ioOperation = IO_READ;
		GetIOCPMgr().PostStatus(0,lpSocketContext->uiSessionID,(const LPOVERLAPPED)&(lpSocketContext->ioContextForRecv.ioOperation));
	}
	else
	{
		assert(false && "OnDisconnect()가 안올라오는 경우도 발생하는 것 같음.");
		//CloseSession(lpSocketContext->socket);		// OnDisconnect()가 안올라오는 경우도 발생하는 것같음.
	}
}

// 모두 퇴출 시킴
void CSessionManager::KickoutAllSessions()
{
	if(m_hashmapSocketContextList.size() == 0) return;

	CGuardLock guard(&m_Lock);
	LPSOCKET_CONTEXT lpSocketContext = NULL;
	hashmapSocketContext::iterator pos = m_hashmapSocketContextList.begin();

	while(pos != m_hashmapSocketContextList.end())
	{
		lpSocketContext = (*pos).second;
		if(lpSocketContext)	
		{
			// LS,LBS,MS들에 대해서는 bypass
			if(lpSocketContext->iPeerType < PEERTYPE_SERVER_BASE)
			{
				Kickout(lpSocketContext);
			}
		}
		++pos;
	}
}

void CSessionManager::CheckZombieConnection()
{
	if(m_hashmapSocketContextList.size() == 0) return;

	CGuardLock guard(&m_Lock);

	LPSOCKET_CONTEXT lpSocketContext = NULL;
	hashmapSocketContext::iterator pos = m_hashmapSocketContextList.begin();

	DWORD dwKeepAliveTime = GetTickCount() - m_dwKeepAliveTimeout;

	while(pos != m_hashmapSocketContextList.end())
	{
		lpSocketContext = (*pos).second;

		if(lpSocketContext)	
		{
#ifdef _DEBUG
			if(lpSocketContext->socket == INVALID_SOCKET || lpSocketContext->socket == 0)
			{
				pos = m_hashmapSocketContextList.erase(pos);
				m_queueDirtyList4SocketContext.push(lpSocketContext);
				continue;
			}
			else 
#endif
			if(IsKeepAliveCheck() && lpSocketContext->dwLatestRecvTime < dwKeepAliveTime)
			{
				if(lpSocketContext->dwLatestRecvTime == 0)
				{
					// 초기화 중
					++pos;
					DebugPrint("lpSocketContext->dwLatestRecvTime == 0\n");
					continue;
				}

				// LS,LBS,MS들에 대해서는 bypass
				if(lpSocketContext->iPeerType < PEERTYPE_SERVER_BASE)
				{
					ErrorLog(">>>>>>>> Disconnect : Zombie(sock=[%d],instanceID=[%u],sessionID=[%u]) [%u][%u][%u]\n",
						lpSocketContext->socket,lpSocketContext->uiInstanceID,lpSocketContext->uiSessionID,
						lpSocketContext->dwLatestRecvTime,dwKeepAliveTime,GetTickCount());


					// KEEP_ALIVE_TIMEOUT 이내 패킷 수신 없었던 경우, 해당 세션 강제 종료
					//{
						lpSocketContext->dwLatestRecvTime = GetTickCount();

						Kickout(lpSocketContext);
					//}
				}
			}
		}
		++pos;
	}
}
