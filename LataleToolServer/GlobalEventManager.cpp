#include "StdAfx.h"
#include ".\globaleventmanager.h"

#include "PCMain.h"
#include "GlobalEventInfoList.h"

CGlobalEventManager* CGlobalEventManager::m_pInstance = NULL;

CGlobalEventManager::CGlobalEventManager(void)
{
	m_uiNextID = 0;
	Clear();
}

CGlobalEventManager::~CGlobalEventManager(void)
{
	Clear();
}

void CGlobalEventManager::Clear()
{
	m_stlApplyEventList.clear();
	m_stlReserveEventList.clear();
}

bool CGlobalEventManager::Init()
{
	Clear();

	GLOBALEVENTINFO* pGlobalEventInfo = NULL;
	STL_GlobalEventInfoList* pSTL = GetGlobalEventInfoList()->GetSTL();
	for(STL_GlobalEventInfoList_i it = pSTL->begin(); it != pSTL->end(); ++it)
	{
		pGlobalEventInfo = (*it).second;
		if(pGlobalEventInfo)
		{
			// 종료시간을 검사하여 현재시간보다 미래면 예약리스트에 추가합니다.
			// 진행중이어야 하는것은 Process()에서 진행리스트에 추가하면서 게임서버들에게 진행명령을 합니다.
			SYSTEMTIME stCurTime = {0,}, stEndTime = {0,};

			// 현재시간
			GetLocalTime(&stCurTime);
			stCurTime.wSecond = stCurTime.wMilliseconds = 0; // 초,ms는 0으로 맞춥니다. DiffDateTime()내부에서도 0으로 초기화됩니다.

			// 이벤트 종료시간
			stEndTime.wYear = (UINT16)pGlobalEventInfo->iEnd_Year;
			stEndTime.wMonth = (UINT16)pGlobalEventInfo->iEnd_Month;
			stEndTime.wDay = (UINT16)pGlobalEventInfo->iEnd_Day;
			stEndTime.wHour = (UINT16)pGlobalEventInfo->iEnd_Hour;
			stEndTime.wMinute = (UINT16)pGlobalEventInfo->iEnd_Minute;

			// 비교
			INT64 iDiffTime = CPCMain::DiffDateTime(&stCurTime, &stEndTime);
			if(0 < iDiffTime)
			{
				GLOBALEVENT stGlobalEvent = {0,};
				stGlobalEvent.uiID = GetNextID();
				stGlobalEvent.uiLDTID = pGlobalEventInfo->uiGlobalEventID;
				stGlobalEvent.wWorldID = (UINT16)pGlobalEventInfo->iWorldID;
				stGlobalEvent.wServerID = (UINT16)pGlobalEventInfo->iServerID;
				stGlobalEvent.byCommanderType = (UINT8)GLOBALEVENT_COMMANDTYPE_SYSTEM;
				strcpy(stGlobalEvent.szCommander, "SYSTEM");
				stGlobalEvent.stStartTime.wYear = (UINT16)pGlobalEventInfo->iStart_Year;
				stGlobalEvent.stStartTime.wMonth = (UINT16)pGlobalEventInfo->iStart_Month;
				stGlobalEvent.stStartTime.wDay = (UINT16)pGlobalEventInfo->iStart_Day;
				stGlobalEvent.stStartTime.wHour = (UINT16)pGlobalEventInfo->iStart_Hour;
				stGlobalEvent.stStartTime.wMinute = (UINT16)pGlobalEventInfo->iStart_Minute;
				stGlobalEvent.stEndTime.wYear = (UINT16)pGlobalEventInfo->iEnd_Year;
				stGlobalEvent.stEndTime.wMonth = (UINT16)pGlobalEventInfo->iEnd_Month;
				stGlobalEvent.stEndTime.wDay = (UINT16)pGlobalEventInfo->iEnd_Day;
				stGlobalEvent.stEndTime.wHour = (UINT16)pGlobalEventInfo->iEnd_Hour;
				stGlobalEvent.stEndTime.wMinute = (UINT16)pGlobalEventInfo->iEnd_Minute;
				stGlobalEvent.uiExpRate = pGlobalEventInfo->iExpRate;
				stGlobalEvent.uiItemDropRate = pGlobalEventInfo->iItemDropRate;
				stGlobalEvent.uiElyRate = pGlobalEventInfo->iElyRate;
				stGlobalEvent.uiItemRareRate = pGlobalEventInfo->iItemRareRate;
				stGlobalEvent.uiPortalID = pGlobalEventInfo->iPortalID;
				stGlobalEvent.uiMaxUseCnt = pGlobalEventInfo->iMaxUseCnt;
				stGlobalEvent.uiNPCID = pGlobalEventInfo->iNPCID;

				if(!AddReserveEvent(stGlobalEvent.uiID, &stGlobalEvent))
				{
					char szError[512] = {0,};
					sprintf(szError, "CGlobalEventManager::Init() -- if(!AddReserveEvent()) \n");
					SC_ERROR(szError);
					sprintf(szError, "   uiID = %u \n", stGlobalEvent.uiID);
					SC_ERROR(szError);
					
					// 중요하지 않다고 생각되어서 continue 합니다. 문제가 되면 GetNextID() 분석 요망.
					continue;
				}
			}
		}
	}

	return true;
}

bool CGlobalEventManager::AddApplyEvent(UINT32 uiGlobalEventID, GLOBALEVENT* pGlobalEvent)
{
	if(0 == uiGlobalEventID || !pGlobalEvent) return false;

	if(m_stlApplyEventList.end() != m_stlApplyEventList.find(uiGlobalEventID)) return false;
	STL_GlobalEventList_pr pr = m_stlApplyEventList.insert(STL_GlobalEventList_vt(uiGlobalEventID, *pGlobalEvent));
	if(!pr.second) return false;

	return true;
}

bool CGlobalEventManager::DeleteApplyEvent(UINT32 uiGlobalEventID)
{
	STL_GlobalEventList_i it = m_stlApplyEventList.find(uiGlobalEventID);
	if(it == m_stlApplyEventList.end()) return false;
	m_stlApplyEventList.erase(uiGlobalEventID);

	return true;
}

bool CGlobalEventManager::AddReserveEvent(UINT32 uiGlobalEventID, GLOBALEVENT* pGlobalEvent)
{
	if(0 == uiGlobalEventID || !pGlobalEvent) return false;

	if(m_stlReserveEventList.end() != m_stlReserveEventList.find(uiGlobalEventID)) return false;
	STL_GlobalEventList_pr pr = m_stlReserveEventList.insert(STL_GlobalEventList_vt(uiGlobalEventID, *pGlobalEvent));
	if(!pr.second) return false;

	return true;
}

bool CGlobalEventManager::DeleteReserveEvent(UINT32 uiGlobalEventID)
{
	STL_GlobalEventList_i it = m_stlReserveEventList.find(uiGlobalEventID);
	if(it == m_stlReserveEventList.end()) return false;
	m_stlReserveEventList.erase(uiGlobalEventID);

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.20 dhpark
// Note		: 이벤트의 종료와 시작을 결정합니다.
///////////////////////////////////////////////////////////////////////////////
void CGlobalEventManager::Process()
{
	static DWORD s_dwLastTime = GetTickCount();
	//if(1*60*1000 > GetTickCount() - s_dwLastTime) return; // 현재는 1분간격으로 설정
	if(10*1000 > GetTickCount() - s_dwLastTime) return; // 테스트용 10초
	s_dwLastTime = GetTickCount();

	// 현재시간
	SYSTEMTIME stCurTime = {0,};
	GetLocalTime(&stCurTime);
	stCurTime.wSecond = stCurTime.wMilliseconds = 0; // 초,ms는 0으로 맞춥니다. DiffDateTime()내부에서도 0으로 초기화됩니다.

	// 적용된 이벤트 종료처리
	for(STL_GlobalEventList_i it = m_stlApplyEventList.begin(); it != m_stlApplyEventList.end();)
	{
		GLOBALEVENT stGlobalEvent = ((*it).second);
		// 종료시간을 검사하여 종료처리합니다.
		INT64 iDiffTime = CPCMain::DiffDateTime(&stCurTime, &stGlobalEvent.stEndTime);
		if(0 >= iDiffTime)
		{
			// 이벤트 종료 명령보내기
			CPCMain::SendPacket_TOOL_TA_GLOBALEVENT_END(&stGlobalEvent);

			// 적용이벤트 관리자에서 제거
			it = m_stlApplyEventList.erase(it);
			continue;
		}
		++it;
	}

	// 예약된 이벤트 시작처리
	for(STL_GlobalEventList_i it = m_stlReserveEventList.begin(); it != m_stlReserveEventList.end();)
	{
		GLOBALEVENT stGlobalEvent = ((*it).second);
		// 시작시간과 종료시간을 검사하여 적용처리/폐기처리합니다.
		INT64 iDiffTime = CPCMain::DiffDateTime(&stCurTime, &stGlobalEvent.stStartTime);
		if(0 >= iDiffTime)
		{
			// 종료시간이 현재시간보다 미래면 이벤트적용처리합니다. 혹시라도 과거면 폐기됩니다.
			iDiffTime = CPCMain::DiffDateTime(&stCurTime, &stGlobalEvent.stEndTime);
			if(0 < iDiffTime)
			{
				// 적용이벤트 관리자에 추가
				if(AddApplyEvent(stGlobalEvent.uiID, &stGlobalEvent))
				{
					// 이벤트 시작 명령보내기
					CPCMain::SendPacket_TOOL_TA_GLOBALEVENT_START(&stGlobalEvent);
				}
			}

			// 예약이벤트 관리자에서 제거
			it = m_stlReserveEventList.erase(it);
			continue;
		}
		++it;
	}
}
