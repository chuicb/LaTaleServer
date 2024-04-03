#include "StdAfx.h"

#include "GuardLock.h"
#include "SendPacketQueue.h"

#include "CSessionManager.h"

CSendPacketQueue::CSendPacketQueue(void)
{
}

CSendPacketQueue::~CSendPacketQueue(void)
{
	CGuardLock guard(&m_LockObject);

	if(m_list.empty())
		return;

	IO_CONTEXT* pIOContext = NULL;

	listSendPacketQueue::iterator pos = m_list.begin();
	while(pos == m_list.end())
	{
		pIOContext = *pos;
		if(pIOContext)
			GetSessionMgr()->DeleteIOContext(pIOContext);
		++pos;
	}

	m_list.clear();
}

// Step 1 : 전송할 데이터를 IO_CONTEXT::Buffer에 Add한다.
// return : -1(add fail), 0(add success), 1(send the first IO_CONTEXT immediatly)
int CSendPacketQueue::AddToBuffer(TCHAR* pszData,DWORD dwLen)
{
	if(!pszData || dwLen <= 0)
	{
		return -1;
	}

	CGuardLock guard(&m_LockObject);
	
	// m_list 상의 마지막 IO_CONTEXT를 얻음.
	IO_CONTEXT* pIOContext = NULL;
	if(m_list.empty())
	{
		pIOContext = GetSessionMgr()->NewIOContext(INVALID_SOCKET,IO_SENDQUEUEING,0);
		m_list.push_back(pIOContext);
	}
	else
	{
		listSendPacketQueue::reverse_iterator rpos = m_list.rbegin();
		if(rpos == m_list.rend())
		{
			SC_ERROR("CSendPacketQueue::AddToBuffer() failed : 1\n");
			return -1;
		}
		pIOContext = *rpos;

		// maybe IO_WRITE : 현재 전송중인 IO_CONTEXT이면 새로운 IO_CONTEXT 할당.
		if(pIOContext->ioOperation != IO_SENDQUEUEING)
		{
			pIOContext = GetSessionMgr()->NewIOContext(INVALID_SOCKET,IO_SENDQUEUEING,0);
			m_list.push_back(pIOContext);
		}
	}

	int nCount = 0;

	// 마지막 IO_CONTEXT에 송신할 데이터 복사
	while(pIOContext != NULL)
	{
		int nVacantLen = MAX_PACKET_SIZE - pIOContext->nTotalBytes;
		TCHAR* pszOffset = pIOContext->Buffer + pIOContext->nTotalBytes;
		if(nVacantLen >= dwLen)
		{
			memcpy(pszOffset,pszData,dwLen);
			pIOContext->nTotalBytes += dwLen;
			return 0;
		}
		else
		{
			pIOContext->ioOperation = IO_WRITE;		//송신 대기가 됨. IO_SENDQUEUEING(현재 데이터 큐잉중이므로 전송 불가 의미)

			// new IO_CONTEXT
			pIOContext = GetSessionMgr()->NewIOContext(INVALID_SOCKET,IO_SENDQUEUEING,0);
			m_list.push_back(pIOContext);
		}

		// 2번 이상 실행되는 경우는 오류!!!
		if(++nCount > 1 )
		{
			SC_ERROR("CSendPacketQueue::AddToBuffer() failed : 2\n");
			return -1;
		}
	}

	// 마지막 IO_CONTEXT 얻기 실패
	SC_ERROR("CSendPacketQueue::AddToBuffer() failed : 3\n");

	return -1;
}

IO_CONTEXT* CSendPacketQueue::PopHead()
{
	CGuardLock guard(&m_LockObject);

	IO_CONTEXT* pIOContext = NULL;
	if(!m_list.empty())
	{
		pIOContext = m_list.front();
		m_list.pop_front();
	}

	return pIOContext;
}
