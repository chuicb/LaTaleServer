#include "StdAfx.h"
#include "Localize.h"

// LDT 
//{
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "LDPLoader.h"
//}
#include "LT_Error.h"

CLocalizationManager* CLocalizationManager::m_pInstance = NULL;

CLocalizationManager::CLocalizationManager(void)
{
	Clear();
}
CLocalizationManager::~CLocalizationManager(void)
{
	;
}

void CLocalizationManager::Clear()
{
	ZeroMemory(m_iLocal,sizeof(int)*LOCAL_DEFINE_MAX);
}

bool CLocalizationManager::Init()
{
	// Localize ฐüทร
	Clear();
	return LoadLocalizeLDT(RES_FNAME_LDT_LOCALIZE);
}

bool CLocalizationManager::LoadLocalizeLDT(TCHAR* pszDescriptor)
{
	CLDPLoader ldtLoader;
	ldtLoader.Init();
	SPLDTManager* pLDTManager = ldtLoader.GetLDTManager();
	if(!pLDTManager) return false;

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
	const int fieldCount = 2;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Check",
		"_Des",
	};

	int		iKeyID;

	DebugPrint("=======================================================================================\n");
	DebugPrint("Localize : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		iKeyID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKeyID, FieldList[field] ,ldtField[field]); 	
		}

		if(iKeyID && iKeyID < LOCAL_DEFINE_MAX)
		{
			m_iLocal[iKeyID] = ldtField[0].uData.lValue;
		}
		else
		{
			DebugPrint("%d\n",iKeyID);
			//SAFE_RELEASE(pLDTFile);
			//return false;
		}

	}

	if((GetFlag(LOCAL_DEFINE_MILEAGE_RATIO) && !GetFlag(LOCAL_DEFINE_MILEAGE_UNIT)) || !GetFlag(LOCAL_DEFINE_CASHSHOP_UNIT))
	{
		char szError[512] = {0,};
		sprintf(szError, "LoadCashShop() %d %d %d\n", GetFlag(LOCAL_DEFINE_MILEAGE_RATIO), GetFlag(LOCAL_DEFINE_MILEAGE_UNIT), GetFlag(LOCAL_DEFINE_CASHSHOP_UNIT));
		SC_ERROR(szError);
		return false;
	}
	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);
//
	return true;
}
