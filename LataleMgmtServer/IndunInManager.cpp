#include "StdAfx.h"
#include ".\induninmanager.h"

CIndunInManager* CIndunInManager::m_pInstance = NULL;

CIndunInManager::CIndunInManager(void)
{
	Clear();
}

CIndunInManager::~CIndunInManager(void)
{
	Clear();
}

void CIndunInManager::Clear()
{
	for(STL_IndunInList_i it = m_stlIndunInList.begin(); it != m_stlIndunInList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlIndunInList.clear();
}

bool CIndunInManager::Add(UINT32 uiID, CIndunIn* pIndunIn)
{
	if(m_stlIndunInList.end() != m_stlIndunInList.find(uiID)) return false;
	STL_IndunInList_pr pr = m_stlIndunInList.insert(STL_IndunInList_vt(uiID, pIndunIn));
	if(!pr.second) return false;

	return true;
}

bool CIndunInManager::Delete(UINT32 uiID)
{
	STL_IndunInList_i it = m_stlIndunInList.find(uiID);
	if(it == m_stlIndunInList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlIndunInList.erase(uiID);

	return true;
}

CIndunIn* CIndunInManager::Find(UINT32 uiID)
{
	STL_IndunInList_i it = m_stlIndunInList.find(uiID);
	if(it == m_stlIndunInList.end()) return NULL;

	return (*it).second;
}

CIndunIn* CIndunInManager::Find(UINT8 byType, UINT32 uiLDTID, INT32 iGNum, UINT32 uiTeamID, INT32 iCharID)
{
	CIndunIn* pIndunIn = NULL;
	for(STL_IndunInList_i it = m_stlIndunInList.begin(); it != m_stlIndunInList.end(); ++it)
	{
		pIndunIn = (*it).second;
		if(pIndunIn)
		{
			if(INDUN_TYPE_GUILD == byType)
			{
				if(pIndunIn->GetData()->uiLDTID == uiLDTID
					&& pIndunIn->GetData()->iGuildNum == iGNum)
				{
					return pIndunIn;
				}
			}
			else if(INDUN_TYPE_SOLO == byType)
			{
				if(pIndunIn->GetData()->uiLDTID == uiLDTID
					&& pIndunIn->GetData()->iCharID == iCharID)
				{
					return pIndunIn;
				}
			}
			else if(INDUN_TYPE_TEAM == byType)
			{
				if(pIndunIn->GetData()->uiLDTID == uiLDTID
					&& pIndunIn->GetData()->uiTeamID == uiTeamID)
				{
					return pIndunIn;
				}

				// 2007.07.05 dhpark 팀인던은 팀원만 들어가도록 변경합니다.
				//if(0 == uiTeamID)
				//{
				//	if(pIndunIn->GetData()->uiLDTID == uiLDTID
				//		&& pIndunIn->GetData()->uiTeamID == uiTeamID
				//		&& pIndunIn->GetData()->iCharID == iCharID)
				//	{
				//		return pIndunIn;
				//	}
				//}
				//else
				//{
				//	if(pIndunIn->GetData()->uiLDTID == uiLDTID
				//		&& pIndunIn->GetData()->uiTeamID == uiTeamID)
				//	{
				//		return pIndunIn;
				//	}
				//}
			}
			else if(INDUN_TYPE_EVENT == byType)
			{
				if(pIndunIn->GetData()->uiLDTID == uiLDTID)
				{
					return pIndunIn;
				}
			}
			else if(INDUN_TYPE_GUILDINDUN == byType)
			{
				if(pIndunIn->GetData()->uiLDTID == uiLDTID
					&& pIndunIn->GetData()->iGuildNum == iGNum)
				{
					return pIndunIn;
				}
			}
		}
	}

	return NULL;
}

CIndunIn* CIndunInManager::Find(UINT8 byType, INT32 iGNum)
{
	CIndunIn* pIndunIn = NULL;
	for(STL_IndunInList_i it = m_stlIndunInList.begin(); it != m_stlIndunInList.end(); ++it)
	{
		pIndunIn = (*it).second;
		if(pIndunIn)
		{
			if(pIndunIn->GetData()->byType == byType && pIndunIn->GetData()->iGuildNum == iGNum)
			{
				return pIndunIn;
			}
		}
	}

	return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.05.10 dhpark
// Note		: 채널이 죽었을때 해당 채널에 생성된 인던을 인던입장관리자에서 제거합니다.
///////////////////////////////////////////////////////////////////////////////
void CIndunInManager::DisconnectServer(UINT16 wServerID)
{
	CIndunIn* pIndunIn = NULL;
	STL_IndunInList_i it = m_stlIndunInList.begin();
	while(it != m_stlIndunInList.end())
	{
		pIndunIn = (*it).second;
		if(pIndunIn)
		{
			if(pIndunIn->GetData()->wServerID == wServerID)
			{
				delete pIndunIn;
				it = m_stlIndunInList.erase(it);
				continue;
			}
		}
		++it;
	}
}

void CIndunInManager::CheckTimeout()
{
	static DWORD s_dwLastTime = GetTickCount();
	if(1*1000 > GetTickCount() - s_dwLastTime) return; // 현재는 1초간격으로 설정
	s_dwLastTime = GetTickCount();

	time_t tmCurrentTime;
	time(&tmCurrentTime);

	CIndunIn* pIndunIn = NULL;
	STL_IndunInList_i it = m_stlIndunInList.begin();
	while(it != m_stlIndunInList.end())
	{
		pIndunIn = (*it).second;
		if(pIndunIn)
		{
			if(INDUNIN_STATUS_RESERVE == pIndunIn->GetStatus() && tmCurrentTime > pIndunIn->GetReserveTime() + 60)
			{
				delete pIndunIn;
				it = m_stlIndunInList.erase(it);
				continue;
			}
		}
		++it;
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.10 dhpark
// Note		: 중복되지 않는 인던아이디를 가진 인던입장정보객체를 생성합니다.
///////////////////////////////////////////////////////////////////////////////
CIndunIn* CIndunInManager::New()
{
	CIndunIn* pIndunIn = new CIndunIn;
	if(!pIndunIn) return NULL;

	UINT32 uiID = pIndunIn->GetID();
	for(int i=0; i<10; i++) // 10번만 시도해보고 안되면 GG
	{
		CIndunIn* pDupID = Find(uiID);
		if(!pDupID)
		{
			return pIndunIn;
		}
		if(0xFFFF+1 == ++uiID) uiID = 1;
		pIndunIn->SetID(uiID); // s_uiNextID와 인던아이디를 갱신합니다.
	}
	delete pIndunIn;
	return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.12 dhpark
// Note		: MS재시작시 채널에서 보내온 인던입장정보추가
///////////////////////////////////////////////////////////////////////////////
bool CIndunInManager::Add(INDUNIN* pIndunInInfo)
{
	if(!pIndunInInfo) return false;
	if(0 == pIndunInInfo->uiID) return false;

	CIndunIn* pIndunIn = new CIndunIn;
	if(!pIndunIn) return false;

	pIndunIn->SetData(pIndunInInfo);
	pIndunIn->SetID(pIndunInInfo->uiID); // 인던아이디를 재설정하면서 s_uiNextID를 현재 아이디로 갱신합니다.
	pIndunIn->SetStatus(INDUNIN_STATUS_CREATE);

	return Add(pIndunIn->GetID(), pIndunIn);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.12 dhpark
// Note		: MS재시작시 채널에서 보내온 인던입장정보추가
///////////////////////////////////////////////////////////////////////////////
INT32 CIndunInManager::GetCount(UINT16 wServerID, UINT8 byType)
{
	INT32 iCnt = 0;
	CIndunIn* pIndunIn = NULL;
	for(STL_IndunInList_i it = m_stlIndunInList.begin(); it != m_stlIndunInList.end(); ++it)
	{
		pIndunIn = (*it).second;
		if(pIndunIn)
		{
			if(pIndunIn->GetData()->wServerID == wServerID && pIndunIn->GetData()->byType == byType)
			{
				++iCnt;
			}
		}
	}
	return iCnt;
}



void CIndunInManager::ViewData(CIndunIn* pIndunIn)
{
	UNREFERENCED_PARAMETER(pIndunIn);
#ifdef _DEBUG
	if(pIndunIn)
	{
		DebugPrint("uiID = %u, uiLDTID = %u, byType = %d    =========== \n", pIndunIn->GetID(), pIndunIn->GetData()->uiLDTID, pIndunIn->GetData()->byType);
		DebugPrint("iGuildNum = %d, uiTeamID = %u, iCharID = %d, wServerID = %d \n", pIndunIn->GetData()->iGuildNum, pIndunIn->GetData()->uiTeamID, pIndunIn->GetData()->iCharID, pIndunIn->GetData()->wServerID);
		DebugPrint("byStatus = %d, tmReserveTime = %I64d \n", pIndunIn->GetStatus(), pIndunIn->GetReserveTime());
	}
#endif
}

void CIndunInManager::Dump()
{
#ifdef _DEBUG
	DebugPrint("<-- CIndunInManager : Begin all dump -------------------------------------------\n");
	CIndunIn* pIndunIn = NULL;
	DebugPrint("m_stlIndunInList.size() = %d\n", m_stlIndunInList.size());
	for(STL_IndunInList_i it = m_stlIndunInList.begin(); it != m_stlIndunInList.end(); ++it)
	{
		pIndunIn = (*it).second;
		if(pIndunIn) ViewData(pIndunIn);
	}
	DebugPrint("--------------------------------------------- CIndunInManager : End all dump -->\n");
#endif
}

void CIndunInManager::Dump(CIndunIn* pIndunIn)
{
	UNREFERENCED_PARAMETER(pIndunIn);
#ifdef _DEBUG
	DebugPrint("<-- CIndunInManager : Begin dump -----------------------------------------------\n");
	if(pIndunIn) ViewData(pIndunIn);
	DebugPrint("------------------------------------------------- CIndunInManager : End dump -->\n");
#endif
}
