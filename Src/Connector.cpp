#include "StdAfx.h"
#include "Connector.h"

#include "PacketMsg.h"

CConnector::CConnector(void) : 
	m_pfnDispatchPacket(NULL)
	,m_bEncyptMode(false)
{
}

CConnector::~CConnector(void)
{
}

bool CConnector::Init()
{
	if(!CmyAsynchSocket4Client::Init()) return false;

	SetCallbackFunc(CConnector::OnReceivedPacketEx);
	SetEncryptMode(false);

	return true;
}

bool CConnector::Init(TCHAR* pszIPAddr,USHORT usPort)
{
	if(!CmyAsynchSocket4Client::Init()) return false;

	SetCallbackFunc(CConnector::OnReceivedPacketEx);
	SetEncryptMode(false);

	return Connect(pszIPAddr,usPort);
}

bool CConnector::Exit()
{
	Close();
	CmyAsynchSocket4Client::Exit();

	return true;
}

// 2008. 8. 1. rowid 수정
//  - 스트림에 있는 단위패킷들을 정상적으로 처리하지 못함
// nReceived 는 버퍼에 있는 스트림 총사이즈
// 스트림에 여러개의 패킷이있을경우 다 처리하고 남은 패킷이 한패킷의 논리적 단위가 안될경우
// 다음턴으로 넘겨서 논리적 단위가 될때까지 남겨둔다
// return : 처리된 총 bytes 수
int CConnector::OnReceivedPacketEx(BYTE* pBuffer,int nReceived,LPVOID pThis)
{
	CConnector* pSelf = (CConnector*)pThis;

	// 패킷의 최소단위까지는 기다렸다가 파싱해야함.
	if(nReceived < 8)	return 0;

	///////////////////////////////////////////
	unsigned __int16 len = 0;
	memcpy(&len,pBuffer,sizeof(len));
	
	// 오류1 - nReceived가 len 보다 작은지 체크해서 다음이벤트에서 받도록 해야함.
	//		 - 완전한 단위패킷이 못들어왔을가능성있음.


	int nRemainedLen = nReceived;

	// nReceived는 패킷의사이즈보다는 커야함.
	while(len >= 8 && nRemainedLen >= len)
	{
		CPacketMsg  packetMsg;
	
		if(pSelf)
			packetMsg.SetEncryptMode(pSelf->GetEncryptMode());
		else
			packetMsg.SetEncryptMode(false);

		USHORT usOriginLen = packetMsg.Set(0,(BYTE*)pBuffer,len,-1);	pBuffer += len;
		if(usOriginLen == 0)
		{
			DWORD dwError = packetMsg.GetLastError();
			ErrorLog("packetMsg.Set() failed. dwError=[%d]\n",dwError);
			return len;
		}

		// 바로 실행하는 구조임.
		// 단위행위가 실행시간이 오래걸리면 네트웍에 부하를 줄수 있음.
		// 구조적으로 고쳐야함.
		if(pSelf && pSelf->m_pfnDispatchPacket)
			pSelf->m_pfnDispatchPacket(&packetMsg,pThis);

		nRemainedLen -= len;

		// for Next Packet
		len = 0;
		if(nRemainedLen >=8) memcpy(&len,pBuffer,sizeof(len));
	}
	return nReceived - nRemainedLen;
}

//int CConnector::OnReceivedPacketEx(BYTE* pBuffer,int nReceived,LPVOID pThis)
//{
//	CConnector* pSelf = (CConnector*)pThis;
//
//	if(nReceived < 8)
//	{
//		return 0;
//	}
//
//	///////////////////////////////////////////
//	unsigned __int16 len = 0;
//	memcpy(&len,pBuffer,sizeof(len));
//	CPacketMsg  packetMsg;
//
//	if(pSelf)
//		packetMsg.SetEncryptMode(pSelf->GetEncryptMode());
//	else
//		packetMsg.SetEncryptMode(false);
//
//	USHORT usOriginLen = packetMsg.Set(0,(BYTE*)pBuffer,len,-1);	pBuffer += len;
//	if(usOriginLen == 0)
//	{
//		DWORD dwError = packetMsg.GetLastError();
//		ErrorLog("packetMsg.Set() failed. dwError=[%d]\n",dwError);
//		return len;
//	}
//	///////////////////////////////////////////
//
//	int nRemainedLen = nReceived;
//	len = min(len,(UINT16)nRemainedLen);
//
//	while(len >= 8 && nRemainedLen >= len)
//	{
//		if(pSelf && pSelf->m_pfnDispatchPacket)
//			pSelf->m_pfnDispatchPacket(&packetMsg,pThis);
//
//		nRemainedLen -= len;
//		if(nRemainedLen <= 0) 
//			break;
//
//		// for the next PacketChunk
//		//{
//		memcpy(&len,pBuffer,sizeof(len));
//		if(len > (UINT16)nRemainedLen) break;
//		usOriginLen = packetMsg.Set(0,(BYTE*)pBuffer,len,-1);	pBuffer += len;
//		if(usOriginLen == 0)
//		{
//			DWORD dwError = packetMsg.GetLastError();
//			ErrorLog("packetMsg.Set() failed. dwError=[%d]\n",dwError);
//			break;
//		}
//		//}
//	}
//
//	return nReceived - nRemainedLen;
//}
