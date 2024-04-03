#include "StdAfx.h"
#include "SessionContext.h"

#include "SessionManager2.h"

CSessionContext::CSessionContext(void) : 
	m_Socket(INVALID_SOCKET),
	m_uiInstanceID(0),
	m_uiSessionID(0),
	m_pData(NULL),
	m_iProcessStep(0)
	,m_dwLatestRecvTime(0)
	,m_usInvalidPacketRecvCount(0)
	,m_iPeerType(PEERTYPE_USER)
	,m_iKeyValue(0)
	,m_uiUserID(0)
	,m_nSentBytes(0)
	,m_nTotalBytes(0)
#ifdef _USING_SENDQUEUE_3
	,m_pCurrentIOContext(NULL)
	,m_iCurrentPos_Write(0)
#endif
{
	ClearIOContext();
}

CSessionContext::~CSessionContext(void)
{
	SAFE_DELETE(m_pData);
}

void CSessionContext::ClearIOContext()
{
	::ZeroMemory(&m_ioContextForRecv,sizeof(IO_CONTEXT2));

	///add by chenhao
	::ZeroMemory(&m_ioContextForSend,sizeof(IO_CONTEXT2));
	memset(m_szSendBuffer, 0, MAX_SEND_BUFFER);
}

bool CSessionContext::Init(SOCKET socket,UINT uiSessionID	/*= 0*/,UINT uiInstanceID /*= 0*/)
{
	ClearIOContext();

	m_pData = NULL;
	m_dwTotalSentAmount = 0;
	m_dwTotalReceivedAmount = 0;
	m_dwTotalSentCount = 0;
	m_dwTotalReceivedCount = 0;

	m_dwLatestRecvTime = 0;
	m_usInvalidPacketRecvCount = 0;

	m_uiUserID = 0;
	m_uiInstanceID = uiInstanceID;
	m_uiSessionID = uiSessionID;
	m_Socket = socket;

	m_ioContextForRecv.wsaBuffer.buf = (char*)m_ioContextForRecv.buffer;
	m_ioContextForRecv.wsaBuffer.len = sizeof(m_ioContextForRecv.buffer);

	m_ioContextForRecv.ioOperation = IO_READ;

	SetPeerType(PEERTYPE_USER);

	ResetRef(1);

	ResetPrcessStep();

	// peer information
	m_iCafeID = 0;
	m_tmConnectTime = 0;
	ZeroMemory(m_szID,sizeof(m_szID));
	ZeroMemory(m_szIP,sizeof(m_szIP));

#ifdef _USING_SENDQUEUE_2 
	SendQueue_Clear();
	SendQueue_SetSendable(TRUE);
#endif

	m_iKeyValue = 0;

	::InterlockedExchange(&m_lDisconnectFlag,0);

#ifdef _USING_SENDQUEUE_3
	if(m_pCurrentIOContext)
	{
		GetSessionMgr2()->DeleteIOContext(m_pCurrentIOContext);
		m_pCurrentIOContext = NULL;
		m_iCurrentPos_Write = 0;
	}
#endif


	m_nSentBytes = 0;
	m_nTotalBytes = 0;

	return true;
}

#ifdef _USING_SENDQUEUE_2 

#include "GuardLock.h"

void CSessionContext::SendQueue_Clear()
{
	CGuardLock guard(&m_SendQueue_LockObject);

	///add by chenhao
	m_nSentBytes = 0;
	m_nTotalBytes = 0;
	memset(m_szSendBuffer, 0, MAX_SEND_BUFFER);

	IO_CONTEXT2* pIOContext = NULL;
	while(!m_SendQueue_List.empty())
	{
		pIOContext = m_SendQueue_List.front();
		m_SendQueue_List.pop_front();
		if(pIOContext)
		{
			GetSessionMgr2()->DeleteIOContext(pIOContext);
		}
	}
#ifdef _USING_SENDQUEUE_3
	if(m_pCurrentIOContext)
	{
		GetSessionMgr2()->DeleteIOContext(m_pCurrentIOContext);
		m_pCurrentIOContext = NULL;
		m_iCurrentPos_Write = 0;
	}
#endif
}


void CSessionContext::Send(const TCHAR* pBuffer, const DWORD& dwLen, bool bSendNow)
{
	m_SendQueue_LockObject.Lock();

	bool bSend = false;
	bool bOverflow = false;

	if (dwLen + m_nTotalBytes > MAX_SEND_BUFFER)
	{
		bOverflow = true;
	}
	else
	{
		memcpy(m_szSendBuffer+m_nTotalBytes, pBuffer, dwLen);
		m_nTotalBytes += dwLen;
	}

	if (0 == m_nTotalBytes)
	{
		m_SendQueue_LockObject.Unlock();
		return;
	}

	if(0 == m_nSentBytes)
	{
		if (m_nTotalBytes > SEND_NOW_PKG_LEN || bSendNow)
		{
			m_nSentBytes = m_nTotalBytes;

			m_ioContextForSend.wsaBuffer.buf = m_szSendBuffer;
			m_ioContextForSend.wsaBuffer.len = m_nSentBytes;

			bSend = true;
		}
	}

	m_SendQueue_LockObject.Unlock();

	if(bOverflow)
	{
		GetSessionMgr2()->CloseSession(this);
		return;
	}


	if(bSend)
	{
		if(!PostSend())
			GetSessionMgr2()->CloseSession(this);
	}
}

bool CSessionContext::PostSend()
{
	ZeroMemory(&m_ioContextForSend.overlapped, sizeof(m_ioContextForSend.overlapped));

	DWORD dwNumberOfBytesSent = 0;
	m_ioContextForSend.ioOperation = IO_WRITE_2;
	if (0 != WSASend(m_Socket, &m_ioContextForSend.wsaBuffer, 1, &dwNumberOfBytesSent, 0, &m_ioContextForSend.overlapped, NULL) )
	{
		if(WSAGetLastError() != WSA_IO_PENDING)
		{
			return false;
		}
	}
	return true;
}

void CSessionContext::OnSend(UINT32 dwBytes)
{
	bool bSend = false;

	m_SendQueue_LockObject.Lock();

	if(dwBytes >= (UINT32)m_nTotalBytes)
	{
		m_nTotalBytes = m_nSentBytes = 0;
	}
	else
	{
		m_nSentBytes = 0;
		m_nTotalBytes -= dwBytes;
		memmove(m_szSendBuffer, m_szSendBuffer+dwBytes, m_nTotalBytes);

		if (m_nTotalBytes > SEND_NOW_PKG_LEN)
		{
			m_ioContextForSend.wsaBuffer.buf = m_szSendBuffer;
			m_ioContextForSend.wsaBuffer.len = m_nTotalBytes;
			m_nSentBytes = m_nTotalBytes;
			bSend = true;
		}
	}

	m_SendQueue_LockObject.Unlock();

	if(bSend)
	{
		if(!PostSend())
			GetSessionMgr2()->CloseSession(this);
	}
}

IO_CONTEXT2* CSessionContext::SendQueue_GetNext()
{
	CGuardLock guard(&m_SendQueue_LockObject);
	IO_CONTEXT2* pIOContext = NULL;
	if(!m_SendQueue_List.empty())
	{
		pIOContext = m_SendQueue_List.front();
		m_SendQueue_List.pop_front();
	}
//#ifdef _USING_SENDQUEUE_3
//	else
//	{
//		if(m_pCurrentIOContext)
//		{
//			pIOContext = m_pCurrentIOContext;
//			m_pCurrentIOContext = NULL;
//			m_iCurrentPos_Write = 0;
//		}
//	}
//#endif

	return pIOContext;
}

bool CSessionContext::SendQueue_AddTail(IO_CONTEXT2* pIOContext)
{
	//if(pIOContext == NULL)
	//{
	//	SC_ASSERT(pIOContext == NULL);
	//	return false;
	//}

	//CGuardLock guard(&m_SendQueue_LockObject);
	//m_SendQueue_List.push_back(pIOContext);

	Send((const TCHAR *)pIOContext->buffer, pIOContext->nTotalBytes);

	GetSessionMgr2()->DeleteIOContext(pIOContext);	

	return true;
}

int	CSessionContext::SendQueue_GetCount()
{
	CGuardLock guard(&m_SendQueue_LockObject);
	int nCount = m_SendQueue_List.size();
	return nCount;
}

void CSessionContext::SendQueue_SetSendable(int iSendable)
{
	CGuardLock guard(&m_SendQueue_LockObject);
	m_SendQueue_iSendable = iSendable;
}

int	CSessionContext::SendQueue_IsSendable()
{
	CGuardLock guard(&m_SendQueue_LockObject);
	int iSendable = m_SendQueue_iSendable;
	return iSendable;
}

void CSessionContext::DumpSendQueue()
{
	CGuardLock guard(&m_SendQueue_LockObject);

	IO_CONTEXT2* pIOContext = NULL;
	BYTE* pBuffer = NULL;
	unsigned int uiPacketID = 0;
	unsigned short usLen = 0;

	typedef stdext::hash_map<DWORD,DWORD> hmPacketStat;
	hmPacketStat m_hmPacketStat;
	hmPacketStat::iterator pos2;

	SENDQUEUE_LIST::iterator pos = m_SendQueue_List.begin();
	while(pos != m_SendQueue_List.end())
	{
		pIOContext = (*pos);
		pBuffer = pIOContext->buffer;

		// packet dump
		//{
			memcpy(&usLen,&pBuffer,2);
			memcpy(&uiPacketID,&pBuffer[4],4);
			//ErrorLog("dwLen=[%u] PacketID=[%u]\n", usLen,uiPacketID);
		//}

		pos2 = m_hmPacketStat.find(uiPacketID);
		if(pos2 == m_hmPacketStat.end())
		{
			m_hmPacketStat.insert(hmPacketStat::value_type(uiPacketID,1));
		}
		else
		{
			(*pos2).second++;
		}
	}

	{
		pos2 = m_hmPacketStat.begin();

		ErrorLog("SessID=[%u]------------------\n",GetSessionID());
		while(pos2 != m_hmPacketStat.end()) 
		{
			ErrorLog("[%u]=[%u] \n",(*pos2).first,(*pos2).second);

			++pos2;
		}
	}
}

#endif


#ifdef _USING_SENDQUEUE_3
//
//bool CSessionContext::CheckVacant(DWORD dwLen)
//{
//	//CGuardLock guard(&m_SendQueue_LockObject);
//
//	if(m_pCurrentIOContext && m_pCurrentIOContext->nTotalBytes + dwLen > MAX_PACKET_SIZE)
//	{
//		return false;
//	}
//
//	return true;
//}
//
//IO_CONTEXT2* CSessionContext::PopCurrentIOContext()
//{
//	//CGuardLock guard(&m_SendQueue_LockObject);
//
//	IO_CONTEXT2* pIOContext = m_pCurrentIOContext;
//	m_pCurrentIOContext = NULL;
//	m_iCurrentPos_Write = 0;
//
//	return pIOContext;
//}
//
//bool CSessionContext::Write(BYTE* pBuffer,DWORD dwLen)
//{
//	//CGuardLock guard(&m_SendQueue_LockObject);
//
//	if(m_pCurrentIOContext)
//	{
//		if(m_pCurrentIOContext->nTotalBytes + dwLen <= MAX_PACKET_SIZE)
//		{
//			 memcpy(m_pCurrentIOContext->buffer + m_iCurrentPos_Write,pBuffer,dwLen);
//			 m_iCurrentPos_Write += dwLen;
//		}
//		else
//			return false;
//	}
//
//	return true;o
//}
//
//void CSessionContext::SetCurrentIOContext(IO_CONTEXT2* pIOContext)
//{
//	//CGuardLock guard(&m_SendQueue_LockObject);
//
//	IO_CONTEXT2* pIOContext = m_pCurrentIOContext;
//	m_pCurrentIOContext = NULL;
//	m_iCurrentPos_Write = 0;
//
//	return pIOContext;
//}
//

// CurrentIOContext를 바로 전송 처리함
void CSessionContext::SendQueue3_Flush()
{
	CGuardLock guard(&m_SendQueue_LockObject);

	if(m_pCurrentIOContext)
	{
		if(!SendQueue_AddTail(m_pCurrentIOContext))
		{
			SC_ASSERT("SendQueue_AddTail() failed.");
			SC_ERROR("SendQueue_AddTail() failed.\n");
			GetSessionMgr2()->DeleteIOContext(m_pCurrentIOContext);
		}

		m_pCurrentIOContext = NULL;
		m_iCurrentPos_Write = 0;
	}
}

bool CSessionContext::SendQueue3_WriteToNextPos(BYTE* pBuffer,DWORD dwLen)
{
	CGuardLock guard(&m_SendQueue_LockObject);

	// 여유 공간 부족시, 기존 IOConext 전송 요청
	if(m_pCurrentIOContext && !(m_pCurrentIOContext->nTotalBytes + dwLen > MAX_PACKET_SIZE))
	{
		//m_pCurrentIOContext->nSentBytes = 0;

		if(!SendQueue_AddTail(m_pCurrentIOContext))
		{
			SC_ASSERT("SendQueue_AddTail() failed.");
			SC_ERROR("SendQueue_AddTail() failed.\n");
			GetSessionMgr2()->DeleteIOContext(m_pCurrentIOContext);
			return false;
		}
		m_pCurrentIOContext = NULL;
		m_iCurrentPos_Write = 0;
	}

	// 새로운 IOContext 할당
	if(!m_pCurrentIOContext)
	{
		m_pCurrentIOContext = GetSessionMgr2()->NewIOContext(IO_WRITE);
		if(!m_pCurrentIOContext) 
		{
			SC_ASSERT("NewIOContext() failed");
			SC_ERROR("NewIOContext() failed.\n");
			return false;
		}
		m_iCurrentPos_Write = 0;
	}

	// 여유공간에 추가

	memcpy(m_pCurrentIOContext->buffer + m_iCurrentPos_Write,pBuffer,dwLen);
	m_iCurrentPos_Write += dwLen;

	return true;
}




#endif