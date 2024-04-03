// CIOCPThread3.cpp

#include "stdafx.h"
#include "Thread.h"
#include "IOCPThread3.h"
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

CIOCPThread3::CIOCPThread3() : m_hIOCP(NULL)
{

}

CIOCPThread3::~CIOCPThread3()
{

}

void CIOCPThread3::Stop()
{
	CThread::Stop();
}

void CIOCPThread3::SetIOCPHandle(const HANDLE hIOCP)
{
	if(!hIOCP) return;
	m_hIOCP = hIOCP;
}

DWORD WINAPI IOCPThread3Proc_(LPVOID lpData)
{
	CIOCPThread3* pThis = (CIOCPThread3*)lpData;
	return pThis->ThreadProc(lpData);
}


void CIOCPThread3::DumpConnectionInfo()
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


void CIOCPThread3::DumpPacket(const TCHAR* pBuffer,DWORD dwSize)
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

DWORD WINAPI CIOCPThread3::ThreadProc(LPVOID /*lpData*/)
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
				ErrorLog("CIOCPThread3(%ld) is stopped.\n", GetThreadHandle());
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
					_stprintf(szBuf,"CIOCPThread3::GetQueuedCompletionStatus() is failed. ErrorCode=[%d]\n",dwError);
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
				//else

				volatile LONG  lFlag_Disconnect = 0;
				::InterlockedExchange(&lFlag_Disconnect,pSessionContext->m_lDisconnectFlag);

				if(lFlag_Disconnect == 0)
				{
					::InterlockedExchange(&pSessionContext->m_lDisconnectFlag,1);

					//if(!pSessionContext->IsValidSocketHandle())
					//{
					//	::InterlockedExchange(&pSessionContext->m_lDisconnectFlag,0);

					//	SC_ERROR("pSessionContext->IsValidSocketHandle() == false\n");
					//	continue;
					//}

					// IO_DISCONNECT	: by Kickout (server-side)
					// IO_READ			: by client's disconnect

					// 2006/10/30 주석처리함.  sock=-1,instanceID=0인 세션에 대해 세션이 Delete되지 않는 현상 해결하기 위함.
					//if(pSessionContext->IsValidSocketHandle())	
					//{
					GetSessionMgr2()->CloseSession(pSessionContext);			

					// 2006/12/06 by hoshim
					// LS/LBS/GS 상의 WorkerThread::OnDisconnect()상에서 PEERTYPE_SERVER_BASE에 대한 체크가 이루어짐. CConnectorOnly 추가 기능 때문에 추가됨
					//if(pSessionContext->GetPeerType() < PEERTYPE_SERVER_BASE)	// User Session에 대해서만 OnDisconnect() 호출됨
					OnDisconnect(pSessionContext);						

					// 2008.02.14 dhpark DeleteSession() 이후에 처리되어서 서버를 죽일수있기에 이 위치로 이동함.
					::InterlockedExchange(&pSessionContext->m_lDisconnectFlag,0);

					GetSessionMgr2()->DeleteSession(uiSessionID);

					//::InterlockedExchange(&pSessionContext->m_lDisconnectFlag,0);

#ifdef _DEBUG
					DumpConnectionInfo();
#endif		
#ifdef _USING_SERVER_STAT
					GetServerStatisticsManager()->Global_DecreaseCurUserCounts();
#endif
					//}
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
				{
					//for statistics
					//{
#ifdef _USING_SERVER_STAT
					pSessionContext->m_dwTotalSentAmount += dwIoSize;
					GetServerStatisticsManager()->Global_AddTotalSentBytes(dwIoSize);
#endif
					//}

					// a write operation has completed, determine if all the data intended to be
					// sent actually was sent.
					pIOContext->nSentBytes += dwIoSize;
					dwFlags = 0;
					if(pIOContext->nSentBytes < pIOContext->nTotalBytes)
					{
						// add comment by hoshim at 2006/12/7
						// IO_WRITE 의 경우 모든 송신 패킷이 하부 송신 버퍼에 모두 쓰여진후에 올라온다. Partial 하게 처리되지 않는다

						// Edited by hoshim at 2006/01/19
						// 이어보내기 필요없다고 판단됨. 오류 로그 남기고, IOContext 삭제토록 수정
#if 0
						//// 이전 송신 작업 미완료. 이어보내기 
						//wsaSentBuf.buf = (char*)(pIOContext->buffer + pIOContext->nSentBytes);
						//wsaSentBuf.len = pIOContext->nTotalBytes - pIOContext->nSentBytes;
						//nRet = ::WSASend(socket,&wsaSentBuf,1,&dwSentBytes,dwFlags,&(pIOContext->overlapped),NULL);
						//if(SOCKET_ERROR == nRet)
						//{
						//	dwError = ::WSAGetLastError();
						//	if ( dwError != WSA_IO_PENDING)
						//	{
						//		SC_WSAERROR_LOG(dwError,WSASend);
						//		GetSessionMgr2()->DeleteIOContext(pIOContext);		// 해당 IO_CONTEXT 삭제
						//		GetSessionMgr2()->CloseSession(pSessionContext);
						//	}
						//}
						//else
						//{
						//	DebugPrint("iocp_WorkerThread %d: Socket(%d) Send partially completed (%d bytes).\n", 
						//		GetCurrentThreadId(), pSessionContext->m_Socket, dwIoSize);
						//}
#else
						ErrorLog(">>>>>>>> iocp_WorkerThread %d: Socket(%d) Send partially completed : dwIoSize=[%d] nTotalBytes=[%d] nSentByates=[%d]\n", 
							GetCurrentThreadId(), socket, dwIoSize,pIOContext->nTotalBytes,pIOContext->nSentBytes);

						GetSessionMgr2()->DeleteIOContext(pIOContext);	
#endif
					}
					else
					{
#ifdef _USING_SERVER_STAT
						pSessionContext->m_dwTotalSentCount++;
						GetServerStatisticsManager()->Global_IncreaseTotalSentCounts();
#endif
						OnSent(pSessionContext);

						GetSessionMgr2()->DeleteIOContext(pIOContext);	

#ifdef _USING_SENDQUEUE_2 
						pSessionContext->SendQueue_SetSendable(TRUE);
#endif
					}
				}
				break;
			case IO_DISCONNECT:
				{
					//SC_TRACE("<<<<<<<<<<<<<<<<<<<<<<CIOCPThread3::IO_DISCONNECT\n");

					//OnDisconnect(pSessionContext);
					//GetSessionMgr2()->DeleteSession(uiSessionID);
					//DumpConnectionInfo();
#ifdef _USING_SERVER_STAT
					//GetServerStatisticsManager()->Global_DecreaseCurUserCounts();
#endif
				}
				break;
			default:
				//SC_TRACE("CIOCPThread3:: !(IO_READ,IO_WRITE)\n");
				break;
			}
		}
	}
	OnCleanup();

	return 0L;
}
#pragma warning (default: 4127)



void CIOCPThread3::DispatchReceivedChunk(CSessionContext* pSessionContext, const DWORD &dwIoSize)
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

void CIOCPThread3::RecvNextNewPacket(CSessionContext* pSessionContext,DWORD dwRemainedBytes)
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

void CIOCPThread3::SendPacket_PlainText(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)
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
//
//// 아무 처리없이 바로 전송됨
//void CIOCPThread3::SendPacketChunk(CSessionContext* pSessionContext,CPacketComposer2* pPacket,bool bUseEncryption)
//{
//	if(pSessionContext == NULL || pPacket == NULL) 
//	{
//		SC_ASSERT("Invalid parameters");
//		static int iCount = 0;
//		if(++iCount > 100)
//		{
//			TCHAR szBuf[MAX_PATH];
//			_stprintf(szBuf,"Invalid parameters. iCount=[%d]\n",iCount);
//			SC_ERROR(szBuf);
//			iCount = 0;
//		}
//		goto error_end;
//	}
//
//	SOCKET sock = pSessionContext->GetSocketHandle();
//	if(sock == INVALID_SOCKET || sock == 0) 
//	{
//		SC_ASSERT("Invalid Socket Handle");
//		static int iCount = 0;
//		if(++iCount > 100)
//		{
//			TCHAR szBuf[MAX_PATH];
//			_stprintf(szBuf,"Invalid Socket Handle. iCount=[%d]\n",iCount);
//			SC_ERROR(szBuf);
//			iCount = 0;
//		}
//		goto error_end;
//	}
//
//	IO_CONTEXT2* pIOContext = pPacket->GetIOContext();
//	if(!pIOContext || pIOContext->nTotalBytes < 8)
//	{
//		SC_ASSERT(pIOContext == NULL);
//		goto error_end;
//	}
//
//	int len = pIOContext->nTotalBytes;
//
//	if(bUseEncryption)
//	{
//#ifdef USING_LATALE_CIPHER
//		UINT16 usEncryptLen = (UINT16)Cipher_Encrypt((BYTE*)(pIOContext->buffer+4),len-4,pSessionContext->GetKeyValue());
//		if(usEncryptLen == 0)
//		{
//			DWORD dwError = Cipher_GetLastError();
//			ErrorLog("Cipher_Encrypt() failed. dwError=[%d]\n",dwError);
//			goto error_end;
//		}
//		usEncryptLen += 4;
//		memcpy(pIOContext->buffer,&usEncryptLen,sizeof(usEncryptLen));
//		len = usEncryptLen;
//#endif
//	}
//
//	WSABUF wsaSentBuf;
//	DWORD dwSentBytes = 0;
//	DWORD dwFlags = 0;
//
//	wsaSentBuf.buf = (char*)(pPacket->GetBuffer());
//	wsaSentBuf.len = len;
//
//	int nRet = ::WSASend(sock,&wsaSentBuf,1,&dwSentBytes,dwFlags,&pIOContext->overlapped,NULL);
//	if(SOCKET_ERROR == nRet)
//	{
//		DWORD dwError = ::WSAGetLastError();
//		if(dwError != WSA_IO_PENDING)
//		{
//			SC_WSAERROR_LOG(dwError,WSASend);
//			GetSessionMgr2()->CloseSession(pSessionContext);
//			goto error_end;
//		}
//	}
//	return;
//	
//error_end:
//	if(pPacket)
//	{
//		GetSessionMgr2()->DeleteIOContext(pPacket->GetIOContext());
//	}
//
//}

#ifdef _USING_SENDQUEUE_2 

// SendQueue에 추가
bool CIOCPThread3::SendQueue_Append(CSessionContext* pSessionContext,IO_CONTEXT2* pIOContext,bool bUseEncryption)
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
		ErrorLog("[%d] pSessionContext->SendQueue_GetCount() > %d : DISCONNECTED : UserID=[%u] [%u,%u,%u]\n",__LINE__,g_iSendPacketQueue_Len,
			pSessionContext->GetUserID(),pSessionContext->GetSessionID(),pSessionContext->GetInstanceID(),pSessionContext->GetSocketHandle());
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

// SendQueue상의 다음 패킷 전송. SendQueue상의 모든 패킷은 암호화 처리가 완료된 패킷이다.
void CIOCPThread3::SendQueue_SendNext(CSessionContext* pSessionContext)
{
	if(pSessionContext == NULL) 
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
}

#endif	// _USING_SENDQUEUE_2


#ifdef _USING_SENDQUEUE_2

// 모든 패킷을 SendQueue_*로 변경하기 전에 임시적으로 사용함. (CPacketComposer를 사용하는 버전)
void CIOCPThread3::SendPacket_Into_SendQueue(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)
{
	if(pSessionContext == NULL || !pBuffer || dwLen < 1) 
	{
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

	WSABUF wsaSentBuf;
	DWORD dwFlags = 0;
	DWORD dwSentBytes = 0;

	wsaSentBuf.buf = (char*)pIOContext->buffer;
	wsaSentBuf.len = len;
	pIOContext->nSentBytes = 0;
	pIOContext->nTotalBytes = len;

	int nCount = pSessionContext->SendQueue_GetCount();
	if(nCount > g_iSendPacketQueue_Len)
	{
		ErrorLog("[%d] pSessionContext->SendQueue_GetCount() > %d : DISCONNECTED : UserID=[%u] [%u,%u,%u]\n",__LINE__,g_iSendPacketQueue_Len,
			pSessionContext->GetUserID(),pSessionContext->GetSessionID(),pSessionContext->GetInstanceID(),pSessionContext->GetSocketHandle());
		GetSessionMgr2()->DeleteIOContext(pIOContext);
		GetSessionMgr2()->CloseSession(pSessionContext);
		return;
	}

	if(!pSessionContext->SendQueue_AddTail(pIOContext))
	{
		SC_ASSERT("pSessionContext->SendQueue_AddTail() failed.");
		GetSessionMgr2()->DeleteIOContext(pIOContext);
		GetSessionMgr2()->CloseSession(pSessionContext);
	}
}

#else

void CIOCPThread3::SendPacket(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen)
{
	if(pSessionContext == NULL || !pBuffer || dwLen < 1) 
	{
		//SC_ASSERT("Invalid parameters");
		//SC_ERROR("Invalid parameters.\n");
		return;
	}

	SOCKET sock = pSessionContext->GetSocketHandle();
	if(sock == INVALID_SOCKET || sock == 0) 
	{
		//SC_ASSERT("Invalid Socket Handle");
		static int iCount = 0;
		if(++iCount > 100)
		{
			TCHAR szBuf[MAX_PATH];
			_stprintf(szBuf,"Invalid Socket Handle. iCount=[%d]\n",iCount);
			SC_ERROR(szBuf);
			iCount = 0;
		}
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

	WSABUF wsaSentBuf;
	DWORD dwSentBytes = 0;
	DWORD dwFlags = 0;

	wsaSentBuf.buf = (char*)pIOContext->buffer;
	wsaSentBuf.len = len;
	pIOContext->nSentBytes = 0;
	pIOContext->nTotalBytes = len;

#ifdef SC_DUMP_PACKET
	DumpPacket(pBuffer,dwLen);
#endif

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

#endif