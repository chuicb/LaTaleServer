#include "StdAfx.h"
#include ".\guildnamemanager.h"

CReserveNameManager* CReserveNameManager::m_pInstance = NULL;

CReserveNameManager::CReserveNameManager(void)
{
	Clear();
}

CReserveNameManager::~CReserveNameManager(void)
{
	Clear();
}

void CReserveNameManager::Clear()
{
	for(STL_GuildNameList_i it = m_stlGuildNameList.begin(); it != m_stlGuildNameList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlGuildNameList.clear();
}

bool CReserveNameManager::Add(char* pszGName, CReserveName* pReserveName)
{
	if(m_stlGuildNameList.end() != m_stlGuildNameList.find(pszGName)) return false;
	STL_GuildNameList_pr pr = m_stlGuildNameList.insert(STL_GuildNameList_vt(pszGName, pReserveName));
	if(!pr.second) return false;

	return true;
}

bool CReserveNameManager::Delete(char* pszGName)
{
	STL_GuildNameList_i it = m_stlGuildNameList.find(pszGName);
	if(it == m_stlGuildNameList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlGuildNameList.erase(pszGName);

	return true;
}

CReserveName* CReserveNameManager::Find(char* pszGName)
{
	string strGName = pszGName;
	STL_GuildNameList_i it = m_stlGuildNameList.find(strGName);
	if(it == m_stlGuildNameList.end()) return NULL;

	return (*it).second;
}

CReserveName* CReserveNameManager::FindByUppercase(char* pszGName)
{
	CReserveName* pReserveName = NULL;
	for(STL_GuildNameList_i it = m_stlGuildNameList.begin(); it != m_stlGuildNameList.end(); ++it)
	{
		pReserveName = (*it).second;
		if(pReserveName)
		{
			if(0 == stricmp(pReserveName->GetName().c_str(), pszGName)) return pReserveName;
		}
	}

	return NULL;
}

void CReserveNameManager::ViewData(CReserveName* pReserveName)
{
	UNREFERENCED_PARAMETER(pReserveName);
#ifdef _DEBUG
	if(pReserveName)
	{
		DebugPrint("strGName = %s    =========== \n", pReserveName->GetName());
		DebugPrint("tmReserveTime = %I64d \n", pReserveName->GetReserveTime());
	}
#endif
}

void CReserveNameManager::Dump()
{
#ifdef _DEBUG
	DebugPrint("<-- CReserveNameManager : Begin all dump -------------------------------------------\n");
	CReserveName* pReserveName = NULL;
	DebugPrint("m_stlGuildNameList.size() = %d\n", m_stlGuildNameList.size());
	for(STL_GuildNameList_i it = m_stlGuildNameList.begin(); it != m_stlGuildNameList.end(); ++it)
	{
		pReserveName = (*it).second;
		if(pReserveName) ViewData(pReserveName);
	}
	DebugPrint("--------------------------------------------- CReserveNameManager : End all dump -->\n");
#endif
}

void CReserveNameManager::Dump(CReserveName* pReserveName)
{
	UNREFERENCED_PARAMETER(pReserveName);
#ifdef _DEBUG
	DebugPrint("<-- CReserveNameManager : Begin dump -----------------------------------------------\n");
	if(pReserveName) ViewData(pReserveName);
	DebugPrint("------------------------------------------------- CReserveNameManager : End dump -->\n");
#endif
}

void CReserveNameManager::CheckTimeout()
{
	static DWORD s_dwLastTime = GetTickCount();
	if(1*1000 > GetTickCount() - s_dwLastTime) return; // 현재는 1초간격으로 설정
	s_dwLastTime = GetTickCount();

	time_t tmCurrentTime;
	time(&tmCurrentTime);

	CReserveName* pReserveName = NULL;
	STL_GuildNameList_i it = m_stlGuildNameList.begin();
	while(it != m_stlGuildNameList.end())
	{
		pReserveName = (*it).second;
		if(pReserveName)
		{
			if(tmCurrentTime > pReserveName->GetReserveTime() + 60)
			{
				delete pReserveName;
				it = m_stlGuildNameList.erase(it);
				continue;
			}
		}
		++it;
	}
}