// CIOCPThread2.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CIOCPThread2
// Comment     : IOCP Thread for CSessionContext
//
// Creation    : hoshim 2005-04-22 오후 21:14:00
//***************************************************************************

#pragma once

#include "Thread.h"
#include "SessionContext.h"

class CPacketComposer;
class CPacketComposer2;

class CIOCPThread2 : public CThread  
{
public:

	virtual void Stop();

#ifdef _USING_SENDQUEUE_2 
	// Using SendPacketQueue
	//{
		// SendQueue에 추가
		//static bool SendQueue_Append(CSessionContext* pSessionContext,IO_CONTEXT2* pIOContext,bool bUseEncryption);
		///modify by chenhao 08.9.1
		static bool SendQueue_Append(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen,bool bUseEncryption);

		// SendQueue상의 다음 패킷 전송. SendQueue상의 모든 패킷은 암호화 처리가 완료된 패킷이다.
		static void SendQueue_SendNext(CSessionContext* pSessionContext);

		static void SendPacket_Into_SendQueue(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen);
	//}
#ifdef _USING_SENDQUEUE_3
		static bool WriteToSendQueue(CSessionContext* pSessionContext,BYTE* pBuffer,DWORD dwLen,bool bUseEncryption,int iReservedValue);
#endif

#else
	static void SendPacket(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen);
#endif

	//static void SendPacketChunk(CSessionContext* pSessionContext,CPacketComposer2* pPacket,bool bUseEncryption);
	static void SendPacket_PlainText(CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwLen);

	void RecvNextNewPacket(CSessionContext* pSessionContext,DWORD dwRemainedBytes);

	CIOCPThread2();
	virtual ~CIOCPThread2();

	bool IsValidSocket(SOCKET socket){return (socket==0||socket==INVALID_SOCKET)?false:true;}

	void SetIOCPHandle(const HANDLE hIOCP);
	DWORD WINAPI ThreadProc(LPVOID lpData);

	virtual void OnSent(CSessionContext* pSessionContext) = 0;

	virtual bool OnAccept(CSessionContext* pSessionContext) = 0;
	virtual bool OnDisconnect(CSessionContext* pSessionContext) = 0;

	virtual bool OnStartup() = 0;
	virtual bool OnCleanup() = 0;

	void DumpPacket(const TCHAR* pBuffer,DWORD dwSize);
	void DumpConnectionInfo();

protected:
	void DispatchReceivedChunk(CSessionContext* pSessionContext, const DWORD &dwIoSize);
private:
	HANDLE m_hIOCP;	
};


//
//void CIOCPThread2::OnReceived(const CSessionContext* pSessionContext,const TCHAR* pBuffer,const DWORD& dwSize)
//{
//	DebugPrint("CIOCPThread2::OnReceived=[%s,%d]\n",pBuffer,dwSize);
//}
//
//void CIOCPThread2::OnSent(const CSessionContext* pSessionContext)
//{
//	DebugPrint("CIOCPThread2::OnSent()\n");
//}

//bool CIOCPThread2::OnStartup()
//{
//	DebugPrint("CIOCPThread2::OnStartup()\n");
//	return true;
//}
//
//bool CIOCPThread2::OnCleanup()
//{
//	DebugPrint("CIOCPThread2::OnStartup()\n");
//	return true;
//}
//
//bool CIOCPThread2::OnAccept(const CSessionContext* pSessionContext)
//{
//	DebugPrint("CIOCPThread2::OnAccept()\n");
//
//	return true;
//
//}
//
//bool CIOCPThread2::OnDisconnect(const CSessionContext* pSessionContext)
//{
//	DebugPrint("CIOCPThread2::OnDisconnect()\n");
//
//	return true;
//}

extern DWORD WINAPI IOCPThread2Proc_(LPVOID lpData);
