///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.28 dhpark
// Note		: 전역함수들의 묶음
///////////////////////////////////////////////////////////////////////////////
#pragma once

#include "GlobalDefines_Share.h"
//#include "GlobalEventManager.h"

class CPacketComposer;

class CPCMain
{
public:
	CPCMain(void);
	~CPCMain(void);

public:
	///////////////////////////////////////////////////////////////////////////
	//
	// Common
	//
	static bool CheckDate(int iYear, int iMonth, int iDay);
	static INT64 DiffDateTime(INT32 iStartYear, INT32 iStartMonth, INT32 iStartDay, INT32 iStartHour, INT32 iStartMinute, INT32 iEndYear, INT32 iEndMonth, INT32 iEndDay, INT32 iEndHour, INT32 iEndMinute);
	static INT64 DiffDateTime(SYSTEMTIME* pStartTime, SYSTEMTIME* pEndTime);
	//
	// Common
	//
	///////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////
	//
	// GlobalEvent
	//
	static void SendPacket_TOOL_TA_GLOBALEVENT_START(GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_TA_GLOBALEVENT_END(GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_SC_GLOBALEVENT_RESERVELIST(CSessionContext* pSessionContext, INT32 iCnt, GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_SC_GLOBALEVENT_APPLYLIST(CSessionContext* pSessionContext, INT32 iCnt, GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_TA_GLOBALEVENT_REALLIST(UINT uiSessionID);
	static void SendPacket_TOOL_SC_GLOBALEVENT_REALLIST(CSessionContext* pSessionContext, UINT16 wWorldID, UINT16 wServerID, INT32 iCnt, GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_SC_GLOBALEVENT_DELETE_RESERVE(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_SC_GLOBALEVENT_DELETE_APPLY(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_TA_GLOBALEVENT_DELETE_APPLY(GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_TA_GLOBALEVENT_DELETE_REAL(UINT uiSessionID, GLOBALEVENT* pGlobalEvent);
	static void SendPacket_TOOL_SC_GLOBALEVENT_DELETE_REAL(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent);

	static void Proc_TOOL_CS_GLOBALEVENT_RESERVELIST(CSessionContext* pSessionContext);
	static void Proc_TOOL_CS_GLOBALEVENT_APPLYLIST(CSessionContext* pSessionContext);
	static void Proc_TOOL_CS_GLOBALEVENT_REALLIST(CSessionContext* pSessionContext);
	static void Proc_TOOL_CS_GLOBALEVENT_RESERVE(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent);
	static void Proc_TOOL_CS_GLOBALEVENT_DELETE_RESERVE(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent);
	static void Proc_TOOL_CS_GLOBALEVENT_DELETE_APPLY(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent);
	static void Proc_TOOL_CS_GLOBALEVENT_DELETE_REAL(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent);

	static bool CheckGlobalEventDateTime(INT32 iYear, INT32 iMonth, INT32 iDay, INT32 iHour, INT32 iMinute);
	static bool CheckGlobalEventDateTime(INT32 iStartYear, INT32 iStartMonth, INT32 iStartDay, INT32 iStartHour, INT32 iStartMinute, INT32 iEndYear, INT32 iEndMonth, INT32 iEndDay, INT32 iEndHour, INT32 iEndMinute);
	static bool CheckReserveListForReserve_PortalID(GLOBALEVENT* pGlobalEvent);
	static bool CheckReserveListForReserve_NPCID(GLOBALEVENT* pGlobalEvent);
	static bool CheckApplyListForReserve_PortalID(GLOBALEVENT* pGlobalEvent);
	static bool CheckApplyListForReserve_NPCID(GLOBALEVENT* pGlobalEvent);
	//
	// GlobalEvent
	//
	///////////////////////////////////////////////////////////////////////////

};
