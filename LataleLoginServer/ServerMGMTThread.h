// ServerMGMTThread.h

#pragma once

#include "thread.h"
#include "NamedPipe.h"

class CServerMGMTThread :
	public CThread
{
public:
	CServerMGMTThread(void);
	virtual ~CServerMGMTThread(void);

	bool OnStartup();
	bool OnCleanup();

	DWORD WINAPI ThreadProc(LPVOID lpData);

	DWORD ReadMsg(PNMP_MSG pMsg);
	DWORD WriteMsg(PNMP_MSG pMsg,bool bAutoDelete = false);

protected:
	CNamedPipe m_NamedPipe;
};

extern DWORD WINAPI ServerMGMTThreadProc_(LPVOID lpData);
