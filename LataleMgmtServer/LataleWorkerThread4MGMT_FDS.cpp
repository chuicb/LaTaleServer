// // LataleWorkerThread4MGMT_FDS.cpp

#include "stdafx.h"
#include "ServerMainThread.h"
#include "FunctionDebugger.h"
#include "ServerManager.h"

#include "CPacketComposer.h"

#include "ConnectorMS2AS.h"	
extern CConnectorMS2AS g_ConnectorMS2AS;

//////////////////////////////////////////////////////////////////////////////
// Fatigue Degree System
//

DEFINE_PACKET_PROC(FDS_GM_QUERYSTATE)
{
	DECLARE_TCHAR(szID,MAX_LEN_ID);
	DECLARE_TCHAR(szCharName,MAX_LEN_NAME);
	SERVER_ID usServerID = 0;
	UINT32 uiUserID = 0;
	UINT32 uiCharID = 0;

	GETVALUE(uiUserID);
	GETVALUE(uiCharID);
	GETVALUE(usServerID);
	GETDATA(szID,MAX_LEN_ID);
	GETDATA(szCharName,MAX_LEN_NAME);

	// GS --> MS
	CPacketComposer packet(FDS_MA_QUERYSTATE);
	packet << uiUserID << uiCharID << usServerID;
	packet.PushBack(szID, MAX_LEN_ID);
	packet.PushBack(szCharName, MAX_LEN_NAME);
	g_ConnectorMS2AS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
}
DEFINE_PACKET_END()