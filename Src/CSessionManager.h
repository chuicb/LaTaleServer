// CSessionManager.h: interface for the CSessionManager class.
//
//////////////////////////////////////////////////////////////////////

#error "NOT SUPPORT!!!"

#pragma once

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>
#include <queue>

using namespace std;
using namespace stdext;

#include "LockObject.h"
#include "GuardLock.h"

#define MAX_LOCK_IOCONTEXT	10

class CSessionManager
{
public:
	CSessionManager();
	virtual ~CSessionManager();

	bool Init(int nDefaultQueueSize = MAX_CLIENT_SESSION,int nMaxSession = MAX_CLIENT_SESSION);
	int GetMaxSessionCount(){return m_nMaxSessions;}		// 최대 접속 허용값

	UINT GetNextSessionID(){return ::InterlockedIncrement(reinterpret_cast<volatile LONG*>(&m_uiNextSessionID));}

	LPIO_CONTEXT NewIOContext(SOCKET newSocket,IO_OPERATION ioOperation,UINT uiSessionID);
	void DeleteIOContext(LPIO_CONTEXT pIOContext);

	LPSOCKET_CONTEXT AddSession(SOCKET newSocket,IO_OPERATION ioOperation);
	void DeleteSession(LPSOCKET_CONTEXT lpSocketContext);

	LPSOCKET_CONTEXT Find(UINT uiSessionID);
	LPSOCKET_CONTEXT FindBySocketHandle(const SOCKET sock);

	void CheckZombieConnection();

	void CloseSession(LPSOCKET_CONTEXT lpSocketContext,bool bGraceful = true);
	void CloseAllSessions(bool bGraceful = false);

	void Kickout(LPSOCKET_CONTEXT lpSocketContext);			// 강제 퇴출(좀비,GM에 의해서 특정 유저 강제 퇴출)
	void KickoutAllSessions();								// 모두 퇴출 시킴
	
	int GetTotalConnection(){return (int)m_hashmapSocketContextList.size();};

	void SetKeepAliveCheckMode(int iMode){m_iKeepAliveCheckMode = iMode;}
	void SetKeepAliveTimeout(DWORD dwTimeout){m_dwKeepAliveTimeout = dwTimeout;}
	bool IsKeepAliveCheck(){return (m_iKeepAliveCheckMode > 0)?true:false;}

private:

	CLockObject m_Lock;
	CLockObject m_Lock4IOContext[MAX_LOCK_IOCONTEXT];

	int		m_nMaxSessions;
	volatile UINT	m_uiNextSessionID;
	int		m_nDefaultContextCount;

	int		m_iKeepAliveCheckMode;
	DWORD	m_dwKeepAliveTimeout;

	typedef queue<LPIO_CONTEXT>	queueDirtyList4IOContext;
	queueDirtyList4IOContext m_queueDirtyList4IOContext[MAX_LOCK_IOCONTEXT];

	typedef queue<LPSOCKET_CONTEXT>	queueDirtyList4SocketContext;
	queueDirtyList4SocketContext m_queueDirtyList4SocketContext;

	typedef hash_map<UINT,LPSOCKET_CONTEXT> hashmapSocketContext;
	hashmapSocketContext m_hashmapSocketContextList;
};

extern CSessionManager g_SessionManager;

#define GetSessionMgr() (&g_SessionManager)
//#define GetSessionMgr() ((CSessionManager*)CSessionManager::GetInstance())