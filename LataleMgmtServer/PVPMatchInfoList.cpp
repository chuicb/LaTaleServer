#include "StdAfx.h"
#include ".\pvpmatchinfolist.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "LDPLoader.h"

// LDT 
//{
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
//}

CPVPMatchInfoList* CPVPMatchInfoList::m_pInstance = NULL;

CPVPMatchInfoList::CPVPMatchInfoList(void)
{
	Clear();
}

CPVPMatchInfoList::~CPVPMatchInfoList(void)
{
	Clear();
}

void CPVPMatchInfoList::Clear()
{
	for(STL_PVPMatchInfoList_i it = m_stlPVPMatchInfoList.begin(); it != m_stlPVPMatchInfoList.end(); ++it)
	{
		if((*it).second) delete (*it).second;
	}
	m_stlPVPMatchInfoList.clear();
}

bool CPVPMatchInfoList::Add(UINT32 uiID, PVPMATCHINFO* pPVPMatchInfo)
{
	if(m_stlPVPMatchInfoList.end() != m_stlPVPMatchInfoList.find(uiID)) return false;
	STL_PVPMatchInfoList_pr pr = m_stlPVPMatchInfoList.insert(STL_PVPMatchInfoList_vt(uiID, pPVPMatchInfo));
	if(!pr.second) return false;

	return true;
}

bool CPVPMatchInfoList::Delete(UINT32 uiID)
{
	STL_PVPMatchInfoList_i it = m_stlPVPMatchInfoList.find(uiID);
	if(it == m_stlPVPMatchInfoList.end()) return false;
	if((*it).second) delete (*it).second;
	m_stlPVPMatchInfoList.erase(uiID);

	return true;
}

PVPMATCHINFO* CPVPMatchInfoList::Find(UINT8 byPVPType, UINT8 byPVPScaleType)
{
	PVPMATCHINFO* pPVPMatchInfo = NULL;
	for(STL_PVPMatchInfoList_i it = m_stlPVPMatchInfoList.begin(); it != m_stlPVPMatchInfoList.end(); ++it)
	{
		pPVPMatchInfo = (*it).second;
		if(pPVPMatchInfo)
		{
			if(pPVPMatchInfo->byPVPType == byPVPType && pPVPMatchInfo->byPVPScaleType == byPVPScaleType)
			{
				return pPVPMatchInfo;
			}
		}
	}

	return pPVPMatchInfo;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.11.21 dhpark
// Note		: PVPMatchInfo 데이터를 LDT에서 읽어옵니다.
///////////////////////////////////////////////////////////////////////////////
bool CPVPMatchInfoList::Init()
{
	if(!LoadPVPMatchInfoList(RES_FNAME_LDT_PVPMATCHINFO))
	{
		assert(false && "PVPMatchInfoList::Init() failed");
		return false;
	}

	return true;
}

// pszDescriptor = RES_FNAME_LDT_PVPMATCHINFO
//
bool CPVPMatchInfoList::LoadPVPMatchInfoList(TCHAR* pszDescriptor)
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
	const int fieldCount = 4;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Pvp_Type",
		"_Change_Game",
		"_Member_Num",
		"_Time_Limite",
	};

	int	iKey, j;
	PVPMATCHINFO* pPVPMatchInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("PVPMATCH INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pPVPMatchInfo = new PVPMATCHINFO;

		if(pPVPMatchInfo)
		{
			pPVPMatchInfo->uiID = iKey;
			//"_Pvp_Type",
			pPVPMatchInfo->byPVPType = (UINT8)ldtField[j++].uData.lValue;
			//"_Change_Game",
			pPVPMatchInfo->byPVPScaleType = (UINT8)ldtField[j++].uData.lValue;
			//"_Member_Num",
			pPVPMatchInfo->iMemberCnt = ldtField[j++].uData.lValue;
			//"_Time_Limite",
			pPVPMatchInfo->iTime = ldtField[j++].uData.lValue;

			// 2008.05.23 dhpark 메모리릭 방지를 위해서 실패시 메모리해제 기능 추가
			// 리스트에 추가
			if(!GetPVPMatchInfoList()->Add(pPVPMatchInfo->uiID, pPVPMatchInfo))
			{
				SAFE_DELETE(pPVPMatchInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.21 dhpark
// Note		: 타입과 스케일타입에 맞는 매치를 위한 멤버수를 반환
///////////////////////////////////////////////////////////////////////////////
INT32 CPVPMatchInfoList::GetMemberCnt(UINT8 byPVPType, UINT8 byPVPScaleType)
{
	PVPMATCHINFO* pPVPMatchInfo = Find(byPVPType, byPVPScaleType);
	if(!pPVPMatchInfo) return PVP_MAX_ROOMUSER;
	return pPVPMatchInfo->iMemberCnt;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.11.21 dhpark
// Note		: 타입과 스케일타입에 맞는 매치를 위한 대기시간을 반환
///////////////////////////////////////////////////////////////////////////////
INT32 CPVPMatchInfoList::GetTime(UINT8 byPVPType, UINT8 byPVPScaleType)
{
	PVPMATCHINFO* pPVPMatchInfo = Find(byPVPType, byPVPScaleType);
	if(!pPVPMatchInfo) return 0;
	return pPVPMatchInfo->iTime;
}