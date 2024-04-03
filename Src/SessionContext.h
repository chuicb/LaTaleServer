// SessionContext.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CSessionContext
// Comment     : Session Context
//
// Creation    : hoshim 2005-04-22 오후 21:14:00
//***************************************************************************


#pragma once

#include "RefCount.h"
#include "PacketID.h"

#ifdef _USING_NPROTECT
	//#pragma pack(push,1)
		#include "nProtect/ggsrv.h"
	//#pragma pack( pop )
#endif

#ifdef USING_LATALE_CIPHER
	#include "nProtect/csauth.h"
#endif

#ifdef _USING_SENDQUEUE
	class CSendPacketQueue;
#endif

class CIOCPThread2;
class CSessionManager2;

#ifdef _USING_SENDQUEUE_2 
	#include <list>
	#include "LockObject.h"
	using namespace std;
#endif

#define MAX_SEND_BUFFER 1024*128
#define SEND_NOW_PKG_LEN 128

#define MAX_INVALID_PACKET_RECV_COUNT	3


typedef struct _IO_CONTEXT2
{
	WSAOVERLAPPED	overlapped;
	IO_OPERATION	ioOperation;
	WSABUF			wsaBuffer;
	BYTE			buffer[MAX_PACKET_SIZE];
	UINT32			nSentBytes;
	UINT32			nTotalBytes;

	int				iIndexLockList;
	LPVOID			lpData;
}IO_CONTEXT2;

class CSessionContext : public CRefCount
{
public:
	CSessionContext();
	virtual ~CSessionContext();

	void	ClearIOContext();
	bool	Init(SOCKET socket,UINT uiSessionID = 0,UINT uiInstanceID = 0);

	void	SetInstanceID(UINT uiInstanceID){m_uiInstanceID = uiInstanceID;}

	UINT	GetSessionID(){return m_uiSessionID;}
	UINT	GetInstanceID(){return m_uiInstanceID;}
	SOCKET	GetSocketHandle(){return m_Socket;}
	void	SetSocketHandle(SOCKET sock){m_Socket = sock;}
	LPVOID	GetUserData(){return m_pData;}
	void	SetUserData(LPVOID lpData){m_pData = lpData;}

	int		GetPeerType(){return m_iPeerType;}
	void	SetPeerType(int iType){m_iPeerType = iType;	}
	
	bool	IsValidSocketHandle() {return (m_Socket == INVALID_SOCKET || m_Socket == 0)?false:true;}

	void	SetIOOperation(IO_OPERATION ioOperation){m_ioContextForRecv.ioOperation = ioOperation;}
	const LPOVERLAPPED GetOverlapped(){return (const LPOVERLAPPED)&m_ioContextForRecv.overlapped;}

	int		GetProcessStep(){return m_iProcessStep;}
	void	SetProcessStep(int iStep){m_iProcessStep = iStep;}
	void	ResetPrcessStep(){m_iProcessStep = PLAYSTEP_INIT;}

	UINT32	GetUserID() { return m_uiUserID; }
	void	SetUserID(UINT32 uiUserID) { m_uiUserID = uiUserID; }

	void	InvalidPacketRecvCount_Increase(){++m_usInvalidPacketRecvCount;}
	void	InvalidPacketRecvCount_Reset(){m_usInvalidPacketRecvCount = 0;}
	bool	InvalidPacketRecvCount_Check(){return (m_usInvalidPacketRecvCount>=MAX_INVALID_PACKET_RECV_COUNT)?true:false;}

//#ifdef USING_LATALE_CIPHER
//	CCSAuth* GetCSAuthPtr(){return &m_csaCipher;}
//	DWORD	GetCSAuthDataLen(){return sizeof(m_csaCipher);}
//#endif

	// peer information
	int		GetCafeID(){return m_iCafeID;}
	TCHAR*	GetID(){return m_szID;}
	TCHAR*	GetIP(){return m_szIP;}
	time_t	GetConnectTime(){return m_tmConnectTime;}

	void	SetCafeID(int iCafeID){m_iCafeID = iCafeID;}
	void	SetConnectTime(time_t& tms){m_tmConnectTime = tms;}
	void	SetID(TCHAR* pszID){_tcsncpy(m_szID,pszID,sizeof(m_szID));}
	void	SetIP(TCHAR* pszIP){_tcsncpy(m_szIP,pszIP,sizeof(m_szIP));}

	void	SetKeyValue(int iIndex) {m_iKeyValue = iIndex;}
	int		GetKeyValue(){return m_iKeyValue;}

	//static void* operator new(size_t size)
	//{
	//	CSessionContext* pContext = NULL;
	//	//pContext = GetSessionManager2()->New();
	//	pContext = ::new CSessionContext;
	//	if(pContext)
	//		pContext->AddRef();
	//	return (void*)pContext;
	//}
	//static void operator delete(void* pData)
	//{
	//	//GetSessionManager2()->DeleteI(pContext);
	//	CSessionContext* pContext = (CSessionContext*)pData;
	//	if(pContext->Release() < 1)
	//	{
	//		//::delete pContext;
	//	}
	//}

	friend CIOCPThread2;
	friend CSessionManager2;

	volatile	LONG	m_lDisconnectFlag;

private:

	UINT			m_uiSessionID;				// sessionID
	UINT			m_uiInstanceID;				// ownerID
	SOCKET			m_Socket;
	IO_CONTEXT2		m_ioContextForRecv;			// forSend는 SendPacket에서 생성되고, IO_WRITE에서 Destroy됨

	LPVOID			m_pData;					// CPC*

	DWORD			m_dwLatestRecvTime;			// 최근의 패킷 수신 시각. keep-alive 확인용으로 사용
	USHORT			m_usInvalidPacketRecvCount;	// 잘못된 패킷 수신 횟수. 일정 횟수 이상이면 해당 session close

	int				m_iProcessStep;
	UINT32			m_uiUserID;					// 로그인서버에서 로그인인증을 받은 유저의 유저아이디를 저장하고 USER_CS_IN시 비교하는데 사용합니다.

	int				m_iPeerType;

	// Peer Information
	//{
		int				m_iCafeID;
		time_t			m_tmConnectTime;
		TCHAR			m_szID[MAX_LEN_ID];
		TCHAR			m_szIP[20];
	//}

	// for statistics
	DWORD			m_dwTotalSentAmount;
	DWORD			m_dwTotalReceivedAmount;
	DWORD			m_dwTotalSentCount;
	DWORD			m_dwTotalReceivedCount;

	int				m_iKeyValue;

//#ifdef USING_LATALE_CIPHER
//	CCSAuth			m_csaCipher;
//#endif

//#ifdef _USING_NPROTECT
//	CCSAuth2		m_csa;
//#endif

	//#ifdef _USING_SENDQUEUE
	//	CSendPacketQueue* pqSendQueue;
	//#endif

#ifdef _USING_SENDQUEUE_2 

protected:
	CLockObject m_SendQueue_LockObject;

	typedef list<IO_CONTEXT2*> SENDQUEUE_LIST;
	SENDQUEUE_LIST m_SendQueue_List;

	int m_SendQueue_iSendable;

	///add by chenhao 
	IO_CONTEXT2		m_ioContextForSend;
	char			m_szSendBuffer[MAX_SEND_BUFFER];

	UINT32			m_nSentBytes;
	UINT32			m_nTotalBytes;

public:
	IO_CONTEXT2*	SendQueue_GetNext();
	bool			SendQueue_AddTail(IO_CONTEXT2* pIOContext);
	int				SendQueue_GetCount();
	void			SendQueue_SetSendable(int iSendable);
	int				SendQueue_IsSendable();

	void Send(const TCHAR* pBuffer, const DWORD& dwLen, bool bSendNow=false);
	void OnSend(UINT32 dwSendBytes);
	bool PostSend();

	// Session이 Close 될때 모든 대기열 삭제
	void			SendQueue_Clear();

	void			DumpSendQueue();

#endif

#ifdef _USING_SENDQUEUE_3
private:
	IO_CONTEXT2*	m_pCurrentIOContext;
	int				m_iCurrentPos_Write;

public:
	bool			SendQueue3_WriteToNextPos(BYTE* pBuffer,DWORD dwLen);		// CurrentIOContext를 이용하여 모아서 전송
	void			SendQueue3_Flush();											// CurrentIOContext를 바로 전송 처리함
//protected:
//	inline bool			CheckVacant(DWORD dwLen);
//	inline IO_CONTEXT2*	PopCurrentIOContext();
//	inline bool			Write(BYTE* pBuffer,DWORD dwLen);
//	inline void			SetCurrentIOContext(IO_CONTEXT2* pIOContext);

#endif
};
