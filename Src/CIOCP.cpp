// CIOCP.cpp: implementation of the CIOCP class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "CIOCP.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CIOCP g_IOCP;

CIOCP::CIOCP() : m_hIOCP(NULL)
{
}

CIOCP::~CIOCP()
{
	SAFE_CLOSEHANDLE(m_hIOCP);
}

bool CIOCP::Create(int nConcurrentThreads)
{
	m_hIOCP = ::CreateIoCompletionPort(INVALID_HANDLE_VALUE,NULL,0,nConcurrentThreads);
	if(m_hIOCP == NULL)
	{
		return false;
	}

	return true;
}

HANDLE CIOCP::GetHandle() const
{
	return m_hIOCP;
}

BOOL CIOCP::PostStatus(const DWORD& dwTransferredBytes,const DWORD& dwCompletionKey,const LPOVERLAPPED lpOverlapped)
{
	return	::PostQueuedCompletionStatus(m_hIOCP,dwTransferredBytes,dwCompletionKey,lpOverlapped);
}

BOOL CIOCP::GetStatus(DWORD& dwTransferredBytes,DWORD& dwCompletionKey,LPOVERLAPPED& lpOverLapped,DWORD& dwMilliSec)
{
	return ::GetQueuedCompletionStatus(m_hIOCP,&dwTransferredBytes,&dwCompletionKey,&lpOverLapped,dwMilliSec);
}

bool CIOCP::Associate(const HANDLE& hDevice, const DWORD& dwComletionKey)
{
	if(NULL == ::CreateIoCompletionPort(hDevice,m_hIOCP,dwComletionKey,0))
	{
		SC_ERROR("CreateIoCompletionPort\n");
		return false;
	}
	return true;
}