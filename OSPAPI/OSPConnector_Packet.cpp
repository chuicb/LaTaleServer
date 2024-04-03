// OSPConnector_Packet.cpp

#include "StdAfx.h"

#include "OSPAPI.h"
#include "Connector.h"
#include "OSPConnector.h"

#include "OSPPacket.h"


#include "CPacketComposer.h"
#include "PacketID.h"
#include <stdio.h>

// 게임 서비스에 대한 프로토콜 인증 절차 수행
bool COSPConnector::CMD_G2O_AUTHENTICATION(TCHAR* pszGameServiceID, TCHAR* pszProtocolVersion)
{
	if(m_iMode == 0) return true;

	COSPPacket ospPacket;
	ospPacket.SetCommand(G20_AUTHENTICATION);
	ospPacket.PushBack(pszGameServiceID);
	ospPacket.PushBack(pszProtocolVersion);
	ospPacket.Finalize();

	bool bOK = SendBuffer(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
	}

	return true;
}

bool COSPConnector::CMD_G2O_GAME_LOGIN(TCHAR* pszIP,TCHAR* pszID,TCHAR* pszPW,UINT uiSequenceID)
{
	if(m_iMode == 0) return true;

	if(pszIP[0] == '\0' || pszID[0] == '\0'|| pszPW[0] == '\0')
	{
		return false;
	}

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_GAME_LOGIN);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszIP);
	ospPacket.PushBack(pszID);
	ospPacket.PushBack(pszPW);
	ospPacket.Finalize();

#ifdef _DEBUG
	DebugPrint("CMD_G2O_GAME_LOGIN :: Len=[%d] Cmd=[%s]\n",ospPacket.GetLength(),ospPacket.GetBuffer());
#endif

	bool bOK = SendBuffer(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}

	return true;
}

bool COSPConnector::CMD_G2O_GAME_LOGOUT(TCHAR* pszID,TCHAR* pszPCRoomID)
{
	if(m_iMode == 0) return true;

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_GAME_LOGOUT);
	ospPacket.PushBack(GetNextSequenceID());
	ospPacket.PushBack(pszID);
	ospPacket.PushBack(pszPCRoomID);
	ospPacket.Finalize();

	bool bOK = SendBuffer(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}
	return true;
}

bool COSPConnector::CMD_G2O_GAME_KEYLOGIN(TCHAR* pszIP,TCHAR* pszKeyID,TCHAR* pszStartTime,UINT uiSequenceID)
{
	if(m_iMode == 0) return true;

	if(pszIP[0] == '\0' || pszKeyID[0] == '\0'|| pszStartTime[0] == '\0')
	{
		return false;
	}

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_GAME_KEYLOGIN);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszIP);
	ospPacket.PushBack_Raw(pszKeyID);
	ospPacket.PushBack_Raw(pszStartTime);
	ospPacket.Finalize();

#ifdef _DEBUG
	DebugPrint("CMD_G2O_GAME_KEYLOGIN :: Len=[%d] Cmd=[%s]\n",ospPacket.GetLength(),ospPacket.GetBuffer());
#endif

	bool bOK = SendBuffer(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}

	return true;
}


bool COSPConnector::CMD_G2O_SNDA_EKEYLOGIN(TCHAR* pszIP,TCHAR* pszEKey,UINT uiTransactionID,UINT uiSequenceID)
{
	if(m_iMode == 0) return true;

	if(pszIP[0] == '\0' || pszEKey[0] == '\0')
	{
		return false;
	}

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_SNDA_EKEYLOGIN);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszIP);
	ospPacket.PushBack(pszEKey);
	ospPacket.PushBack(uiTransactionID);
	ospPacket.Finalize();

	#ifdef _DEBUG
		DebugPrint("G2O_SNDA_EKEYLOGIN :: Len=[%d] Cmd=[%s]\n",ospPacket.GetLength(),ospPacket.GetBuffer());
	#endif

	bool bOK = SendBuffer(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}

	return true;
}

bool COSPConnector::CMD_G2O_SNDA_SNLOGIN(TCHAR* pszIP,TCHAR* pszEKeySN,UINT uiTransactionID,UINT uiSequenceID)
{
	if(m_iMode == 0) return true;

	if(pszIP[0] == '\0' || pszEKeySN[0] == '\0')
	{
		return false;
	}

	COSPPacket ospPacket;
	ospPacket.SetCommand(G2O_SNDA_EKEYLOGIN);
	ospPacket.PushBack(uiSequenceID);
	ospPacket.PushBack(pszIP);
	ospPacket.PushBack(pszEKeySN);
	ospPacket.PushBack(uiTransactionID);
	ospPacket.Finalize();

#ifdef _DEBUG
	DebugPrint("G2O_SNDA_SNLOGIN :: Len=[%d] Cmd=[%s]\n",ospPacket.GetLength(),ospPacket.GetBuffer());
#endif

	bool bOK = SendBuffer(ospPacket.GetBuffer(),ospPacket.GetLength());
	if(!bOK)
	{
		DebugPrint("%s(%s,%d) ErrCode=[%ld]\n",__FILE__,__FUNCTION__,__LINE__,::WSAGetLastError());
		return false;
	}

	return true;
}