#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "PCMain.h"

#include "GeoObject.h"
#include "../LataleGameLogic/SystemManager.h"
#include "MovingObject.h"

#include "../LataleGameLogic/CashShopInfo.h"
#include "../LataleGameLogic/CashShopInfoManager.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/Localize.h"

#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
#include "../LataleMapLoader/SPResourceDef.h"
#include "../LataleMapLoader/LDPLoader.h"

#include "Thread_DynamicLoading.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iOSPCashShopMode;
extern WORLD_ID g_WorldID;

//bool CPCMain::ReLoadGlobalSysDataForCashShop(TCHAR* pszDescriptor)
//{
//
//	CLDPLoader ldtLoader;
//	ldtLoader.Init();
//	SPLDTManager* pLDTManager = ldtLoader.GetLDTManager();
//	
//	if(!pLDTManager)return false;
//
//	assert(pLDTManager && pszDescriptor);
//	if(!pLDTManager || !pszDescriptor) return false;
//
//
//	SPLDTFile* pLDTFile;
//	pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
//	if(pLDTFile == NULL) 
//	{
//#ifdef _DEBUG
//		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
//#endif		
//		return false;
//	}
//	//
//	int recordCount = pLDTFile->GetItemCount();
//	const int fieldCount = 1;
//	LDT_Field ldtField[fieldCount];
//	const char* FieldList[]=
//	{
//		"_Check",
//	};
//
//	int		iKeyID;
//
//	DebugPrint("=======================================================================================\n");
//	DebugPrint("GlobalSys : [%s]\n",pszDescriptor);
//
//	for( int record = 0; record < recordCount; record++ )
//	{
//		iKeyID = pLDTFile->GetPrimaryKey( record );
//
//		for( int field = 0; field < fieldCount ; ++ field)
//		{
//			pLDTFile->GetFieldFromLable( iKeyID, FieldList[field] ,ldtField[field]); 	
//		}
//
//		if(iKeyID == LOGIC_VALUE_CASHSHOP_MAJOR)
//		{
//			int iMajorVer = ldtField[0].uData.lValue;
//			if(iMajorVer != GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR))
//			{
//
//				SET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR, iMajorVer);
//				if(!GetCashShopInfoManager()->LoadLDT(RES_FNAME_LDT_CASHSHOP, true))
//				{
//					SC_ERROR("ReLoadCashShopMajorData Fail \n");	
//					SAFE_RELEASE(pLDTFile);
//					return false;
//				}
//			}
//
//		}
//		
//		if(iKeyID == LOGIC_VALUE_CASHSHOP_MINOR)
//		{
//			int iMinorVer = ldtField[0].uData.lValue;
//			if(iMinorVer != GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR))
//			{
//				SET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR, iMinorVer);
//
//				if(!GetCashShopInfoManager()->LoadMinorLDT(RES_FNAME_LDT_CASHSHOP_MINOR, true))
//				{
//					SC_ERROR("ReLoadCashShopMinorData Fail \n");	
//					SAFE_RELEASE(pLDTFile);
//					return false;
//				}
//			}
//		}
//
//	}
//	DebugPrint("=======================================================================================\n");
//
//	SAFE_RELEASE(pLDTFile);
//
//	return true;
//}

bool CPCMain::ReLoadCashShopVersion(TCHAR* pszDescriptor, int& iMajorVer, int& iMinorVer)
{

	CLDPLoader ldtLoader;
	ldtLoader.Init();
	SPLDTManager* pLDTManager = ldtLoader.GetLDTManager();
	
	if(!pLDTManager)return false;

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
	const int fieldCount = 1;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Check",
	};

	int		iKeyID = 0;
	for( int record = 0; record < recordCount; record++ )
	{
		iKeyID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKeyID, FieldList[field] ,ldtField[field]); 	
		}

		if(iKeyID == LOGIC_VALUE_CASHSHOP_MAJOR)
		{
			iMajorVer = ldtField[0].uData.lValue;
		}
		
		if(iKeyID == LOGIC_VALUE_CASHSHOP_MINOR)
		{
			iMinorVer = ldtField[0].uData.lValue;
		}
	}

	return true;
}
bool CPCMain::ProcReLoadCashShop(TCHAR* pszDescriptor)
{

	int iMajorVer = 0;
	int iMinorVer = 0;
	
	if(!ReLoadCashShopVersion(RES_FNAME_LDT_GLOBAL_SYS, iMajorVer, iMinorVer ))
	{
		SC_ERROR("ReLoadCashShopVersion Fail \n");	
		return false;
	}

	SC_ERROR("=======================================================================================\n");
	TCHAR szError[1000] = {0,};
	sprintf(szError, " CashShop Version Reload : [%s] MajorVer[%d->%d] MinorVer[%d->%d]\n", pszDescriptor, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR), iMajorVer, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR), iMinorVer );
	SC_ERROR(szError);

	GetCashShopInfoManager()->Clear();

	//SC_ERROR("=======================================================================================\n");
	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " CashShop Data Clear : [%s,%s]\n",RES_FNAME_LDT_CASHSHOP, RES_FNAME_LDT_CASHSHOP_MINOR);
	SC_ERROR(szError);

	//SC_ERROR("=======================================================================================\n");
	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " CashShop Major Data Reload Start : [%s]\n",RES_FNAME_LDT_CASHSHOP);
	SC_ERROR(szError);

	if(!GetCashShopInfoManager()->LoadLDT(RES_FNAME_LDT_CASHSHOP, true))
	{
		SC_ERROR("ReLoadCashShopMajorData Fail \n");	
		return false;
	}

	if(iMajorVer != GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR))
	{
		SET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MAJOR, iMajorVer);
	}

	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " CashShop Major Data Reload End : [%s]\n",RES_FNAME_LDT_CASHSHOP);
	SC_ERROR(szError);

	//SC_ERROR("=======================================================================================\n");
	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " CashShop Minor Data Reload Start: [%s]\n",RES_FNAME_LDT_CASHSHOP_MINOR);
	SC_ERROR(szError);

	if(iMinorVer != GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR))
	{
		if(!GetCashShopInfoManager()->LoadMinorLDT(RES_FNAME_LDT_CASHSHOP_MINOR, true))
		{
			SC_ERROR("ReLoadCashShopMinorData Fail \n");	
			return false;
		}

		SET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_MINOR, iMinorVer);
	}

	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " CashShop Minor Data Reload End: [%s]\n",RES_FNAME_LDT_CASHSHOP_MINOR);
	SC_ERROR(szError);

	SC_ERROR("=======================================================================================\n");

	return true;
}


bool CPCMain::ReLoadHotCashShopVersion(TCHAR* pszDescriptor, int& iHotVer)
{

	CLDPLoader ldtLoader;
	ldtLoader.Init();
	SPLDTManager* pLDTManager = ldtLoader.GetLDTManager();
	
	if(!pLDTManager)return false;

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
	const int fieldCount = 1;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Check",
	};

	int		iKeyID = 0;
	for( int record = 0; record < recordCount; record++ )
	{
		iKeyID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKeyID, FieldList[field] ,ldtField[field]); 	
		}

		if(iKeyID == LOGIC_VALUE_CASHSHOP_HOT)
		{
			iHotVer = ldtField[0].uData.lValue;
		}
	}

	return true;
}


bool CPCMain::ProcReLoadHotCashShop(TCHAR* pszDescriptor)
{
	int iHotVer = 0;
	
	if(!ReLoadHotCashShopVersion(RES_FNAME_LDT_GLOBAL_SYS, iHotVer))
	{
		SC_ERROR("ReLoadHotCashShopVersion Fail \n");	
		return false;
	}

	SC_ERROR("=======================================================================================\n");
	TCHAR szError[1000] = {0,};
	sprintf(szError, " Hot CashShop Version Reload : [%s] HotVer[%d->%d] \n", pszDescriptor, GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT), iHotVer );
	SC_ERROR(szError);

	GetCashShopInfoManager()->ClearHotData();

	//SC_ERROR("=======================================================================================\n");
	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " Hot CashShop Data Clear : [%s]\n", RES_FNAME_LDT_CASHSHOP_HOT);
	SC_ERROR(szError);

	//SC_ERROR("=======================================================================================\n");
	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " Hot CashShop Data Reload Start: [%s]\n", RES_FNAME_LDT_CASHSHOP_HOT);
	SC_ERROR(szError);

	if(iHotVer != GET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT))
	{
		if(!GetCashShopInfoManager()->LoadHotLDT(RES_FNAME_LDT_CASHSHOP_HOT, true))
		{
			SC_ERROR("ReLoadCashShopHotData Fail \n");	
			return false;
		}

		SET_GLOBAL_VALUE(LOGIC_VALUE_CASHSHOP_HOT, iHotVer);
	}

	ZeroMemory(szError, sizeof(TCHAR)*1000);
	sprintf(szError, " Hot CashShop Data Reload End: [%s]\n", RES_FNAME_LDT_CASHSHOP_HOT);
	SC_ERROR(szError);

	SC_ERROR("=======================================================================================\n");

	return true;
}
