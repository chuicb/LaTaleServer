#include "StdAfx.h"
#include ".\guildmanager.h"

CGuildManager* CGuildManager::m_pInstance = NULL;

CGuildManager::CGuildManager(void)
{
	Clear();
}

CGuildManager::~CGuildManager(void)
{
	Clear();
}

void CGuildManager::Clear()
{
	for(STL_GuildList_i it = m_stlGuildList.begin(); it != m_stlGuildList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlGuildList.clear();
}

bool CGuildManager::Add(INT32 iGNum, CGuild* pGuild)
{
	if(m_stlGuildList.end() != m_stlGuildList.find(iGNum)) return false;
	STL_GuildList_pr pr = m_stlGuildList.insert(STL_GuildList_vt(iGNum, pGuild));
	if(!pr.second) return false;

	return true;
}

bool CGuildManager::Delete(INT32 iGNum)
{
	STL_GuildList_i it = m_stlGuildList.find(iGNum);
	if(it == m_stlGuildList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlGuildList.erase(iGNum);

	return true;
}

CGuild* CGuildManager::Find(INT32 iGNum)
{
	STL_GuildList_i it = m_stlGuildList.find(iGNum);
	if(it == m_stlGuildList.end()) return NULL;

	return (*it).second;
}

CGuild* CGuildManager::Find(char* pszGName)
{
	CGuild* pGuild = NULL;
	for(STL_GuildList_i it = m_stlGuildList.begin(); it != m_stlGuildList.end(); ++it)
	{
		pGuild = (*it).second;
		if(pGuild)
		{
			// 2008.03.04 dhpark 길드 생성시 길드명에 대해서 대소문자를 구별하지 않도록 strcmp() --> stricmp()로 수정합니다.
			// 길드사칭 비매너행위 방지
			if(0 == stricmp(pGuild->GetGName(), pszGName)) return pGuild;
		}
	}

	return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.05.02 dhpark
// Note		: 채널이 죽었을때 해당 채널에서 플레이중인 길드원의 
//			: 서버아이디정보를 로그아웃상태로 만듭니다.
///////////////////////////////////////////////////////////////////////////////
void CGuildManager::DisconnectServer(UINT16 wServerID)
{
	CGuild* pGuild = NULL;
	for(STL_GuildList_i it = m_stlGuildList.begin(); it != m_stlGuildList.end(); ++it)
	{
		pGuild = (*it).second;
		if(pGuild)
		{
			pGuild->GetGuildMemberMgr()->DisconnectServer(wServerID);
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.05 dhpark
// Note		: 길드 프로세스. 각 길드의 프로세스를 호출합니다.
//			: 프로세스의 텀을 결정합니다.
///////////////////////////////////////////////////////////////////////////////
void CGuildManager::Process(CServerMainThread* pServerMainThread)
{
	static DWORD s_dwLastTime = GetTickCount();
	if(1*1000 > GetTickCount() - s_dwLastTime) return; // 현재는 1초간격으로 설정
	s_dwLastTime = GetTickCount();

	CGuild* pGuild = NULL;
	for(STL_GuildList_i it = m_stlGuildList.begin(); it != m_stlGuildList.end(); ++it)
	{
		pGuild = (*it).second;
		if(pGuild)
		{
			pGuild->Process(pServerMainThread);
		}
	}
}


void CGuildManager::ViewData(CGuild* pGuild)
{
	UNREFERENCED_PARAMETER(pGuild);
#ifdef _DEBUG
	if(pGuild)
	{
		pGuild->CalcRemainTime(); // 남은 시간을 계산하여 저장합니다.
		DebugPrint("iGNum = %d, szGName = %s    =========== \n", pGuild->GetDBGuild()->iGNum, pGuild->GetDBGuild()->szGName);
		DebugPrint("arrGMark[0] = %d, arrGMark[1] = %d, byGType = %d, byGRank = %d \n", pGuild->GetDBGuild()->arrGMark[0], pGuild->GetDBGuild()->arrGMark[1], pGuild->GetDBGuild()->byGType, pGuild->GetDBGuild()->byGRank);
		DebugPrint("szGSlogan = %s \n", pGuild->GetDBGuild()->szGSlogan);
		DebugPrint("uiCropID = %u, uiRemainTime = %u, uiNourishTime = %u, uiHastenSumTime = %u \n", pGuild->GetDBGuild()->uiCropID, pGuild->GetDBGuild()->uiRemainTime, pGuild->GetDBGuild()->uiNourishTime, pGuild->GetDBGuild()->uiHastenSumTime);
		DebugPrint("iOriginRemainTime = %d, iOriginNourishTime = %d, iEventID = %d, byIndunFinish = %d \n", pGuild->GetDBGuild()->iOriginRemainTime, pGuild->GetDBGuild()->iOriginNourishTime, pGuild->GetDBGuild()->iEventID, pGuild->GetDBGuild()->byIndunFinish);
		DebugPrint("stDBLoadTime.year = %d, .month = %d, .day = %d, .hour = %d, .minute = %d, .second = %d \n", pGuild->GetDBGuild()->stDBLoadTime.year, pGuild->GetDBGuild()->stDBLoadTime.month, pGuild->GetDBGuild()->stDBLoadTime.day, pGuild->GetDBGuild()->stDBLoadTime.hour, pGuild->GetDBGuild()->stDBLoadTime.minute, pGuild->GetDBGuild()->stDBLoadTime.second);
		DebugPrint("stNourishStartTime.year = %d, .month = %d, .day = %d, .hour = %d, .minute = %d, .second = %d \n", pGuild->GetDBGuild()->stNourishStartTime.year, pGuild->GetDBGuild()->stNourishStartTime.month, pGuild->GetDBGuild()->stNourishStartTime.day, pGuild->GetDBGuild()->stNourishStartTime.hour, pGuild->GetDBGuild()->stNourishStartTime.minute, pGuild->GetDBGuild()->stNourishStartTime.second);
	}
#endif
}

void CGuildManager::Dump()
{
#ifdef _DEBUG
	DebugPrint("<-- CGuildManager : Begin all dump -------------------------------------------\n");
	CGuild* pGuild = NULL;
	DebugPrint("m_stlGuildList.size() = %d\n", m_stlGuildList.size());
	for(STL_GuildList_i it = m_stlGuildList.begin(); it != m_stlGuildList.end(); ++it)
	{
		pGuild = (*it).second;
		if(pGuild) ViewData(pGuild);
	}
	DebugPrint("--------------------------------------------- CGuildManager : End all dump -->\n");
#endif
}

void CGuildManager::Dump(CGuild* pGuild)
{
	UNREFERENCED_PARAMETER(pGuild);
#ifdef _DEBUG
	DebugPrint("<-- CGuildManager : Begin dump -----------------------------------------------\n");
	if(pGuild) ViewData(pGuild);
	DebugPrint("------------------------------------------------- CGuildManager : End dump -->\n");
#endif
}
