// Connect2MS.cpp

#include "StdAfx.h"
#include "Connect2MS.h"

#include "GlobalDefines.h"

#include "CPacketComposer.h"
//#include "ServerManager.h"
//#include "LT_Error.h"

//#ifdef _LATALE_CIPHER_LIB
//#include "../LataleCipher/LataleCipher.h"
//#endif

#include "DebugPrint.h"

CConnect2MS::CConnect2MS(void)
{
}

CConnect2MS::~CConnect2MS(void)
{
}

bool CConnect2MS::Init()
{
	SetCallbackFunc(OnReceivedPacketEx);
	return CmyAsynchSocket4Client::Init();
}

bool CConnect2MS::Exit()
{
	CmyAsynchSocket4Client::Exit();
	return true;
}

int CConnect2MS::OnConnect(DWORD Event)
{
	if(CmyAsynchSocket4Client::OnConnect(Event) <0)
		return -1;

	return 0;
}

int CConnect2MS::OnClose(DWORD /*Event*/)
{
	return 0;
}


// return : Ã³¸®µÈ ÃÑ bytes ¼ö
int CConnect2MS::OnReceivedPacketEx(TCHAR* pszBuf,int nReceived)
{
	//DebugPrint("CConnect2MS::OnReceivedPacketEx() = [%s]\n",pszBuf);

	if(nReceived < 8)
	{
		return 0;
	}

	TCHAR* pBuffer = pszBuf;

	short len = 0,key = 0;
	int packetID = 0;

	GETVALUE(len);

	int nRemainedLen = nReceived;
	len = min(len,(UINT16)nRemainedLen);

	int nProcessed = 0;
	while(len >= 8 && nRemainedLen >= len)
	{
		nProcessed = DispatchPacketChunk(pBuffer,len);

		pBuffer += nProcessed-sizeof(len);
		nRemainedLen -= nProcessed;
		if(nRemainedLen <= 0) 
			break;

		// for the next PacketChunk
		GETVALUE(len);
		len = min(len,(UINT16)nRemainedLen);
	}

	return nReceived - nRemainedLen;
}

int CConnect2MS::DispatchPacketChunk(TCHAR* pszBuf,int nReceived)
{
	//DebugPrint("CConnect2MS::OnReceivedPacket() : dwLen = [%d]\n",nReceived);

	TCHAR* pBuffer = pszBuf;

	short len = 0,key = 0;
	int packetID = 0;

	len = nReceived;
	GETVALUE(key);

//#ifdef _LATALE_CIPHER_LIB
//	Cipher_Decrypt((char*)pBuffer,len-4);
//#endif

	GETVALUE(packetID);

	//if(len > (8+4))
	//{
	//	DebugPrint("OnReceivedPacket[%d] = len=[%d],key=[%d],packetID=[%d],pstr=[%02X %02X %02X %02X  ...]\n",nReceived,
	//		len,key,packetID,*pstr,*(pstr+1),*(pstr+2),*(pstr+3));
	//}

	switch(packetID)
	{
	default:
		DebugPrint(">>>[%d][%d][%d] \n",len,key,packetID);
		break;
	}

	return nReceived;
}
