#include "StdAfx.h"
#include ".\pcmain.h"

#include "ServerMainThread.h"
#include "CPacketComposer.h"
#include "GlobalEventInfoList.h"
#include "GlobalEventManager.h"

extern CConnectorTS2MS	g_Connector2MS;


// 이벤트 적용명령
//TOOL_TA_GLOBALEVENT_START	= PI_SS_GLOBALEVENT,
// GLOBALEVENT stGlobalEvent;		// 적용할 이벤트정보
void CPCMain::SendPacket_TOOL_TA_GLOBALEVENT_START(GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_TA_GLOBALEVENT_START);
	objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(), objPacket.GetLength());
}

// 이벤트 종료명령
//TOOL_TA_GLOBALEVENT_END,
// GLOBALEVENT stGlobalEvent;		// 종료할 이벤트정보
void CPCMain::SendPacket_TOOL_TA_GLOBALEVENT_END(GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_TA_GLOBALEVENT_END);
	objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(), objPacket.GetLength());
}

// 예약된 전역이벤트리스트를 가져옵니다.
//TOOL_SC_GLOBALEVENT_RESERVELIST,
// INT32			iCnt;
// GLOBALEVENT		stGlobalEvent;
// ...
void CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_RESERVELIST(CSessionContext* pSessionContext, INT32 iCnt, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_SC_GLOBALEVENT_RESERVELIST);
	objPacket.PushBack(iCnt);
	for(int i=0; i<iCnt; i++)
	{
		objPacket.PushBack(&pGlobalEvent[i], sizeof(GLOBALEVENT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 적용된 전역이벤트리스트를 가져옵니다.
//TOOL_SC_GLOBALEVENT_APPLYLIST,
// INT32			iCnt;
// GLOBALEVENT		stGlobalEvent;
// ...
void CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_APPLYLIST(CSessionContext* pSessionContext, INT32 iCnt, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_SC_GLOBALEVENT_APPLYLIST);
	objPacket.PushBack(iCnt);
	for(int i=0; i<iCnt; i++)
	{
		objPacket.PushBack(&pGlobalEvent[i], sizeof(GLOBALEVENT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 게임서버에 실제 적용된 전역이벤트리스트를 가져옵니다.
//TOOL_TA_GLOBALEVENT_REALLIST,
void CPCMain::SendPacket_TOOL_TA_GLOBALEVENT_REALLIST(UINT uiSessionID)
{
	CPacketComposer objPacket(TOOL_TA_GLOBALEVENT_REALLIST);
	objPacket.PushBack(uiSessionID);
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(), objPacket.GetLength());
}

// 게임서버에 실제 적용된 전역이벤트리스트를 가져옵니다.
//TOOL_SC_GLOBALEVENT_REALLIST,
// UINT16			wWorldID;
// UINT16			wServerID;
// INT32			iCnt;
// GLOBALEVENT		stGlobalEvent;
// ...
void CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_REALLIST(CSessionContext* pSessionContext, UINT16 wWorldID, UINT16 wServerID, INT32 iCnt, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_SC_GLOBALEVENT_REALLIST);
	objPacket.PushBack(wWorldID);
	objPacket.PushBack(wServerID);
	objPacket.PushBack(iCnt);
	for(int i=0; i<iCnt; i++)
	{
		objPacket.PushBack(&pGlobalEvent[i], sizeof(GLOBALEVENT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 지엠툴로 전역이벤트를 예약합니다.
//TOOL_SC_GLOBALEVENT_RESERVE,
// GLOBAL_STRING_ID	uiErrorID;		// 에러코드
// GLOBALEVENT		stGlobalEvent;
void CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_SC_GLOBALEVENT_RESERVE);
	objPacket.PushBack(uiErrorID);
	if(0 == uiErrorID)
	{
		objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 예약된 전역이벤트를 삭제합니다.
//TOOL_SC_GLOBALEVENT_DELETE_RESERVE,
// GLOBAL_STRING_ID	uiErrorID;		// 에러코드
// GLOBALEVENT		stGlobalEvent;
void CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_DELETE_RESERVE(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_SC_GLOBALEVENT_DELETE_RESERVE);
	objPacket.PushBack(uiErrorID);
	if(0 == uiErrorID)
	{
		objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 적용된 전역이벤트를 삭제합니다.
//TOOL_SC_GLOBALEVENT_DELETE_APPLY,
// GLOBAL_STRING_ID	uiErrorID;		// 에러코드
// GLOBALEVENT		stGlobalEvent;
void CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_DELETE_APPLY(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_SC_GLOBALEVENT_DELETE_APPLY);
	objPacket.PushBack(uiErrorID);
	if(0 == uiErrorID)
	{
		objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}

// 적용된 이벤트 강제종료명령
//TOOL_TA_GLOBALEVENT_DELETE_APPLY,
// GLOBALEVENT stGlobalEvent;		// 종료할 이벤트정보
void CPCMain::SendPacket_TOOL_TA_GLOBALEVENT_DELETE_APPLY(GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_TA_GLOBALEVENT_DELETE_APPLY);
	objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(), objPacket.GetLength());
}

// 게임서버에 실제 적용된 이벤트 강제종료명령
//TOOL_TA_GLOBALEVENT_DELETE_REAL,
// GLOBALEVENT stGlobalEvent;		// 종료할 이벤트정보
void CPCMain::SendPacket_TOOL_TA_GLOBALEVENT_DELETE_REAL(UINT uiSessionID, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_TA_GLOBALEVENT_DELETE_REAL);
	objPacket.PushBack(uiSessionID);
	objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	g_Connector2MS.SendBufferEx(objPacket.GetBuffer(), objPacket.GetLength());
}

// 게임서버에 실제 적용된 전역이벤트를 삭제합니다.
//TOOL_SC_GLOBALEVENT_DELETE_REAL,
// GLOBAL_STRING_ID	uiErrorID;		// 에러코드
// GLOBALEVENT		stGlobalEvent;
void CPCMain::SendPacket_TOOL_SC_GLOBALEVENT_DELETE_REAL(CSessionContext* pSessionContext, GLOBAL_STRING_ID uiErrorID, GLOBALEVENT* pGlobalEvent)
{
	CPacketComposer objPacket(TOOL_SC_GLOBALEVENT_DELETE_REAL);
	objPacket.PushBack(uiErrorID);
	if(0 == uiErrorID)
	{
		objPacket.PushBack(pGlobalEvent, sizeof(GLOBALEVENT));
	}
	SENDPACKET_PLAINTEXT(objPacket);
}





////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.24 dhpark
// Note		: 예약된 전역이벤트리스트를 가져옵니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TOOL_CS_GLOBALEVENT_RESERVELIST(CSessionContext* pSessionContext)
{
	INT32 iCnt = 0, iTotalCnt = 0;
	GLOBALEVENT arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,};

	STL_GlobalEventList* pSTL = GetGlobalEventMgr()->GetSTL_ReserveEventList();
	if(!pSTL) return;

	for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		iTotalCnt++;
		arrGlobalEvent[iCnt++] = (*it).second;
		if(MAX_GLOBALEVENT_PERPACKET <= iCnt)
		{
			SendPacket_TOOL_SC_GLOBALEVENT_RESERVELIST(pSessionContext, iCnt, arrGlobalEvent);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		SendPacket_TOOL_SC_GLOBALEVENT_RESERVELIST(pSessionContext, iCnt, arrGlobalEvent);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GLOBALEVENT_RESERVELIST]{%s}[%u] : %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iTotalCnt);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.24 dhpark
// Note		: 적용된 전역이벤트리스트를 가져옵니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TOOL_CS_GLOBALEVENT_APPLYLIST(CSessionContext* pSessionContext)
{
	INT32 iCnt = 0, iTotalCnt = 0;
	GLOBALEVENT arrGlobalEvent[MAX_GLOBALEVENT_PERPACKET] = {0,};

	STL_GlobalEventList* pSTL = GetGlobalEventMgr()->GetSTL_ApplyEventList();
	if(!pSTL) return;

	for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		iTotalCnt++;
		arrGlobalEvent[iCnt++] = (*it).second;
		if(MAX_GLOBALEVENT_PERPACKET <= iCnt)
		{
			SendPacket_TOOL_SC_GLOBALEVENT_APPLYLIST(pSessionContext, iCnt, arrGlobalEvent);
			iCnt = 0;
		}
	}

	// 아무것도 없어도 패킷은 보내야합니다.
	if(0 < iCnt || 0 == iTotalCnt)
	{
		SendPacket_TOOL_SC_GLOBALEVENT_APPLYLIST(pSessionContext, iCnt, arrGlobalEvent);
	}

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GLOBALEVENT_APPLYLIST]{%s}[%u] : %d \n", szIPAddress, pSessionContext->GetUserID(), 
		iTotalCnt);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.24 dhpark
// Note		: 게임서버에 실제 적용된 전역이벤트리스트를 가져옵니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TOOL_CS_GLOBALEVENT_REALLIST(CSessionContext* pSessionContext)
{
	SendPacket_TOOL_TA_GLOBALEVENT_REALLIST(pSessionContext->GetSessionID());

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GLOBALEVENT_REALLIST]{%s}[%u] \n", szIPAddress, pSessionContext->GetUserID());
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.27 dhpark
// Note		: 지엠툴로 전역이벤트를 예약합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TOOL_CS_GLOBALEVENT_RESERVE(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent)
{
	GLOBAL_STRING_ID uiErrorID = 0;

	// 예약된 전역이벤트 검사.(PortalID)
	if(!CheckReserveListForReserve_PortalID(pGlobalEvent))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TOOL_CS_GLOBALEVENT_RESERVE() -- if(!CheckReserveListForReserve_PortalID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiID = %u \n", pGlobalEvent->uiID);
		SC_ERROR(szError);

		uiErrorID = 8000009; // Portal is overlapping
		SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);
		return;
	}

	// 예약된 전역이벤트 검사.(NPCID)
	if(!CheckReserveListForReserve_NPCID(pGlobalEvent))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TOOL_CS_GLOBALEVENT_RESERVE() -- if(!CheckReserveListForReserve_NPCID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiID = %u \n", pGlobalEvent->uiID);
		SC_ERROR(szError);

		uiErrorID = 8000010; // NPC is overlapping
		SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);
		return;
	}

	// 적용된 전역이벤트 검사.(PortalID)
	if(!CheckApplyListForReserve_PortalID(pGlobalEvent))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TOOL_CS_GLOBALEVENT_RESERVE() -- if(!CheckApplyListForReserve_PortalID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiID = %u \n", pGlobalEvent->uiID);
		SC_ERROR(szError);

		uiErrorID = 8000009; // Portal is overlapping
		SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);
		return;
	}

	// 적용된 전역이벤트 검사.(NPCID)
	if(!CheckApplyListForReserve_NPCID(pGlobalEvent))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TOOL_CS_GLOBALEVENT_RESERVE() -- if(!CheckApplyListForReserve_NPCID()) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiID = %u \n", pGlobalEvent->uiID);
		SC_ERROR(szError);

		uiErrorID = 8000010; // NPC is overlapping
		SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);
		return;
	}

	// 예약된 이벤트에 추가
	pGlobalEvent->uiID = GetGlobalEventMgr()->GetNextID();
	if(!GetGlobalEventMgr()->AddReserveEvent(pGlobalEvent->uiID, pGlobalEvent))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TOOL_CS_GLOBALEVENT_RESERVE() -- if(!GetGlobalEventMgr()->AddReserveEvent()) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiID = %u \n", pGlobalEvent->uiID);
		SC_ERROR(szError);

		uiErrorID = DEFAULT_ERROR_ID;
		SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);
		return;
	}

	// 성공송신
	uiErrorID = 0;
	SendPacket_TOOL_SC_GLOBALEVENT_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GLOBALEVENT_RESERVE]{%s}[%u] : %u, %u, %d, %d, %d, %s, %04d-%02d-%02d %02d:%02d, %04d-%02d-%02d %02d:%02d, %u, %u, %u, %u, %u, %u, %u \n", szIPAddress, pSessionContext->GetUserID(), 
		pGlobalEvent->uiID,
		pGlobalEvent->uiLDTID,
		pGlobalEvent->wWorldID,
		pGlobalEvent->wServerID,
		pGlobalEvent->byCommanderType,
		pGlobalEvent->szCommander,
		pGlobalEvent->stStartTime.wYear,
		pGlobalEvent->stStartTime.wMonth,
		pGlobalEvent->stStartTime.wDay,
		pGlobalEvent->stStartTime.wHour,
		pGlobalEvent->stStartTime.wMinute,
		pGlobalEvent->stEndTime.wYear,
		pGlobalEvent->stEndTime.wMonth,
		pGlobalEvent->stEndTime.wDay,
		pGlobalEvent->stEndTime.wHour,
		pGlobalEvent->stEndTime.wMinute,
		pGlobalEvent->uiExpRate,
		pGlobalEvent->uiItemDropRate,
		pGlobalEvent->uiElyRate,
		pGlobalEvent->uiItemRareRate,
		pGlobalEvent->uiPortalID,
		pGlobalEvent->uiMaxUseCnt,
		pGlobalEvent->uiNPCID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.27 dhpark
// Note		: 적용된 전역이벤트를 삭제합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TOOL_CS_GLOBALEVENT_DELETE_RESERVE(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent)
{
	GLOBAL_STRING_ID uiErrorID = 0;

	// 삭제
	if(!GetGlobalEventMgr()->DeleteReserveEvent(pGlobalEvent->uiID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TOOL_CS_GLOBALEVENT_DELETE_RESERVE() -- if(!GetGlobalEventMgr()->DeleteReserveEvent()) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiID = %u \n", pGlobalEvent->uiID);
		SC_ERROR(szError);

		uiErrorID = 8000027; // event is null [Tool Server - Reserve]
		SendPacket_TOOL_SC_GLOBALEVENT_DELETE_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);
		return;
	}

	// 성공송신
	uiErrorID = 0;
	SendPacket_TOOL_SC_GLOBALEVENT_DELETE_RESERVE(pSessionContext, uiErrorID, pGlobalEvent);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GLOBALEVENT_DELETE_RESERVE]{%s}[%u] : %u, %u, %d, %d, %d, %s, %04d-%02d-%02d %02d:%02d, %04d-%02d-%02d %02d:%02d, %u, %u, %u, %u, %u, %u, %u \n", szIPAddress, pSessionContext->GetUserID(), 
		pGlobalEvent->uiID,
		pGlobalEvent->uiLDTID,
		pGlobalEvent->wWorldID,
		pGlobalEvent->wServerID,
		pGlobalEvent->byCommanderType,
		pGlobalEvent->szCommander,
		pGlobalEvent->stStartTime.wYear,
		pGlobalEvent->stStartTime.wMonth,
		pGlobalEvent->stStartTime.wDay,
		pGlobalEvent->stStartTime.wHour,
		pGlobalEvent->stStartTime.wMinute,
		pGlobalEvent->stEndTime.wYear,
		pGlobalEvent->stEndTime.wMonth,
		pGlobalEvent->stEndTime.wDay,
		pGlobalEvent->stEndTime.wHour,
		pGlobalEvent->stEndTime.wMinute,
		pGlobalEvent->uiExpRate,
		pGlobalEvent->uiItemDropRate,
		pGlobalEvent->uiElyRate,
		pGlobalEvent->uiItemRareRate,
		pGlobalEvent->uiPortalID,
		pGlobalEvent->uiMaxUseCnt,
		pGlobalEvent->uiNPCID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.27 dhpark
// Note		: 예약된 전역이벤트를 삭제합니다.
//			: 이미 적용된것이므로 게임서버에 이벤트종료 명령도 보냅니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TOOL_CS_GLOBALEVENT_DELETE_APPLY(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent)
{
	GLOBAL_STRING_ID uiErrorID = 0;

	// 삭제
	if(!GetGlobalEventMgr()->DeleteApplyEvent(pGlobalEvent->uiID))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TOOL_CS_GLOBALEVENT_DELETE_APPLY() -- if(!GetGlobalEventMgr()->DeleteApplyEvent()) \n");
		SC_ERROR(szError);
		sprintf(szError, "   uiID = %u \n", pGlobalEvent->uiID);
		SC_ERROR(szError);

		uiErrorID = 8000026; // event is null [Tool Server - Active]
		SendPacket_TOOL_SC_GLOBALEVENT_DELETE_APPLY(pSessionContext, uiErrorID, pGlobalEvent);
		return;
	}

	// 이벤트 종료 명령보내기
	SendPacket_TOOL_TA_GLOBALEVENT_DELETE_APPLY(pGlobalEvent);

	// 성공송신
	uiErrorID = 0;
	SendPacket_TOOL_SC_GLOBALEVENT_DELETE_APPLY(pSessionContext, uiErrorID, pGlobalEvent);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GLOBALEVENT_DELETE_APPLY]{%s}[%u] : %u, %u, %d, %d, %d, %s, %04d-%02d-%02d %02d:%02d, %04d-%02d-%02d %02d:%02d, %u, %u, %u, %u, %u, %u, %u \n", szIPAddress, pSessionContext->GetUserID(), 
		pGlobalEvent->uiID,
		pGlobalEvent->uiLDTID,
		pGlobalEvent->wWorldID,
		pGlobalEvent->wServerID,
		pGlobalEvent->byCommanderType,
		pGlobalEvent->szCommander,
		pGlobalEvent->stStartTime.wYear,
		pGlobalEvent->stStartTime.wMonth,
		pGlobalEvent->stStartTime.wDay,
		pGlobalEvent->stStartTime.wHour,
		pGlobalEvent->stStartTime.wMinute,
		pGlobalEvent->stEndTime.wYear,
		pGlobalEvent->stEndTime.wMonth,
		pGlobalEvent->stEndTime.wDay,
		pGlobalEvent->stEndTime.wHour,
		pGlobalEvent->stEndTime.wMinute,
		pGlobalEvent->uiExpRate,
		pGlobalEvent->uiItemDropRate,
		pGlobalEvent->uiElyRate,
		pGlobalEvent->uiItemRareRate,
		pGlobalEvent->uiPortalID,
		pGlobalEvent->uiMaxUseCnt,
		pGlobalEvent->uiNPCID);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.27 dhpark
// Note		: 게임서버에 실제 적용된 전역이벤트를 삭제합니다.
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TOOL_CS_GLOBALEVENT_DELETE_REAL(CSessionContext* pSessionContext, GLOBALEVENT* pGlobalEvent)
{
	GLOBAL_STRING_ID uiErrorID = 0;

	// 이벤트 종료 명령보내기
	SendPacket_TOOL_TA_GLOBALEVENT_DELETE_REAL(pSessionContext->GetSessionID(), pGlobalEvent);

	// 로그(현재는 파일에만)
	TCHAR szIPAddress[LEN_IP] = "127.0.0.1";
	u_short usPort = 0;
	GetPeerInfo(pSessionContext->GetSocketHandle(),szIPAddress,usPort);
	Log_Tool("[TOOL_CS_GLOBALEVENT_DELETE_REAL]{%s}[%u] : %u, %u, %d, %d, %d, %s, %04d-%02d-%02d %02d:%02d, %04d-%02d-%02d %02d:%02d, %u, %u, %u, %u, %u, %u, %u \n", szIPAddress, pSessionContext->GetUserID(), 
		pGlobalEvent->uiID,
		pGlobalEvent->uiLDTID,
		pGlobalEvent->wWorldID,
		pGlobalEvent->wServerID,
		pGlobalEvent->byCommanderType,
		pGlobalEvent->szCommander,
		pGlobalEvent->stStartTime.wYear,
		pGlobalEvent->stStartTime.wMonth,
		pGlobalEvent->stStartTime.wDay,
		pGlobalEvent->stStartTime.wHour,
		pGlobalEvent->stStartTime.wMinute,
		pGlobalEvent->stEndTime.wYear,
		pGlobalEvent->stEndTime.wMonth,
		pGlobalEvent->stEndTime.wDay,
		pGlobalEvent->stEndTime.wHour,
		pGlobalEvent->stEndTime.wMinute,
		pGlobalEvent->uiExpRate,
		pGlobalEvent->uiItemDropRate,
		pGlobalEvent->uiElyRate,
		pGlobalEvent->uiItemRareRate,
		pGlobalEvent->uiPortalID,
		pGlobalEvent->uiMaxUseCnt,
		pGlobalEvent->uiNPCID);
}







///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.20 dhpark
// Note		: 전역이벤트용 날짜검사규칙
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckGlobalEventDateTime(INT32 iYear, INT32 iMonth, INT32 iDay, INT32 iHour, INT32 iMinute)
{
	// 범위 검사
	if(1700 > iYear || 9999 < iYear
		|| 1 > iMonth || 12 < iMonth
		|| 1 > iDay || 31 < iDay
		|| 0 > iHour || 23 < iHour
		|| 0 > iMinute || 59 < iMinute) return false;

	// 정상적인 날짜인지 검사
	if(!CheckDate(iYear, iMonth, iDay)) return false;

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.20 dhpark
// Note		: 시작일시와 종료일시 검사 / 비교
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckGlobalEventDateTime(INT32 iStartYear, INT32 iStartMonth, INT32 iStartDay, INT32 iStartHour, INT32 iStartMinute, INT32 iEndYear, INT32 iEndMonth, INT32 iEndDay, INT32 iEndHour, INT32 iEndMinute)
{
	if(!CheckGlobalEventDateTime(iStartYear, iStartMonth, iStartDay, iStartHour, iStartMinute)) return false;
	if(!CheckGlobalEventDateTime(iEndYear, iEndMonth, iEndDay, iEndHour, iEndMinute)) return false;

	// 시작일시가 종료일시의 차를 검사합니다.
	INT64 iDiffDate = DiffDateTime(iStartYear, iStartMonth, iStartDay, iStartHour, iStartMinute, iEndYear, iEndMonth, iEndDay, iEndHour, iEndMinute);
	if(GLOBALEVENT_MIN_DATEDIFF > iDiffDate || GLOBALEVENT_MAX_DATEDIFF < iDiffDate) return false;

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.29 dhpark
// Note		: 예약시 예약된 이벤트리스트를 검사하여 맵이벤트가 중복되는지 검사(PortalID)
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckReserveListForReserve_PortalID(GLOBALEVENT* pGlobalEvent)
{
	// PortalID가 0이면 검사패스
	if(0 == pGlobalEvent->uiPortalID) return true;

	GLOBALEVENT stGlobalEvent = {0,};
	STL_GlobalEventList* pSTL = GetGlobalEventMgr()->GetSTL_ReserveEventList();
	if(!pSTL) return false;

	for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		stGlobalEvent = (*it).second;
		if(pGlobalEvent->uiPortalID == stGlobalEvent.uiPortalID)
		{
			// 시간대 검사. 겹치는 시간대에 발생하는 이벤트인 경우인지 검사
			if(0 < DiffDateTime(&pGlobalEvent->stStartTime, &stGlobalEvent.stEndTime)
				&& 0 < DiffDateTime(&stGlobalEvent.stStartTime, &pGlobalEvent->stEndTime))
			{
				return false;
			}
		}
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.29 dhpark
// Note		: 예약시 예약된 이벤트리스트를 검사하여 맵이벤트가 중복되는지 검사(NPCID)
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckReserveListForReserve_NPCID(GLOBALEVENT* pGlobalEvent)
{
	// NPCID가 0이면 검사패스
	if(0 == pGlobalEvent->uiNPCID) return true;

	GLOBALEVENT stGlobalEvent = {0,};
	STL_GlobalEventList* pSTL = GetGlobalEventMgr()->GetSTL_ReserveEventList();
	if(!pSTL) return false;

	for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		stGlobalEvent = (*it).second;
		if(pGlobalEvent->uiNPCID == stGlobalEvent.uiNPCID)
		{
			// 시간대 검사. 겹치는 시간대에 발생하는 이벤트인 경우인지 검사
			if(0 < DiffDateTime(&pGlobalEvent->stStartTime, &stGlobalEvent.stEndTime)
				&& 0 < DiffDateTime(&stGlobalEvent.stStartTime, &pGlobalEvent->stEndTime))
			{
				return false;
			}
		}
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.29 dhpark
// Note		: 예약시 적용된 이벤트리스트를 검사하여 맵이벤트가 중복되는지 검사(PortalID)
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckApplyListForReserve_PortalID(GLOBALEVENT* pGlobalEvent)
{
	// PortalID가 0이면 검사패스
	if(0 == pGlobalEvent->uiPortalID) return true;

	GLOBALEVENT stGlobalEvent = {0,};
	STL_GlobalEventList* pSTL = GetGlobalEventMgr()->GetSTL_ApplyEventList();
	if(!pSTL) return false;

	for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		stGlobalEvent = (*it).second;
		if(pGlobalEvent->uiPortalID == stGlobalEvent.uiPortalID)
		{
			// 시간대 검사. 겹치는 시간대에 발생하는 이벤트인 경우인지 검사
			if(0 < DiffDateTime(&pGlobalEvent->stStartTime, &stGlobalEvent.stEndTime)
				&& 0 < DiffDateTime(&stGlobalEvent.stStartTime, &pGlobalEvent->stEndTime))
			{
				return false;
			}
		}
	}

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.29 dhpark
// Note		: 예약시 예약된 이벤트리스트를 검사하여 맵이벤트가 중복되는지 검사(NPCID)
///////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckApplyListForReserve_NPCID(GLOBALEVENT* pGlobalEvent)
{
	// NPCID가 0이면 검사패스
	if(0 == pGlobalEvent->uiNPCID) return true;

	GLOBALEVENT stGlobalEvent = {0,};
	STL_GlobalEventList* pSTL = GetGlobalEventMgr()->GetSTL_ApplyEventList();
	if(!pSTL) return false;

	for(STL_GlobalEventList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		stGlobalEvent = (*it).second;
		if(pGlobalEvent->uiNPCID == stGlobalEvent.uiNPCID)
		{
			// 시간대 검사. 겹치는 시간대에 발생하는 이벤트인 경우인지 검사
			if(0 < DiffDateTime(&pGlobalEvent->stStartTime, &stGlobalEvent.stEndTime)
				&& 0 < DiffDateTime(&stGlobalEvent.stStartTime, &pGlobalEvent->stEndTime))
			{
				return false;
			}
		}
	}

	return true;
}
