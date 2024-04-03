#include "stdafx.h"
#include "ServerMainThread.h"

#include "ODBC4AccountDB.h"
#include "ODBC4GameDB.h"

#include "../Common/ServerLog.h"
#include "../LataleMapLoader/LataleVersionDef.h"

#include "GlobalDefines_Share.h"
#include "PCMain.h"

extern SERVER_ID g_ServerID;
extern WORLD_ID	g_WorldID;
extern CConnectorTS2MS	g_Connector2MS;


// 예약된 전역이벤트리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_GLOBALEVENT_RESERVELIST)
{
	CPCMain::Proc_TOOL_CS_GLOBALEVENT_RESERVELIST(pSessionContext);
}
DEFINE_PACKET_END()

// 적용된 전역이벤트리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_GLOBALEVENT_APPLYLIST)
{
	CPCMain::Proc_TOOL_CS_GLOBALEVENT_APPLYLIST(pSessionContext);
}
DEFINE_PACKET_END()

// 게임서버에 실제 적용된 전역이벤트리스트를 가져옵니다.
DEFINE_PACKET_PROC(TOOL_CS_GLOBALEVENT_REALLIST)
{
	CPCMain::Proc_TOOL_CS_GLOBALEVENT_REALLIST(pSessionContext);
}
DEFINE_PACKET_END()

// 지엠툴로 전역이벤트를 예약합니다.
DEFINE_PACKET_PROC(TOOL_CS_GLOBALEVENT_RESERVE)
{
	GLOBALEVENT stGlobalEvent = {0,};

	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	CPCMain::Proc_TOOL_CS_GLOBALEVENT_RESERVE(pSessionContext, &stGlobalEvent);
}
DEFINE_PACKET_END()

// 예약된 전역이벤트를 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_GLOBALEVENT_DELETE_RESERVE)
{
	GLOBALEVENT stGlobalEvent = {0,};

	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	CPCMain::Proc_TOOL_CS_GLOBALEVENT_DELETE_RESERVE(pSessionContext, &stGlobalEvent);
}
DEFINE_PACKET_END()

// 적용된 전역이벤트를 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_GLOBALEVENT_DELETE_APPLY)
{
	GLOBALEVENT stGlobalEvent = {0,};

	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	CPCMain::Proc_TOOL_CS_GLOBALEVENT_DELETE_APPLY(pSessionContext, &stGlobalEvent);
}
DEFINE_PACKET_END()

// 게임서버에 실제 적용된 전역이벤트를 삭제합니다.
DEFINE_PACKET_PROC(TOOL_CS_GLOBALEVENT_DELETE_REAL)
{
	GLOBALEVENT stGlobalEvent = {0,};

	GETDATA(&stGlobalEvent, sizeof(GLOBALEVENT));

	CPCMain::Proc_TOOL_CS_GLOBALEVENT_DELETE_REAL(pSessionContext, &stGlobalEvent);
}
DEFINE_PACKET_END()

