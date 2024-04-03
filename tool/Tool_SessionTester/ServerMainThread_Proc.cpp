// ServerMainThread_Proc.cpp

#include "stdafx.h"
#include "ServerMainThread.h"

#include "LT_Error.h"

// OnDisconnect --> MsgQ --> MainLogicThread
DEFINE_PACKET_PROC(WORLD_SS_LEAVE)
{
	// 주의 : 이미 pSessionContext가 삭제되었으므로 절대 사용 금지
	UNREFERENCED_PARAMETER(pSessionContext);

	UINT32 uiInstanceID;
	UINT32 uiSessionID;

	GETVALUE(uiInstanceID);
	GETVALUE(uiSessionID);

	
}
DEFINE_PACKET_END()
