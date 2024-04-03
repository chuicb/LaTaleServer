#include "StdAfx.h"
#include ".\guildmembermanager.h"

CGuildMemberManager::CGuildMemberManager(void)
{
	Clear();
}

CGuildMemberManager::~CGuildMemberManager(void)
{
	Clear();
}

void CGuildMemberManager::Clear()
{
	for(STL_GuildMemberList_i it = m_stlGuildMemberList.begin(); it != m_stlGuildMemberList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlGuildMemberList.clear();
}

bool CGuildMemberManager::Add(INT32 iCharID, GUILD_MEMBER* pGuildMember)
{
	if(m_stlGuildMemberList.end() != m_stlGuildMemberList.find(iCharID)) return false;
	STL_GuildMemberList_pr pr = m_stlGuildMemberList.insert(STL_GuildMemberList_vt(iCharID, pGuildMember));
	if(!pr.second) return false;

	return true;
}

bool CGuildMemberManager::Delete(INT32 iCharID)
{
	STL_GuildMemberList_i it = m_stlGuildMemberList.find(iCharID);
	if(it == m_stlGuildMemberList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlGuildMemberList.erase(iCharID);

	return true;
}

GUILD_MEMBER* CGuildMemberManager::Find(INT32 iCharID)
{
	STL_GuildMemberList_i it = m_stlGuildMemberList.find(iCharID);
	if(it == m_stlGuildMemberList.end()) return NULL;

	return (*it).second;
}

GUILD_MEMBER* CGuildMemberManager::Find(char* pszName)
{
	GUILD_MEMBER* pGuildMember = NULL;
	for(STL_GuildMemberList_i it = m_stlGuildMemberList.begin(); it != m_stlGuildMemberList.end(); ++it)
	{
		pGuildMember = (*it).second;
		if(pGuildMember)
		{
			if(0 == strcmp(pGuildMember->szName, pszName)) return pGuildMember;
		}
	}

	return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.05.02 dhpark
// Note		: 채널이 죽었을때 해당 채널에서 플레이중인 길드원의 
//			: 서버아이디정보를 로그아웃상태로 만듭니다.
///////////////////////////////////////////////////////////////////////////////
void CGuildMemberManager::DisconnectServer(UINT16 wServerID)
{
	GUILD_MEMBER* pGuildMember = NULL;
	for(STL_GuildMemberList_i it = m_stlGuildMemberList.begin(); it != m_stlGuildMemberList.end(); ++it)
	{
		pGuildMember = (*it).second;
		if(pGuildMember)
		{
			if(wServerID == pGuildMember->wServerID)
			{
				pGuildMember->wServerID = 0;
			}
		}
	}
}


void CGuildMemberManager::ViewData(GUILD_MEMBER* pGuildMember)
{
	UNREFERENCED_PARAMETER(pGuildMember);
#ifdef _DEBUG
	if(pGuildMember)
	{
		DebugPrint("iCharID = %d, iUserID = %d, szName = %s    =========== \n", pGuildMember->iCharID, pGuildMember->iUserID, pGuildMember->szName);
		DebugPrint("byClass = %d, wLevel = %d, wServerID = %d, byGrade = %d \n", pGuildMember->byClass, pGuildMember->wLevel, pGuildMember->wServerID, pGuildMember->byGrade);
	}
#endif
}

void CGuildMemberManager::Dump()
{
#ifdef _DEBUG
	DebugPrint("<-- CGuildMemberManager : Begin all dump -------------------------------------------\n");
	GUILD_MEMBER* pGuildMember = NULL;
	DebugPrint("m_stlGuildMemberList.size() = %d\n", m_stlGuildMemberList.size());
	for(STL_GuildMemberList_i it = m_stlGuildMemberList.begin(); it != m_stlGuildMemberList.end(); ++it)
	{
		pGuildMember = (*it).second;
		if(pGuildMember) ViewData(pGuildMember);
	}
	DebugPrint("--------------------------------------------- CGuildMemberManager : End all dump -->\n");
#endif
}

void CGuildMemberManager::Dump(GUILD_MEMBER* pGuildMember)
{
	UNREFERENCED_PARAMETER(pGuildMember);
#ifdef _DEBUG
	DebugPrint("<-- CGuildMemberManager : Begin dump -----------------------------------------------\n");
	if(pGuildMember) ViewData(pGuildMember);
	DebugPrint("------------------------------------------------- CGuildMemberManager : End dump -->\n");
#endif
}
