#include "StdAfx.h"
#include ".\globaleventinfolist.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "LDPLoader.h"
// LDT 
//{
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
//}

#include "PCMain.h"

CGlobalEventInfoList* CGlobalEventInfoList::m_pInstance = NULL;

CGlobalEventInfoList::CGlobalEventInfoList(void)
{
	Clear();
}

CGlobalEventInfoList::~CGlobalEventInfoList(void)
{
	Clear();
}

void CGlobalEventInfoList::Clear()
{
	for(STL_GlobalEventInfoList_i it = m_stlGlobalEventInfoList.begin(); it != m_stlGlobalEventInfoList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlGlobalEventInfoList.clear();
}

bool CGlobalEventInfoList::Add(UINT32 uiGlobalEventID, GLOBALEVENTINFO* pGlobalEventInfo)
{
	if(m_stlGlobalEventInfoList.end() != m_stlGlobalEventInfoList.find(uiGlobalEventID)) return false;
	STL_GlobalEventInfoList_pr pr = m_stlGlobalEventInfoList.insert(STL_GlobalEventInfoList_vt(uiGlobalEventID, pGlobalEventInfo));
	if(!pr.second) return false;

	return true;
}

bool CGlobalEventInfoList::Delete(UINT32 uiGlobalEventID)
{
	STL_GlobalEventInfoList_i it = m_stlGlobalEventInfoList.find(uiGlobalEventID);
	if(it == m_stlGlobalEventInfoList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlGlobalEventInfoList.erase(uiGlobalEventID);

	return true;
}

GLOBALEVENTINFO* CGlobalEventInfoList::Find(UINT32 uiGlobalEventID)
{
	STL_GlobalEventInfoList_i it = m_stlGlobalEventInfoList.find(uiGlobalEventID);
	if(it == m_stlGlobalEventInfoList.end()) return NULL;

	return (*it).second;
}

bool CGlobalEventInfoList::Init()
{
	if(!LoadGlobalEventInfoList(RES_FNAME_LDT_GLOBALEVENTINFO))
	{
		assert(false && "GlobalEventInfoList::Init() failed");
		return false;
	}

	return true;
}

// pszDescriptor = RES_FNAME_LDT_GLOBALEVENTINFO
//
bool CGlobalEventInfoList::LoadGlobalEventInfoList(TCHAR* pszDescriptor)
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
	const int fieldCount = 19;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_WorldID",
		"_ServerID",
		"_Start_Year",
		"_Start_Month",
		"_Start_Day",
		"_Start_Hour",
		"_Start_Minute",
		"_End_Year",
		"_End_Month",
		"_End_Day",
		"_End_Hour",
		"_End_Minute",
		"_Exp",
		"_Item",
		"_Ely",
		"_Rare",
		"_Portal",
		"_Portal_Limit",
		"_Npc",
	};

	int	iKey, j;
	GLOBALEVENTINFO* pGlobalEventInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("GLOBALEVENT INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pGlobalEventInfo = new GLOBALEVENTINFO;

		if(pGlobalEventInfo)
		{
			pGlobalEventInfo->uiGlobalEventID = (UINT32)iKey;

			//"_WorldID",
			pGlobalEventInfo->iWorldID = ldtField[j++].uData.lValue;
			//"_ServerID",
			pGlobalEventInfo->iServerID = ldtField[j++].uData.lValue;
			//"_Start_Year",
			pGlobalEventInfo->iStart_Year = ldtField[j++].uData.lValue;
			//"_Start_Month",
			pGlobalEventInfo->iStart_Month = ldtField[j++].uData.lValue;
			//"_Start_Day",
			pGlobalEventInfo->iStart_Day = ldtField[j++].uData.lValue;
			//"_Start_Hour",
			pGlobalEventInfo->iStart_Hour = ldtField[j++].uData.lValue;
			//"_Start_Minute",
			pGlobalEventInfo->iStart_Minute = ldtField[j++].uData.lValue;
			//"_End_Year",
			pGlobalEventInfo->iEnd_Year = ldtField[j++].uData.lValue;
			//"_End_Month",
			pGlobalEventInfo->iEnd_Month = ldtField[j++].uData.lValue;
			//"_End_Day",
			pGlobalEventInfo->iEnd_Day = ldtField[j++].uData.lValue;
			//"_End_Hour",
			pGlobalEventInfo->iEnd_Hour = ldtField[j++].uData.lValue;
			//"_End_Minute",
			pGlobalEventInfo->iEnd_Minute = ldtField[j++].uData.lValue;
			//"_Exp",
			pGlobalEventInfo->iExpRate = ldtField[j++].uData.lValue;
			//"_Item",
			pGlobalEventInfo->iItemDropRate = ldtField[j++].uData.lValue;
			//"_Ely",
			pGlobalEventInfo->iElyRate = ldtField[j++].uData.lValue;
			//"_Rare",
			pGlobalEventInfo->iItemRareRate = ldtField[j++].uData.lValue;
			//"_Portal",
			pGlobalEventInfo->iPortalID = ldtField[j++].uData.lValue;
			//"_Portal_Limit",
			pGlobalEventInfo->iMaxUseCnt = ldtField[j++].uData.lValue;
			//"_Npc",
			pGlobalEventInfo->iNPCID = ldtField[j++].uData.lValue;

			if(!CPCMain::CheckGlobalEventDateTime(pGlobalEventInfo->iStart_Year, pGlobalEventInfo->iStart_Month, pGlobalEventInfo->iStart_Day, pGlobalEventInfo->iStart_Hour, pGlobalEventInfo->iStart_Minute, pGlobalEventInfo->iEnd_Year, pGlobalEventInfo->iEnd_Month, pGlobalEventInfo->iEnd_Day, pGlobalEventInfo->iEnd_Hour, pGlobalEventInfo->iEnd_Minute))
			{
				char szError[512] = {0,};
				sprintf(szError, "LoadGlobalEventInfoList() -- if(!CPCMain::CheckGlobalEventDateTime()) \n");
				SC_ERROR(szError);
				sprintf(szError, "    uiGlobalEventID = %u \n", pGlobalEventInfo->uiGlobalEventID);
				SC_ERROR(szError);
				sprintf(szError, "    iStart_Year = %d, iStart_Month = %d, iStart_Day = %d, iStart_Hour = %d, iStart_Minute = %d \n", pGlobalEventInfo->iStart_Year, pGlobalEventInfo->iStart_Month, pGlobalEventInfo->iStart_Day, pGlobalEventInfo->iStart_Hour, pGlobalEventInfo->iStart_Minute);
				SC_ERROR(szError);
				sprintf(szError, "    iEnd_Year = %d, iEnd_Month = %d, iEnd_Day = %d, iEnd_Hour = %d, iEnd_Minute = %d \n", pGlobalEventInfo->iEnd_Year, pGlobalEventInfo->iEnd_Month, pGlobalEventInfo->iEnd_Day, pGlobalEventInfo->iEnd_Hour, pGlobalEventInfo->iEnd_Minute);
				SC_ERROR(szError);

				delete pGlobalEventInfo;
				SAFE_RELEASE(pLDTFile);
				return false;
			}

			// 리스트에 추가
			GetGlobalEventInfoList()->Add(pGlobalEventInfo->uiGlobalEventID, pGlobalEventInfo);
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

