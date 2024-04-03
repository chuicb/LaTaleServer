// CIOCPThread2.cpp

#include "stdafx.h"
#include "Thread.h"
#include "IOCPThread2.h"
#include "Util.h"
#include "SessionManager2.h"

#include "PacketID.h"
#include "CPacketComposer.h"
#include "PacketComposer2.h"

#include "myAutoPtr.h"
#include "CIOCP.h"

// 서버 통계
//{
	#define _USING_SERVER_STAT	1
	#include "ServerStatisticsManager.h"
//}

#include "LataleCipherDefines.h"

#ifdef USING_LATALE_CIPHER
	#include "../LataleCipher/LataleCipher.h"
#endif

#include "PacketMsg.h"
#include "PacketMsgQueue.h"

int g_iSendPacketQueue_Len = 500;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CIOCPThread2::CIOCPThread2() : m_hIOCP(NULL)
{

}

CIOCPThread2::~CIOCPThread2()
{

}

void CIOCPThread2::Stop()
{
	CThread::Stop();
}

void CIOCPThread2::SetIOCPHandle(const HANDLE hIOCP)
{
	if(!hIOCP) return;
	m_hIOCP = hIOCP;
}

DWORD WINAPI IOCPThread2Proc_(LPVOID lpData)
{
	CIOCPThread2* pThis = (CIOCPThread2*)lpData;
	return pThis->ThreadProc(lpData);
}


void CIOCPThread2::DumpConnectionInfo()
{
	TCHAR szDateTime[100];
	TCHAR* pszFormat = "%04d/%02d/%02d %02d:%02d:%02d";
	GetCurDateTimeStr((char*)szDateTime,(char*)pszFormat);

#if 0
	_tprintf(TEXT("Tick=[%s] TotalSessionCount=[%d]\n"),szDateTime,GetSessionMgr2()->GetTotalConnection());
	_flushall();
#else
	DebugPrint(TEXT("Tick=[%s] TotalSessionCount=[%d]\n"),szDateTime,GetSessionMgr2()->GetTotalConnection());
#endif
}


void CIOCPThread2::DumpPacket(const TCHAR* pBuffer,DWORD dwSize)
{
	if(!pBuffer) return;

	unsigned char* pData = (unsigned char*)pBuffer;

	int nLineFeed = 10;
	for(register int i=0;i<(int)dwSize;++i)
	{
		DebugPrint("%02X ",pData[i]);
		if(((i+1) % nLineFeed) == 0)
			DebugPrint("\n");
	}
	DebugPrint("\n");
}

#pragma warning (disable : 4127)

DWORD WINAPI CIOCPThread2::ThreadProc(LPVOID /*lpData*/)
{
	//int nRet;
	BOOL bSuccess = FALSE;
	DWORD dwIoSize = 0;//, dwSentBytes = 0;
	DWORD dwFlags = 0;

	//WSABUF wsaSentBuf;
	LPOVERLAPPED lpOverlapped = NULL;
	CSessionContext* pSessionContext = NULL;
	IO_CONTEXT2* pIOContext = NULL;

	UINT uiSessionID = 0;
	SOCKET socket = 0;
	DWORD dwError = 0;

	if(OnStartup())
	{
		while(true)
		{
			dwIoSize = 0;
			uiSessionID = 0;

			// bSuccess == true &&
			//		dwIoSize == 0 && uiSessionID == 0 && lpOverlapped == NULL : Thread Termination(Server Stop)
			//		m_hStopEvent is set : Thread Termination
			//		
			//		dwIoSize == 0		: The socket handle is closed.
			//
			bSuccess = ::GetQueuedCompletionStatus(m_hIOCP,&dwIoSize,(LPDWORD)&uiSessionID,&lpOverlapped,INFINITE);

			//	...
			//	OUT PULONG_PTR lpCompletionKey,	: 어떤 SocketContext가 작업 완료되었는지 알림용. socket 내포.
			//	OUT LPOVERLAPPED *lpOverlapped, : 해당 SocketContext에서 어떤 작업(WRITE/READ)이 완료되었는지 확인용. ioType 내포.
			//	...


			// Thread 종료 체크
			if(bSuccess && (dwIoSize==0 && uiSessionID==0 && lpOverlapped==NULL)			// GetIOCPMgr().PostStatus(0,0,NULL) is sent.
				|| (WAIT_OBJECT_0 == WaitForSingleObject(m_hStopEvent,0)) )
			{
				// ^C handler used PostQueuedCompletionStatus to post an I/O packet with
				// a NULL CompletionKey (or if we get one for any reason).  It is time to exit.
				ErrorLog("CIOCPThread2(%ld) is stopped.\n", GetThreadHandle());
				break;
			}

			// bSuccess == FALSE : 요청된 IO 작업이 실패
			if(!bSuccess)
			{
				dwError = ::WSAGetLastError();
				if(ERROR_NETNAME_DELETED != dwError && ERROR_OPERATION_ABORTED != dwError)	// Client Disconnected(ERROR_NETNAME_DELETED(64)), ERROR_OPERATION_ABORTED(ZombieCheck)
				{
					if(dwError == WAIT_TIMEOUT)
					{
						continue;
					}

					TCHAR szBuf[MAX_PATH];
					_stprintf(szBuf,"CIOCPThread2::GetQueuedCompletionStatus() is failed. ErrorCode=[%d]\n",dwError);
					SC_ERROR(szBuf);
				}
			}

			pIOContext = (IO_CONTEXT2*)lpOverlapped;
			if(!pIOContext) 
			{
				SC_ERROR("(IO_CONTEXT2*)lpOverlapped == NULL\n");
				continue;
			}

			// 세션 스트럭쳐 검색
			pSessionContext = GetSessionMgr2()->Find(uiSessionID);
			if(pSessionContext == NULL)
			{
//				ErrorLog("pSessionContext(%d,%d) == NULL\n",uiSessionID,pIOContext->ioOperation);
//				SC_ERROR("pSessionContext == NULL\n");
//#ifdef _DEBUG
//				DebugPrint("pSessionContext(%d,%d) == NULL\n",uiSessionID,pIOContext->ioOperation);
//#endif
				if(pIOContext->ioOperation == IO_WRITE)
				{
					GetSessionMgr2()->DeleteIOContext(pIOContext);		// 해당 IO_CONTEXT 삭제
				}

				continue;
			}
			else
				socket = pSessionContext->GetSocketHandle();

			// 클라이언트 세션 종료 체크
			//{
				if(dwIoSize==0)												// The client socket is closed & GetIOCPMgr().PostStatus(0,...);   // from CheckZombieConnection()
				{
					if(pIOContext->ioOperation == IO_WRITE)
					{
						GetSessionMgr2()->DeleteIOContext(pIOContext);		// 해당 IO_CONTEXT 삭제
					}
					else
					{
						volatile LONG  lFlag_Disconnect = 0;
						::InterlockedExchange(&lFlag_Disconnect,pSessionContext->m_lDisconnectFlag);

						if(lFlag_Disconnect == 0)
						{
							::InterlockedExchange(&pSessionContext->m_lDisconnectFlag,1);

							// IO_DISCONNECT	: by Kickout (server-side)
							// IO_READ			: by client's disconnect

							GetSessionMgr2()->CloseSession(pSessionContext);			
							OnDisconnect(pSessionContext);
							// 2008.02.14 dhpark DeleteSession() 이후에 처리되어서 서버를 죽일수있기에 이 위치로 이동함.
							::InterlockedExchange(&pSessionContext->m_lDisconnectFlag,0);
							GetSessionMgr2()->DeleteSession(uiSessionID);

	#ifdef _DEBUG
							DumpConnectionInfo();
	#endif		
	#ifdef _USING_SERVER_STAT
							GetServerStatisticsManager()->Global_DecreaseCurUserCounts();
	#endif

							// 2008.02.14 dhpark 중국 첸호씨가 찾은 버그.
							// m_lDisconnectFlag의 사용목적은 OnDisconnect(), DeleteSession()이 실행중에 다른 쓰레드에서 실행되지 않도록 하기위함이었음.
							// *** 미결 : OnDisconnect()가 오직 1번만 실행되기 위해서는 보완해야함.
							//::InterlockedExchange(&pSessionContext->m_lDisconnectFlag,0);
						}
					}
					continue;
				}
			//}

			switch(pIOContext->ioOperation)
			{
			case IO_ACCEPT:
				{
					bool bOK = OnAccept(pSessionContext);
					if(!bOK)
					{
						GetSessionMgr2()->CloseSession(pSessionContext);			
						GetSessionMgr2()->DeleteSession(uiSessionID);
						break;
					}
					pSessionContext->m_dwLatestRecvTime = GetTickCount();

					RecvNextNewPacket(pSessionContext,0);

#ifdef _DEBUG
					DumpConnectionInfo();
#endif
#ifdef _USING_SERVER_STAT
					GetServerStatisticsManager()->Global_IncreaseCurUserCounts();
#endif
				}
				break;
			case IO_READ:
				{
					pSessionContext->m_dwLatestRecvTime = GetTickCount();

					DispatchReceivedChunk(pSessionContext,dwIoSize);
					
					//for statistics
					//{
						//pSessionContext->m_dwTotalReceivedAmount += dwIoSize;
						//pSessionContext->m_dwTotalReceivedCount++;

#ifdef _USING_SERVER_STAT
						GetServerStatisticsManager()->Global_AddTotalRecvBytes(dwIoSize);
#endif
					//}

					if(pSessionContext->InvalidPacketRecvCount_Check())
					{
						GetSessionMgr2()->CloseSession(pSessionContext);
					}
				}
				break;
			case IO_WRITE:
			case IO_WRITE_2:
				{
					///add by chenhao

#ifdef _USING_SERVER_STAT
					pSessionContext->m_dwTotalSentAmount += dwIoSize;
					GetServerStatisticsManager()->Global_AddTotalSentBytes(dwIoSize);
#endif
					pIOContext->nSentBytes += dwIoSize;
					dwFlags = 0;

#ifdef _USING_SERVER_STAT
					pSessionContext->m_dwTotalSentCount++;
					GetServerStatisticsManager()->Global_IncreaseTotalSentCounts();
#endif
					OnSent(pSessionContext);

					if (pIOContext->ioOperation == IO_WRITE_2)
					{
						pSessionContext->OnSend(dwIoSize);
					}
					else
					{
						GetSessionMgr2()->DeleteIOContext(pIOContext);	
						pSessionContext->OnSend(0);
					}

#ifdef _USING_SENDQUEUE_2 
					//pSessionContext->SendQueue_SetSendable(TRUE);
					//SendQueue_SendNext(pSessionContext);

#endif
				}
				break;
			case IO_DISCONNECT:
				{
					//SC_TRACE("<<<<<<<<<<<<<<<<<<<<<<CIOCPThread2::IO_DISCONNECT\n");

					//OnDisconnect(pSessionContext);
					//GetSessionMgr2()->DeleteSession(uiSessionID);
					//DumpConnectionInfo();
#ifdef _USING_SERVER_STAT
					//GetServerStatisticsManager()->Global_DecreaseCurUserCounts();
#endif
				}
				break;
			default:
				//SC_TRACE("CIOCPThread2:: !(IO_READ,IO_WRITE)\n");
				break;
			}
		}
	}
	OnCleanup();

	return 0L;
}
#pragma warning (default: 4127)



void CIOCPThread2::DispatchReceivedChunk(CSessionContext* pSessionContext, const DWORD &dwIoSize)
{
	assert(pSessionContext != NULL);
	if(!pSessionContext || pSessionContext->GetSocketHandle() == INVALID_SOCKET) return;

	IO_CONTEXT2* pIOContext = &pSessionContext->m_ioContextForRecv;
	assert(pIOContext != NULL);
	if(!pIOContext) return;

	unsigned __int16 len = 0;
	unsigned __int16 magicNo = 0;
	DWORD dwRemainedBytes = pIOContext->nSentBytes + dwIoSize;
	TCHAR* pstr = (char*)pIOContext->buffer;

	if(dwRemainedBytes >= 8)
	{
		memcpy(&len,pstr,2);
		if(len > MAX_PACKET_SIZE)
		{
			ErrorLog("Invalid Packet Length : len=[%u] dwIoSize=[%u] UID=[%u]\n", len,dwIoSize,pSessionContext->GetUserID());
			GetSessionMgr2()->CloseSession(pSessionContext);
			return;
		}

		CPacketMsg packetMsg;
		USHORT usOriginLen = 0;
		CPacketMsg* pEntry = NULL;

		while(len >= 8 && dwRemainedBytes >= len)
		{
			pEntry = GetPacketMsgQueue()->Alloc();
			if(!pEntry)
			{
				SC_ERROR("pEntry == NULL\n");
			}
			else
			{
#ifdef USING_LATALE_CIPHER
				// Method 2 : 패킷 수신 서버의 설정으로 모든 패킷 가정
				if(g_bUseEncryption)
				{
					// 서버간 패킷(PlainText), 클라이언트 패킷(암호화 적용)
					if(pSessionContext->GetPeerType() > PEERTYPE_SERVER_BASE)	// Server to Server
					{
						pEntry->SetEncryptMode(false);
					}
					else		// Client(User or PM) to Server
					{
						pEntry->SetEncryptMode(true);
						memcpy(&magicNo,pstr+2,2);
						if(magicNo != Cipher_GetMode())
						{
							GetPacketMsgQueue()->Free(pEntry);

							ErrorLog(_T("Cipher_GetMode[%d] != magic_NO[%d]\n"),Cipher_GetMode(),magicNo);
							DebugPrint(_T("Cipher_GetMode[%d] != magic_NO[%d]\n"),Cipher_GetMode(),magicNo);

							goto error_mismatch_encryption_code;
						}
					}
				}
				else
				{
					// Method 1 : 각 패킷별로 판단 
					// 서버 전체 설정은 false(PlainText)이면, 각 패킷별로 판단 
					memcpy(&magicNo,pstr+2,2);
					pEntry->SetEncryptMode((magicNo == 0)?false:true);	// MAGIC# == 0(plain text)
				}
#endif
				usOriginLen = pEntry->Set(pSessionContext->GetSessionID(),(BYTE*)pstr,len,pSessionContext->GetKeyValue());
				if(usOriginLen == 0)
				{
#ifdef USING_LATALE_CIPHER
					assert(false && "Check this point!!!");

					DWORD dwError = Cipher_GetLastError();
					ErrorLog(_T("Cipher_Decrypt() failed. dwError=[%d]\n"),dwError);
					DebugPrint(_T("Cipher_Decrypt() failed. dwError=[%d]\n"),dwError);

					GetPacketMsgQueue()->Free(pEntry);

					goto error_mismatch_encryption_code;
#endif
				}
				else
				{
					if(pEntry->GetPacketID() > 0)
					{
						if(!GetPacketMsgQueue()->PushBack(pEntry))
						{
							SC_ERROR("GetPacketMsgQueue()->PushBack() failed.\n");
							GetPacketMsgQueue()->Free(pEntry);
						}
					}
					else
					{
						// case KEEP_ALIVE_PACKET
						GetPacketMsgQueue()->Free(pEntry);
					}
				}
			}

			// for Statistics
#ifdef _USING_SERVER_STAT
			GetServerStatisticsManager()->Global_AddTotalRecvBytes(len);
			GetServerStatisticsManager()->Global_IncreaseTotalRecvCounts();
#endif
			pstr += len;
			dwRemainedBytes -= len;
			if(dwRemainedBytes <= 0) 
				break;

			// for the next PacketChunk
			memcpy(&len,pstr,2);
		}
	}

	if(dwRemainedBytes > 0)
	{
		// 마지막 PacketChunk가 미완성 패킷임. 고로 이어받기 시도

		if(pstr != (char*)pIOContext->buffer)	
			memcpy(pIOContext->buffer,pstr,dwRemainedBytes);		// 버퍼 앞으로 복사
	}

	RecvNextNewPacket(pSessionContext,dwRemainedBytes);

	return;

error_mismatch_encryption_code:

	GLOBAL_STRING_ID	itemID = 90001;				// 암호화키가 일치하지 않습니다
	CPacketComposer packet(SYSTEM_SC_ERROR);
	packet << itemID;
	SendPacket_PlainText(pSessionContext,packet.GetBuffer(),packet.GetLength());

	RecvNextNewPacket(pSessionContext,0);
}

void CIOCPThread2::RecvNextNewPacket(CSessionContext* pSessionContext,DWORD dwRemainedBytes)
{
	assert(pSessionContext);
	if(!pSessionContext || pSessionContext->GetSocketHandle() == INVALID_SOCKET) return;

	WSABUF wsaBuffer;
	DWORD dwRecvBytes,dwFlags;
	IO_CONTEXT2* pIOContext = &(pSessionContext->m_ioContextForRecv);

	dwFlags = dwRecvBytes = 0;
	pIOContext->ioOperation = IO_READ;
	pIOContext->nSentBytes = dwRemainedBytes;
	wsaBuffer.buf = (char*)(pIOContext->buffer + dwRemainedBytes);
	wsaBuffer.len = sizeof(pIOContext->buffer) - dwRemainedBytes;

	int nRet = ::WSARecv(pSessionContext->m_Socket,&wsaBuffer,1,&dwRecvBytes,&dwFlags,&(pIOContext->overlapped),NULL);
	if(SOCKET_ERROR == nRet)
	{
		DWORD dwError = ::WSAGetLastError();
		if(dwError != WSA_IO_PENDING)
		{
			SC_WSAERROR_LOG(dwError,WSARecv);
			GetSessionMgr2()->CloseSession(pSessionContext);
		}
	}
}

void CIOCPThread2::SendPacket_PlainText(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)
{
	if(pSessionContext == NULL || !pBuffer || dwLen < 1) 
	{
		return;
	}

	SOCKET sock = pSessionContext->GetSocketHandle();
	if(sock == INVALID_SOCKET || sock == 0) 
	{
		SC_ASSERT("Invalid Socket Handle");
		SC_ERROR("Invalid Socket Handle.\n");
		return;
	}

	IO_CONTEXT2* pIOContext = GetSessionMgr2()->NewIOContext(IO_WRITE);
	if(!pIOContext) 
	{
		SC_ASSERT("NewIOContext() failed");
		SC_ERROR("NewIOContext() failed.\n");
		return;
	}

	UINT16 len = min((UINT16)dwLen,sizeof(pIOContext->buffer));
	memcpy(pIOContext->buffer,pBuffer,len);

	WSABUF wsaSentBuf;
	DWORD dwSentBytes = 0;
	DWORD dwFlags = 0;

	wsaSentBuf.buf = (char*)pIOContext->buffer;
	wsaSentBuf.len = len;
	pIOContext->nSentBytes = 0;
	pIOContext->nTotalBytes = len;

	int nRet = ::WSASend(sock,&wsaSentBuf,1,&dwSentBytes,dwFlags,&pIOContext->overlapped,NULL);
	if(SOCKET_ERROR == nRet)
	{
		DWORD dwError = ::WSAGetLastError();
		if(dwError != WSA_IO_PENDING)
		{
			SC_WSAERROR_LOG(dwError,WSASend);
			GetSessionMgr2()->DeleteIOContext(pIOContext);
			GetSessionMgr2()->CloseSession(pSessionContext);
			return;
		}
	}
	return;
}


// SendQueue상의 다음 패킷 전송. SendQueue상의 모든 패킷은 암호화 처리가 완료된 패킷이다.
void CIOCPThread2::SendQueue_SendNext(CSessionContext* pSessionContext)
{
	/*if(pSessionContext == NULL) 
	{
		return;
	}

	SOCKET sock = pSessionContext->GetSocketHandle();
	if(sock == INVALID_SOCKET || sock == 0) 
	{
		SC_ASSERT("Invalid Socket Handle");
		return;
	}

	IO_CONTEXT2* pIOContext_SendNext = pSessionContext->SendQueue_GetNext();
	if(!pIOContext_SendNext)
	{
		SC_ASSERT(pIOContext_SendNext == NULL);
		return;
	}

	WSABUF wsaSentBuf = {0,};
	DWORD dwSentBytes = 0;
	DWORD dwFlags = 0;

	wsaSentBuf.buf = (char*)(pIOContext_SendNext->buffer);
	wsaSentBuf.len = pIOContext_SendNext->nTotalBytes;

	pSessionContext->SendQueue_SetSendable(FALSE);

	int nRet = ::WSASend(sock,&wsaSentBuf,1,&dwSentBytes,dwFlags,&pIOContext_SendNext->overlapped,NULL);
	if(SOCKET_ERROR == nRet)
	{
		DWORD dwError = ::WSAGetLastError();
		if(dwError != WSA_IO_PENDING)
		{
			SC_WSAERROR_LOG(dwError,WSASend);
			GetSessionMgr2()->CloseSession(pSessionContext);
			GetSessionMgr2()->DeleteIOContext(pIOContext_SendNext);
		}
	}
	*/
}

#ifdef _USING_SENDQUEUE_3


	// SendQueue에 추가
	bool CIOCPThread2::SendQueue_Append(CSessionContext* pSessionContext,IO_CONTEXT2* pIOContext,bool bUseEncryption)
	{
		if(pSessionContext == NULL)
		{
			SC_ASSERT("Invalid parameters");
			if(pIOContext)
				GetSessionMgr2()->DeleteIOContext(pIOContext);
			return false;
		}
		if(pIOContext == NULL || pIOContext->nTotalBytes < 8) 
		{
			SC_ASSERT("Invalid parameters");
			if(pIOContext)
				GetSessionMgr2()->DeleteIOContext(pIOContext);
			return false;
		}

		SOCKET sock = pSessionContext->GetSocketHandle();
		if(sock == INVALID_SOCKET || sock == 0) 
		{
			SC_ASSERT("Invalid Socket Handle");
			GetSessionMgr2()->DeleteIOContext(pIOContext);
			return false;
		}


		DWORD len = pIOContext->nTotalBytes;
		BYTE szBuffer[MAX_PACKET_SIZE] = {0,};
		memcpy(szBuffer,pIOContext->buffer,len);

		GetSessionMgr2()->DeleteIOContext(pIOContext);

		if(!WriteToSendQueue(pSessionContext,szBuffer,len,bUseEncryption,1))
		{
			GetSessionMgr2()->CloseSession(pSessionContext);
			return false;
		}

		return true;
	}

	// 모든 패킷을 SendQueue_*로 변경하기 전에 임시적으로 사용함. (CPacketComposer를 사용하는 버전)
	void CIOCPThread2::SendPacket_Into_SendQueue(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)
	{
		if(pSessionContext == NULL || !pBuffer || dwLen < 1) 
		{
			return;
		}

		SOCKET sock = pSessionContext->GetSocketHandle();
		if(sock == INVALID_SOCKET || sock == 0) 
		{
			return;
		}

		DWORD len = dwLen;
		BYTE szBuffer[MAX_PACKET_SIZE] = {0,};
		memcpy(szBuffer,pBuffer,len);

		if(!WriteToSendQueue(pSessionContext,szBuffer,len,g_bUseEncryption,2))
		{
			GetSessionMgr2()->CloseSession(pSessionContext);
		}
	}

	bool CIOCPThread2::WriteToSendQueue(CSessionContext* pSessionContext,BYTE* pBuffer,DWORD dwLen,bool bUseEncryption,int iReservedValue)
	{
		// SendQueue 용량 체크
		int nCount = pSessionContext->SendQueue_GetCount();
		if(nCount > g_iSendPacketQueue_Len)
		{
			ErrorLog("[%d,%d] SendQueue_GetCount(%d) > %d : DISCONNECTED : UserID=[%u] [%u,%u,%u] [%d,%s]\n",__LINE__,iReservedValue,nCount,g_iSendPacketQueue_Len,
				pSessionContext->GetUserID(),pSessionContext->GetSessionID(),pSessionContext->GetInstanceID(),pSessionContext->GetSocketHandle(),
				pSessionContext->GetProcessStep(),pSessionContext->GetIP());

			// for debugging
			//pSessionContext->DumpSendQueue();

			return false;
		}

		if(bUseEncryption)
		{
			UINT16 usEncryptLen = (UINT16)Cipher_Encrypt((BYTE*)(pBuffer+4),dwLen-4,pSessionContext->GetKeyValue());
			if(usEncryptLen == 0)
			{
				DWORD dwError = Cipher_GetLastError();
				ErrorLog("Cipher_Encrypt() failed. dwError=[%d]\n",dwError);
				return false;
			}
			usEncryptLen += 4;
			memcpy(pBuffer,&usEncryptLen,sizeof(usEncryptLen));
			dwLen = usEncryptLen;
		}

		if(!pSessionContext->SendQueue3_WriteToNextPos(pBuffer,dwLen))
		{
			SC_ASSERT("pSessionContext->WriteToNextPos() failed.");
			return false;
		}
		return true;
	}

#else



///add by chenhao
void CIOCPThread2::SendPacket_Into_SendQueue(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)
{
	if(pSessionContext == NULL || !pBuffer || dwLen < 1) 
	{
		return;
	}

#ifdef USING_LATALE_CIPHER
	if(g_bUseEncryption)
	{
		char szBuf[1024*128] = {0};
		memcpy(szBuf, pBuffer, dwLen);
		UINT16 usEncryptLen = (UINT16)Cipher_Encrypt((BYTE*)(szBuf+4), dwLen-4,pSessionContext->GetKeyValue());
		if(usEncryptLen == 0)
		{
			DWORD dwError = Cipher_GetLastError();
			ErrorLog("Cipher_Encrypt() failed. dwError=[%d]\n",dwError);
			return;
		}
		usEncryptLen += 4;
		memcpy(szBuf, &usEncryptLen, sizeof(usEncryptLen));

		pSessionContext->Send(szBuf, usEncryptLen);
	}
	else
	{
		pSessionContext->Send(pBuffer, dwLen);
	}

#else
	pSessionContext->Send(pBuffer, dwLen);
#endif

}

/*
	// 모든 패킷을 SendQueue_*로 변경하기 전에 임시적으로 사용함. (CPacketComposer를 사용하는 버전)
	void CIOCPThread2::SendPacket_Into_SendQueue(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)
	{
		if(pSessionContext == NULL || !pBuffer || dwLen < 1) 
		{
			return;
		}

		// SendQueue 용량 체크
		int nCount = pSessionContext->SendQueue_GetCount();
		if(nCount > g_iSendPacketQueue_Len)
		{
			ErrorLog("[%d] SendQueue_GetCount(%d) > %d : DISCONNECTED : UserID=[%u] [%u,%u,%u] [%d,%s]\n",__LINE__,nCount,g_iSendPacketQueue_Len,
				pSessionContext->GetUserID(),pSessionContext->GetSessionID(),pSessionContext->GetInstanceID(),pSessionContext->GetSocketHandle(),
				pSessionContext->GetProcessStep(),pSessionContext->GetIP());

			// for debugging
			//pSessionContext->DumpSendQueue();

			GetSessionMgr2()->CloseSession(pSessionContext);
			return;
		}

		SOCKET sock = pSessionContext->GetSocketHandle();
		if(sock == INVALID_SOCKET || sock == 0) 
		{
			//*(int*)0 = 12;

			static int iCount = 0;
			if(++iCount > 100)
			{
				TCHAR szBuf[MAX_PATH];
				_stprintf(szBuf,"Invalid Socket Handle. iCount=[%d]\n",iCount);
				SC_ERROR(szBuf);

				iCount = 0;
			}

			//#if 0
			//		int iPacketID = 0;
			//
			//		memcpy(&iPacketID,&pBuffer[4],4);
			//		//{
			//			ErrorLog("Sock=[%d] [%u,%u,%u] dwLen=[%u] %02X %02X %02X %02X : %02X %02X %02X %02X [%u]\n", 
			//				pSessionContext->GetSocketHandle(),pSessionContext->GetInstanceID(),
			//				pSessionContext->GetSessionID(), pSessionContext->GetUserID(),
			//				dwLen,pBuffer[0],pBuffer[1],pBuffer[2],pBuffer[3],pBuffer[4],pBuffer[5],pBuffer[6],pBuffer[7],iPacketID);
			//		//}
			//#endif
			return;
		}

		IO_CONTEXT2* pIOContext = GetSessionMgr2()->NewIOContext(IO_WRITE);
		if(!pIOContext) 
		{
			SC_ASSERT("NewIOContext() failed");
			SC_ERROR("NewIOContext() failed.\n");
			return;
		}

		UINT16 len = min((UINT16)dwLen,sizeof(pIOContext->buffer));
		memcpy(pIOContext->buffer,pBuffer,len);

	#ifdef USING_LATALE_CIPHER
		if(g_bUseEncryption)
		{
			UINT16 usEncryptLen = (UINT16)Cipher_Encrypt((BYTE*)(pIOContext->buffer+4),len-4,pSessionContext->GetKeyValue());
			if(usEncryptLen == 0)
			{
				DWORD dwError = Cipher_GetLastError();
				ErrorLog("Cipher_Encrypt() failed. dwError=[%d]\n",dwError);
				return;
			}
			usEncryptLen += 4;
			memcpy(pIOContext->buffer,&usEncryptLen,sizeof(usEncryptLen));
			len = usEncryptLen;
		}
	#endif

		pIOContext->nSentBytes = 0;
		pIOContext->nTotalBytes = len;

		if(!pSessionContext->SendQueue_AddTail(pIOContext))
		{
			SC_ASSERT("pSessionContext->SendQueue_AddTail() failed.");
			GetSessionMgr2()->DeleteIOContext(pIOContext);
			GetSessionMgr2()->CloseSession(pSessionContext);
		}
	}
*/

///modify by chenhao 08.9.1
bool CIOCPThread2::SendQueue_Append(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen,bool bUseEncryption)
{
	if(pSessionContext == NULL || !pBuffer || dwLen < 1) 
	{
		return false;
	}

#ifdef USING_LATALE_CIPHER
	if(bUseEncryption)
	{
		char szBuf[1024*128] = {0};
		memcpy(szBuf, pBuffer, dwLen);
		UINT16 usEncryptLen = (UINT16)Cipher_Encrypt((BYTE*)(szBuf+4), dwLen-4,pSessionContext->GetKeyValue());
		if(usEncryptLen == 0)
		{
			DWORD dwError = Cipher_GetLastError();
			ErrorLog("Cipher_Encrypt() failed. dwError=[%d]\n",dwError);
			return false;
		}
		usEncryptLen += 4;
		memcpy(szBuf, &usEncryptLen, sizeof(usEncryptLen));

		pSessionContext->Send(szBuf, usEncryptLen);
	}
	else
	{
		pSessionContext->Send(pBuffer, dwLen);
	}

#else
	pSessionContext->Send(pBuffer, dwLen);
#endif

	return true;

}

/*
	// SendQueue에 추가
	bool CIOCPThread2::SendQueue_Append(CSessionContext* pSessionContext,IO_CONTEXT2* pIOContext,bool bUseEncryption)
	{
		if(pSessionContext == NULL)
		{
			SC_ASSERT("Invalid parameters");
			if(pIOContext)
				GetSessionMgr2()->DeleteIOContext(pIOContext);
			return false;
		}
		if(pIOContext == NULL || pIOContext->nTotalBytes < 8) 
		{
			SC_ASSERT("Invalid parameters");
			if(pIOContext)
				GetSessionMgr2()->DeleteIOContext(pIOContext);
			return false;
		}

		SOCKET sock = pSessionContext->GetSocketHandle();
		if(sock == INVALID_SOCKET || sock == 0) 
		{
			SC_ASSERT("Invalid Socket Handle");
			GetSessionMgr2()->DeleteIOContext(pIOContext);
			return false;
		}

#if 1
		int nCount = pSessionContext->SendQueue_GetCount();
		if(nCount > g_iSendPacketQueue_Len)
		{
			ErrorLog("[%d] SendQueue_GetCount(%d) > %d : DISCONNECTED : UserID=[%u] [%u,%u,%u] [%d,%s]\n",__LINE__,nCount,g_iSendPacketQueue_Len,
				pSessionContext->GetUserID(),pSessionContext->GetSessionID(),pSessionContext->GetInstanceID(),pSessionContext->GetSocketHandle(),
				pSessionContext->GetProcessStep(),pSessionContext->GetIP());

			// for debugging
			//pSessionContext->DumpSendQueue();

			GetSessionMgr2()->DeleteIOContext(pIOContext);
			GetSessionMgr2()->CloseSession(pSessionContext);
			return false;
		}
#endif

		int len = pIOContext->nTotalBytes;

		if(bUseEncryption)
		{
#ifdef USING_LATALE_CIPHER
			UINT16 usEncryptLen = (UINT16)Cipher_Encrypt((BYTE*)(pIOContext->buffer+4),len-4,pSessionContext->GetKeyValue());
			if(usEncryptLen == 0)
			{
				DWORD dwError = Cipher_GetLastError();
				ErrorLog("Cipher_Encrypt() failed. dwError=[%d]\n",dwError);
				GetSessionMgr2()->DeleteIOContext(pIOContext);
				return false;
			}
			usEncryptLen += 4;
			memcpy(pIOContext->buffer,&usEncryptLen,sizeof(usEncryptLen));
			len = usEncryptLen;
#endif
		}

		pIOContext->nTotalBytes = len;

		if(!pSessionContext->SendQueue_AddTail(pIOContext))
		{
			SC_ASSERT("pSessionContext->SendQueue_AddTail() failed.");
			GetSessionMgr2()->DeleteIOContext(pIOContext);
			return false;
		}

		return true;
	}
*/
#endif


//void CIOCPThread2::StatisticsForSendPacket(IO_CONTEXT2* pIOContext)
//{
//	//CGuardLock guard(&m_SendQueue_LockObject);
//
//	if(!pIOContext)
//		return;
//
//	BYTE* pBuffer = NULL;
//	unsigned int uiPacketID = 0;
//	unsigned short usLen = 0;
//
//	{
//		pBuffer = pIOContext->buffer;
//
//		memcpy(&usLen,&pBuffer,2);
//		memcpy(&uiPacketID,&pBuffer[4],4);
//
//		hmPacketStat::iterator pos2 = s_hmPacketStat.find(uiPacketID);
//		if(pos2 == s_hmPacketStat.end())
//		{
//			s_hmPacketStat.insert(hmPacketStat::value_type(uiPacketID,1));
//		}
//		else
//		{
//			(*pos2).second++;
//		}
//	}
//}
