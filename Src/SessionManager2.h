// SessionManager2.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CSessionManager2
// Comment     : Session Manager
//
// Creation    : hoshim 2005-04-22 오후 21:14:00
//***************************************************************************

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

#include "SessionContext.h"

typedef bool (*CALLBACK_FOR_COMPARE_USERDATA)(LPVOID,LPVOID,int) ;
typedef void (*CALLBACK_FOR_BROADCAST_PACKET)(CSessionContext* pSessionContext,LPVOID lpData);

class CSessionManager2
{
public:
	CSessionManager2(void);
	virtual ~CSessionManager2(void);

	bool Init(int nInitialSessionCount = MAX_CLIENT_SESSION,int nMaxSession = MAX_CLIENT_SESSION,int nInitialIOContextQueueCount = 0);

	int GetMaxSessionCount(){return m_nMaxSessions;}		// 최대 접속 허용값

	UINT GetNextSessionID(){return ::InterlockedIncrement(reinterpret_cast<volatile LONG*>(&m_uiNextSessionID));}
	
	IO_CONTEXT2* NewIOContext(IO_OPERATION ioOperation);
	void DeleteIOContext(IO_CONTEXT2* pIOContext);

	CSessionContext* NewSession(SOCKET socket,UINT uiInstanceID);
	void DeleteSession(UINT uiSessionID);

	void BroadcastPacket(TCHAR* pBuffer,int nLen);
	void BroadcastPacket_Callback(CALLBACK_FOR_BROADCAST_PACKET pfnCallback,LPVOID lpData);

	//CmyAutoPtr<CSessionContext> apSocketContext(pSocketContext); 와 같이 사용함
	CSessionContext* Find(UINT uiSessionID);
	CSessionContext* FindBySocketHandle(const SOCKET sock);

	//CSessionContext* FindByUserData(TCHAR* pszData,CALLBACK_FOR_COMPARE_USERDATA pfn,int iDataType);

	void CheckZombieConnection();

	void CloseSession(CSessionContext* pSessionContext,bool bGraceful = true);
	void CloseAllSessions(bool bGraceful = false);

	void Kickout(CSessionContext* pSessionContext);			// 강제 퇴출(좀비,GM에 의해서 특정 유저 강제 퇴출)
	void KickoutAllSessions();								// 모두 퇴출 시킴


	int GetTotalConnection(){return (int)m_hmSessionContextList.size();}

	void SetKeepAliveCheckMode(int iMode){m_iKeepAliveCheckMode = iMode;}
	void SetKeepAliveTimeout(DWORD dwTimeout){m_dwKeepAliveTimeout = dwTimeout;}
	bool IsKeepAliveCheck(){return (m_iKeepAliveCheckMode > 0)?true:false;}
	
#ifdef _USING_SENDQUEUE_2 
	void SendQueue_Process();
#endif

	DWORD GetProfileData_NewCount(){return m_dwProfileData_NewCount;}

private:

	CLockObject m_Lock;
	CLockObject m_Lock4IOContext;

	int			m_nMaxSessions;
	volatile UINT	m_uiNextSessionID;
	int			m_nDefaultContextCount;
	DWORD		m_dwProfileData_NewCount;

	int			m_iKeepAliveCheckMode;
	DWORD		m_dwKeepAliveTimeout;

	typedef queue<CSessionContext*>	queueDirtyList;
	queueDirtyList m_queueDirtyList;

	typedef hash_map<UINT,CSessionContext*> hmSocketContext;
	hmSocketContext m_hmSessionContextList;

	typedef queue<IO_CONTEXT2*>	queueDirtyList4IOContext;
	queueDirtyList4IOContext m_queueDirtyList4IOContext;

	static CSessionManager2* m_pInstance;

	CSessionManager2(const CSessionManager2&);					// 복사본 생성 방지
	CSessionManager2& operator=(const CSessionManager2&);		// 대입에 의한 생성 방지

public:
	static CSessionManager2* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CSessionManager2;
		}
		return m_pInstance;
	}
};

#define GetSessionMgr2()	(CSessionManager2::GetInstance())
