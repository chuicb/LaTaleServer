// ItemInfo.cpp
//
// LDT파일로 부터 읽어들인 아이템 정보 관리


#include "stdafx.h"
#include "ItemInfo.h"
#include <map>

#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
#include "../LataleMapLoader/SPResourceDEF.h"
#include "LDPLoader.h"
//}
extern int g_iServerType;

//////////////////////////////////////////////////////////////////////////
// CItemInfo
//////////////////////////////////////////////////////////////////////////
CItemInfoManager* CItemInfoManager::m_pInstance = NULL;

CItemInfo::CItemInfo()
:m_iItemID(0)		// 번호
,m_iStackCount(1)	// 스텍커블 여부.
{
	memset(m_strItemName,0,MAX_ITEM_NAME + 1);
}

//////////////////////////////////////////////////////////////////////////
// CItemInfoManager
//////////////////////////////////////////////////////////////////////////
CItemInfoManager::~CItemInfoManager()
{
	Reset();
}

bool CItemInfoManager::Init()
{
	m_ItemInfoList.clear();


	if(!LoadItemInfo(RES_FNAME_LDT_ITEM_CLUSTER1))
	{
		return false;
	}

	if(!LoadItemInfo(RES_FNAME_LDT_ITEM_CLUSTER2))
	{
		return false;
	}

	if(!LoadItemInfo(RES_FNAME_LDT_ITEM_CLUSTER3))
	{
		return false;
	}

//	Debug();

	return true;
}

bool CItemInfoManager::LoadItemInfo(TCHAR* pszDescriptor)
{
	int j = 0;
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
	const int fieldCount = 6;
	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Name",
		"_RareLimit",
		"_ItemLvValue",
		"_AuctionCategory",
		"_AuctionQuality",
		"_CashCheck",
	};

	j = 0;
	int	iKey;
	CItemInfo* pItemInfo = NULL;

	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("ITEM INFO : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		if(iKey)
		{
			pItemInfo = new CItemInfo;
			if(pItemInfo)
			{
				pItemInfo->m_iItemID = iKey;

				_tcsncpy( pItemInfo->m_strItemName,	ldtField[j].uData.pValue,MAX_ITEM_NAME); ++j; //"_Name",

				pItemInfo->m_iRare					= ldtField[j].uData.lValue;j++;//"_RareLimit",
				pItemInfo->m_iItemLv				= (short)ldtField[j].uData.lValue;j++;
				pItemInfo->m_iAuctionCategory		= ldtField[j].uData.lValue;j++;
				pItemInfo->m_iQuality				= (UINT8)ldtField[j].uData.lValue;j++;
				pItemInfo->m_bCash					= (bool)ldtField[j].uData.lValue;j++;

				if(!GetItemInfoManager()->SetData(pItemInfo))
				{
					GetItemInfoManager()->Reset();
					SAFE_DELETE(pItemInfo);
					SAFE_RELEASE(pLDTFile);
					return false;
				}
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

void CItemInfoManager::Reset()
{
	// Item Info
	ITEM_INFO_ITR posItemInfo = m_ItemInfoList.begin();
	while(m_ItemInfoList.end() != posItemInfo)
	{
		SAFE_DELETE ((*posItemInfo).second);
		++posItemInfo;
	}

	m_ItemInfoList.clear();

}

CItemInfo* CItemInfoManager::GetInfo(ITEMID iItemID)
{
	ITEM_INFO_ITR pos = m_ItemInfoList.find(iItemID);

	if(pos != m_ItemInfoList.end())
		return (CItemInfo *)((*pos).second);
	return NULL;
}

void CItemInfoManager::Debug()
{
	ITEM_INFO_ITR itrCurr = m_ItemInfoList.begin();
	ITEM_INFO_ITR itrEnd = m_ItemInfoList.end();

	CItemInfo *pItemInfo;

	while(itrCurr != itrEnd)
	{
		pItemInfo = (CItemInfo*)((*itrCurr).second);
		itrCurr ++;
	}
}

bool CItemInfoManager::SetData(CItemInfo *pItemInfo)
{
	if(!pItemInfo) return false;
	ITEM_INFO_LIST::iterator pos = m_ItemInfoList.find(pItemInfo->m_iItemID);
	if(pos != m_ItemInfoList.end())
	{
		char szError[512] = {0,};
		sprintf(szError, "CItemInfoManager::SetData -- if(pos != m_ItemInfoList.end()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    iItemID = %d\n", pItemInfo->m_iItemID);
		SC_ERROR(szError);		assert(false && "ItemInfo already exists\n" );

		SAFE_DELETE(pItemInfo);
		return true;
	}

	m_ItemInfoList.insert(ITEM_INFO_LIST::value_type(pItemInfo->m_iItemID, pItemInfo));

	return true;
}

