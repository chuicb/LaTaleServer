// LataleGameServerMGMTThread.h

#error "NOT SUPPORT!!!"

#pragma once
#include "thread.h"
#include "NamedPipe.h"

class CLataleGameServerMGMTThread :
	public CThread
{
public:
	CLataleGameServerMGMTThread(void);
	virtual ~CLataleGameServerMGMTThread(void);

	bool OnStartup();
	bool OnCleanup();

	DWORD WINAPI ThreadProc(LPVOID lpData);

	DWORD ReadMsg(PNMP_MSG pMsg);
	DWORD WriteMsg(PNMP_MSG pMsg,bool bAutoDelete = false);

protected:
	CNamedPipe m_NamedPipe;
};

extern DWORD WINAPI ServerMGMTThreadProc_(LPVOID lpData);
