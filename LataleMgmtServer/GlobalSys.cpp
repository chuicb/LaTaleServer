#include "stdafx.h"
#include "GlobalSys.h"
#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
#include "../LataleMapLoader/LDPLoader.h"
#include "../LataleMapLoader/SPResourceDEF.h"
#include "GlobalDefines_Share.h"
bool LoadGlobalSysLDT(TCHAR* pszDescriptor)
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
	const int fieldCount = 1;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Check",
	};

	int		iKeyID;

	DebugPrint("=======================================================================================\n");
	DebugPrint("GlobalSys : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		iKeyID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKeyID, FieldList[field] ,ldtField[field]); 	
		}

		if(iKeyID && iKeyID < LOGIC_VALUE_MAX)
		{
			SET_GLOBAL_VALUE(iKeyID,ldtField[0].uData.lValue);
		}
		else
		{
			DebugPrint("%d\n",iKeyID);
		}

		if(!GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_MAX_LIST) || GET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_MAX_LIST)> 40) SET_GLOBAL_VALUE(LOGIC_VALUE_MAIL_MAX_LIST,40);
	}

#if 0
	// by zjp 2008-08-14
	if(GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STARTPRICE_FACTOR) < MIN_AUCTION_STARTPRICE_FACTOR || GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STARTPRICE_FACTOR) > MAX_AUCTION_STARTPRICE_FACTOR ||
	GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_GAMEPRICE_FACTOR) < MIN_AUCTION_GAMEPRICE_FACTOR || GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_GAMEPRICE_FACTOR) > MAX_AUCTION_GAMEPRICE_FACTOR ||
	GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STANDARD_FACTOR) < MIN_AUCTION_STANDARDPRICE_FACTOR || GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STANDARD_FACTOR) > MAX_AUCTION_STANDARDPRICE_FACTOR )
	{
		char szError[512] = {0,};
		sprintf(szError, "LoadGlobalSysLDT() ID %d, Value %d,ID %d, Value %d ,ID %d, Value %d \n",
			LOGIC_VALUE_AUCTION_STARTPRICE_FACTOR ,	GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STARTPRICE_FACTOR), 
			LOGIC_VALUE_AUCTION_GAMEPRICE_FACTOR,GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_GAMEPRICE_FACTOR), 
			LOGIC_VALUE_AUCTION_STANDARD_FACTOR,GET_GLOBAL_VALUE(LOGIC_VALUE_AUCTION_STANDARD_FACTOR));
		SC_ERROR(szError);
		SAFE_RELEASE(pLDTFile);
		return false;
	}
#endif
	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);
	//
	return true;
}