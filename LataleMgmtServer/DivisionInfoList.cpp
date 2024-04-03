#include "StdAfx.h"
#include ".\divisioninfolist.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "LDPLoader.h"

// LDT 
//{
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
//}

CDivisionInfoList* CDivisionInfoList::m_pInstance = NULL;

CDivisionInfoList::CDivisionInfoList(void)
{
	Clear();
}

CDivisionInfoList::~CDivisionInfoList(void)
{
	Clear();
}

void CDivisionInfoList::Clear()
{
	for(STL_DivisionInfoList_i it = m_stlDivisionInfoList.begin(); it != m_stlDivisionInfoList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlDivisionInfoList.clear();
}

bool CDivisionInfoList::Add(UINT32 uiCropID, DIVISIONINFO* pDivisionInfo)
{
	if(m_stlDivisionInfoList.end() != m_stlDivisionInfoList.find(uiCropID)) return false;
	STL_DivisionInfoList_pr pr = m_stlDivisionInfoList.insert(STL_DivisionInfoList_vt(uiCropID, pDivisionInfo));
	if(!pr.second) return false;

	return true;
}

bool CDivisionInfoList::Delete(UINT32 uiCropID)
{
	STL_DivisionInfoList_i it = m_stlDivisionInfoList.find(uiCropID);
	if(it == m_stlDivisionInfoList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlDivisionInfoList.erase(uiCropID);

	return true;
}

DIVISIONINFO* CDivisionInfoList::Find(UINT32 uiCropID)
{
	STL_DivisionInfoList_i it = m_stlDivisionInfoList.find(uiCropID);
	if(it == m_stlDivisionInfoList.end()) return NULL;

	return (*it).second;
}

void CDivisionInfoList::ViewData(DIVISIONINFO* pDivisionInfo)
{
	UNREFERENCED_PARAMETER(pDivisionInfo);
#ifdef _DEBUG
	if(pDivisionInfo)
	{
		DebugPrint("uiCropID = %d, iTotalCnt_EventID = %d    ===========\n", pDivisionInfo->uiCropID, pDivisionInfo->iTotalCnt_EventID);
		for(int i=0; i<DIVISION_MAX_EVENTID; i++)
		{
			DebugPrint("arrEventID[%d] = %d \n", i, pDivisionInfo->arrEventID[i]);
		}
	}
#endif
}

void CDivisionInfoList::Dump()
{
#ifdef _DEBUG
	DebugPrint("<-- CDivisionInfoList : Begin all dump -------------------------------------------\n");
	DIVISIONINFO* pDivisionInfo = NULL;
	DebugPrint("m_stlDivisionInfoList.size() = %d\n", m_stlDivisionInfoList.size());
	for(STL_DivisionInfoList_i it = m_stlDivisionInfoList.begin(); it != m_stlDivisionInfoList.end(); ++it)
	{
		pDivisionInfo = (*it).second;
		if(pDivisionInfo) ViewData(pDivisionInfo);
	}
	DebugPrint("--------------------------------------------- CDivisionInfoList : End all dump -->\n");
#endif
}

void CDivisionInfoList::Dump(DIVISIONINFO* pDivisionInfo)
{
	UNREFERENCED_PARAMETER(pDivisionInfo);
#ifdef _DEBUG
	DebugPrint("<-- CDivisionInfoList : Begin dump -----------------------------------------------\n");
	if(pDivisionInfo) ViewData(pDivisionInfo);
	DebugPrint("------------------------------------------------- CDivisionInfoList : End dump -->\n");
#endif
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.13 dhpark
// Note		: DivisionInfo 데이터를 LDT에서 읽어옵니다.
///////////////////////////////////////////////////////////////////////////////
bool CDivisionInfoList::Init()
{
	if(!LoadDivisionInfoList(RES_FNAME_LDT_DIVISIONINFO))
	{
		assert(false && "DivisionInfoList::Init() failed");
		return false;
	}

	return true;
}

// pszDescriptor = RES_FNAME_LDT_DIVISIONINFO
//
bool CDivisionInfoList::LoadDivisionInfoList(TCHAR* pszDescriptor)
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
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 11;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Crop_Id",
		"_Map_Event1",
		"_Map_Event2",
		"_Map_Event3",
		"_Map_Event4",
		"_Map_Event5",
		"_Map_Event6",
		"_Map_Event7",
		"_Map_Event8",
		"_Map_Event9",
		"_Map_Event10",
	};

	int	iKey, j;
	DIVISIONINFO* pDivisionInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("DIVISION INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pDivisionInfo = new DIVISIONINFO;

		if(pDivisionInfo)
		{
			//"_Crop_Id",
			pDivisionInfo->uiCropID = ldtField[j++].uData.lValue;
			//"_Map_Event1",
			//"_Map_Event2",
			//"_Map_Event3",
			//"_Map_Event4",
			//"_Map_Event5",
			//"_Map_Event6",
			//"_Map_Event7",
			//"_Map_Event8",
			//"_Map_Event9",
			//"_Map_Event10",
			iTotalCnt = 0;
			for(int i=0; i<DIVISION_MAX_EVENTID; i++)
			{
				int iEventID = ldtField[j++].uData.lValue;
				if(0 != iEventID)
				{
					pDivisionInfo->arrEventID[iTotalCnt] = iEventID;
					iTotalCnt++;
				}
			}
			pDivisionInfo->iTotalCnt_EventID = iTotalCnt;

			// 2008.05.23 dhpark 메모리릭 방지를 위해서 실패시 메모리해제 기능 추가
			// 리스트에 추가
			if(!GetDivisionInfoList()->Add(pDivisionInfo->uiCropID, pDivisionInfo))
			{
				SAFE_DELETE(pDivisionInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.06.07 dhpark
// Note		: 입력받은 묘목의 인던포탈이벤트 중 랜덤하게 1개를 결정하여 반환합니다.
///////////////////////////////////////////////////////////////////////////////
INT32 CDivisionInfoList::GetRandomEventID(UINT32 uiCropID)
{
	DIVISIONINFO* pDivisionInfo = Find(uiCropID);
	if(!pDivisionInfo) return 0;
	if(0 >= pDivisionInfo->iTotalCnt_EventID || DIVISION_MAX_EVENTID < pDivisionInfo->iTotalCnt_EventID) return 0;

	INT32 iIndex = rand() % pDivisionInfo->iTotalCnt_EventID;
	return pDivisionInfo->arrEventID[iIndex];
}