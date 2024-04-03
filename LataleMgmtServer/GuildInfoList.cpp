#include "StdAfx.h"
#include ".\guildinfolist.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "LDPLoader.h"

// LDT 
//{
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
//}

CGuildInfoList* CGuildInfoList::m_pInstance = NULL;

CGuildInfoList::CGuildInfoList(void)
{
	Clear();
}

CGuildInfoList::~CGuildInfoList(void)
{
	Clear();
}

void CGuildInfoList::Clear()
{
	for(STL_GuildInfoList_i it = m_stlGuildInfoList.begin(); it != m_stlGuildInfoList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlGuildInfoList.clear();
}

bool CGuildInfoList::Add(UINT32 uiGuildID, GUILDINFO* pGuildInfo)
{
	if(m_stlGuildInfoList.end() != m_stlGuildInfoList.find(uiGuildID)) return false;
	STL_GuildInfoList_pr pr = m_stlGuildInfoList.insert(STL_GuildInfoList_vt(uiGuildID, pGuildInfo));
	if(!pr.second) return false;

	return true;
}

bool CGuildInfoList::Delete(UINT32 uiGuildID)
{
	STL_GuildInfoList_i it = m_stlGuildInfoList.find(uiGuildID);
	if(it == m_stlGuildInfoList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlGuildInfoList.erase(uiGuildID);

	return true;
}

GUILDINFO* CGuildInfoList::Find(UINT32 uiGuildID)
{
	STL_GuildInfoList_i it = m_stlGuildInfoList.find(uiGuildID);
	if(it == m_stlGuildInfoList.end()) return NULL;

	return (*it).second;
}

GUILDINFO* CGuildInfoList::Find(UINT8 byGType, UINT8 byGRank)
{
	GUILDINFO* pGuildInfo = NULL;
	for(STL_GuildInfoList_i it = m_stlGuildInfoList.begin(); it != m_stlGuildInfoList.end(); ++it)
	{
		pGuildInfo = (*it).second;
		if(pGuildInfo)
		{
			if(pGuildInfo->byGType == byGType && pGuildInfo->byGRank == byGRank)
			{
				return pGuildInfo;
			}
		}
	}

	return NULL;
}

void CGuildInfoList::ViewData(GUILDINFO* pGuildInfo)
{
	UNREFERENCED_PARAMETER(pGuildInfo);
#ifdef _DEBUG
	if(pGuildInfo)
	{
		DebugPrint("uiGuildID = %d, byGType = %d, byGRank = %d    ===========\n", pGuildInfo->uiGuildID, pGuildInfo->byGType, pGuildInfo->byGRank);
		DebugPrint("iMaxMemberCnt = %d \n", pGuildInfo->iMaxMemberCnt);
	}
#endif
}

void CGuildInfoList::Dump()
{
#ifdef _DEBUG
	DebugPrint("<-- CGuildInfoList : Begin all dump -------------------------------------------\n");
	GUILDINFO* pGuildInfo = NULL;
	DebugPrint("m_stlGuildInfoList.size() = %d\n", m_stlGuildInfoList.size());
	for(STL_GuildInfoList_i it = m_stlGuildInfoList.begin(); it != m_stlGuildInfoList.end(); ++it)
	{
		pGuildInfo = (*it).second;
		if(pGuildInfo) ViewData(pGuildInfo);
	}
	DebugPrint("--------------------------------------------- CGuildInfoList : End all dump -->\n");
#endif
}

void CGuildInfoList::Dump(GUILDINFO* pGuildInfo)
{
	UNREFERENCED_PARAMETER(pGuildInfo);
#ifdef _DEBUG
	DebugPrint("<-- CGuildInfoList : Begin dump -----------------------------------------------\n");
	if(pGuildInfo) ViewData(pGuildInfo);
	DebugPrint("------------------------------------------------- CGuildInfoList : End dump -->\n");
#endif
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.13 dhpark
// Note		: GuildInfo 데이터를 LDT에서 읽어옵니다.
///////////////////////////////////////////////////////////////////////////////
bool CGuildInfoList::Init()
{
	if(!LoadGuildInfoList(RES_FNAME_LDT_GUILDINFO))
	{
		assert(false && "GuildInfoList::Init() failed");
		return false;
	}

	return true;
}

// pszDescriptor = RES_FNAME_LDT_GUILDINFO
//
bool CGuildInfoList::LoadGuildInfoList(TCHAR* pszDescriptor)
{
	CLDPLoader ldtLoader;
	ldtLoader.Init();

	SPLDTManager* pLDTManager = ldtLoader.GetLDTManager();
	if(!pLDTManager)
		return false;

	assert(pLDTManager && pszDescriptor);
	if(!pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}

	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 3;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Guild_Personality",
		"_Guild_Rank",
		"_Guild_Max_Num",
	};

	int	iKey, j;
	GUILDINFO* pGuildInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("GUILD INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pGuildInfo = new GUILDINFO;

		if(pGuildInfo)
		{
			pGuildInfo->uiGuildID = (UINT32)iKey;
			//"_Guild_Personality",
			pGuildInfo->byGType = ldtField[j++].uData.lValue;
			//"_Guild_Rank",
			pGuildInfo->byGRank = ldtField[j++].uData.lValue;
			//"_Guild_Max_Num",
			pGuildInfo->iMaxMemberCnt = ldtField[j++].uData.lValue;
			// 시스템제한 최대멤버수를 검사합니다.
			if(GUILD_MAX_MEMBERCNT < pGuildInfo->iMaxMemberCnt)
			{
				assert(false && "LoadGuildInfoList() -- if(GUILD_MAX_MEMBERCNT < pGuildInfo->iMaxMemberCnt)");
				char szError[512] = {0,};
				sprintf(szError, "LoadGuildInfoList() -- if(GUILD_MAX_MEMBERCNT < pGuildInfo->iMaxMemberCnt)\n");
				SC_ERROR(szError);
				sprintf(szError, "    uiGuildID = %u, byGType = %d, byGRank = %d, iMaxMemberCnt = %d \n", pGuildInfo->uiGuildID, pGuildInfo->byGType, pGuildInfo->byGRank, pGuildInfo->iMaxMemberCnt);
				SC_ERROR(szError);

				delete pGuildInfo;
				SAFE_RELEASE(pLDTFile);
				return false;
			}

			// 2008.05.23 dhpark 메모리릭 방지를 위해서 실패시 메모리해제 기능 추가
			// 리스트에 추가
			if(!GetGuildInfoList()->Add(pGuildInfo->uiGuildID, pGuildInfo))
			{
				SAFE_DELETE(pGuildInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

