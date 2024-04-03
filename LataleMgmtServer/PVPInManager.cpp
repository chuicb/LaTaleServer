#include "StdAfx.h"
#include ".\pvpinmanager.h"

CPVPInManager* CPVPInManager::m_pInstance = NULL;

CPVPInManager::CPVPInManager(void)
{
	Clear();
}

CPVPInManager::~CPVPInManager(void)
{
	Clear();
}

void CPVPInManager::Clear()
{
	for(STL_PVPInList_i it = m_stlPVPInList.begin(); it != m_stlPVPInList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlPVPInList.clear();
}

bool CPVPInManager::Add(UINT32 uiID, CPVPIn* pPVPIn)
{
	if(m_stlPVPInList.end() != m_stlPVPInList.find(uiID)) return false;
	STL_PVPInList_pr pr = m_stlPVPInList.insert(STL_PVPInList_vt(uiID, pPVPIn));
	if(!pr.second) return false;

	return true;
}

bool CPVPInManager::Delete(UINT32 uiID)
{
	STL_PVPInList_i it = m_stlPVPInList.find(uiID);
	if(it == m_stlPVPInList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlPVPInList.erase(uiID);

	return true;
}

CPVPIn* CPVPInManager::Find(UINT32 uiID)
{
	STL_PVPInList_i it = m_stlPVPInList.find(uiID);
	if(it == m_stlPVPInList.end()) return NULL;

	return (*it).second;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: 채널이 죽었을때 해당 채널에 생성된 PVP인던을 PVP인던입장관리자에서 제거합니다.
///////////////////////////////////////////////////////////////////////////////
void CPVPInManager::DisconnectServer(UINT16 wServerID)
{
	CPVPIn* pPVPIn = NULL;
	STL_PVPInList_i it = m_stlPVPInList.begin();
	while(it != m_stlPVPInList.end())
	{
		pPVPIn = (*it).second;
		if(pPVPIn)
		{
			if(pPVPIn->GetData()->wServerID == wServerID)
			{
				delete pPVPIn;
				it = m_stlPVPInList.erase(it);
				continue;
			}
		}
		++it;
	}
}

void CPVPInManager::CheckTimeout()
{
	static DWORD s_dwLastTime = GetTickCount();
	if(1*1000 > GetTickCount() - s_dwLastTime) return; // 현재는 1초간격으로 설정
	s_dwLastTime = GetTickCount();

	time_t tmCurrentTime;
	time(&tmCurrentTime);

	CPVPIn* pPVPIn = NULL;
	STL_PVPInList_i it = m_stlPVPInList.begin();
	while(it != m_stlPVPInList.end())
	{
		pPVPIn = (*it).second;
		if(pPVPIn)
		{
			if(PVPIN_STATUS_RESERVE == pPVPIn->GetStatus() && tmCurrentTime > pPVPIn->GetReserveTime() + 60)
			{
				delete pPVPIn;
				it = m_stlPVPInList.erase(it);
				continue;
			}
		}
		++it;
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: 중복되지 않는 PVP인던아이디를 가진 PVP인던입장정보객체를 생성합니다.
///////////////////////////////////////////////////////////////////////////////
CPVPIn* CPVPInManager::New()
{
	CPVPIn* pPVPIn = new CPVPIn;
	if(!pPVPIn) return NULL;

	UINT32 uiID = pPVPIn->GetID();
	for(int i=0; i<10; i++) // 10번만 시도해보고 안되면 GG
	{
		CPVPIn* pDupID = Find(uiID);
		if(!pDupID)
		{
			return pPVPIn;
		}
		if(0xFFFF+1 == ++uiID) uiID = 1;
		pPVPIn->SetID(uiID); // s_uiNextID와 인던아이디를 갱신합니다.
	}
	delete pPVPIn;
	return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: MS재시작시 채널에서 보내온 PVP인던입장정보추가
///////////////////////////////////////////////////////////////////////////////
bool CPVPInManager::Add(PVPIN* pPVPInInfo)
{
	if(!pPVPInInfo) return false;
	if(0 == pPVPInInfo->uiID) return false;

	CPVPIn* pPVPIn = new CPVPIn;
	if(!pPVPIn) return false;

	pPVPIn->SetData(pPVPInInfo);
	pPVPIn->SetID(pPVPInInfo->uiID); // PVP인던아이디를 재설정하면서 s_uiNextID를 현재 아이디로 갱신합니다.
	pPVPIn->SetStatus(PVPIN_STATUS_CREATE);

	return Add(pPVPIn->GetID(), pPVPIn);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.16 dhpark
// Note		: 서버별 PVP인던의 수 반환
///////////////////////////////////////////////////////////////////////////////
INT32 CPVPInManager::GetCount(UINT16 wServerID)
{
	INT32 iCnt = 0;
	CPVPIn* pPVPIn = NULL;
	for(STL_PVPInList_i it = m_stlPVPInList.begin(); it != m_stlPVPInList.end(); ++it)
	{
		pPVPIn = (*it).second;
		if(pPVPIn)
		{
			if(pPVPIn->GetData()->wServerID == wServerID)
			{
				++iCnt;
			}
		}
	}
	return iCnt;
}
