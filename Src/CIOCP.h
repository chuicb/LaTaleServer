// CIOCP.h: interface for the CIOCP class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "basetypes.h"

class CIOCP  
{
public:
	
	bool Create(int nConcurrentThreads = 0);
	bool Associate(const HANDLE& hDevice,const DWORD& dwCompletionKey);
	BOOL PostStatus(const DWORD& dwTransferredBytes,const DWORD& dwCompletionKey,const LPOVERLAPPED lpOverlapped);
	BOOL GetStatus(DWORD& dwTransferredBytes,DWORD& dwCompletionKey,LPOVERLAPPED& lpOverLapped,DWORD& dwMilliSec);

	HANDLE GetHandle() const;

	CIOCP();
	virtual ~CIOCP();

private:
	HANDLE m_hIOCP;
};

extern CIOCP g_IOCP;

#define GetIOCPMgr() g_IOCP