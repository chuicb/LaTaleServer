#include "StdAfx.h"
#include ".\pvpdivisioninfolist.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "LDPLoader.h"

// LDT 
//{
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
//}

CPVPDivisionInfoList* CPVPDivisionInfoList::m_pInstance = NULL;

CPVPDivisionInfoList::CPVPDivisionInfoList(void)
{
	Clear();
}

CPVPDivisionInfoList::~CPVPDivisionInfoList(void)
{
	Clear();
}

void CPVPDivisionInfoList::Clear()
{
	for(STL_PVPDivisionInfoList_i it = m_stlPVPDivisionInfoList.begin(); it != m_stlPVPDivisionInfoList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlPVPDivisionInfoList.clear();
}

bool CPVPDivisionInfoList::Add(UINT8 byPVPType, PVPDIVISIONINFO* pPVPDivisionInfo)
{
	if(m_stlPVPDivisionInfoList.end() != m_stlPVPDivisionInfoList.find(byPVPType)) return false;
	STL_PVPDivisionInfoList_pr pr = m_stlPVPDivisionInfoList.insert(STL_PVPDivisionInfoList_vt(byPVPType, pPVPDivisionInfo));
	if(!pr.second) return false;

	return true;
}

bool CPVPDivisionInfoList::Delete(UINT8 byPVPType)
{
	STL_PVPDivisionInfoList_i it = m_stlPVPDivisionInfoList.find(byPVPType);
	if(it == m_stlPVPDivisionInfoList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlPVPDivisionInfoList.erase(byPVPType);

	return true;
}

PVPDIVISIONINFO* CPVPDivisionInfoList::Find(UINT8 byPVPType)
{
	STL_PVPDivisionInfoList_i it = m_stlPVPDivisionInfoList.find(byPVPType);
	if(it == m_stlPVPDivisionInfoList.end()) return NULL;

	return (*it).second;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.21 dhpark
// Note		: PVPDivisionInfo 데이터를 LDT에서 읽어옵니다.
///////////////////////////////////////////////////////////////////////////////
bool CPVPDivisionInfoList::Init()
{
	if(!LoadPVPDivisionInfoList(RES_FNAME_LDT_PVPDIVISIONINFO))
	{
		assert(false && "PVPDivisionInfoList::Init() failed");
		return false;
	}

	return true;
}

// pszDescriptor = RES_FNAME_LDT_PVPDIVISIONINFO
//
bool CPVPDivisionInfoList::LoadPVPDivisionInfoList(TCHAR* pszDescriptor)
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
	const int fieldCount = 21;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Pvp_Type",
		"_Ind_Num1",
		"_Ind_Num2",
		"_Ind_Num3",
		"_Ind_Num4",
		"_Ind_Num5",
		"_Ind_Num6",
		"_Ind_Num7",
		"_Ind_Num8",
		"_Ind_Num9",
		"_Ind_Num10",
		"_Ind_Num11",
		"_Ind_Num12",
		"_Ind_Num13",
		"_Ind_Num14",
		"_Ind_Num15",
		"_Ind_Num16",
		"_Ind_Num17",
		"_Ind_Num18",
		"_Ind_Num19",
		"_Ind_Num20",
	};

	int	iKey, j;
	PVPDIVISIONINFO* pPVPDivisionInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("PVPDIVISION INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pPVPDivisionInfo = new PVPDIVISIONINFO;

		if(pPVPDivisionInfo)
		{
			//"_Pvp_Type",
			pPVPDivisionInfo->byPVPType = (UINT8)ldtField[j++].uData.lValue;
			//"_Ind_Num1",
			//"_Ind_Num2",
			//"_Ind_Num3",
			//"_Ind_Num4",
			//"_Ind_Num5",
			//"_Ind_Num6",
			//"_Ind_Num7",
			//"_Ind_Num8",
			//"_Ind_Num9",
			//"_Ind_Num10",
			//"_Ind_Num11",
			//"_Ind_Num12",
			//"_Ind_Num13",
			//"_Ind_Num14",
			//"_Ind_Num15",
			//"_Ind_Num16",
			//"_Ind_Num17",
			//"_Ind_Num18",
			//"_Ind_Num19",
			//"_Ind_Num20",
			iTotalCnt = 0;
			for(int i=0; i<PVPDIVISION_MAX_PVPINDUN; i++)
			{
				UINT32 uiPVPIndunLDTID = ldtField[j++].uData.lValue;
				if(0 != uiPVPIndunLDTID)
				{
					pPVPDivisionInfo->arrPVPIndunLDTID[iTotalCnt] = uiPVPIndunLDTID;
					iTotalCnt++;
				}
			}
			pPVPDivisionInfo->iTotalCnt_PVPIndunLDTID = iTotalCnt;

			// 2008.05.23 dhpark 메모리릭 방지를 위해서 실패시 메모리해제 기능 추가
			// 리스트에 추가
			if(!GetPVPDivisionInfoList()->Add(pPVPDivisionInfo->byPVPType, pPVPDivisionInfo))
			{
				SAFE_DELETE(pPVPDivisionInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.21 dhpark
// Note		: PVP인던LDT아이디를 랜덤하게 1개를 결정하여 반환합니다.
///////////////////////////////////////////////////////////////////////////////
UINT32 CPVPDivisionInfoList::GetRandomPVPIndunLDTID(UINT8 byPVPType)
{
	PVPDIVISIONINFO* pPVPDivisionInfo = Find(byPVPType);
	if(!pPVPDivisionInfo) return 0;
	if(0 >= pPVPDivisionInfo->iTotalCnt_PVPIndunLDTID || PVPDIVISION_MAX_PVPINDUN < pPVPDivisionInfo->iTotalCnt_PVPIndunLDTID) return 0;

	INT32 iIndex = rand() % pPVPDivisionInfo->iTotalCnt_PVPIndunLDTID;
	return pPVPDivisionInfo->arrPVPIndunLDTID[iIndex];
}