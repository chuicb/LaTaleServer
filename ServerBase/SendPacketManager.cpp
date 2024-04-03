// CSendPacketManager.cpp

#include "stdafx.h"
#include "SendPacketManager.h"

CSendPacketManager* CSendPacketManager::m_pInstance = NULL;

CSendPacketManager::CSendPacketManager() :
	m_pLockObject(NULL)
	,m_nBufferLen(0)
{
}

CSendPacketManager::~CSendPacketManager()
{

	LPIO_CONTEXT pIOContext = NULL;
	hmIOContext::iterator pos = m_hmIOContextList.begin();
	while(pos != m_hmIOContextList.end())
	{
		pIOContext = (*pos).second;
		SAFE_DELETE(pIOContext);
		++pos;
	}
	m_hmIOContextList.clear();

	if(!m_queueDirtyList.empty())
	{
		pIOContext = m_queueDirtyList.front();
		while(!m_queueDirtyList.empty())
		{
			SAFE_DELETE(pIOContext);
			m_queueDirtyList.pop();
			pIOContext = m_queueDirtyList.front();
		}
	}
}

bool CSendPacketManager::Init(int nTotalSessions/* = MAX_CLIENT_SESSION*/,CLockObject* pLockObject/* = NULL*/)
{
	m_pLockObject = pLockObject;
	//{
		CGuardLock guard(m_pLockObject);

		LPIO_CONTEXT pIOContext = NULL;
		for(int i=0;i<nTotalSessions;++i)
		{
			pIOContext = new IO_CONTEXT;
			m_queueDirtyList.push(pIOContext);
		}
		assert(nTotalSessions == (int)m_queueDirtyList.size());
	//}

	m_nBufferLen = MAX_PACKET_SIZE;

	memset(&m_uiSendCount,0,sizeof(m_uiSendCount));

	return true;
}

LPIO_CONTEXT CSendPacketManager::Find(SOCKET sock)
{
	CGuardLock guard(m_pLockObject);

	LPIO_CONTEXT pIOContext = NULL;
	hmIOContext::iterator pos = m_hmIOContextList.find(sock);
	if(pos != m_hmIOContextList.end())
	{
		pIOContext = (*pos).second;
	}
	return pIOContext;
}

LPIO_CONTEXT CSendPacketManager::FindByData(LPVOID lpData)
{
	if(!lpData) return NULL;

	//CGuardLock guard(m_pLockObject);

	//LPIO_CONTEXT pIOContext = NULL;
	//m_hmIOContextList::iterator pos = m_hmIOContextList.begin();
	//while(pos != m_hmIOContextList.end())
	//{
	//	pIOContext = (*pos).second;
	//	if(pIOContext)
	//	{
	//		return pIOContext;
	//	}
	//	++pos;
	//}
	return NULL;
}

bool CSendPacketManager::Send(SOCKET sock,LPIO_CONTEXT lpIOContext)
{
	CGuardLock guard(m_pLockObject);

	LPIO_CONTEXT pIOContext = NULL;

	if(m_queueDirtyList.size() > 0)
	{
		pIOContext = m_queueDirtyList.front();
		m_queueDirtyList.pop();
		if(!pIOContext)
		{
			assert(false && "CSendPacketManager::front() : pIOContext == NULL");
			return false;
		}
	}
	else
	{
		pIOContext = new IO_CONTEXT;
		if(!pIOContext)
		{
			assert(false && "CSendPacketManager::Send() : pIOContext == NULL");
			return false;
		}
	}

	if(pIOContext) 
	{
		//memset(pIOContext,0,sizeof(IO_CONTEXT));
		pIOContext->overlapped.Internal = 0;
		pIOContext->overlapped.InternalHigh = 0;
		pIOContext->overlapped.Offset = 0;
		pIOContext->overlapped.OffsetHigh = 0;
		pIOContext->overlapped.hEvent = NULL;
		pIOContext->nTotalBytes = 0;
		pIOContext->nSentBytes = 0;
		pIOContext->lpData = NULL;
		pIOContext->iIndexLockList = 0;

		pIOContext->wsaBuffer.buf = pIOContext->Buffer;
		pIOContext->wsaBuffer.len = sizeof(pIOContext->Buffer);
		pIOContext->clientSock = sock;
		pIOContext->ioOperation = IO_WRITE;

		m_hmIOContextList.insert(hmIOContext::value_type(sock,lpIOContext));
	}
	else return false;

	return true;
}

void CSendPacketManager::Delete(SOCKET sock,LPIO_CONTEXT pIOContext)
{
	CGuardLock guard(m_pLockObject);
	m_hmIOContextList.erase(sock);
	m_queueDirtyList.push(pIOContext);
}

// Queue에 전송 대기중인 패킷 전송
void CSendPacketManager::SendPacketFromQueue()
{
	if(m_hmIOContextList.size() == 0) return;

	CGuardLock guard(m_pLockObject);

	SOCKET sock = INVALID_SOCKET;
	LPIO_CONTEXT pIOContext = NULL;
	hmIOContext::iterator pos = m_hmIOContextList.begin();
	while(pos != m_hmIOContextList.end())
	{
		sock = (*pos).first;
		pIOContext = (*pos).second;

		if(sock == INVALID_SOCKET)
		{
			pos = m_hmIOContextList.erase(pos);
			if(pIOContext)
				m_queueDirtyList.push(pIOContext);
			continue;
		}

		if(pIOContext)
		{
			if(!SendPacket(sock,pIOContext))
			{
				pos = m_hmIOContextList.erase(pos);
				m_queueDirtyList.push(pIOContext);
				continue;
			}
		}

		++pos;
	}
}

bool CSendPacketManager::SendPacket(SOCKET sock,LPIO_CONTEXT lpIOContext)
{
	if(IsInvalid(sock) || !lpIOContext) 
		return false;

	UINT32 uiStartOffset = BETWEEN(0,lpIOContext->nSentBytes,m_nBufferLen);
	DWORD dwLenForSend = min(0,lpIOContext->nTotalBytes-uiStartOffset);

	lpIOContext->wsaBuffer.buf = lpIOContext->Buffer + uiStartOffset;
	lpIOContext->wsaBuffer.len = dwLenForSend;

//	송신 패킷 횟수 파악
//
//	m_uiSendCount[packetHeader.GetPacketID()]++;
//
//#if 1
//	CPacketHeader packetHeader;
//	if(packetHeader.ParsePacketHeader((BYTE*)pBuffer,dwLen))
//	{
//		GetServerStatisticsManager()->Global_UpdatePacketStatistics(packetHeader.GetPacketID(),1);		// 1(RecvCount의미가 됨)
//	}
//#endif

	DWORD dwFlags = 0;

	int nRet = ::WSASend(sock,&lpIOContext->wsaBuffer,1,&dwLenForSend,dwFlags,&lpIOContext->overlapped,NULL);
	if(SOCKET_ERROR == nRet)
	{
		DWORD dwError = ::WSAGetLastError();
		if(dwError != WSA_IO_PENDING)
		{
			SC_WSAERROR_LOG(dwError,WSASend);
			::closesocket(sock);
			return false;
		}
	}
	return true;
}