#include "stdafx.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "LataleGameLogicThread.h"


#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern SERVER_ID g_ServerID;
extern CConnectorGS2MS g_Connector2MS;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Fatigue Degree System

DEFINE_PACKET_PROC2(FDS_CS_QUERYSTATE,pPC) 
{	
	//UINT32		uiReservedParam1 = 0;
	//UINT32		uiReservedParam2 = 0;

	//GETVALUE(uiReservedParam1);
	//GETVALUE(uiReservedParam1);

	DECLARE_TCHAR(szID,MAX_LEN_ID);
	DECLARE_TCHAR(szCharName,MAX_LEN_NAME);
	_tcsncpy(szID,pPC->GetLoginID(),MAX_LEN_ID);
	_tcsncpy(szCharName,pPC->GetName(),MAX_LEN_NAME);

	// 일반 유저가 자신의 접속 시간를 확인 못함. GM만 가능(테스트용도로만 사용)
	//if(pPC->GetPermission() >= USER_GM_1)
	{
		// GS --> MS
		CPacketComposer packet(FDS_GM_QUERYSTATE);
		packet << pPC->GetUserID();
		packet << pPC->GetCharID() << g_ServerID;
		packet.PushBack(szID, MAX_LEN_ID);
		packet.PushBack(szCharName, MAX_LEN_NAME);
		g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
	}
}
DEFINE_PACKET_END()

