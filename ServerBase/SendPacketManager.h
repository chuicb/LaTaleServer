// SendPacketManager.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CSendPacketManager
// Comment     : Send Packet Manager
//
// Creation    : hoshim 2005-12-28 오후 13:59:00
//***************************************************************************

#pragma once

#include <queue>
using namespace std;

#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	// .NET2003 전용 해시맵 사용때문에.. 
#endif
#include <hash_map>
using namespace stdext;

#include "LockObject.h"
#include "GuardLock.h"

#ifndef MAX_PACKETS
	#define MAX_PACKETS				1024
#endif

#ifndef BETWEEN
	#define BETWEEN(X,Y,Z)			Y = max(X,Y); Y = min(Y,Z)
#endif

class CSendPacketManager
{
public:
	CSendPacketManager(void);
	virtual ~CSendPacketManager(void);

	bool Init(int nTotalSessions = MAX_CLIENT_SESSION,CLockObject* pLockObject = NULL);
	LPIO_CONTEXT Find(SOCKET sock);
	LPIO_CONTEXT FindByData(LPVOID lpData);

	bool Send(SOCKET sock,LPIO_CONTEXT lpIOContext);
	void SendPacketFromQueue();

	void Delete(SOCKET sock,LPIO_CONTEXT pIOContext);

	bool SendPacket(SOCKET sock,LPIO_CONTEXT lpIOContext);
	bool IsInvalid(SOCKET sock) {return (sock == INVALID_SOCKET || sock == 0)? true:false;}

private:

	int m_nBufferLen;
	CLockObject* m_pLockObject;

	UINT32 m_uiSendCount[MAX_PACKETS];

	typedef queue<LPIO_CONTEXT>	queueDirtyList;
	queueDirtyList m_queueDirtyList;

	typedef hash_map<SOCKET,LPIO_CONTEXT> hmIOContext;
	hmIOContext m_hmIOContextList;

	static CSendPacketManager* m_pInstance;

	CSendPacketManager(const CSendPacketManager&);					// 복사본 생성 방지
	CSendPacketManager& operator=(const CSendPacketManager&);		// 대입에 의한 생성 방지

public:
	static CSendPacketManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CSendPacketManager;
		}
		return m_pInstance;
	}
};

#define GetSendPacketManager()	(CSendPacketManager::GetInstance())
