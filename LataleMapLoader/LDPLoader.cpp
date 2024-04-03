#include "stdafx.h"

#include "PacketID.h"
#include "LDPLoader.h"

#include "../LataleGameServer/StringTable.h"

#include "../LataleGameLogic/SystemManager.h"
#include "../LataleGameLogic/SkillManager.h"
#include "../LataleGameLogic/MotionManager.h"
#include "../LataleGameLogic/FestivalManager.h"
#include "../LataleGameLogic/GiftManager.h"
#include "../LataleGameServer/MapManager.h"

#include "PacketID.h"

// LDT 
//{
	#include "SPLDTFile.h"
	#include "SPLDTManager.h"
	#include "SPResourceDef.h"
//}


#include "../LataleGameLogic/EventManager.h"
#include "../LataleGameLogic/ItemInfo.h"
#include "../LataleGameLogic/LootingInfoManager.h"
#include "../LataleGameLogic/Loot.h"
#include "../LataleGameLogic/MobManager2.h"
#include "../LataleGameLogic/DataStructure.h"
#include "../LataleGameServer/NPCManager.h"
#include "../LataleGameLogic/ExpManager.h"
#include "../LataleGameLogic/EffectManager.h"
#include "../LataleGameLogic/Skill.h"
#include "../LataleGameLogic/SkillManager.h"
#include "../LataleGameLogic/KnockBack.h"
#include "../LataleGameLogic/QuestInfoList.h"
#include "../LataleGameLogic/QuestRewardInfoList.h"
#include "../LataleGameLogic/QuestGroupList.h"
#include "../LataleGameLogic/QuestDropItemInfoList.h"
#include "../LataleGameLogic/MobLvFactorList.h"
#include "../LataleGameLogic/TeamFactorList.h"
#include "../LataleGameLogic/TeamLvFactorList.h"
#include "../LataleGameLogic/CashShopInfo.h"
#include "../LataleGameLogic/CashShopInfoManager.h"
#include "../LataleGameLogic/BeautyShopInfoManager.h"
#include "../LataleGameLogic/TitleInfoList.h"
#include "../LataleGameLogic/EnchantInfoManager.h"
#include "../LataleGameLogic/ItemUpgradeInfoManager.h"
#include "../LataleGameLogic/FreeMarketInfoList.h"
#include "../LataleGameLogic/WayPointInfoList.h"
#include "../LataleGameLogic/ItemAddTimeInfoList.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/GuildInfoList.h"
#include "../LataleGameLogic/IndunInfoList.h"
#include "../LataleGameLogic/GuildAuthorityInfoList.h"
#include "../LataleGameLogic/CropInfoList.h"
#include "../LataleGameLogic/BoosterInfoList.h"
#include "../LataleGameLogic/IndunMissionInfoList.h"
#include "../LataleGameLogic/RecallInfoList.h"
#include "../LataleGameLogic/GuildMarkInfoList.h"
#include "../LataleGameLogic/PVPIndunInfoList.h"
#include "../LataleGameLogic/PVPPointInfoList.h"
#include "../LataleGameLogic/MapEventInfoList.h" // 2008.03.18 dhpark 채널내 맵이벤트 동적생성을 위해서 인포데이터풀을 추가합니다. LDT로딩은 CEventManager()->Init()에서 합니다.(기존구조따름)
#include "../LataleGameLogic/BugleInfoList.h"
#include "../LataleGameLogic/quickbuyinfolist.h"
#include "../LataleGameLogic/EffectItemInfoList.h"
#include "../LataleGameLogic/MailNotifyList.h"
#include "../LataleGameLogic/gambleprobabiltymanagerch.h"
#include "../LataleGameLogic/gambleitemmanagerch.h"
#include "../LataleGameLogic/gambleitemsetmanager.h"
#include "../LataleGameLogic/ServerNotice.h"
#include "../LataleGameLogic/ServerNotice.h"
#include "../LataleGameLogic/ItemUpgradeJew.h"
#include "../LataleGameLogic/petsspfoodmanager.h"
#include "../LataleGameLogic/petlevelmanager.h"

#include "SPStage.h"
#include "SPStageManager.h"

extern TCHAR g_szRescourceDir[MAX_PATH];

//#ifdef _DEBUG
	extern int g_iMaxMOB;
//#endif

CLDPLoader::CLDPLoader(void) : m_pLDTManager(NULL)
{
}

CLDPLoader::~CLDPLoader(void)
{
	if(m_pLDTManager)
		m_pLDTManager->Release();
}

bool CLDPLoader::Init()
{
	m_pLDTManager = SPLDTManager::Create();
	if(!m_pLDTManager)
		return false;

	m_pLDTManager->SetResourceDir(g_szRescourceDir);

	return true;
}


// pszDescriptor = RES_FNAME_LDT_LOGINSERVER_INFO
//
bool CLDPLoader::LoadLDT(TCHAR* pszDescriptor)
{
	assert(pszDescriptor);
	if(!pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}

	int recordCount = pLDTFile->GetItemCount();
	LDT_Field ldtField1;
	LDT_Field ldtField2;
	LDT_Field ldtField3;
	LDT_Field ldtField4;

	int		iItemID;

	DebugPrint("=======================================================================================\n");
	DebugPrint("LoginServerInfo : ID,Name,IPAddress,Port\n");

	for( int record = 0; record < recordCount; record++ )
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		//_ID				로긴 서버 ID	num
		//_NAME				서버 이름		txt
		//_IP				ip address		txt
		//_PORT				port #			num

		pLDTFile->GetFieldFromLable( iItemID, "_ID",	ldtField1);
		pLDTFile->GetFieldFromLable( iItemID, "_NAME",	ldtField2); 
		pLDTFile->GetFieldFromLable( iItemID, "_IP",	ldtField3); 
		pLDTFile->GetFieldFromLable( iItemID, "_PORT",	ldtField4);

		if(ldtField4.uData.lValue == 0)
			break;
		DebugPrint("ServerID=[%d] [%s] [%s:%d]\n",ldtField1.uData.lValue,ldtField2.uData.pValue,ldtField3.uData.pValue,ldtField4.uData.lValue);

		//...

	}
	DebugPrint("=======================================================================================\n");
	SAFE_RELEASE(pLDTFile);

	return true;
}


// pszDescriptor = RES_FNAME_LDT_MAP_EVENT
//
bool CLDPLoader::LoadMapEventLDT(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}

	int recordCount = pLDTFile->GetItemCount();
	LDT_Field ldtFieldName;
	
	LDT_Field ldtFieldStageID;
	LDT_Field ldtFieldMapGroupID;
	LDT_Field ldtFieldMapID;
	LDT_Field ldtFieldPosX;
	LDT_Field ldtFieldPosY;
	
	LDT_Field ldtFieldLeft;
	LDT_Field ldtFieldTop;
	LDT_Field ldtFieldRight;
	LDT_Field ldtFieldBottom;

	LDT_Field ldtFieldEventType;
	LDT_Field ldtFieldEventSubType;
	LDT_Field ldtFieldEventTypeID;
	
	LDT_Field ldtFieldReq1_Type;
	LDT_Field ldtFieldReq1_ID;
	LDT_Field ldtFieldReq1_Velue1;
	LDT_Field ldtFieldReq1_Velue2;

	LDT_Field ldtFieldReq2_Type;
	LDT_Field ldtFieldReq2_ID;
	LDT_Field ldtFieldReq2_Velue1;
	LDT_Field ldtFieldReq2_Velue2;

	LDT_Field ldtFieldConsumeItemID;
	LDT_Field ldtFieldConsumeItemCount;

#ifdef __ADD_GUILD
	LDT_Field ldtFieldDynamicCreate;
#endif

	int		iItemID;

	DebugPrint("=======================================================================================\n");
	DebugPrint("MapEventInfo : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		pLDTFile->GetFieldFromLable( iItemID, "_Name",					ldtFieldName);
		pLDTFile->GetFieldFromLable( iItemID, "_StageID",				ldtFieldStageID); 
		pLDTFile->GetFieldFromLable( iItemID, "_MapGroupID",			ldtFieldMapGroupID); 
		pLDTFile->GetFieldFromLable( iItemID, "_MapID",					ldtFieldMapID);
		pLDTFile->GetFieldFromLable( iItemID, "_PosX",					ldtFieldPosX);
		pLDTFile->GetFieldFromLable( iItemID, "_PosY",					ldtFieldPosY);
		pLDTFile->GetFieldFromLable( iItemID, "_RectLeft",				ldtFieldLeft);
		pLDTFile->GetFieldFromLable( iItemID, "_RectTop",				ldtFieldTop);
		pLDTFile->GetFieldFromLable( iItemID, "_RectRight",				ldtFieldRight);
		pLDTFile->GetFieldFromLable( iItemID, "_RectBottom",			ldtFieldBottom);
		pLDTFile->GetFieldFromLable( iItemID, "_EventType",				ldtFieldEventType);
		pLDTFile->GetFieldFromLable( iItemID, "_EventSubType",			ldtFieldEventSubType);
		pLDTFile->GetFieldFromLable( iItemID, "_EventTypeID",			ldtFieldEventTypeID);
		pLDTFile->GetFieldFromLable( iItemID, "_Require1_Type",			ldtFieldReq1_Type);
		pLDTFile->GetFieldFromLable( iItemID, "_Require1_ID",			ldtFieldReq1_ID);
		pLDTFile->GetFieldFromLable( iItemID, "_Require1_Value1",		ldtFieldReq1_Velue1);
		pLDTFile->GetFieldFromLable( iItemID, "_Require1_Value2",		ldtFieldReq1_Velue2);
		pLDTFile->GetFieldFromLable( iItemID, "_Require2_Type",			ldtFieldReq2_Type);
		pLDTFile->GetFieldFromLable( iItemID, "_Require2_ID",			ldtFieldReq2_ID);
		pLDTFile->GetFieldFromLable( iItemID, "_Require2_Value1",		ldtFieldReq2_Velue1);
		pLDTFile->GetFieldFromLable( iItemID, "_Require2_Value2",		ldtFieldReq2_Velue2);
		pLDTFile->GetFieldFromLable( iItemID, "_Consumption_ItemID",	ldtFieldConsumeItemID);
#ifdef __ADD_GUILD
		pLDTFile->GetFieldFromLable( iItemID, "_Field_Dynamic_Create",	ldtFieldDynamicCreate);
#endif

		MAPEVENT_INFO mapEvent;
		memset(&mapEvent,0,sizeof(MAPEVENT_INFO));

		mapEvent.id = iItemID;
		_tcsncpy(mapEvent.name,	ldtFieldName.uData.pValue,LEN_NAME);
		mapEvent.mapInfo.uiStageID				= (UINT16)ldtFieldStageID.uData.lValue;
		mapEvent.mapInfo.uiMapGroupID			= (UINT16)ldtFieldMapGroupID.uData.lValue;
		mapEvent.mapInfo.uiMapID				= (UINT16)ldtFieldMapID.uData.lValue;
		mapEvent.posX							= (float)ldtFieldPosX.uData.lValue ;
		mapEvent.posY							= (float)ldtFieldPosY.uData.lValue;			
		mapEvent.rectLeft						= (float)ldtFieldLeft.uData.lValue;
		mapEvent.rectTop						= (float)ldtFieldTop.uData.lValue;	
		mapEvent.rectRight						= (float)ldtFieldRight.uData.lValue;
		mapEvent.rectBottom						= (float)ldtFieldBottom.uData.lValue;
		mapEvent.eventType						= (UINT8)ldtFieldEventType.uData.lValue;
		mapEvent.eventSubType					= ldtFieldEventSubType.uData.lValue;
		mapEvent.eventTypeID					= ldtFieldEventTypeID.uData.lValue;
		mapEvent.requireInfo[0].requireType		= ldtFieldReq1_Type.uData.lValue;
		mapEvent.requireInfo[0].requireID		= ldtFieldReq1_ID.uData.lValue;
		mapEvent.requireInfo[0].requireValue1	= ldtFieldReq1_Velue1.uData.lValue;
		mapEvent.requireInfo[0].requireValue2	= ldtFieldReq1_Velue2.uData.lValue;
		mapEvent.requireInfo[1].requireType		= ldtFieldReq2_Type.uData.lValue;
		mapEvent.requireInfo[1].requireID		= ldtFieldReq2_ID.uData.lValue;
		mapEvent.requireInfo[1].requireValue1	= ldtFieldReq2_Velue1.uData.lValue;
		mapEvent.requireInfo[1].requireValue2	= ldtFieldReq2_Velue2.uData.lValue;
		mapEvent.iConsumeItemID					= ldtFieldConsumeItemID.uData.lValue;
#ifdef __ADD_GUILD
		mapEvent.byDynamicCreate				= ldtFieldDynamicCreate.uData.lValue;
#endif


// 2008.03.18 dhpark 이벤트툴추가에 따라서 채널내 MapEvent동적생성 가능하도록 수정하기위해 데이터풀 생성
#ifdef __ADD_GLOBALEVENT
		MAPEVENT_INFO* pMapEvent = new MAPEVENT_INFO;
		if(!pMapEvent)
		{
			SAFE_RELEASE(pLDTFile);
			return false;
		}
		memcpy(pMapEvent, &mapEvent, sizeof(MAPEVENT_INFO));

		// 리스트에 추가
		if(!GetMapEventInfoList()->Add(pMapEvent->id, pMapEvent))
		{
			SAFE_DELETE(pMapEvent);
			SAFE_RELEASE(pLDTFile);
			return false;
		}
#else
		if(!GetEventManager()->SetMapEventInfo(&mapEvent))
		{
			SAFE_RELEASE(pLDTFile);
			return false;
		}
#endif
	}
	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


//// pszDescriptor = RES_FNAME_LDT_EVENT_PORTAL
////
//bool CLDPLoader::LoadEventPortalLDT(TCHAR* pszDescriptor)
//{
//	assert(m_pLDTManager && pszDescriptor);
//	if(!m_pLDTManager || !pszDescriptor) return false;
//
//	SPLDTFile* pLDTFile;
//	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
//	if(pLDTFile == NULL) 
//	{
//#ifdef _DEBUG
//		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
//#endif		
//		return false;
//	}
//
//	int recordCount = pLDTFile->GetItemCount();
//
//	LDT_Field ldtFieldStageID;
//	LDT_Field ldtFieldMapGroupID;
//	LDT_Field ldtFieldMapID;
//	LDT_Field ldtFieldPosX;
//	LDT_Field ldtFieldPosY;
//
//	int		iItemID;
//
//	DEST_SPOT portalInfo;
//
//	DebugPrint("=======================================================================================\n");
//	DebugPrint("DEST_SPOT : [%s]\n",pszDescriptor);
//
//	CEventManager::hashmapEventPortalInfo& hmEventPortalInfo = GetEventManager()->GetEventPoralInfo();
//
//	for( int record = 0; record < recordCount; record++ )
//	{
//		iItemID = pLDTFile->GetPrimaryKey( record );
//
//		pLDTFile->GetFieldFromLable( iItemID, "_StageID",			ldtFieldStageID); 
//		pLDTFile->GetFieldFromLable( iItemID, "_MapGroupID",		ldtFieldMapGroupID); 
//		pLDTFile->GetFieldFromLable( iItemID, "_MapID",				ldtFieldMapID);
//		pLDTFile->GetFieldFromLable( iItemID, "_PosX",				ldtFieldPosX);
//		pLDTFile->GetFieldFromLable( iItemID, "_PosY",				ldtFieldPosY);
//
//		memset(&portalInfo,0,sizeof(DEST_SPOT));
//
//		portalInfo.id = iItemID;
//		portalInfo.stageID = (short)ldtFieldStageID.uData.lValue;
//		portalInfo.mapGroupID = (short)ldtFieldMapGroupID.uData.lValue;
//		portalInfo.mapID = (short)ldtFieldMapID.uData.lValue;
//
//		SPStage* pStage = g_StageManager.GetCurStage(portalInfo.stageID);
//		if(!pStage) 
//		{
//			assert(false && "Invalid StageID");
//			continue;
//		}
//
//		SPMapGroup* pMapGroup = pStage->GetMapGroup(portalInfo.mapGroupID);
//		if(!pMapGroup)
//		{
//			assert(false && "Invalid MapGroupID");
//			continue;
//		}		
//		int iMapWidth = static_cast<int>(pMapGroup->m_vpMapInfo[0]->fMapWidth);
//		int iMapHeight = static_cast<int>(pMapGroup->m_vpMapInfo[0]->fMapHeight);
//		MAP_LINK iLink = pMapGroup->m_iMapLink;
//
//		if(iLink != MAP_LINK_VERTICAL) 
//		{
//			portalInfo.posX	= (float)(ldtFieldPosX.uData.lValue + portalInfo.mapID * iMapWidth);
//			portalInfo.posY	= (float)ldtFieldPosY.uData.lValue;			
//		}
//		else if(iLink == MAP_LINK_VERTICAL) 
//		{
//			portalInfo.posX	= (float)ldtFieldPosX.uData.lValue;
//			portalInfo.posY	= (float)(ldtFieldPosY.uData.lValue  + portalInfo.mapID * iMapHeight);
//		}
//	
//		DebugPrint("\tkey=[%d] ItemID=[%d] map=[%d,%d,%d] pos=[%.2f,%.2f]\n",portalInfo.id,
//			portalInfo.id,portalInfo.stageID,portalInfo.mapGroupID,portalInfo.mapID,portalInfo.posX,portalInfo.posY);
//	
//		DEST_SPOT* pPortal = new DEST_SPOT;
//		if(pPortal)
//		{
//			memcpy(pPortal,&portalInfo,sizeof(DEST_SPOT));
//			hmEventPortalInfo.insert(CEventManager::hashmapEventPortalInfo::value_type(portalInfo.id,pPortal));
//		}
//	}
//	DebugPrint("=======================================================================================\n");
//
//	SAFE_RELEASE(pLDTFile);
//
//	return true;
//}

// pszDescriptor = RES_FNAME_LDT_ITEM_SET
//
bool CLDPLoader::LoadItemSetLDT(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 40;

	//typedef char szLabel[30]    FIELD_LABEL;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{

		"_ItemID1",
		"_ItemProbability1",
		"_ItemID2",
		"_ItemProbability2",
		"_ItemID3",
		"_ItemProbability3",
		"_ItemID4",
		"_ItemProbability4",
		"_ItemID5",
		"_ItemProbability5",
		"_ItemID6",
		"_ItemProbability6",
		"_ItemID7",
		"_ItemProbability7",
		"_ItemID8",
		"_ItemProbability8",
		"_ItemID9",
		"_ItemProbability9",
		"_ItemID10",
		"_ItemProbability10",
		"_ItemID11",
		"_ItemProbability11",
		"_ItemID12",
		"_ItemProbability12",
		"_ItemID13",
		"_ItemProbability13",
		"_ItemID14",
		"_ItemProbability14",
		"_ItemID15",
		"_ItemProbability15",
		"_ItemID16",
		"_ItemProbability16",
		"_ItemID17",
		"_ItemProbability17",
		"_ItemID18",
		"_ItemProbability18",
		"_ItemID19",
		"_ItemProbability19",
		"_ItemID20",
		"_ItemProbability20",
	};
	
	

	int		iItemID;

//
	DebugPrint("=======================================================================================\n");
	DebugPrint("ItemSetInfo : [%s]\n",pszDescriptor);

	CLootingItemSet *pItemSet;

	for( int record = 0; record < recordCount; record++ )
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iItemID, FieldList[field] ,ldtField[field]); 	
		}
	
		pItemSet = new CLootingItemSet;

		if(pItemSet)
		{

			pItemSet->Init();
			pItemSet->m_iSetID = iItemID;

			int j = 0;
			for(int i = 0 ; i < 20 ; ++i)
			{

				pItemSet->m_ItemList[i].iItemID = ldtField[j].uData.lValue; 
				++j;
				pItemSet->m_ItemList[i].iProb = ldtField[j].uData.lValue; 
				++j;

			}

			if(!GetLootingInfoManager()->SetLootingItemSet(pItemSet))
			{
				SAFE_DELETE(pItemSet);
				SAFE_RELEASE(pLDTFile);
				return false;
			}
		}
		else
		{
			SAFE_RELEASE(pLDTFile);
			return false;
		}

	}
	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


// pszDescriptor = RES_FNAME_LDT_ITEM_SET
//
bool CLDPLoader::LoadMobLootLDT(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 29;


	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{

			"_XP",
			"_ElyProbability",
			"_ElyMin",
			"_ElyMax",
			"_ItemID1",
			"_ItemProbability1",
			"_ItemID2",
			"_ItemProbability2",
			"_ItemID3",
			"_ItemProbability3",
			"_ItemSetID1",
			"_ItemSetProbability1",
			"_ItemSetID2",
			"_ItemSetProbability2",
			"_ItemSetID3",
			"_ItemSetProbability3",
			"_ItemSetID4",
			"_ItemSetProbability4",
			"_ItemSetID5",
			"_ItemSetProbability5",
			"_ItemSetID6",
			"_ItemSetProbability6",
			"_ItemSetID7",
			"_ItemSetProbability7",

			"_RareProbability1",
			"_RareProbability2",
			"_RareProbability3",
			"_RareProbability4",
			"_RareProbability5",

	};

	int		iItemID;

	CLoot *pLootInfo = NULL;

	for( int record = 0; record < recordCount; record++ )
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iItemID, FieldList[field] ,ldtField[field]); 	
		}
		
		pLootInfo = new CLoot;
		if(pLootInfo)
		{
			pLootInfo->m_iMobID = iItemID;

			pLootInfo->m_iExp = ldtField[0].uData.lValue;	//"_XP",
			pLootInfo->m_iProbMoney = ldtField[1].uData.lValue;	//"_ElyProbability",
			pLootInfo->m_iMinMoney = ldtField[2].uData.lValue;	//"_ElyMin",
			pLootInfo->m_iMaxMoney = ldtField[3].uData.lValue;	//"_ElyMax",

			int i=4;
			int j = 0;
			for (j=0; j<MAX_LOOT_ITEM; ++j)
			{
				pLootInfo->m_LootingItem[j].ItemID = ldtField[i].uData.lValue;   // "_ItemID1" 
				++i;
				pLootInfo->m_LootingItem[j].Probability = ldtField[i].uData.lValue; // "_ItemProbability1"
				++i;

			}

			for (j=0; j<MAX_LOOT_ITEM_SET; ++j)
			{
				pLootInfo->m_LootingItemSet[j].ItemSetID = ldtField[i].uData.lValue;   //"_ItemSetID1",
				++i;
				pLootInfo->m_LootingItemSet[j].Probability = ldtField[i].uData.lValue; //"_ItemSetProbabilit
				++i;
			}

			for (j=0; j<MAX_ITEM_RARE; ++j)
			{
				pLootInfo->m_ProbItemRare[j][PROBABILITY_CUR] = ldtField[i].uData.lValue;   //"_ItemRare,
				if(pLootInfo->m_ProbItemRare[j][PROBABILITY_CUR] > 1000000)
				{
					pLootInfo->m_ProbItemRare[j][PROBABILITY_CUR] = 1000000;
					SC_ERROR("pLootInfo->m_ProbItemRare is Over 1000000 \n ");
				}
				++i;
				pLootInfo->SetProbAcc(j);

			}

			if(!GetMobManager2()->SetLootInfo(pLootInfo))
			{
				assert(false && "LootInfo fail");
				SAFE_DELETE(pLootInfo);
				SAFE_RELEASE(pLDTFile);
				return false;
			}
		}
		else
		{
			assert(false && "mob loot error");
			SAFE_RELEASE(pLDTFile);
			return false;
		}
		
#ifdef _DEBUG
		//		DebugPrint("\tItemID=[%d] map=[%d,%d,%d] pos=[%.2f,%.2f]\n",portalInfo.id,
		//			portalInfo.stageID,portalInfo.mapGroupID,portalInfo.mapID,portalInfo.posX,portalInfo.posY);
#endif

	}

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadItemSetDecisionLDT(int iDecisionOrder, TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 20;


	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_ItemID1",
		"_ItemID2",
		"_ItemID3",
		"_ItemID4",
		"_ItemID5",
		"_ItemID6",
		"_ItemID7",
		"_ItemID8",
		"_ItemID9",
		"_ItemID10",
		"_ItemID11",
		"_ItemID12",
		"_ItemID13",
		"_ItemID14",
		"_ItemID15",
		"_ItemID16",
		"_ItemID17",
		"_ItemID18",
		"_ItemID19",
		"_ItemID20",
	};

	int		iItemID;

	DECISION_ITEMSET* pDecisionInfo = NULL;

	int j=0;
	for( int record = 0; record < recordCount; record++ )
	{
		iItemID = pLDTFile->GetPrimaryKey( record );
		
		if(iItemID > 0)
		{
			for( int field = 0; field < fieldCount ; ++ field)
			{
				pLDTFile->GetFieldFromLable( iItemID, FieldList[field] ,ldtField[field]); 	
			}

			pDecisionInfo = new DECISION_ITEMSET;
			if(pDecisionInfo)
			{
				ZeroMemory(pDecisionInfo, sizeof(DECISION_ITEMSET));

				pDecisionInfo->iDecisionID = iItemID;

				for( j=0; j < MAX_ITEMSET_DECISION; ++j)
				{
					int iDecisionSetID = ldtField[j].uData.lValue;

					if(iDecisionSetID > 0)
					{
						pDecisionInfo->iDecisionSet[pDecisionInfo->iCount] = iDecisionSetID;
						pDecisionInfo->iCount++;
					}
				}

				if(!GetMobManager2()->SetDecisionInfo(iDecisionOrder, pDecisionInfo))
				{
					assert(false && "SetDecisionInfo");
					SAFE_DELETE(pDecisionInfo);
					SAFE_RELEASE(pLDTFile);
					return false;
				}
			}
			else
			{
				assert(false && "SetDecisionInfo error");
				SAFE_RELEASE(pLDTFile);
				return false;
			}

		}

#ifdef _DEBUG
		//		DebugPrint("\tItemID=[%d] map=[%d,%d,%d] pos=[%.2f,%.2f]\n",portalInfo.id,
		//			portalInfo.stageID,portalInfo.mapGroupID,portalInfo.mapID,portalInfo.posX,portalInfo.posY);
#endif

	}

	SAFE_RELEASE(pLDTFile);

	return true;
}
// pszDescriptor = RES_FNAME_LDT_STATLV
bool CLDPLoader::LoadStatLv(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	//
	int recordCount = pLDTFile->GetItemCount();
#ifdef __USE_ADD_EXP1
	const int fieldCount = 74;
#else
	const int fieldCount = 71;
#endif

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Lv",
		"_Class",
		"_MOD_BaseMHP",
		"_MOD_BaseMSP",
		"_Base_Luk_Prob",
		"_Base_Atk_Prob",
		"_Base_Def_Prob",
		"_Base_Ele_Prob",
		"_Base_Guard",
		"_Base_Atk_Min_Dam",
		"_Base_Atk_Max_Dam",
		"_Base_Ele_Min_Dam",
		"_Base_Ele_Max_Dam",
		"_Base_Speed_X",
		"_Base_Speed_Y",
		"_Base_Rope_Speed_X",
		"_Base_Rope_Speed_Y",
		"_Skill_Point",
		"_Stat_Point",
		"_BASE_WATER",
		"_BASE_EARTH",
		"_BASE_FIRE",
		"_BASE_WIND",
		"_BASE_EXP_MOD",
		"_BASE_ITEM_DROP_MOD",
		"_BASE_DAMAGE_ABSOLUTE",
		"_BASE_REDUCE_DAMAGE_ABSOLUTE",
		"_BASE_DEF_PENETRATION",
		"_BASE_ELE_PENETRATION",
		"_BASE_JUMP_ATK",
		"_BASE_NORMAL",
		"_BASE_HEAVY",
		"_BASE_CRITICAL_DAMAGE",
		"_BASE_ELE_CRITICAL_DAMAGE",
		"_BASE_HEAL_CRITICAL_AUGMENT",
		"_BASE_HEAL_CRITICAL_PROBABILITY",
		"_CLASS_MHP_FACTOR",
		"_CLASS_MSP_FACTOR",
		"_CLASS_RECV_HP_FACTOR",
		"_CLASS_RECV_SP_FACTOR",
		"_BASE_PHY_HIT_RATE",
		"_BASE_ELE_HIT_RATE",
		"_BASE_PHY_DODGE_RATE",
		"_BASE_ELE_DODGE_RATE",
		"_BASE_BACK_DAM",
		"_BASE_ELE_BACK_DAM",
		"_BASE_ATK_ADD_FACTOR",
		"_BASE_ATK_RATIO_FACTOR",
		"_BASE_ELE_ADD_FACTOR",
		"_BASE_ELE_RATIO_FACTOR",
		"_BASE_AMOR",
		"_BASE_HEAL_HP_ADD",
		"_BASE_HEAL_SP_ADD",
		"_BASE_HEAL_HP_FACTOR",
		"_BASE_HEAL_SP_FACTOR",
		"_BASE_ELE_DAMAGE_ABSOLUTE",
		"_BASE_ELE_REDUCE_DAMAGE_ABSOLUTE",
		"_BASE_WATER_MIN_DAM",
		"_BASE_WATER_MAX_DAM",
		"_BASE_WIND_MIN_DAM",
		"_BASE_WIND_MAX_DAM",
		"_BASE_FIRE_MIN_DAM",
		"_BASE_FIRE_MAX_DAM",
		"_BASE_EARTH_MIN_DAM",
		"_BASE_EARTH_MAX_DAM",
		"_BASE_RES_WATER",
		"_BASE_RES_WIND",
		"_BASE_RES_FIRE",
		"_BASE_RES_EARTH",
		"_BASE_DROP_SPEED",
		"_BASE_MAX_DROP_SPEED",
#ifdef __USE_ADD_EXP1
		"_EXP_FACTOR",
		"_EffectID1",
		"_EffectID2",
#endif
	};

	int	iKey;
	UINT16 iLv ;
	UINT8 ClassType;
	PC_STAT tBaseStat = {0,};

	//
	//DebugPrint("=======================================================================================\n");
	//DebugPrint("STATLV : [%s]\n",pszDescriptor);

	int j=0;
	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			if(!pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field])) 
			{
				//SAFE_RELEASE(pLDTFile);
				//return false;
			}
		}

		j = 0;

		iLv								= ldtField[j].uData.lValue;++j;
		ClassType						= ldtField[j].uData.lValue;++j;
		tBaseStat.Stat.iMaxHP			= ldtField[j].uData.lValue;++j;
		tBaseStat.Stat.iMaxSP			= ldtField[j].uData.lValue;++j;
		for(int i =0; i<STAT_TOTAL; ++i)
		{
			tBaseStat.Stat.iStatProb[i]	= ldtField[j].uData.lValue;++j;
		}
		
		tBaseStat.Stat.iGuard			= ldtField[j].uData.lValue;++j;//	"_Base_Guard",
		tBaseStat.Stat.iAtkMinDmg		= ldtField[j].uData.lValue;++j;//;"_Base_Atk_Min_Dmg",
		tBaseStat.Stat.iAtkMaxDmg		= ldtField[j].uData.lValue;++j;//"_Base_Atk_Max_Dmg",
		tBaseStat.Stat.iEleMinDmg		= ldtField[j].uData.lValue;++j;//"_Base_Ele_Min_Dmg",
		tBaseStat.Stat.iEleMaxDmg		= ldtField[j].uData.lValue;++j;//"_Base_Ele_Max_Dmg",
		tBaseStat.Speed.iSpeedX			= ldtField[j].uData.lValue;++j;//"_Base_Speed_X",
		tBaseStat.Speed.iSpeedY			= ldtField[j].uData.lValue;++j;//"_Base_Rope_Speed_X",
		tBaseStat.Speed.iRopeSpeedX		= ldtField[j].uData.lValue;++j;//"_Base_Rope_Speed_Y",
		tBaseStat.Speed.iRopeSpeedY		= ldtField[j].uData.lValue;++j;//"_Skill_Point",
		tBaseStat.Stat.iSkillPoint		= ldtField[j].uData.lValue;++j;
		tBaseStat.Stat.iStatPoint		= ldtField[j].uData.lValue;++j;

		for(int i=0; i<ELEMENT_ARRAY_TOTAL; ++i)
		{
			tBaseStat.Stat.iElement[i]	= ldtField[j].uData.lValue;++j;
		}
		tBaseStat.iExpFactor		= ldtField[j].uData.lValue;++j;
		tBaseStat.iItemDropFactor	= ldtField[j].uData.lValue;++j;
		tBaseStat.iAbsoluteIncDmgRatio		= ldtField[j].uData.lValue;++j;
		tBaseStat.iAbsoluteDecDmgRatio		= ldtField[j].uData.lValue;++j;
		tBaseStat.iPenetrationDmgRatio		= ldtField[j].uData.lValue;++j;
		tBaseStat.iPenetrationMagicDmgRatio	= ldtField[j].uData.lValue;++j;
		tBaseStat.iJumpAtk					= ldtField[j].uData.lValue;++j;
		tBaseStat.iNormalAtk				= ldtField[j].uData.lValue;++j;
		tBaseStat.iHeavyAtk					= ldtField[j].uData.lValue;++j;
		tBaseStat.iCriDmgRatio				= ldtField[j].uData.lValue;++j;

		tBaseStat.iBASE_ELE_CRITICAL_DAMAGE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_HEAL_CRITICAL_AUGMENT= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_HEAL_CRITICAL_PROBABILITY= ldtField[j].uData.lValue;++j;
		tBaseStat.iCLASS_MHP_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iCLASS_MSP_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iCLASS_RECV_HP_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iCLASS_RECV_SP_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_PHY_HIT_RATE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ELE_HIT_RATE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_PHY_DODGE_RATE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ELE_DODGE_RATE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_BACK_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ELE_BACK_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ATK_ADD_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ATK_RATIO_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ELE_ADD_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ELE_RATIO_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_AMOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_HEAL_HP_ADD= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_HEAL_SP_ADD= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_HEAL_HP_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_HEAL_SP_FACTOR= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ELE_DAMAGE_ABSOLUTE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_ELE_REDUCE_DAMAGE_ABSOLUTE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_WATER_MIN_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_WATER_MAX_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_WIND_MIN_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_WIND_MAX_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_FIRE_MIN_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_FIRE_MAX_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_EARTH_MIN_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_EARTH_MAX_DAM= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_RES_WATER= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_RES_WIND= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_RES_FIRE= ldtField[j].uData.lValue;++j;
		tBaseStat.iBASE_RES_EARTH= ldtField[j].uData.lValue;++j;
		tBaseStat.Speed.iDropSpeedNow		= ldtField[j].uData.lValue;++j;//"_Base_Rope_Speed_Y",
		tBaseStat.Speed.iDropSpeedMax		= ldtField[j].uData.lValue;++j;//"
#ifdef __USE_ADD_EXP1
		tBaseStat.iEffectExpFactor			= ldtField[j].uData.lValue;++j;//"
		tBaseStat.aryEffectID[0]			= ldtField[j].uData.lValue;++j;//"
		tBaseStat.aryEffectID[1]			= ldtField[j].uData.lValue;++j;//"
#endif
		GetLevelUpMgr()->SetData(iLv, ClassType, tBaseStat);
	} 

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_EXPERIENCE
bool CLDPLoader::LoadEXPERIENCE(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
		

	const char * FieldList[]=
	{
		"_MinXp",
		"_MaxXp",
	};

	int	iKey;
	EXP_INFO ExpInfo  = {0,};
	//
	//DebugPrint("=======================================================================================\n");
	//DebugPrint("EXPERIENCE : [%s]\n",pszDescriptor);

	CExpManager &ExpManager = GetLevelUpMgr()->GetExpMgr();

	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		ExpInfo.iMinExp = _atoi64(ldtField[0].uData.pValue);
		ExpInfo.iMaxExp = _atoi64(ldtField[1].uData.pValue);
		
		ExpManager.SetData(iKey, ExpInfo);
	}

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


bool CLDPLoader::LoadNPCLDT(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 10;


	LDT_Field ldtField[fieldCount];


	const char * FieldList[]=
	{
		"_CutInImage",
		"_Message",
		"_EventType1",
		"_TypeID1",
		"_EventType2",
		"_TypeID2",
		"_EventType3",
		"_TypeID3",
		"_EventType4",
		"_TypeID4",
	};

	int	iKey;

	//
	//DebugPrint("=======================================================================================\n");
	//DebugPrint("NPC : [%s]\n",pszDescriptor);


	CNPCManager::NPC_LIST& NPCList = GetNPCMgr()->GetNPCList();

	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		CNPC *tNpc = new CNPC(); 
		tNpc->SetNpcID(iKey);

		// 2005.09.15 dhpark NPC용 이벤트 타입을 클라이언트와 통일 / 퀘스트타입정보 저장
		int j=1;

		NPC_EVENT_TYPE EventType = NPC_EVENT_TYPE_NULL;
		int iEventValue = 0;

		for(int i=0; i<NPC_MAX_EVENT ; ++i)
		{
			++j;
			EventType	= (NPC_EVENT_TYPE)ldtField[j].uData.lValue;
			++j;
			iEventValue = ldtField[j].uData.lValue;

			switch (EventType)
			{
				case NPC_EVENT_TYPE_TRADE:
					if(!tNpc->SetShopInfo(GetNPCMgr()->GetShopInfo(iEventValue)))
					{
						char szError[512] = {0,};
						sprintf(szError, "CNPC::SetShopInfo %d \n", iEventValue);
						SC_ERROR(szError);
					}
					break;

				case NPC_EVENT_TYPE_STORAGE:
					if(iEventValue > 0)
						tNpc->m_bStorage = true;
					else
						tNpc->m_bStorage = false;

					break;

				case NPC_EVENT_TYPE_QUEST:
					tNpc->SetEventInfo(i, (UINT8)NPC_EVENT_TYPE_QUEST, (UINT32)iEventValue);
					break;

				case NPC_EVENT_TYPE_PORTAL: // 2007.07.31 rowid 이벤트포탈 구현
					tNpc->SetEventInfo(i, (UINT8)NPC_EVENT_TYPE_PORTAL, (UINT32)iEventValue);
					break;
				case NPC_EVENT_TYPE_CHANGE: // 2007.07.31 rowid 이벤트포탈 구현
					tNpc->SetEventInfo(i, (UINT8)NPC_EVENT_TYPE_CHANGE, (UINT32)iEventValue);
					break;

				default :
					break;
					
			}

		}

		NPCList.insert(CNPCManager::NPC_LIST::value_type(iKey, tNpc));

#ifdef _DEBUG
#endif
	}

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadNPCTradeLDT(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 51;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_BuyFactor",
		"_ID1",
		"_ID2",
		"_ID3",
		"_ID4",
		"_ID5",
		"_ID6",
		"_ID7",
		"_ID8",
		"_ID9",
		"_ID10",
		"_ID11",
		"_ID12",
		"_ID13",
		"_ID14",
		"_ID15",
		"_ID16",
		"_ID17",
		"_ID18",
		"_ID19",
		"_ID20",
		"_ID21",
		"_ID22",
		"_ID23",
		"_ID24",
		"_ID25",
		"_ID26",
		"_ID27",
		"_ID28",
		"_ID29",
		"_ID30",
		"_ID31",
		"_ID32",
		"_ID33",
		"_ID34",
		"_ID35",
		"_ID36",
		"_ID37",
		"_ID38",
		"_ID39",
		"_ID40",
		"_ID41",
		"_ID42",
		"_ID43",
		"_ID44",
		"_ID45",
		"_ID46",
		"_ID47",
		"_ID48",
		"_ID49",
		"_ID50",
	};

	int		iKey; // shop id

	//
	//DebugPrint("=======================================================================================\n");
	//DebugPrint("NPCTraceInfo : [%s]\n",pszDescriptor);
	
	NPC_TRADE tNpcTradeInfo;
	CNPCManager::NPC_SHOP_LIST& ShopList = GetNPCMgr()->GetShopList();

	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );

		memset(&tNpcTradeInfo, 0, sizeof(tNpcTradeInfo));

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		tNpcTradeInfo.iShopID = iKey;
		tNpcTradeInfo.iBuyPercent = ldtField[0].uData.lValue ;

		int i=1;
		int j = 0;
		for (j=0; j<MAX_NPC_TRADE_ITEM; ++j)
		{
			tNpcTradeInfo.iPackageID[j]	= ldtField[i].uData.lValue;   // "_ItemID1" 
			++i;
		}
		
		ShopList.insert(CNPCManager::NPC_SHOP_LIST::value_type(tNpcTradeInfo.iShopID, tNpcTradeInfo));

	}

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadNPCTradeItemLDT(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
	const char * FieldList[]=
	{
		"_ItemID",
		"_ItemRare",
		"_ItemCount",
		"_SellFactor"
	};


	int		iKey; // shop id

	//
	//DebugPrint("=======================================================================================\n");
	//DebugPrint("NPCTraceInfo : [%s]\n",pszDescriptor);

	NPC_TRADE_ITEM* pNpcTradeItem  = NULL;
	CNPCManager::NPC_SHOP_ITEM_LIST& ShopItemList = GetNPCMgr()->GetShopItemList();

	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}
		int i = 0;
		
		pNpcTradeItem = new NPC_TRADE_ITEM;
		ZeroMemory(pNpcTradeItem, sizeof(NPC_TRADE_ITEM));

		if(pNpcTradeItem)
		{
			pNpcTradeItem->iPackageID	= iKey;
			pNpcTradeItem->Item.iItemID	= ldtField[i].uData.lValue;   // "_ItemID1" 
			++i;
			pNpcTradeItem->Item.iRare	= (UINT8)ldtField[i].uData.lValue; // "_ItemProbability1"
			++i;
			++i; // Count
			pNpcTradeItem->SellRatio	= ldtField[i].uData.lValue;

			/** Npc trade 미결 */
			/* Item LDT 에 존재 하는지 아닌지 체크 */
			/* 기존에 있는 아이템인지 체크 */
			ShopItemList.insert(CNPCManager::NPC_SHOP_ITEM_LIST::value_type(pNpcTradeItem->iPackageID, pNpcTradeItem));
		}
	}

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


// pszDescriptor = RES_FNAME_LDT_MOBBASE
//
//bool CLDPLoader::LoadMOBBase(TCHAR* pszDescriptor,MOBInfo* pMobInfoList,int nMaxCount,int& nCount)
//{
//	assert(m_pLDTManager && pszDescriptor);
//	if(!m_pLDTManager || !pszDescriptor) return false;
//
//	SPLDTFile* pLDTFile;
//
//	Log_WriteToFile(CLogManager2::LOG_START,"\tMOBBase : [%s] : ",pszDescriptor);
//	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
//	if(pLDTFile == NULL) 
//	{
//#ifdef _DEBUG
//		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
//#endif		
//		Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_FAILED);
//		return false;
//	}
//	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_OK);
//
//	int recordCount = pLDTFile->GetItemCount();
//	//	int fieldCount = pLDTFile->GetFieldCount();
//	LDT_Field ldtField_Name;
//	LDT_Field ldtField_Level;
//	LDT_Field ldtField_MHP;
//	LDT_Field ldtField_MSP;
//	LDT_Field ldtField_ATK;
//	LDT_Field ldtField_DEF;
//	LDT_Field ldtField_ELE;
//	LDT_Field ldtField_LUK;
//	LDT_Field ldtField_EARTH;
//	LDT_Field ldtField_WATER;
//	LDT_Field ldtField_FIRE;
//	LDT_Field ldtField_WIND;
//	LDT_Field ldtField_MOVE;
//	LDT_Field ldtField_JUMP;
//	LDT_Field ldtField_RECV_HP;
//	LDT_Field ldtField_RECV_SP;
//	LDT_Field ldtField_AtkMinDam;
//	LDT_Field ldtField_AtkMaxDam;
//	LDT_Field ldtField_EleMinDam;
//	LDT_Field ldtField_EleMaxDam;
//
//	LDT_Field ldtField_AbsoluteIncDmgRatio;
//	LDT_Field ldtField_AbsoluteDecDmgRatio;
//	LDT_Field ldtField_PenetrationDmgRatio;
//	LDT_Field ldtField_JumpAtk;
//	LDT_Field ldtField_HeavyAtk;
//	LDT_Field ldtField_NormalAtk;
//	LDT_Field ldtField_CriDmg;
//	LDT_Field ldtField_TargetType;
//
//
//	int		iItemID;
//
//	MOBInfo mobInfo;
//
//	DebugPrint("=======================================================================================\n");
//	DebugPrint("MOBBase : [%s]\n",pszDescriptor);
//
//	for( int record = 0; record < recordCount; record++ ,nCount++)
//	{
//		iItemID = pLDTFile->GetPrimaryKey( record );
//
//		pLDTFile->GetFieldFromLable( iItemID, "_NAME",				ldtField_Name); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Lv",				ldtField_Level); 
//		pLDTFile->GetFieldFromLable( iItemID, "_MOD_BaseMHP",		ldtField_MHP); 
//		pLDTFile->GetFieldFromLable( iItemID, "_MOD_BaseMSP",		ldtField_MSP); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Atk",			ldtField_ATK); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Def",			ldtField_DEF); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Ele",			ldtField_ELE); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Luk",			ldtField_LUK); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Water",		ldtField_WATER); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Earth",		ldtField_EARTH); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Fire",			ldtField_FIRE); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Wind",			ldtField_WIND); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Speed_X",		ldtField_MOVE); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Speed_Y",		ldtField_JUMP); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Add_Recv_Hp",		ldtField_RECV_HP); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Add_Recv_Sp",		ldtField_RECV_SP); 
//
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Atk_Min_Dam",	ldtField_AtkMinDam); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Atk_Max_Dam",	ldtField_AtkMaxDam); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Ele_Min_Dam",	ldtField_EleMinDam); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Base_Ele_Max_Dam",	ldtField_EleMaxDam); 
//
//		pLDTFile->GetFieldFromLable( iItemID, "_BASE_DAMAGE_ABSOLUTE",	ldtField_AbsoluteIncDmgRatio); 
//		pLDTFile->GetFieldFromLable( iItemID, "_BASE_REDUCE_DAMAGE_ABSOLUTE",	ldtField_AbsoluteDecDmgRatio); 
//		pLDTFile->GetFieldFromLable( iItemID, "_BASE_DEF_PENETRATION",	ldtField_PenetrationDmgRatio); 
//		pLDTFile->GetFieldFromLable( iItemID, "_BASE_JUMP_ATK",	ldtField_JumpAtk); 
//		pLDTFile->GetFieldFromLable( iItemID, "_BASE_NORMAL",	ldtField_NormalAtk); 
//		pLDTFile->GetFieldFromLable( iItemID, "_BASE_HEAVY",	ldtField_HeavyAtk); 
//		pLDTFile->GetFieldFromLable( iItemID, "_BASE_CRITICAL_DAMAGE",	ldtField_CriDmg); 
//		pLDTFile->GetFieldFromLable( iItemID, "_Target_Type",	ldtField_TargetType); 
//
//		memset(&mobInfo,0,sizeof(MOBInfo));
//
//		mobInfo.classID		= iItemID;
//		mobInfo.mobID		= iItemID;
//		_tcsncpy(mobInfo.name,ldtField_Name.uData.pValue,LEN_NAME);
//		mobInfo.lv			= (INT16)ldtField_Level.uData.lValue;
//		mobInfo.max_hp		= ldtField_MHP.uData.lValue;
//		mobInfo.max_sp		= ldtField_MSP.uData.lValue;
//		mobInfo.atk			= (INT16)ldtField_ATK.uData.lValue;
//		mobInfo.def			= (INT16)ldtField_DEF.uData.lValue;
//		mobInfo.ele			= (INT16)ldtField_ELE.uData.lValue;
//		mobInfo.luk			= (INT16)ldtField_LUK.uData.lValue;
//		mobInfo.earth		= (INT16)ldtField_EARTH.uData.lValue;
//		mobInfo.water		= (INT16)ldtField_WATER.uData.lValue;
//		mobInfo.fire		= (INT16)ldtField_FIRE.uData.lValue;
//		mobInfo.wind		= (INT16)ldtField_WIND.uData.lValue;
//		mobInfo.velocityX	= ldtField_MOVE.uData.lValue;
//		mobInfo.velocityY	= 0;
//		mobInfo.accelX		= 0;
//		mobInfo.accelY		= 0;
//		mobInfo.jump		= (INT16)ldtField_JUMP.uData.lValue;
//		mobInfo.recvHP		= (INT16)ldtField_RECV_HP.uData.lValue;
//		mobInfo.recvSP		= (INT16)ldtField_RECV_SP.uData.lValue;
//
//		mobInfo.atkMinDamage = ldtField_AtkMinDam.uData.lValue;
//		mobInfo.atkMaxDamage = ldtField_AtkMaxDam.uData.lValue;
//		mobInfo.eleMinDamage = ldtField_EleMinDam.uData.lValue;
//		mobInfo.eleMaxDamage = ldtField_EleMaxDam.uData.lValue;
//
//		mobInfo.iAbsoluteIncDmgRatio	= ldtField_AbsoluteIncDmgRatio.uData.lValue;
//		mobInfo.iAbsoluteDecDmgRatio	= ldtField_AbsoluteDecDmgRatio.uData.lValue;
//		mobInfo.iPenetrationDmgRatio	= ldtField_PenetrationDmgRatio.uData.lValue;
//
//		mobInfo.iJumpAtk				= ldtField_JumpAtk.uData.lValue;
//		mobInfo.iNormalAtk				= ldtField_NormalAtk.uData.lValue;
//		mobInfo.iHeavyAtk				= ldtField_HeavyAtk.uData.lValue;
//		mobInfo.iCriDmgRatio			= ldtField_CriDmg.uData.lValue;
//		mobInfo.iCriDmgRatio			= ldtField_CriDmg.uData.lValue;
//		
//		mobInfo.iTargetType				= ldtField_TargetType.uData.lValue;
//
//		DebugPrint("\t[%d] %s,%d\n",mobInfo.classID,mobInfo.name,mobInfo.lv);
//
//		memcpy(&pMobInfoList[record],&mobInfo,sizeof(MOBInfo));
//		if(record>=nMaxCount) break;
//	}
//	DebugPrint("=======================================================================================\n");
//
//	SAFE_RELEASE(pLDTFile);
//
//	return true;
//}

bool CLDPLoader::LoadMOBBase(TCHAR* pszDescriptor,MOBInfo* pMobInfoList,int nMaxCount,int& nCount)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;

	Log_WriteToFile(CLogManager2::LOG_START,"\tMOBBase : [%s] : ",pszDescriptor);
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_FAILED);
		return false;
	}
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_OK);

	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 82;
	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Name",
		"_Target_Type",
		"_Lv",
		"_MOD_BaseMHP",
		"_MOD_BaseMSP",
		"_Base_Atk",
		"_Base_Def",
		"_Base_Ele",
		"_Base_Luk",
		"_Base_Guard",
		"_Base_Atk_Min_Dam",
		"_Base_Atk_Max_Dam",
		"_Base_Ele_Min_Dam",
		"_Base_Ele_Max_Dam",
		"_Base_Speed_X",
		"_Base_Speed_Y",
		"_Base_Water",
		"_Base_Wind",
		"_Base_Fire",
		"_Base_Earth",
		"_BASE_DAMAGE_ABSOLUTE",
		"_BASE_REDUCE_DAMAGE_ABSOLUTE",
		"_BASE_DEF_PENETRATION",
		"_BASE_ELE_PENETRATION",
		"_BASE_JUMP_ATK",
		"_BASE_NORMAL",
		"_BASE_HEAVY",
		"_BASE_CRITICAL_DAMAGE",
		"_BASE_ELE_CRITICAL_DAMAGE",
		"_BASE_HEAL_CRITICAL_AUGMENT",
		"_BASE_HEAL_CRITICAL_PROBABILITY",
		"_CLASS_MHP_FACTOR",
		"_CLASS_MSP_FACTOR",
		"_CLASS_RECV_HP_FACTOR",
		"_CLASS_RECV_SP_FACTOR",
		"_BASE_PHY_HIT_RATE",
		"_BASE_ELE_HIT_RATE",
		"_BASE_PHY_DODGE_RATE",
		"_BASE_ELE_DODGE_RATE",
		"_BASE_BACK_DAM",
		"_BASE_ELE_BACK_DAM",
		"_BASE_ATK_ADD_FACTOR",
		"_BASE_ATK_RATIO_FACTOR",
		"_BASE_ELE_ADD_FACTOR",
		"_BASE_ELE_RATIO_FACTOR",
		"_BASE_AMOR",
		"_BASE_HEAL_HP_ADD",
		"_BASE_HEAL_SP_ADD",
		"_BASE_HEAL_HP_FACTOR",
		"_BASE_HEAL_SP_FACTOR",
		"_BASE_ELE_DAMAGE_ABSOLUTE",
		"_BASE_ELE_REDUCE_DAMAGE_ABSOLUTE",
		"_BASE_WATER_MIN_DAM",
		"_BASE_WATER_MAX_DAM",
		"_BASE_WIND_MIN_DAM",
		"_BASE_WIND_MAX_DAM",
		"_BASE_FIRE_MIN_DAM",
		"_BASE_FIRE_MAX_DAM",
		"_BASE_EARTH_MIN_DAM",
		"_BASE_EARTH_MAX_DAM",
		"_BASE_RES_WATER",
		"_BASE_RES_WIND",
		"_BASE_RES_FIRE",
		"_BASE_RES_EARTH",
		"_WATER_DAM",
		"_WIND_DAM",
		"_FIRE_DAM",
		"_EARTH_DAM",
		"_PHY_IMMUNE",
		"_ELE_IMMUNE",
		"_WATER_IMMUNE",
		"_WIND_IMMUNE",
		"_FIRE_IMMUNE",
		"_EARTH_IMMUNE",
		"_BASE_DROP_SPEED",
		"_BASE_MAX_DROP_SPEED",
		"_EffectID1",
		"_EffectID2",
		"_EffectID3",
		"_EffectID4",
		"_RecallID",
		"_Drop_place",
	};	
		
	int		iItemID;

	MOBInfo mobInfo;

	DebugPrint("=======================================================================================\n");
	DebugPrint("MOBBase : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ ,nCount++)
	{
		iItemID = pLDTFile->GetPrimaryKey( record );
	
		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iItemID, FieldList[field] ,ldtField[field]); 	
		}

		int j = 3;
		memset(&mobInfo,0,sizeof(MOBInfo));
		mobInfo.classID		= iItemID;
		mobInfo.mobID		= iItemID;
		_tcsncpy(mobInfo.name,ldtField[0].uData.pValue,LEN_NAME);
		mobInfo.iTargetType = ldtField[1].uData.lValue;
		mobInfo.lv			= ldtField[2].uData.lValue;
		
		mobInfo.iMOD_BaseMHP					= ldtField[j].uData.lValue;j++;
		mobInfo.iMOD_BaseMSP					= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Atk						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Def						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Ele 						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Luk 						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Guard						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Atk_Min_Dam 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Atk_Max_Dam 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Ele_Min_Dam 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Ele_Max_Dam 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Speed_X					= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Speed_Y					= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Water						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Wind 						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Fire 						= ldtField[j].uData.lValue;j++;
		mobInfo.iBase_Earth						= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_DAMAGE_ABSOLUTE			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_REDUCE_DAMAGE_ABSOLUTE	= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_DEF_PENETRATION			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_PENETRATION			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_JUMP_ATK					= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_NORMAL					= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_HEAVY						= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_CRITICAL_DAMAGE			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_CRITICAL_DAMAGE		= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_HEAL_CRITICAL_AUGMENT		= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_HEAL_CRITICAL_PROBABILITY = ldtField[j].uData.lValue;j++;
		mobInfo.iCLASS_MHP_FACTOR				= ldtField[j].uData.lValue;j++;
		mobInfo.iCLASS_MSP_FACTOR				= ldtField[j].uData.lValue;j++;
		mobInfo.iCLASS_RECV_HP_FACTOR			= ldtField[j].uData.lValue;j++;
		mobInfo.iCLASS_RECV_SP_FACTOR			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_PHY_HIT_RATE				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_HIT_RATE				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_PHY_DODGE_RATE 			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_DODGE_RATE 			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_BACK_DAM					= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_BACK_DAM				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ATK_ADD_FACTOR			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ATK_RATIO_FACTOR			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_ADD_FACTOR			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_RATIO_FACTOR			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_AMOR						= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_HEAL_HP_ADD 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_HEAL_SP_ADD 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_HEAL_HP_FACTOR 			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_HEAL_SP_FACTOR 			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_DAMAGE_ABSOLUTE		= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_ELE_REDUCE_DAMAGE_ABSOLUTE = ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_WATER_MIN_DAM 			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_WATER_MAX_DAM 			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_WIND_MIN_DAM 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_WIND_MAX_DAM 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_FIRE_MIN_DAM 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_FIRE_MAX_DAM 				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_EARTH_MIN_DAM				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_EARTH_MAX_DAM				= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_RES_WATER					= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_RES_WIND					= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_RES_FIRE					= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_RES_EARTH					= ldtField[j].uData.lValue;j++;
		mobInfo.iWATER_DAM						= ldtField[j].uData.lValue;j++;
		mobInfo.iWIND_DAM 						= ldtField[j].uData.lValue;j++;
		mobInfo.iFIRE_DAM 						= ldtField[j].uData.lValue;j++;
		mobInfo.iEARTH_DAM						= ldtField[j].uData.lValue;j++;
		mobInfo.iPHY_IMMUNE 					= ldtField[j].uData.lValue;j++;
		mobInfo.iELE_IMMUNE 					= ldtField[j].uData.lValue;j++;
		mobInfo.iWATER_IMMUNE					= ldtField[j].uData.lValue;j++;
		mobInfo.iWIND_IMMUNE					= ldtField[j].uData.lValue;j++;
		mobInfo.iFIRE_IMMUNE					= ldtField[j].uData.lValue;j++;
		mobInfo.iEARTH_IMMUNE					= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_DROP_SPEED_NOW			= ldtField[j].uData.lValue;j++;
		mobInfo.iBASE_DROP_SPEED_MAX			= ldtField[j].uData.lValue;j++;
		for(int i = 0; i< MAX_EFFECT; ++i)
		{
			int iEffectID = ldtField[j].uData.lValue;j++;
			if(iEffectID > 0 )
			{
				mobInfo.iEffectID[mobInfo.iTotalEffect] = iEffectID;
				mobInfo.iTotalEffect++;
			}
		}
		mobInfo.uiRecallID						= ldtField[j].uData.lValue;j++;
		mobInfo.bDropCurrPos					= ldtField[j].uData.lValue;j++;

		//DebugPrint("\t[%d] %s,%d\n",mobInfo.classID,mobInfo.name,mobInfo.lv);

		memcpy(&pMobInfoList[record],&mobInfo,sizeof(MOBInfo));
		if(record >= (nMaxCount-1)) break;
	}
	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}
// pszDescriptor = RES_FNAME_LDT_MOBARRANGE
//
bool CLDPLoader::LoadMOBArrange(TCHAR* pszDescriptor,MOBArrangeInfo* pMobArrnageInfoList,int maxCount,int& nCount)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;

	Log_WriteToFile(CLogManager2::LOG_START,"\tMOBArrange : [%s] : ",pszDescriptor);
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_FAILED);
		return false;
	}
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_OK);

	int recordCount = pLDTFile->GetItemCount();
	LDT_Field ldtField_StageID;
	LDT_Field ldtField_MapGroupID;
	LDT_Field ldtField_MapID;
	LDT_Field ldtField_RectLeft;
	LDT_Field ldtField_RectTop;
	LDT_Field ldtField_RectRight;
	LDT_Field ldtField_RectBottom;
	LDT_Field ldtField_MobID;
	LDT_Field ldtField_Count;
	LDT_Field ldtField_RespawnTime;

	int		iItemID;

	MOBArrangeInfo mobArrangeInfo;

#ifdef _DEBUG
	DebugPrint("=======================================================================================\n");
	DebugPrint("MOBArrange : [%s]\n",pszDescriptor);
#endif

	for( int record = 0; record < recordCount; record++ ,nCount++)
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		pLDTFile->GetFieldFromLable( iItemID, "_StageID",		ldtField_StageID); 
		pLDTFile->GetFieldFromLable( iItemID, "_MapGroupID",	ldtField_MapGroupID); 
		pLDTFile->GetFieldFromLable( iItemID, "_MapID",			ldtField_MapID); 
		pLDTFile->GetFieldFromLable( iItemID, "_RectLeft",		ldtField_RectLeft); 
		pLDTFile->GetFieldFromLable( iItemID, "_RectTop",		ldtField_RectTop); 
		pLDTFile->GetFieldFromLable( iItemID, "_RectRight",		ldtField_RectRight); 
		pLDTFile->GetFieldFromLable( iItemID, "_RectBottom",	ldtField_RectBottom); 
		pLDTFile->GetFieldFromLable( iItemID, "_MobID",			ldtField_MobID); 
		pLDTFile->GetFieldFromLable( iItemID, "_Count",			ldtField_Count); 
		pLDTFile->GetFieldFromLable( iItemID, "_RespawnTime",	ldtField_RespawnTime); 

		memset(&mobArrangeInfo,0,sizeof(MOBArrangeInfo));

		mobArrangeInfo.stageID				= (MAPID)ldtField_StageID.uData.lValue;
		mobArrangeInfo.mapGroupID			= (MAPID)ldtField_MapGroupID.uData.lValue;
		mobArrangeInfo.mapID				= (MAPID)ldtField_MapID.uData.lValue;
		mobArrangeInfo.rtRegion.left 		= ldtField_RectLeft.uData.lValue;
		mobArrangeInfo.rtRegion.top 		= ldtField_RectTop.uData.lValue;
		mobArrangeInfo.rtRegion.right 		= ldtField_RectRight.uData.lValue;
		mobArrangeInfo.rtRegion.bottom 		= ldtField_RectBottom.uData.lValue;
		mobArrangeInfo.nRespawnTime			= ldtField_RespawnTime.uData.lValue;
		mobArrangeInfo.nCount				= (UINT16)ldtField_Count.uData.lValue;
		mobArrangeInfo.mobID				= ldtField_MobID.uData.lValue;
		mobArrangeInfo.nRespawnTime			= ldtField_RespawnTime.uData.lValue;

#ifdef _DEBUG
		DebugPrint("\t[%d] [%d] [%d,%d,%d] rtRegion=[%d,%d,%d,%d]  nCount=[%d] respawnTime=[%d] \n",record,mobArrangeInfo.mobID,mobArrangeInfo.stageID,mobArrangeInfo.mapGroupID,mobArrangeInfo.mapID,
			mobArrangeInfo.rtRegion.left,mobArrangeInfo.rtRegion.top,mobArrangeInfo.rtRegion.right,mobArrangeInfo.rtRegion.bottom,mobArrangeInfo.nCount,mobArrangeInfo.nRespawnTime);
#endif
		memcpy(&pMobArrnageInfoList[record],&mobArrangeInfo,sizeof(MOBArrangeInfo));
		if(record>=maxCount) break;

//#ifdef _DEBUG
		static int iMOB = 0;
		if(g_iMaxMOB >= 1)			//g_iMaxMOB ==0 (MOB 무제한), >0 (제한값)
		{
			if(g_iMaxMOB < ++iMOB)
			{
				return true;
			}
		}
//#endif
	}
#ifdef _DEBUG
	DebugPrint("=======================================================================================\n");
#endif

	SAFE_RELEASE(pLDTFile);

	return true;
}

/*
bool CLDPLoader::LoadMOBAITable(TCHAR* pszDescriptor, MOBAI_TABLE* pkMOBAITableList, int iMaxCount, int& iCount)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;

	Log_WriteToFile(CLogManager2::LOG_START,"\tMOBAITable : [%s] : ",pszDescriptor);
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		

		Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_FAILED);
		return false;
	}
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_OK);

	int recordCount = pLDTFile->GetItemCount();
	//	int fieldCount = pLDTFile->GetFieldCount();
	LDT_Field ldtField_Type;
	LDT_Field ldtField_MinStandTime;
	LDT_Field ldtField_MaxStandTime;
	LDT_Field ldtField_MinMoveTime;
	LDT_Field ldtField_MaxMoveTime;
	LDT_Field ldtField_ScanLeft;
	LDT_Field ldtField_ScanTop;
	LDT_Field ldtField_ScanRight;
	LDT_Field ldtField_ScanBottom;
	LDT_Field ldtField_ScanDelay;
	LDT_Field ldtField_TargetDelay;
	LDT_Field ldtField_TraceLeft;
	LDT_Field ldtField_TraceTop;
	LDT_Field ldtField_TraceRight;
	LDT_Field ldtField_TraceBottom;
	LDT_Field ldtField_MeleeAttackLeft;
	LDT_Field ldtField_MeleeAttackTop;
	LDT_Field ldtField_MeleeAttackRight;
	LDT_Field ldtField_MeleeAttackBottom;
	LDT_Field ldtField_RangeAttackLeft;
	LDT_Field ldtField_RangeAttackTop;
	LDT_Field ldtField_RangeAttackRight;
	LDT_Field ldtField_RangeAttackBottom;
	LDT_Field ldtField_ChargeDelay;
	LDT_Field ldtField_TraceGiveupTime;
	LDT_Field ldtField_MinMeleeAttackTime;
	LDT_Field ldtField_MaxMeleeAttackTime;
	LDT_Field ldtField_MinRangeAttackTime;
	LDT_Field ldtField_MaxRangeAttackTime;

	int		iItemID;

	MOBAI_TABLE MOBAIInfo;

	//DebugPrint("=======================================================================================\n");
	//DebugPrint("MOBArrange : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ ,iCount++)
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		pLDTFile->GetFieldFromLable( iItemID, "_Type",					ldtField_Type); 
		pLDTFile->GetFieldFromLable( iItemID, "_StandTimeMin",			ldtField_MinStandTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_StandTimeMax",			ldtField_MaxStandTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_MoveTimeMin",			ldtField_MinMoveTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_MoveTimeMax",			ldtField_MaxMoveTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_Rect_Left",				ldtField_ScanLeft); 
		pLDTFile->GetFieldFromLable( iItemID, "_Rect_Top",				ldtField_ScanTop); 
		pLDTFile->GetFieldFromLable( iItemID, "_Rect_Right",			ldtField_ScanRight); 
		pLDTFile->GetFieldFromLable( iItemID, "_Rect_Bottom",			ldtField_ScanBottom); 
		pLDTFile->GetFieldFromLable( iItemID, "_Scan_Delay",			ldtField_ScanDelay); 
		pLDTFile->GetFieldFromLable( iItemID, "_Target_Delay",			ldtField_TargetDelay); 
		pLDTFile->GetFieldFromLable( iItemID, "_Charge_Rect_Left",		ldtField_TraceLeft); 
		pLDTFile->GetFieldFromLable( iItemID, "_Charge_Rect_Top",		ldtField_TraceTop); 
		pLDTFile->GetFieldFromLable( iItemID, "_Charge_Rect_Right",		ldtField_TraceRight); 
		pLDTFile->GetFieldFromLable( iItemID, "_Charge_Rect_Bottom",	ldtField_TraceBottom); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectLeft_Normal",	ldtField_MeleeAttackLeft); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectTop_Normal",	ldtField_MeleeAttackTop); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectRight_Normal",	ldtField_MeleeAttackRight); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectBottom_Normal",	ldtField_MeleeAttackBottom); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectLeft_Range",	ldtField_RangeAttackLeft); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectTop_Range",		ldtField_RangeAttackTop); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectRight_Range",	ldtField_RangeAttackRight); 
		pLDTFile->GetFieldFromLable( iItemID, "_Atk_RectBottom_Range",	ldtField_RangeAttackBottom); 
		pLDTFile->GetFieldFromLable( iItemID, "_Charge_Delay",			ldtField_ChargeDelay); 
		pLDTFile->GetFieldFromLable( iItemID, "_Giveup_Time",			ldtField_TraceGiveupTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_AttackDelay_NormalMin",	ldtField_MinMeleeAttackTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_AttackDelay_NormalMax",	ldtField_MaxMeleeAttackTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_AttackDelay_RangeMin",	ldtField_MinRangeAttackTime); 
		pLDTFile->GetFieldFromLable( iItemID, "_AttackDelay_RangeMax",	ldtField_MaxRangeAttackTime); 

		memset(&MOBAIInfo,0,sizeof(MOBAI_TABLE));

		MOBAIInfo.uiClassID					= iItemID;
		MOBAIInfo.iType						= ldtField_Type.uData.lValue;
		MOBAIInfo.AIInfo.fMinStandTime		= (float)ldtField_MinStandTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fMaxStandTime		= (float)ldtField_MaxStandTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fMinMoveTime		= (float)ldtField_MinMoveTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fMaxMoveTime		= (float)ldtField_MaxMoveTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.rcScanRgn.left		= ldtField_ScanLeft.uData.lValue;
		MOBAIInfo.AIInfo.rcScanRgn.top		= ldtField_ScanTop.uData.lValue;
		MOBAIInfo.AIInfo.rcScanRgn.right	= ldtField_ScanRight.uData.lValue;
		MOBAIInfo.AIInfo.rcScanRgn.bottom	= ldtField_ScanBottom.uData.lValue;
		MOBAIInfo.AIInfo.fTargetScanTime	= (float)ldtField_ScanDelay.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fTargetChangeTime	= (float)ldtField_TargetDelay.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.rcTraceRgn.left	= ldtField_TraceLeft.uData.lValue;
		MOBAIInfo.AIInfo.rcTraceRgn.top		= ldtField_TraceTop.uData.lValue;
		MOBAIInfo.AIInfo.rcTraceRgn.right	= ldtField_TraceRight.uData.lValue;
		MOBAIInfo.AIInfo.rcTraceRgn.bottom	= ldtField_TraceBottom.uData.lValue;
		MOBAIInfo.AIInfo.rcMeleeRgn.left	= ldtField_MeleeAttackLeft.uData.lValue;
		MOBAIInfo.AIInfo.rcMeleeRgn.top		= ldtField_MeleeAttackTop.uData.lValue;
		MOBAIInfo.AIInfo.rcMeleeRgn.right	= ldtField_MeleeAttackRight.uData.lValue;
		MOBAIInfo.AIInfo.rcMeleeRgn.bottom	= ldtField_MeleeAttackBottom.uData.lValue;
		MOBAIInfo.AIInfo.rcRangeRgn.left	= ldtField_RangeAttackLeft.uData.lValue;
		MOBAIInfo.AIInfo.rcRangeRgn.top		= ldtField_RangeAttackTop.uData.lValue;
		MOBAIInfo.AIInfo.rcRangeRgn.right	= ldtField_RangeAttackRight.uData.lValue;
		MOBAIInfo.AIInfo.rcRangeRgn.bottom	= ldtField_RangeAttackBottom.uData.lValue;
		MOBAIInfo.AIInfo.fTraceCheckTime	= (float)ldtField_ChargeDelay.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fTraceGiveupTime	= (float)ldtField_TraceGiveupTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fMinMeleeAttackDelayTime	= (float)ldtField_MinMeleeAttackTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fMaxMeleeAttackDelayTime	= (float)ldtField_MaxMeleeAttackTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fMinRangeAttackDelayTime	= (float)ldtField_MinRangeAttackTime.uData.lValue / 10.0f;
		MOBAIInfo.AIInfo.fMaxRangeAttackDelayTime	= (float)ldtField_MaxRangeAttackTime.uData.lValue / 10.0f;
		
		memcpy(&pkMOBAITableList[record], &MOBAIInfo, sizeof(MOBAI_TABLE));
		if(record>=iMaxCount) break;
	}
	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}
*/

bool CLDPLoader::LoadMOBAITable(TCHAR* pszDescriptor, MOBAI_TABLE* pkMOBAITableList, int iMaxCount, int& iCount)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;

	Log_WriteToFile(CLogManager2::LOG_START,"\tMOBAITable : [%s] : ",pszDescriptor);
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		

		Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_FAILED);
		return false;
	}
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_OK);

	int recordCount = pLDTFile->GetItemCount();
	int	iItemID, i, j;
	char szBuf[128];
	
	LDT_Field lfField;
	MOBAI_TABLE MOBAIInfo;

	for( i = 0; i < recordCount; i++ ,iCount++)
	{
		if( i >= iMaxCount ) break;
		iItemID = pLDTFile->GetPrimaryKey(i);
		memset(&MOBAIInfo,0,sizeof(MOBAI_TABLE));

		MOBAIInfo.uiClassID	= iItemID;
		pLDTFile->GetFieldFromLable(iItemID, "_Type", lfField);
		MOBAIInfo.iType = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_AttackType", lfField);
		MOBAIInfo.iAttackType = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_AttackID", lfField);
		MOBAIInfo.iAttackID = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Rect_Left", lfField);
		MOBAIInfo.AIInfo.rcScanRgn.left = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Rect_Top", lfField);
		MOBAIInfo.AIInfo.rcScanRgn.top = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Rect_Right", lfField);
		MOBAIInfo.AIInfo.rcScanRgn.right = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Rect_Bottom", lfField);
		MOBAIInfo.AIInfo.rcScanRgn.bottom = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Charge_Rect_Left", lfField);
		MOBAIInfo.AIInfo.rcTraceLimiteRgn.left = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Charge_Rect_Top", lfField);
		MOBAIInfo.AIInfo.rcTraceLimiteRgn.top = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Charge_Rect_Right", lfField);
		MOBAIInfo.AIInfo.rcTraceLimiteRgn.right = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Charge_Rect_Bottom", lfField);
		MOBAIInfo.AIInfo.rcTraceLimiteRgn.bottom = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Scan_Delay", lfField);
		MOBAIInfo.AIInfo.fTargetScanTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Target_Delay", lfField);
		MOBAIInfo.AIInfo.fTargetChangeTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Charge_Delay", lfField);
		MOBAIInfo.AIInfo.fTraceLimiteCheckTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Giveup_Time", lfField);
		MOBAIInfo.AIInfo.fTraceGiveupTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_Delay", lfField);
		MOBAIInfo.AIInfo.fTraceCheckTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_Rect_Left", lfField);
		MOBAIInfo.AIInfo.rcTraceRgn.left = lfField.uData.lValue;
		
		pLDTFile->GetFieldFromLable(iItemID, "_Chase_Rect_Top", lfField);
		MOBAIInfo.AIInfo.rcTraceRgn.top = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_Rect_Right", lfField);
		MOBAIInfo.AIInfo.rcTraceRgn.right = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_Rect_Bottom", lfField);
		MOBAIInfo.AIInfo.rcTraceRgn.bottom = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_RetreatType", lfField);
		MOBAIInfo.AIInfo.bRetreatType = lfField.uData.lValue ? true : false;

		pLDTFile->GetFieldFromLable(iItemID, "_Retreat_HP_Check", lfField);
		MOBAIInfo.AIInfo.iRetreatHP = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_Move_Probability", lfField);
		MOBAIInfo.AIInfo.iTraceMoveProbability = lfField.uData.lValue;
		MOBAIInfo.AIInfo.iTotalTraceProbability += lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_Run_Probability", lfField);
		MOBAIInfo.AIInfo.iTraceRunProbability = lfField.uData.lValue;
		MOBAIInfo.AIInfo.iTotalTraceProbability += lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_ActionTimeMin", lfField);
		MOBAIInfo.AIInfo.fTraceActionMinTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Chase_ActionTimeMax", lfField);
		MOBAIInfo.AIInfo.fTraceActionMaxTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Retreat_Move_Probability", lfField);
		MOBAIInfo.AIInfo.iRetreatMoveProbability = lfField.uData.lValue;
		MOBAIInfo.AIInfo.iTotalRetreatProbability += lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Retreat_Run_Probability", lfField);
		MOBAIInfo.AIInfo.iRetreatRunProbability = lfField.uData.lValue;
		MOBAIInfo.AIInfo.iTotalRetreatProbability += lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Retreat_ActionTimeMin", lfField);
		MOBAIInfo.AIInfo.fRetreatActionMinTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Retreat_ActionTimeMax", lfField);
		MOBAIInfo.AIInfo.fRetreatActionMaxTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_CallType", lfField);
		MOBAIInfo.AIInfo.bCallType = lfField.uData.lValue ? true : false;

		pLDTFile->GetFieldFromLable(iItemID, "_Call_Delay", lfField);
		MOBAIInfo.AIInfo.bCallDelayTime = (float)lfField.uData.lValue / 10.0f;

		pLDTFile->GetFieldFromLable(iItemID, "_Call_Rect_Left", lfField);
		MOBAIInfo.AIInfo.rcCallRgn.left = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Call_Rect_Top", lfField);
		MOBAIInfo.AIInfo.rcCallRgn.top = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Call_Rect_Right", lfField);
		MOBAIInfo.AIInfo.rcCallRgn.right = lfField.uData.lValue;

		pLDTFile->GetFieldFromLable(iItemID, "_Call_Rect_Bottom", lfField);
		MOBAIInfo.AIInfo.rcCallRgn.bottom = lfField.uData.lValue;

		int iActionCount = 0;
		for( j = 0; j < MOBAI_IDLE_NUM_MAX; j++ )
		{
			sprintf(szBuf, "_Idle_Action%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField);
			if( lfField.uData.lValue == 0 )
				continue;

			MOBAIInfo.AIInfo.iValidAction++;
			MOBAIInfo.AIInfo.iIdleAction[iActionCount] = lfField.uData.lValue;
			
			sprintf(szBuf, "_Idle_Probability%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField);
			MOBAIInfo.AIInfo.iIdleProbability[iActionCount] = lfField.uData.lValue;
			MOBAIInfo.AIInfo.iTotalProbability += lfField.uData.lValue;

			sprintf(szBuf, "_Idle_ActionTimeMin%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField);
			MOBAIInfo.AIInfo.fIdleMinTime[iActionCount] = (float)lfField.uData.lValue / 10.0f;

			sprintf(szBuf, "_Idle_ActionTimeMax%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField);
			MOBAIInfo.AIInfo.fIdleMaxTime[iActionCount] = (float)lfField.uData.lValue / 10.0f;
			++iActionCount;
		}
		
		memcpy(&pkMOBAITableList[i], &MOBAIInfo, sizeof(MOBAI_TABLE));
	}

	SAFE_RELEASE(pLDTFile);
	return true;
}

bool CLDPLoader::LoadMOBAIAttackTable(TCHAR* pszDescriptor, std::map< int, MOBAI_ATTACK_INFO >& mAttackTableList)
{
	mAttackTableList.clear();
	
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;

	Log_WriteToFile(CLogManager2::LOG_START,"\tMOBAIAttackTable : [%s] : ",pszDescriptor);
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		

		Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_FAILED);
		return false;
	}
	Log_WriteToFile(CLogManager2::LOG_START,"%s",STRING_OK);

	int recordCount = pLDTFile->GetItemCount();
	int iItemID, i, j;
	char szBuf[128];
	
	LDT_Field lfField;
	MOBAI_ATTACK_INFO AttackInfo;

	for( i = 0; i < recordCount; i++ )
	{
		iItemID = pLDTFile->GetPrimaryKey(i);

		ZeroMemory(&AttackInfo, sizeof(MOBAI_ATTACK_INFO));
		pLDTFile->GetFieldFromLable( iItemID, "_Default_Delay",	lfField); 
		AttackInfo.fDefaultDelayTime = (float)lfField.uData.lValue / 10.0f;

		for( j = 0; j < MOBAI_ATTACK_NUM_MAX; j++ )
		{
			sprintf(szBuf, "_Attack%d_Use_Check", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.bCheckUsed[j] = lfField.uData.lValue ? true : false;

			sprintf(szBuf, "_Attack%d_Rect_Check", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.bCheckAttackRgn[j] = lfField.uData.lValue ? true : false;

			sprintf(szBuf, "_Attack%d_Rect_Left", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.rcAttackRgn[j].left = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Rect_Top", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.rcAttackRgn[j].top = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Rect_Right", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.rcAttackRgn[j].right = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Rect_Bottom", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.rcAttackRgn[j].bottom = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Target_Require_Type", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iTargetRequireType[j] = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Target_Require_ID", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iTargetRequireID[j] = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Target_Require_Value1", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iTargetRequireValue1[j] = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Target_Require_Value2", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iTargetRequireValue2[j] = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Require_Type", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iRequireType[j] = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Require_ID", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iRequireID[j] = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Require_Value1", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iRequireValue1[j] = lfField.uData.lValue;

			sprintf(szBuf, "_Attack%d_Require_Value2", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iRequireValue2[j] = lfField.uData.lValue;

			sprintf(szBuf, "_AttackDelayMin%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.fDelayMinTime[j] = (float)lfField.uData.lValue / 10.0f;

			sprintf(szBuf, "_AttackDelayMax%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.fDelayMaxTime[j] = (float)lfField.uData.lValue / 10.0f;

			sprintf(szBuf, "_AttackCoolTime%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.fCoolTime[j] = (float)lfField.uData.lValue / 10.0f;

			sprintf(szBuf, "_Attack_Probability%d", j + 1);
			pLDTFile->GetFieldFromLable(iItemID, szBuf, lfField); 
			AttackInfo.iProbability[j] = lfField.uData.lValue;
		}

		mAttackTableList.insert(make_pair(iItemID, AttackInfo));
	}

	SAFE_RELEASE(pLDTFile);
	return true;
}


bool CLDPLoader::LoadItemInfo(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();

#ifdef _ADD_WEDDING
	#ifdef _USE_AUCTION
		const int fieldCount = 92;
	#else
		const int fieldCount = 89;
	#endif
#else
	#ifdef _USE_AUCTION
		const int fieldCount = 91;
	#else
		const int fieldCount = 88;
	#endif
#endif

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Name",
		"_GamePrice",
		"_CashPrice",
		"_RareLimit",
		"_Type",
		"_SubType",
		"_PosID1",
		"_SubPosID11",
		"_SubPosID12",
		"_PosID2",
		"_SubPosID21",
		"_SubPosID22",
		"_Kind",
		"_StatusType1",
		"_StatusValue1",
		"_StatusType2",
		"_StatusValue2",
		"_StatusType3",
		"_StatusValue3",
		"_StatusType4",
		"_StatusValue4",
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_Value2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_Value2",
		"_Require3_Type",
		"_Require3_ID",
		"_Require3_Value1",
		"_Require3_Value2",
		"_Require4_Type",
		"_Require4_ID",
		"_Require4_Value1",
		"_Require4_Value2",
		"_CoolTime1",
		"_CoolTime2",
		"_CoolTimeApplyID1",
		"_CoolTimeApplyID2",
		"_ItemCoolTimeID",
		"_CashCheck",
		"_StackLimit",
		"_ItemLv",
		"_Logging",
		"_Serialized",
		"_Trade",
		"_Destroy",
		"_Storage",
		"_Sell",
		"_ItemPointMin",
		"_ItemPointMax",
		"_OptionID1",
		"_OptionID2",
		"_OptionID3",
		"_OptionID4",
		"_MotionTypeID1",
		"_MotionTypeID2",
		"_EffectID1",
		"_EffectID2",
		"_EffectID3",
		"_EffectID4",
		"_OptionType",
		"_OptionClass",
		"_Time_Type",
		"_LifeTime",
		"_Default_Type",
		"_Limit_EXP",
		"_Max_EXP",
		"_Skill1",
		"_SLv1",
		"_Consume_SP1",
		"_Skill2",
		"_SLv2",
		"_Consume_SP2",
		"_Skill3",
		"_SLv3",
		"_Consume_SP3",
		"_Skill4",
		"_SLv4",
		"_Consume_SP4",
		"_SetID",
		"_PvpUse",
		"_CashPoint",
#ifdef _USE_AUCTION
		"_ItemLvValue",
		"_AuctionCategory",
		"_AuctionQuality",
#endif
		"_ItemNotice",
		"_NewPet",
		"_PosID3",
#ifdef _ADD_WEDDING
		"_WeddingItem"
#endif
	};

	j = 0;
	int	iKey;
	ITEM_INFO ItemInfo;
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

		memset(&ItemInfo,0,sizeof(ItemInfo));
		
		ItemInfo.iItemID = iKey;
		
		_tcsncpy( ItemInfo.strItemName,	ldtField[j].uData.pValue,MAX_ITEM_NAME); ++j; //"_Name",

		ItemInfo.iPrice						= ldtField[j].uData.lValue;j++;//"_GamePrice",
		ItemInfo.iCash						= ldtField[j].uData.lValue;j++;//"_CashPrice",
		ItemInfo.iRare						= ldtField[j].uData.lValue;j++;//"_RareLimit",
		ItemInfo.Type						= ldtField[j].uData.lValue;j++;//"_Type",
		ItemInfo.SubType					= ldtField[j].uData.lValue;j++;//"_SubType",
		ItemInfo.EffectPos[0].iPart[0]		= ldtField[j].uData.lValue;j++;//"_PosID1",
		ItemInfo.EffectPos[0].iPart[1]		= ldtField[j].uData.lValue;j++;//"_SubPosID11",
		ItemInfo.EffectPos[0].iPart[2]		= ldtField[j].uData.lValue;j++;//"_SubPosID12",
		ItemInfo.EffectPos[1].iPart[0]		= ldtField[j].uData.lValue;j++;//"_PosID2",
		ItemInfo.EffectPos[1].iPart[1]		= ldtField[j].uData.lValue;j++;//"_SubPosID21",
		ItemInfo.EffectPos[1].iPart[2]		= ldtField[j].uData.lValue;j++;//"_SubPosID22",
		ItemInfo.iKind						= ldtField[j].uData.lValue;j++;//"_Kind",
																	 
		for(int i = 0; i < MAX_ITEM_STATUS ; ++i)					 
		{		
			int Type = STAT_CMD;
			int SubType	= ldtField[j].uData.lValue;j++;

			if(Type && SubType)
				ItemInfo.Status[i].CommandID	= MakeApplyCmdID(Type, SubType);
			ItemInfo.Status[i].Param.iValue[0]	= ldtField[j].uData.lValue;j++;
			ItemInfo.Status[i].Param.iValue[1]	= 0;
		}															 
																	 
		for(int i = 0; i < MAX_ITEM_REQUIRES ; ++i)					 
		{	
			int Type	= ldtField[j].uData.lValue;j++;
			int SubType = ldtField[j].uData.lValue;j++;
			if(Type && SubType)
				ItemInfo.Requires[i].CommandID	= MakeCheckCmdID(Type,SubType); 

			ItemInfo.Requires[i].Param.iValue[0]= ldtField[j].uData.lValue;j++;
			ItemInfo.Requires[i].Param.iValue[1]= ldtField[j].uData.lValue;j++;
		}

		// cool time begin

		ItemInfo.CoolTimeInfo[0].iTime				= ldtField[j].uData.lValue;j++;//_CoolTime1
		ItemInfo.CoolTimeInfo[1].iTime				= ldtField[j].uData.lValue;j++;//_CoolTime1

		ItemInfo.CoolTimeInfo[0].iApplyID			= ldtField[j].uData.lValue;j++;//_CoolTimeApplyID1
		ItemInfo.CoolTimeInfo[1].iApplyID			= ldtField[j].uData.lValue;j++;//_CoolTimeApplyID1

		ItemInfo.iCoolTimeID						= ldtField[j].uData.lValue;j++; //"_ItemCoolTimeID",

		// cool time end

		ItemInfo.bCash									= ldtField[j].uData.lValue;j++;//"_CashCheck",
		ItemInfo.iStackCount							= ldtField[j].uData.lValue;j++;//"_StackLimit",
		ItemInfo.iLevel									= ldtField[j].uData.lValue;j++;//"_ItemLv",
		ItemInfo.bLog									= ldtField[j].uData.lValue;j++;//"_Logging",
		ItemInfo.bSerial								= ldtField[j].uData.lValue;j++;//"_Serialized",
		ItemInfo.bAvailables[ITEM_AVAILABLE_TRADE]		= ldtField[j].uData.lValue;j++;//"_Trade",
		ItemInfo.bAvailables[ITEM_AVAILABLE_DESTROY]		= ldtField[j].uData.lValue;j++;//"_Destroy",
		ItemInfo.bAvailables[ITEM_AVAILABLE_STORAGE]		= ldtField[j].uData.lValue;j++;//"_Storage",
		ItemInfo.bAvailables[ITEM_AVAILABLE_SELL]			= ldtField[j].uData.lValue;j++;//"_Sell",

		ItemInfo.iMinOptPoint								= ldtField[j].uData.lValue;j++;//ItemInfo.		= ldtField[j++].uData.lValue;//"_ItemPointMin",
		ItemInfo.iMaxOptPoint								= ldtField[j].uData.lValue;j++;//ItemInfo.		= ldtField[j++].uData.lValue;//"_ItemPointMax",
		j++;//ItemInfo.		= ldtField[j++].uData.lValue;//"_OptionID1",
		j++;//ItemInfo.		= ldtField[j++].uData.lValue;//"_OptionID2",
		j++;//ItemInfo.		= ldtField[j++].uData.lValue;//"_OptionID3",
		j++;//ItemInfo.		= ldtField[j++].uData.lValue;//"_OptionID4",
	
		ItemInfo.WeaponMotionID[WEAPON_SET_WEAPON] = ldtField[j].uData.lValue;j++;//"_MotionTypeID1",
		ItemInfo.WeaponMotionID[WEAPON_SET_BUCKLER] = ldtField[j].uData.lValue;j++;//"_MotionTypeID2",							
		int iTotal = 0;
		for(int i= 0 ; i<MAX_ITEM_EFFECTS; ++i)
		{
			int iEffectID = ldtField[j].uData.lValue;j++;
			if( iEffectID > 0 )
			{
				if(GetEffectManager()->CheckValidEffect(iEffectID))
				{
					ItemInfo.Effects[iTotal]	= iEffectID; //							
					++iTotal;
				}
				else
				{

					char szError[512] = {0,};
					sprintf(szError, "LoadItemInfo() -- if(!Effects)\n");
					SC_ERROR(szError);
					sprintf(szError, "    iItemID = %d, EffectID = %d\n", ItemInfo.iItemID, iEffectID);
					SC_ERROR(szError);
					SAFE_RELEASE(pLDTFile);

					assert(false && "LoadItemInfo() -- if(!Effects)");
					return false;

				}
				
			}
		}

		ItemInfo.iOptType	= ldtField[j].uData.lValue;j++;
		ItemInfo.iOptClass	= ldtField[j].uData.lValue;j++;
		ItemInfo.iTimeType	= ldtField[j].uData.lValue;j++;
		ItemInfo.iLifeTime	= ldtField[j].uData.lValue;j++;
		ItemInfo.bSpecialBasicFigure = ldtField[j].uData.lValue;j++;

		// 2006.11.14 dhpark 펫 경험치
		ItemInfo.iLimitExp	= ldtField[j].uData.lValue;j++;
		ItemInfo.iMaxExp	= _atoi64(ldtField[j].uData.pValue);j++;

		// 2006.11.23 dhpark 아이템스킬
		int iCnt = 0;
		ITEM_SKILL stItemSkill = {0,};
		for(int i = 0; i<MAX_ITEM_SKILL; i++)
		{
			stItemSkill.iSkillID = ldtField[j].uData.lValue;j++;
			stItemSkill.iSkillLv = ldtField[j].uData.lValue;j++;
			stItemSkill.iConsumeSP = ldtField[j].uData.lValue;j++;

			if(0 >= stItemSkill.iSkillID || 0 >= stItemSkill.iSkillLv) continue;

			ItemInfo.arrItemSkill[iCnt] = stItemSkill;
			++iCnt;
		}
		ItemInfo.iTotalCnt_ItemSkill = iCnt;

		// Set ID
		ItemInfo.iSetID = ldtField[j].uData.lValue;j++;;

		// 2007.11.26 dhpark PVP서버에서 아이템사용가능여부
		//"_PvpUse",
		ItemInfo.byPVPUse = (UINT8)ldtField[j].uData.lValue;j++;;

		ItemInfo.iMileage = ldtField[j].uData.lValue;j++;

		ItemInfo.iItemLv = (short)ldtField[j].uData.lValue;j++;

		ItemInfo.iAuctionCategory = ldtField[j].uData.lValue;j++;
		ItemInfo.iQuality	 = (UINT8)ldtField[j].uData.lValue;j++;

		// "_ItemNotice",
		ItemInfo.uiItemPublicFlag		= (UINT32)ldtField[j].uData.lValue;j++;

		//	2008－11－12 侊價츰，警속녘膠털뙤뵨陋구貫零
		// 	"_NewPet",
		//	"_PosID3",
		ItemInfo.uIsOldPet	=	(UINT8)ldtField[j].uData.lValue;j++;
		ItemInfo.EffectPos[2].iPart[0] = (UINT8)ldtField[j].uData.lValue;j++;

#ifdef _ADD_WEDDING
		//	"_WeddingItem",
		ItemInfo.iWeddingItem = (UINT8)ldtField[j].uData.lValue;j++;
#endif
		// 2006.10.27 dhpark 시간제아이템은 스택카운트가 1이어야만합니다.
		if(ItemInfo.iTimeType > 0 && 1 != ItemInfo.iStackCount)
		{
			char szError[512] = {0,};
			sprintf(szError, "LoadItemInfo() -- if(ItemInfo.iTimeType > 0 && 1 != ItemInfo.iStackCount) \n");
			SC_ERROR(szError);
			sprintf(szError, "    iItemID = %d, iTimeType = %d, iStackCount = %d \n", ItemInfo.iItemID, ItemInfo.iTimeType, ItemInfo.iStackCount);
			SC_ERROR(szError);
			SAFE_RELEASE(pLDTFile);

			assert(false && "LoadItemInfo() -- if(ItemInfo.iTimeType > 0 && 1 != ItemInfo.iStackCount) ");
			return false;
		}

		if(ItemInfo.iMileage && (ItemInfo.iMileage <0 || ItemInfo.iMileage > 100000 || !ItemInfo.bCash)) // 최대 10만원까지만 가능하기로 기획팀장님과 협의함 ( 07.12.10 )
		{
			TCHAR szError[1000] = {0,};
			sprintf(szError, "ITEM.LDT : Invalid Data  ITEM_ID(%d) _CashPoint(%d) _CashCheck(%d)\n",
				ItemInfo.iItemID,
				ItemInfo.iMileage,
				ItemInfo.bCash);
			SC_ERROR(szError);

			SAFE_RELEASE(pLDTFile);
			assert(false && "LoadItemInfo() Invalid _CashPoint ");
			return false;
		}

		if(!GetItemInfoManager()->SetData(ItemInfo))
		{
			GetItemInfoManager()->Reset();
			SAFE_RELEASE(pLDTFile);
			return false;
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadItemOptInfo(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 10;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Name",
		"_Application_Type",
		"_OptionGroup",
		"_OptionLevel",
		"_Effect",
		"_Effect_Type",
		"_Option_Min",
		"_Option_Max",
		"_Enchant_Min",
		"_Enchant_Max",

	};

	j = 0;
	int	iOptID;
	OPT_INFO *pInfo  = NULL;

	DebugPrint("=======================================================================================\n");
	DebugPrint("ITEM OPT INFO : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iOptID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iOptID, FieldList[field] ,ldtField[field]); 	
		}

		pInfo = new OPT_INFO;
		if(pInfo)
		{
			
			pInfo->iOptID = iOptID;
			_tcsncpy( pInfo->szOptName,	ldtField[j].uData.pValue,MAX_OPT_NAME); ++j; //"_Name",
			pInfo->iMode		= ldtField[j].uData.lValue;j++;
			pInfo->iOptGroup	= ldtField[j].uData.lValue;j++;
			pInfo->iOptLv		= ldtField[j].uData.lValue;j++;
			pInfo->Type			= ldtField[j].uData.lValue;j++;
			pInfo->SubType		= MakeApplyCmdID(STAT_CMD, ldtField[j].uData.lValue);j++;
			pInfo->iBaseMin		= ldtField[j].uData.lValue;j++;
			pInfo->iBaseMax		= ldtField[j].uData.lValue;j++;
			pInfo->iEnchMin		= ldtField[j].uData.lValue;j++;
			pInfo->iEnchMax		= ldtField[j].uData.lValue;j++;

			if(!GetItemInfoManager()->SetOptData(pInfo))
			{
				//Log_WriteToFile(CLogManager2::LOG_START,"CLDPLoader::LoadItemInfo(%d,%d)\n", ItemInfo.iItemID,iEffectID);
				SAFE_DELETE(pInfo);
				SAFE_RELEASE(pLDTFile);
				return false;

			}

		}
		else
		{
			//Log_WriteToFile(CLogManager2::LOG_START,"CLDPLoader::LoadItemInfo(%d,%d)\n", ItemInfo.iItemID,iEffectID);
			SAFE_RELEASE(pLDTFile);
			return false;
		}


	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadItemOptKindGroup(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 20;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Option_Group1",
		"_Option_Group2",
		"_Option_Group3",
		"_Option_Group4",
		"_Option_Group5",
		"_Option_Group6",
		"_Option_Group7",
		"_Option_Group8",
		"_Option_Group9",
		"_Option_Group10",
		"_Option_Group11",
		"_Option_Group12",
		"_Option_Group13",
		"_Option_Group14",
		"_Option_Group15",
		"_Option_Group16",
		"_Option_Group17",
		"_Option_Group18",
		"_Option_Group19",
		"_Option_Group20",

	};

	j = 0;
	int	iOptionKind;
	int iKindGroup[MAX_OPT_GROUP_LIST];
	
	DebugPrint("=======================================================================================\n");
	DebugPrint("ITEM OPT KIND GROUP : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iOptionKind = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iOptionKind, FieldList[field] ,ldtField[field]); 	
		}

		ZeroMemory(&iKindGroup, sizeof(int)*MAX_OPT_GROUP_LIST);
		int iTotal = 0;
		for(int i=0; i <MAX_OPT_GROUP_LIST; ++i)
		{
			iKindGroup[iTotal] = ldtField[j].uData.lValue;j++;
			if(iKindGroup[iTotal] == 0) break;
			++iTotal;
		}

		GetItemInfoManager()->SetOptKindGroupList(iOptionKind, iTotal, iKindGroup);
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}



bool CLDPLoader::LoadItemOptGroupList(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 20;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Option_ID1",
		"_Option_Probability1",
		"_Option_ID2",
		"_Option_Probability2",
		"_Option_ID3",
		"_Option_Probability3",
		"_Option_ID4",
		"_Option_Probability4",
		"_Option_ID5",
		"_Option_Probability5",
		"_Option_ID6",
		"_Option_Probability6",
		"_Option_ID7",
		"_Option_Probability7",
		"_Option_ID8",
		"_Option_Probability8",
		"_Option_ID9",
		"_Option_Probability9",
		"_Option_ID10",
		"_Option_Probability10",

	};

	int	iGroupID;
	OPT_PROB OptProbs[MAX_OPT_PER_GROUP];
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("ITEM Option List INFO : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iGroupID = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iGroupID, FieldList[field] ,ldtField[field]); 	
		}

		ZeroMemory(OptProbs, sizeof(OPT_PROB)*MAX_OPT_PER_GROUP);

		int iTotal = 0;
		for(int i=0; i< MAX_OPT_PER_GROUP; ++i)
		{
			OptProbs[iTotal].iOptID = ldtField[j].uData.lValue;j++;
			OptProbs[iTotal].iProb = ldtField[j].uData.lValue;j++;
			OptProbs[iTotal].iAccProb = OptProbs[i].iProb;
			if(iTotal>0)
				OptProbs[iTotal].iAccProb += OptProbs[iTotal-1].iAccProb;

			if(OptProbs[iTotal].iOptID == 0) break;

			++iTotal;
		}
		GetItemInfoManager()->SetOptGroupInfoList(iGroupID, iTotal, OptProbs);
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}
// pszDescriptor = RES_FNAME_LDT_EFFECT
bool CLDPLoader::LoadEffectStatus(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 50;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Name",
		"_Attack_Type",
		"_BuffID",	
		"_BuffLv",	
		"_BuffElv",	
		"_BuffID_Check",	
		"_BuffLv_Check",	
		"_BuffElv_Check",	
		"_EffectType",	
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_ValueElv1",
		"_Require1_Value2",
		"_Require1_ValueElv2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_ValueElv1",
		"_Require2_Value2",
		"_Require2_ValueElv2",
		"_Apply_Probability",
		"_Apply_ProbabilityElv",
		"_ApplyTime",	
		"_ApplyTimeElv",	
		//"_MissileType",	
		//"_FxMissile_Target",	
		//"_FxMissileSpeed_Target",	
		"_RequireEquipType",	
		"_RequireItemKind",	
		"_RequireAction", // 아래 필드와 세트	
		"_RequireStand",
		"_EffectEquipType",
		"_EffectItemKind",
		"_EffectAction",
		"_EffectStand", 
		"_StatusEffect",	
		"_StatusEffectType",	
		"_EffectParameter1",	
		"_EffectParameter2",	
		"_EffectParameter3",	
		"_EffectParameter4",	
		"_EffectParameter5",	
		"_EffectParameter6",	
		"_EffectParameter7",
		"_EffectParameter8",
		"_EffectParameter9",
		"_EffectDelayTime",	
		"_EffectDelayTimeElv",	
		"_EffectValueType",
		"_SaveCheck",	
		"_Target_Dam_Factor",
		"_Effect_Start_Delay",
		//"",	
		//"",	
		//"",	
	};	

	DebugPrint("=======================================================================================\n");
	DebugPrint("EFFECT STATUS: [%s]\n",pszDescriptor);

	CEffectInfo EffectInfo;
	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		int iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}
		
		EffectInfo.Clear();
		EffectInfo.m_EffectID = iKey; 
		_tcsncpy(EffectInfo.m_szName,ldtField[j].uData.pValue, MAX_EFFECT_NAME);
		EffectInfo.m_iAttackType					=ldtField[++j].uData.lValue; //"_AttackType",
		EffectInfo.m_ApplyBuff.iBuffID				=ldtField[++j].uData.lValue; //"_BuffID",	
		EffectInfo.m_ApplyBuff.iBuffLv				=ldtField[++j].uData.lValue; //"_BuffLv",	
		EffectInfo.m_ApplyBuff.iBuffELv				=ldtField[++j].uData.lValue; //"_BuffElv",	
		EffectInfo.m_CheckBuff.iBuffID				=ldtField[++j].uData.lValue; //"_BuffID",	
		EffectInfo.m_CheckBuff.iBuffLv				=ldtField[++j].uData.lValue; //"_BuffLv",	
		EffectInfo.m_CheckBuff.iBuffELv				=ldtField[++j].uData.lValue; //"_BuffElv",	
		EffectInfo.m_Type							=(EFFECT_KIND)ldtField[++j].uData.lValue; //"_EffectType",	
		int iTotal = 0; // 유효 총갯수
		for(int i=0; i < MAX_EFFECT_REQUIRE; ++i)
		{
			USE_REQ RequireStatInfo={0,};

			RequireStatInfo.Type		= ldtField[++j].uData.lValue;//
			RequireStatInfo.SubType		= ldtField[++j].uData.lValue;//
			RequireStatInfo.iValue		= ldtField[++j].uData.lValue;//
			RequireStatInfo.iValueSlv	= ldtField[++j].uData.lValue;//
			RequireStatInfo.iValue2		= ldtField[++j].uData.lValue;//
			RequireStatInfo.iValueSlv2	= ldtField[++j].uData.lValue;//

			if(RequireStatInfo.Type && RequireStatInfo.Type,RequireStatInfo.SubType)
			{
				if(GetCommandManager()->FindProc(MakeCheckCmdID(RequireStatInfo.Type, RequireStatInfo.SubType)))
				{
					EffectInfo.m_UseRequireStatInfo[iTotal] = RequireStatInfo;
					++iTotal;
				}
			}
		}
	
		EffectInfo.m_iTotRequireStatInfo = iTotal;
		
		EffectInfo.m_iSuccProb					= ldtField[++j].uData.lValue;
		EffectInfo.m_iSuccProbElv				= ldtField[++j].uData.lValue;
			
		EffectInfo.m_iApplyTime					=ldtField[++j].uData.lValue; //"_ApplyTime",	
		EffectInfo.m_iApplyTimeElv				=ldtField[++j].uData.lValue; //"_ApplyTimeElv",	
		EffectInfo.m_RequireItemKind.EquipType	=ldtField[++j].uData.lValue; //"_RequireItemKind",	
		EffectInfo.m_RequireItemKind.EquipKind	=ldtField[++j].uData.lValue; //"_RequireItemKind",	
		EffectInfo.m_RequireAction.Other		=_atoi64(ldtField[++j].uData.pValue); //"_RequireMotionStatus",	
		EffectInfo.m_RequireAction.Stand		=ldtField[++j].uData.lValue; //"_RequireMotionStatus",	
		EffectInfo.m_EnableItemKind.EquipType	=ldtField[++j].uData.lValue; //"_RequireEquipType",	
		EffectInfo.m_EnableItemKind.EquipKind	=ldtField[++j].uData.lValue; //"_RequireItemKind",	
		EffectInfo.m_EnableAction.Other			=_atoi64(ldtField[++j].uData.pValue); //"_RequireMotionStatus",	
		EffectInfo.m_EnableAction.Stand			=ldtField[++j].uData.lValue; //"_RequireMotionStatus",	

		EffectInfo.m_EffectType					=(EFFECT_TYPE)ldtField[++j].uData.lValue; //"_StatusEffect",	
		EffectInfo.m_EffectSubType				=ldtField[++j].uData.lValue; //"_StatusEffectType",	

		for(int i = 0; i < MAX_EFFECT_PARAM ; ++i)
		{
			EffectInfo.m_iEffectParam[i]		=ldtField[++j].uData.lValue; //"_EffectParameter1" ~ "_EffectParameter6"	
		}
		
		EffectInfo.m_iEffectDelayTime			=ldtField[++j].uData.lValue; //"_EffectDelayTime",	
		EffectInfo.m_iEffectDelayTimeElv		=ldtField[++j].uData.lValue; //"_EffectDelayTimeElv",	
		EffectInfo.m_bRestoration				=ldtField[++j].uData.lValue; //"_SaveCheck",	
		EffectInfo.m_bKeep						=ldtField[++j].uData.lValue; //"_SaveCheck",	
		EffectInfo.m_fEffectValueFactor			=ldtField[++j].uData.fValue;
		EffectInfo.m_iEffectStartDelayTime		=ldtField[++j].uData.lValue;

		GetEffectManager()->SetData(EffectInfo);

	}

	return true;
}

//RES_FNMAE_LDT_ITEM_ENCHANT
bool CLDPLoader::LoadItemEnchant(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 30;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Result",
		"_When_Fails",
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_Value2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_Value2",
		"_Require3_Type",
		"_Require3_ID",
		"_Require3_Value1",
		"_Require3_Value2",
		"_Require4_Type",
		"_Require4_ID",
		"_Require4_Value1",
		"_Require4_Value2",
		"_Item_OptionType",
		"_Item_OptionClass",
		"_Item_OptionGroup",
		"_Item_OptionLevel",
		"_Item_OptionGroup_Check",
		"_Enchant_Material",
		"_Enchant_Material_Count",
		"_Consumption_OP_Min",
		"_Consumption_OP_Max",
		"_Probability_Modifier",
		"_Probability_Min",
		"_Probability_Max",
	};	

	DebugPrint("=======================================================================================\n");
	DebugPrint("EFFECT STATUS: [%s]\n",pszDescriptor);

	CEnchantInfo *pEnchantInfo = NULL;
	for( int record = 0; record < recordCount; record++ )
	{
		
		int iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		short iResOptID = ldtField[0].uData.lValue;
		if(iResOptID > 0)
		{
			pEnchantInfo = new CEnchantInfo;
			if(pEnchantInfo)
			{
				j = 1;
				pEnchantInfo->Init();
				pEnchantInfo->m_iEnchantID		= iKey; 
				pEnchantInfo->m_iResultOptID	= iResOptID;//"_Result",
				pEnchantInfo->m_iFail			= ldtField[j].uData.lValue;//"_When_Fails",

				for(int i = 0; i < MAX_ENCHANT_REQUIRES; ++i)
				{
					USE_REQ Req = {0,};

					Req.Type	= ldtField[++j].uData.lValue;//"_Require1_Type",
					Req.SubType	= ldtField[++j].uData.lValue;//"_Require1_ID",
					Req.iValue	= ldtField[++j].uData.lValue;//"_Require1_Value1",
					Req.iValue2	= ldtField[++j].uData.lValue;//"_Require1_Value2",

					if(Req.Type && Req.SubType)
					{
						int iCmdID = MakeCheckCmdID(Req.Type,Req.SubType);
						if(GetCommandManager()->FindProc(iCmdID))
						{
							pEnchantInfo->m_ReqCmd[pEnchantInfo->m_iReqCount].CommandID			= iCmdID;
							pEnchantInfo->m_ReqCmd[pEnchantInfo->m_iReqCount].Param.iValue[0]	= Req.iValue;
							pEnchantInfo->m_ReqCmd[pEnchantInfo->m_iReqCount].Param.iValue[1]	= Req.iValue2;
							pEnchantInfo->m_iReqCount ++;
						}
						else
						{
							/** 미결 : 에러 */
						}
					}
				}

				pEnchantInfo->m_iItemOptType			= ldtField[++j].uData.lValue;//"_Item_OptionType",
				pEnchantInfo->m_iItemOptClass 			= ldtField[++j].uData.lValue;//"_Item_OptionClass",
				pEnchantInfo->m_iItemOptGroup 			= ldtField[++j].uData.lValue;//"_Item_OptionGroup",
				pEnchantInfo->m_iItemOptLv				= ldtField[++j].uData.lValue;//"_Item_OptionLevel",
				pEnchantInfo->m_iItemOptGroupCheck		= ldtField[++j].uData.lValue;//"_Item_OptionGroup_Check",
				pEnchantInfo->m_iMeterialItemID			= ldtField[++j].uData.lValue;//"_Enchant_Material",
				pEnchantInfo->m_iMeterialItemCount		= ldtField[++j].uData.lValue;//"_Enchant_Material_Count",
				pEnchantInfo->m_iConsumeMinOptPoint		= ldtField[++j].uData.lValue;//"_Consumption_OP_Min",
				pEnchantInfo->m_iConsumeMaxOptPoint		= ldtField[++j].uData.lValue;//"_Consumption_OP_Max",
				pEnchantInfo->m_iProbMod				= ldtField[++j].uData.lValue;//"_Probability_Modifier",
				pEnchantInfo->m_iProbMin				= ldtField[++j].uData.lValue;//"_Probability_Min",
				pEnchantInfo->m_iProbMax				= ldtField[++j].uData.lValue;//"_Probability_Max",

				if(!GetEnchantInfoManager()->SetData(pEnchantInfo))
				{
					SAFE_DELETE(pEnchantInfo);
					SAFE_RELEASE(pLDTFile);
					return false;
				}
			}
			else
			{
				SAFE_RELEASE(pLDTFile);
				return false;
			}


		}
	}

	return true;
}

//RES_FNMAE_LDT_ITEM_UPGRADE
bool CLDPLoader::LoadItemUpgrade(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 37;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
			"_Result",
			"_When_Fails",
			"_Main_Item",
			"_Rare_Check",
			"_Material1",
			"_Material_Count1",
			"_Material_Rare1",
			"_Material2",
			"_Material_Count2",
			"_Material_Rare2",
			"_Material3",
			"_Material_Count3",
			"_Material_Rare3",
			"_Material4",
			"_Material_Count4",
			"_Material_Rare4",
			"_Require1_Type",
			"_Require1_ID",
			"_Require1_Value1",
			"_Require1_Value2",
			"_Require2_Type",
			"_Require2_ID",
			"_Require2_Value1",
			"_Require2_Value2",
			"_Require3_Type",
			"_Require3_ID",
			"_Require3_Value1",
			"_Require3_Value2",
			"_Require4_Type",
			"_Require4_ID",
			"_Require4_Value1",
			"_Require4_Value2",
			"_Consumption_OP_Min",
			"_Consumption_OP_Max",
			"_Probability_Modifier",
			"_Probability_Min",
			"_Probability_Max",
	};	

	DebugPrint("=======================================================================================\n");
	DebugPrint("EFFECT STATUS: [%s]\n",pszDescriptor);

	CItemUpgradeInfo *pItemUpgradeInfo = NULL;
	for( int record = 0; record < recordCount; record++ )
	{

		int iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		ITEMID iResItemID = ldtField[0].uData.lValue;
		if(iResItemID > 0)
		{
			pItemUpgradeInfo = new CItemUpgradeInfo;
			if(pItemUpgradeInfo)
			{
				j = 1;
				pItemUpgradeInfo->Init();
				pItemUpgradeInfo->m_iItemUpgradeID		= iKey; 
				pItemUpgradeInfo->m_iResultItemID	= iResItemID;//"_Result",
				pItemUpgradeInfo->m_iFail			= ldtField[j].uData.lValue;//"_When_Fails",
				pItemUpgradeInfo->m_iMainItemID		= ldtField[++j].uData.lValue;//"Main
				pItemUpgradeInfo->m_iMainItemRare	= ldtField[++j].uData.lValue;//"

				for(int i = 0; i < MAX_ITEM_UPGRADE_MATERIALS; ++i)
				{
					pItemUpgradeInfo->m_MaterialItem[i].iItemID		= ldtField[++j].uData.lValue;
					pItemUpgradeInfo->m_MaterialItem[i].iItemCount	= ldtField[++j].uData.lValue;
					pItemUpgradeInfo->m_MaterialItem[i].iItemRare	= ldtField[++j].uData.lValue;
				}

				for(int i = 0; i < MAX_ENCHANT_REQUIRES; ++i)
				{

					USE_REQ Req = {0,};

					Req.Type	= ldtField[++j].uData.lValue;//"_Require1_Type",
					Req.SubType	= ldtField[++j].uData.lValue;//"_Require1_ID",
					Req.iValue	= ldtField[++j].uData.lValue;//"_Require1_Value1",
					Req.iValue2	= ldtField[++j].uData.lValue;//"_Require1_Value2",

					if(Req.Type && Req.SubType)
					{
						int iCmdID = MakeCheckCmdID(Req.Type,Req.SubType);
						if(GetCommandManager()->FindProc(iCmdID))
						{
							pItemUpgradeInfo->m_ReqCmd[pItemUpgradeInfo->m_iReqCount].CommandID			= iCmdID;
							pItemUpgradeInfo->m_ReqCmd[pItemUpgradeInfo->m_iReqCount].Param.iValue[0]	= Req.iValue;
							pItemUpgradeInfo->m_ReqCmd[pItemUpgradeInfo->m_iReqCount].Param.iValue[1]	= Req.iValue2;
							pItemUpgradeInfo->m_iReqCount ++;

						}
						else
						{
							/** 미결 : 에러 */
						}
					}
				}

				pItemUpgradeInfo->m_iConsumeMinOptPoint = ldtField[++j].uData.lValue;//"_Consumption_OP_Min",
				pItemUpgradeInfo->m_iConsumeMaxOptPoint = ldtField[++j].uData.lValue;//"_Consumption_OP_Max",
				pItemUpgradeInfo->m_iProbMod = ldtField[++j].uData.lValue;//"_Probability_Modifier",
				pItemUpgradeInfo->m_iProbMin = ldtField[++j].uData.lValue;//"_Probability_Min",
				pItemUpgradeInfo->m_iProbMax = ldtField[++j].uData.lValue;//"_Probability_Max",

				// 2006.10.27 dhpark 업그레이드의 목적상 메인아이템아이디와 결과아이템아이디가 같으면 데이터오류입니다.
				if(pItemUpgradeInfo->m_iMainItemID == pItemUpgradeInfo->m_iResultItemID)
				{
					char szError[512] = {0,};
					sprintf(szError, "LoadItemUpgrade() -- if(pItemUpgradeInfo->m_iMainItemID == pItemUpgradeInfo->m_iResultItemID) \n");
					SC_ERROR(szError);
					sprintf(szError, "    m_iMainItemID = %d, m_iResultItemID = %d \n", pItemUpgradeInfo->m_iMainItemID, pItemUpgradeInfo->m_iResultItemID);
					SC_ERROR(szError);

					SAFE_DELETE(pItemUpgradeInfo);
					SAFE_RELEASE(pLDTFile);
					assert(false && "LoadItemInfo() -- if(pItemUpgradeInfo->m_iMainItemID == pItemUpgradeInfo->m_iResultItemID) ");
					return false;
				}

				if(!GetItemUpgradeManager()->SetData(pItemUpgradeInfo))
				{
					SAFE_DELETE(pItemUpgradeInfo);
					SAFE_RELEASE(pLDTFile);
					return false;
				}
			}
			else
			{
				SAFE_RELEASE(pLDTFile);
				return false;
			}


		}
	}

	return true;
}

bool CLDPLoader::LoadSkillInfo(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
#ifdef __NEW_SKILL_LEARN
	#ifdef __ADD_SKILLLEVELUP_USING_ELY
		const int fieldCount = 100;
	#else
		const int fieldCount = 86;
	#endif
#else
	#ifdef __ADD_SKILLLEVELUP_USING_ELY
		const int fieldCount = 99;
	#else
		const int fieldCount = 85;
	#endif
#endif

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_Name",
			"_SkillType",
			"_MotionInfo1",
			"_MotionInfo2",
			"_BaseSlv",
			"_MaxSlv",
			"_GetSkillLv",
			"_GetSkillID",
			"_SaveCheck",
			"_UpRequireSkillPoint",
			"_UpRequireSkillPointSlv",
			"_UpRequire1_Type",
			"_UpRequire1_ID",
			"_UpRequire1_Value1",
			"_UpRequire1_ValueSlv1",
			"_UpRequire1_Value2",
			"_UpRequire1_ValueSlv2",
			"_UpRequire2_Type",
			"_UpRequire2_ID",
			"_UpRequire2_Value1",
			"_UpRequire2_ValueSlv1",
			"_UpRequire2_Value2",
			"_UpRequire2_ValueSlv2",
			"_Require1_Type",
			"_Require1_ID",
			"_Require1_Value1",
			"_Require1_ValueSlv1",
			"_Require1_Value2",
			"_Require1_ValueSlv2",
			"_Require2_Type",
			"_Require2_ID",
			"_Require2_Value1",
			"_Require2_ValueSlv1",
			"_Require2_Value2",
			"_Require2_ValueSlv2",
			"_RequireEquipType",
			"_RequireItemKind",
			"_MotionStatusCheck",
			"_StandCheck",
			"_Buff_Check",
			"_ComboCheck",
			"_Skill_ComboID",
			"_ComboTimeDelay",
			"_ComboTime",
			"_ComboApplyID",
			"_Skill_CoolTimeID",
			"_CoolTime1",
			"_CoolTimeSLv1",
			"_CoolTimeApplyID1",
			"_CoolTime2",
			"_CoolTimeSLv2",
			"_CoolTimeApplyID2",
			"_ConsumptionStat1",
			"_ConsumptionStatValue1",
			"_ConsumptionStatValueSlv1",
			"_Combo_ConsumptionStatValue1",
			"_ConsumptionStat2",
			"_ConsumptionStatValue2",
			"_ConsumptionStatValueSlv2",
			"_Combo_ConsumptionStatValue2",
			"_ConditionCheckTime",
			"_Speed_Delay",
			"_Speed_X",
			"_Speed_Time",
			"_Speed_Y",
			"_TargetType",
			"_TargetMaxCount",
			"_TargetMaxCountSlv",
			"_LoopCheck",
			"_Effect_Start_Delay",
			"_Effect_Delay1",
			"_Effect_Self1",
			"_Effect_Target1",
			"_Effect_Delay2",
			"_Effect_Self2",
			"_Effect_Target2",
			"_Effect_Delay3",
			"_Effect_Self3",
			"_Effect_Target3",
			"_Effect_Delay4",
			"_Effect_Self4",
			"_Effect_Target4",
			"_Special_Skill",
			"_Toggle_Check",
#ifdef __NEW_SKILL_LEARN
			"_Learn_Skill",
#endif
#ifdef __ADD_SKILLLEVELUP_USING_ELY
			"_StatusType1",
			"_StatusValue1",
			"_StatusValueSlv1",
			"_StatusType2",
			"_StatusValue2",
			"_StatusValueSlv2",
			"_StatusType3",
			"_StatusValue3",
			"_StatusValueSlv3",
			"_StatusType4",
			"_StatusValue4",
			"_StatusValueSlv4",
			"_UpConsumption_Ely",
			"_UpConsumption_ElySlv",
#endif
			"_Requirepet",
	};


	int	iKey;
	CSkillInfo *pSkillInfo = NULL;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("SKILL INFO: [%s]\n",pszDescriptor);


	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pSkillInfo = new CSkillInfo;

		if(pSkillInfo)
		{
			pSkillInfo->m_iSkillID = iKey;
			_tcsncpy(pSkillInfo->m_strName,ldtField[j].uData.pValue,SKILL_NAME_LEN);//_Name
			pSkillInfo->m_iActiveType				= (ACTIVE_TYPE) ldtField[++j].uData.lValue;//_SkillType
			pSkillInfo->m_iMotionID					= ldtField[++j].uData.lValue;
			pSkillInfo->m_iMotionIDForBuckler		= ldtField[++j].uData.lValue;
			pSkillInfo->m_iBaseSlv					= ldtField[++j].uData.lValue;//_BaseSlv
			pSkillInfo->m_iMaxSlv					= ldtField[++j].uData.lValue;//_MaxSlv
			pSkillInfo->m_iGetSkillLv				= ldtField[++j].uData.lValue;//_GetSkillLv
			pSkillInfo->m_iGetSkillID				= ldtField[++j].uData.lValue;//_GetSkillID
			pSkillInfo->m_iSaveCheck				= ldtField[++j].uData.lValue;//_SaveCheck
			pSkillInfo->m_iUpRequireSkillPoint		= ldtField[++j].uData.lValue;//_UpRequireSkillPoint
			pSkillInfo->m_iUpRequireSkillPointSlv	= ldtField[++j].uData.lValue;//_UpRequireSkillPointSlv

			for(int i=0; i < MAX_SKILL_UP_REQUIRE; ++i) //_UpRequireStatInfo 0 ~ 1 
			{
				pSkillInfo->m_UpRequireStatInfo[i].Type			= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UpRequireStatInfo[i].SubType		= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UpRequireStatInfo[i].iValue		= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UpRequireStatInfo[i].iValueSlv	= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UpRequireStatInfo[i].iValue2		= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UpRequireStatInfo[i].iValueSlv2	= ldtField[++j].uData.lValue;//

			}

			int iTotal = 0; // 유효 총갯수
			for(int i=0; i < MAX_SKILL_USE_REQUIRE; ++i)
			{
				pSkillInfo->m_UseRequireStatInfo[iTotal].Type		= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UseRequireStatInfo[iTotal].SubType	= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UseRequireStatInfo[iTotal].iValue		= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UseRequireStatInfo[iTotal].iValueSlv	= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UseRequireStatInfo[iTotal].iValue2	= ldtField[++j].uData.lValue;//
				pSkillInfo->m_UseRequireStatInfo[iTotal].iValueSlv2	= ldtField[++j].uData.lValue;//
				++iTotal;
			}

			pSkillInfo->m_iTotRequireStatInfo = iTotal;

			pSkillInfo->m_RequireItemKind.EquipType				= ldtField[++j].uData.lValue;//_RequireEquipType
			pSkillInfo->m_RequireItemKind.EquipKind				= ldtField[++j].uData.lValue;//_RequireItemKindm_RequireItemKind;
			pSkillInfo->m_RequireAction.Other					= _atoi64(ldtField[++j].uData.pValue);//_OtherCheck
			pSkillInfo->m_RequireAction.Stand					= ldtField[++j].uData.lValue;//_StandCheck				
			
			pSkillInfo->m_bBuffCheck							= (bool)ldtField[++j].uData.lValue;//_BuffCheck
			pSkillInfo->m_ComboInfo.bComboCheck							= ldtField[++j].uData.lValue;//_ComboCheck
			pSkillInfo->m_ComboInfo.iComboID								= ldtField[++j].uData.lValue;//_Skill_ComboID
			pSkillInfo->m_ComboInfo.iComboTimeDelay						= ldtField[++j].uData.lValue;//_ComboTimeDelay
			pSkillInfo->m_ComboInfo.iComboTime							= ldtField[++j].uData.lValue;//_ComboTime
			pSkillInfo->m_ComboInfo.iComboApplyID							= ldtField[++j].uData.lValue;//_ComboApplyID
			pSkillInfo->m_iCoolTimeID							= ldtField[++j].uData.lValue;//_Skill_CoolTimeID

			for(int i=0; i < MAX_SKILL_COOLTIME_INFO; ++i)
			{
				pSkillInfo->m_CoolTimeInfo[i].iTime				= ldtField[++j].uData.lValue;//_CoolTime1
				pSkillInfo->m_CoolTimeInfo[i].iTimeSlv			= ldtField[++j].uData.lValue;//_CoolTimeSlv1
				pSkillInfo->m_CoolTimeInfo[i].iApplyID			= ldtField[++j].uData.lValue;//_CoolTimeApplyID1
			}

			pSkillInfo->m_iConsumptionStatInfoCount = 0;
			for(int i=0; i< MAX_SKILL_CONSUME_STAT; ++i)
			{

				CONSUME_STAT StatInfo = {0,}; 

				StatInfo.iStat		= ldtField[++j].uData.lValue;//_ConsumptionStat1
				StatInfo.iValue		= ldtField[++j].uData.lValue;//_ConsumptionStatValue1
				StatInfo.iValueSlv	= ldtField[++j].uData.lValue;//_ConsumptionStatValueSlv1
				StatInfo.iComboValue = ldtField[++j].uData.lValue;//_Combo_ConsumptionStatValue1

				if(StatInfo.iStat > 0 && StatInfo.iValue > 0)
				{
					pSkillInfo->m_ConsumptionStatInfo[pSkillInfo->m_iConsumptionStatInfoCount] = StatInfo;
					pSkillInfo->m_iConsumptionStatInfoCount++ ;
				}
			}

			pSkillInfo->m_iRequireCheckTime			= ldtField[++j].uData.lValue;
			pSkillInfo->m_MoveInfo.iSpeedDelayTime	= ldtField[++j].uData.lValue;
			pSkillInfo->m_MoveInfo.iSpeedX			= ldtField[++j].uData.lValue;
			pSkillInfo->m_MoveInfo.iSpeedTime		= ldtField[++j].uData.lValue;
			pSkillInfo->m_MoveInfo.iSpeedY			= ldtField[++j].uData.lValue;

			pSkillInfo->m_TargetInfo.iType			= ldtField[++j].uData.lValue;//_TargetType
			pSkillInfo->m_TargetInfo.iMaxCount		= ldtField[++j].uData.lValue;//_TargetMaxCount
			pSkillInfo->m_TargetInfo.iMaxCountSlv	= ldtField[++j].uData.lValue;//_TargetMaxCountSlv

			pSkillInfo->m_bLoop				= (bool)ldtField[++j].uData.lValue;
			pSkillInfo->m_iEffectStartDelay	= ldtField[++j].uData.lValue;
			pSkillInfo->m_iTotalEffectInfo = 0;
			pSkillInfo->m_iTotalSelfEffect = 0;

			for( int i = 0; i < MAX_SKILL_EFFECT_REPEAT; ++i )
			{
				CMotionInfo::MOTION_EFFECT EffectInfo = {0,};

				EffectInfo.iDelay = ldtField[++j].uData.lValue;
				EffectInfo.iSelfEffectID = ldtField[++j].uData.lValue;
				EffectInfo.iTargetEffectID = ldtField[++j].uData.lValue;

				CEffectInfo* pSelfEffectInfo = GetEffectManager()->GetEffectInfo(EffectInfo.iSelfEffectID);
				CEffectInfo* pTargetEffectInfo = GetEffectManager()->GetEffectInfo(EffectInfo.iTargetEffectID);

				if(pSelfEffectInfo || pTargetEffectInfo)
				{
					if(pSelfEffectInfo)
					{
						pSkillInfo->m_SelfEffectList[pSkillInfo->m_iTotalSelfEffect] = EffectInfo.iSelfEffectID;	// 링크용 데이타일뿐
						pSkillInfo->m_iTotalSelfEffect++; 
					}

					pSkillInfo->m_EffectInfo[pSkillInfo->m_iTotalEffectInfo] = EffectInfo;
					pSkillInfo->m_iTotalEffectInfo++;
				}
			}

			// 2006.11.23 dhpark 펫 / 아이템 스킬 관련
			pSkillInfo->m_iSpecialSkillType	= ldtField[++j].uData.lValue;
			pSkillInfo->m_iToggleCheck	= ldtField[++j].uData.lValue;
#ifdef __NEW_SKILL_LEARN
			pSkillInfo->m_iLearnType	= ldtField[++j].uData.lValue;
#endif
#ifdef __ADD_SKILLLEVELUP_USING_ELY
			pSkillInfo->m_iTotalStatusCnt = 0;
			for(int i = 0; i < MAX_STATUS_PASSIVE_SKILL ; ++i)					 
			{		
				int Type = STAT_CMD;
				int SubType	= ldtField[++j].uData.lValue;

				if(Type && SubType)
				{
					pSkillInfo->m_StatusList[i].CommandID	= MakeApplyCmdID(Type, SubType);
					pSkillInfo->m_iTotalStatusCnt++;
				}
				pSkillInfo->m_StatusList[i].Param.iValue[0]	= ldtField[++j].uData.lValue;
				pSkillInfo->m_StatusList[i].Param.iValue[1]	= ldtField[++j].uData.lValue;
			}
			pSkillInfo->m_iUpConsumption_Ely = ldtField[++j].uData.lValue;
			pSkillInfo->m_iUpConsumption_SlvEly = ldtField[++j].uData.lValue;
#endif
			pSkillInfo->m_iRequirepet = (int)ldtField[++j].uData.lValue;
			GetSkillMgr()->SetSkillInfo(pSkillInfo);
		}

	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_MOTION
bool CLDPLoader::LoadMotionInfo(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 39;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
			"_ActiveType",
			"_Require1_Type",
			"_Require1_ID",
			"_Require1_Value1",
			"_Require1_Value2",
			"_Require2_Type",
			"_Require2_ID",
			"_Require2_Value1",
			"_Require2_Value2",
			"_ConsumptionStat1",
			"_ConsumptionStatValue1",
			"_ConsumptionStat2",
			"_ConsumptionStatValue2",
			"_ConditionCheckTime",
			"_Buff_Check",
			"_Speed_Delay",
			"_Speed_X",
			"_Speed_Time",
			"_Speed_Y",
			"_TargetType",
			"_TargetMaxCount",
			"_LoopCheck",
			"_Effect_Start_Delay",
			"_Effect_Delay1",
			"_Effect_Self1",
			"_Effect_Target1",
			"_Effect_Delay2",
			"_Effect_Self2",
			"_Effect_Target2",
			"_Effect_Delay3",
			"_Effect_Self3",
			"_Effect_Target3",
			"_Effect_Delay4",
			"_Effect_Self4",
			"_Effect_Target4",
			"_Motion_ComboID",
			"_ComboTimeDelay",
			"_ComboTime",
			"_ComboApplyID",


	};


	int	iKey;
	CMotionInfo *pMotion;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("MOTION INFO: [%s]\n",pszDescriptor);


	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pMotion = new CMotionInfo;

		if(pMotion)
		{
			pMotion->m_iMotionID = iKey;
			pMotion->m_iActiveType				= (ACTIVE_TYPE) ldtField[j].uData.lValue;//_MotionType

			int iTotal = 0; // 유효 총갯수
			for(int i=0; i < MAX_SKILL_USE_REQUIRE; ++i)
			{
				pMotion->m_UseRequireStatInfo[iTotal].Type		= ldtField[++j].uData.lValue;//
				pMotion->m_UseRequireStatInfo[iTotal].SubType	= ldtField[++j].uData.lValue;//
				pMotion->m_UseRequireStatInfo[iTotal].iValue	= ldtField[++j].uData.lValue;//
				pMotion->m_UseRequireStatInfo[iTotal].iValueSlv	= 0;
				pMotion->m_UseRequireStatInfo[iTotal].iValue2	= ldtField[++j].uData.lValue;//
				pMotion->m_UseRequireStatInfo[iTotal].iValueSlv2= 0;
				iTotal++;
			}

			pMotion->m_iTotRequireStatInfo = iTotal;

			pMotion->m_iConsumptionStatInfoCount = 0;
			for(int i=0; i< MAX_SKILL_CONSUME_STAT; ++i)
			{
				CONSUME_STAT StatInfo = {0,}; 

				StatInfo.iStat		= ldtField[++j].uData.lValue;//_ConsumptionStat1
				StatInfo.iValue		= ldtField[++j].uData.lValue;//_ConsumptionStatValue1

				if(StatInfo.iStat > 0 && StatInfo.iValue > 0)
				{
					pMotion->m_ConsumptionStatInfo[pMotion->m_iConsumptionStatInfoCount] = StatInfo;
					pMotion->m_iConsumptionStatInfoCount++;
				}
			}

			pMotion->m_iRequireCheckTime	= ldtField[++j].uData.lValue;//_ConsumptionStatValueSlv1

			pMotion->m_bBuffCheck			= (bool)ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedDelayTime	= ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedX		= ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedTime	= ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedY		= ldtField[++j].uData.lValue;

			pMotion->m_TargetInfo.iType		= ldtField[++j].uData.lValue;//_TargetType
			pMotion->m_TargetInfo.iMaxCount	= ldtField[++j].uData.lValue;//_TargetMaxCount
			pMotion->m_bLoop				= (bool)ldtField[++j].uData.lValue;
			pMotion->m_iEffectStartDelay	= ldtField[++j].uData.lValue;

			pMotion->m_iTotalEffectInfo = 0;
			pMotion->m_iTotalSelfEffect = 0;

			for( int i = 0; i < MAX_SKILL_EFFECT_REPEAT; ++i )
			{
				CMotionInfo::MOTION_EFFECT EffectInfo = {0,};

				EffectInfo.iDelay = ldtField[++j].uData.lValue;
				EffectInfo.iSelfEffectID = ldtField[++j].uData.lValue;
				EffectInfo.iTargetEffectID = ldtField[++j].uData.lValue;

				CEffectInfo* pSelfEffectInfo = GetEffectManager()->GetEffectInfo(EffectInfo.iSelfEffectID);
				CEffectInfo* pTargetEffectInfo = GetEffectManager()->GetEffectInfo(EffectInfo.iTargetEffectID);

				if(pSelfEffectInfo || pTargetEffectInfo)
				{
					if(pSelfEffectInfo)
					{
						pMotion->m_SelfEffectList[pMotion->m_iTotalSelfEffect] = EffectInfo.iSelfEffectID;	// 링크용 데이타일뿐
						pMotion->m_iTotalSelfEffect++; 
					}

					pMotion->m_EffectInfo[pMotion->m_iTotalEffectInfo] = EffectInfo;
					pMotion->m_iTotalEffectInfo++;
				}
			}
			
			//pMotion->m_ComboInfo.bComboCheck 					= false;//_ComboCheck
			pMotion->m_ComboInfo.iComboID						= ldtField[++j].uData.lValue;//_Skill_ComboID
			pMotion->m_ComboInfo.iComboTimeDelay				= ldtField[++j].uData.lValue;//_ComboTimeDelay
			pMotion->m_ComboInfo.iComboTime						= ldtField[++j].uData.lValue;//_ComboTime
			pMotion->m_ComboInfo.iComboApplyID					= ldtField[++j].uData.lValue;//_ComboApplyID
			//if(pMotion->m_ComboInfo.iComboID) pMotion->m_ComboInfo.bComboCheck = true;
	
			GetMotionMgr()->SetMotionInfo(pMotion);
		}

	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


bool CLDPLoader::LoadKnockBackInfo(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if( !m_pLDTManager || !pszDescriptor )
		return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if( pLDTFile == NULL )
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}

	LDT_Field LFD_Type, LFD_Demage, LFD_Delay, LFD_KnockX, LFD_KnockY, LFD_KnockTime, LFD_Motion;

	int i, iItemID;
	int iDataNum = pLDTFile->GetItemCount();
	for( i = 0; i < iDataNum; i++ )
	{
		iItemID = pLDTFile->GetPrimaryKey(i);

		pLDTFile->GetFieldFromLable(iItemID, "_Type",			LFD_Type);
		pLDTFile->GetFieldFromLable(iItemID, "_Damage",			LFD_Demage);
		pLDTFile->GetFieldFromLable(iItemID, "_KnockBack_Delay",LFD_Delay);
		pLDTFile->GetFieldFromLable(iItemID, "_KnockBack_X",	LFD_KnockX);
		pLDTFile->GetFieldFromLable(iItemID, "_KnockBack_Time",	LFD_KnockTime);
		pLDTFile->GetFieldFromLable(iItemID, "_Speed_Y",		LFD_KnockY);
		pLDTFile->GetFieldFromLable(iItemID, "_MotionType",		LFD_Motion);

		KNOCK_MOTION KnockInfo;
		KnockInfo.fMaxDemage = (float)LFD_Demage.uData.lValue;
		KnockInfo.fDelay = (float)LFD_Delay.uData.lValue / 10.0f;
		KnockInfo.fKnockVelocityX = (float)LFD_KnockX.uData.lValue;
		KnockInfo.fKnockVelocityY = (float)LFD_KnockY.uData.lValue;
		KnockInfo.fKnockTime = (float)LFD_KnockTime.uData.lValue / 10.0f;
		
		if( LFD_Motion.uData.lValue <= 1 )
			KnockInfo.uiMotionType = 0;
		else
		{
			int iShiftCount = LFD_Motion.uData.lValue - 2;
			KnockInfo.uiMotionType = 1 << iShiftCount;
		}

		//if( LFD_Type.uData.lValue < 100 )
		//	CKnockBack::GetInstance()->AddPCKnockBack(LFD_Type.uData.lValue, KnockInfo);
		//else
		//	CKnockBack::GetInstance()->AddMOBKnockBack(LFD_Type.uData.lValue, KnockInfo);

		CKnockBack::GetInstance()->AddPCKnockBack(LFD_Type.uData.lValue, KnockInfo);
	}

	return true;
}


// pszDescriptor = RES_FNAME_LDT_QUESTINFO
//
bool CLDPLoader::LoadQuestInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 102;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Name",
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_Value2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_Value2",
		"_Require3_Type",
		"_Require3_ID",
		"_Require3_Value1",
		"_Require3_Value2",
		"_Require4_Type",
		"_Require4_ID",
		"_Require4_Value1",
		"_Require4_Value2",
		"_Require5_Type",
		"_Require5_ID",
		"_Require5_Value1",
		"_Require5_Value2",
		"_Visible",
		"_Acquisition_EffectID1",
		"_Acquisition_EffectID2",
		"_Acquisition_EffectID3",
		"_Acquisition_EffectID4",
		"_Acquisition_EffectID5",
		"_Acquisition_ItemID1",
		"_Acquisition_StackCount1",
		"_Acquisition_Rare1",
		"_Acquisition_ItemID2",
		"_Acquisition_StackCount2",
		"_Acquisition_Rare2",
		"_Mission_Type1",
		"_Mission_ID1",
		"_Mission_Count1",
		"_Mission_Type2",
		"_Mission_ID2",
		"_Mission_Count2",
		"_Mission_Type3",
		"_Mission_ID3",
		"_Mission_Count3",
		"_Mission_Type4",
		"_Mission_ID4",
		"_Mission_Count4",
		"_Complete_NPCID",
		"_Consumption_ItemID1",
		"_Consumption_ItemCount1",
		"_Consumption_ItemID2",
		"_Consumption_ItemCount2",
		"_Consumption_ItemID3",
		"_Consumption_ItemCount3",
		"_Consumption_ItemID4",
		"_Consumption_ItemCount4",
		"_Consumption_ItemID5",
		"_Consumption_ItemCount5",
		"_Rank1_Require1_Type",
		"_Rank1_Require1_ID",
		"_Rank1_Require1_Value1",
		"_Rank1_Require1_Value2",
		"_Rank1_Require2_Type",
		"_Rank1_Require2_ID",
		"_Rank1_Require2_Value1",
		"_Rank1_Require2_Value2",
		"_Rank2_Require1_Type",
		"_Rank2_Require1_ID",
		"_Rank2_Require1_Value1",
		"_Rank2_Require1_Value2",
		"_Rank2_Require2_Type",
		"_Rank2_Require2_ID",
		"_Rank2_Require2_Value1",
		"_Rank2_Require2_Value2",
		"_Rank3_Require1_Type",
		"_Rank3_Require1_ID",
		"_Rank3_Require1_Value1",
		"_Rank3_Require1_Value2",
		"_Rank3_Require2_Type",
		"_Rank3_Require2_ID",
		"_Rank3_Require2_Value1",
		"_Rank3_Require2_Value2",
		"_Rank1_Type",
		"_Rank1_ID1",
		"_Rank1_Probability1",
		"_Rank1_ID2",
		"_Rank1_Probability2",
		"_Rank1_ID3",
		"_Rank1_Probability3",
		"_Rank2_Type",
		"_Rank2_ID1",
		"_Rank2_Probability1",
		"_Rank2_ID2",
		"_Rank2_Probability2",
		"_Rank2_ID3",
		"_Rank2_Probability3",
		"_Rank3_Type",
		"_Rank3_ID1",
		"_Rank3_Probability1",
		"_Rank3_ID2",
		"_Rank3_Probability2",
		"_Rank3_ID3",
		"_Rank3_Probability3",
		"_Quest_Type",
	};

	int	iKey, j;
	QUESTINFO* pQuestInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("QUEST INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pQuestInfo = new QUESTINFO;

		if(pQuestInfo)
		{
			pQuestInfo->uiQuestID = (UINT32)iKey;
			//"_Name",
			_tcsncpy(pQuestInfo->szName,ldtField[j++].uData.pValue, QUEST_MAX_NAME);
			//"_Require1_Type",
			//"_Require1_ID",
			//"_Require1_Value1",
			//"_Require1_Value2",
			//"_Require2_Type",
			//"_Require2_ID",
			//"_Require2_Value1",
			//"_Require2_Value2",
			//"_Require3_Type",
			//"_Require3_ID",
			//"_Require3_Value1",
			//"_Require3_Value2",
			//"_Require4_Type",
			//"_Require4_ID",
			//"_Require4_Value1",
			//"_Require4_Value2",
			//"_Require5_Type",
			//"_Require5_ID",
			//"_Require5_Value1",
			//"_Require5_Value2",
			iTotalCnt = 0;
			for(int i=0; i<QUEST_MAX_REQUIRE; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pQuestInfo->arrRequire[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pQuestInfo->arrRequire[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pQuestInfo->arrRequire[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pQuestInfo->iTotalCnt_Require = iTotalCnt;
			//"_Visible",
			j++;
			//"_Acquisition_EffectID1",
			//"_Acquisition_EffectID2",
			//"_Acquisition_EffectID3",
			//"_Acquisition_EffectID4",
			//"_Acquisition_EffectID5",
			iTotalCnt = 0;
			for(int i=0; i<QUEST_MAX_ACQUISITION_EFFECTID; i++)
			{
				pQuestInfo->arrAcquisition_EffectID[iTotalCnt] = ldtField[j++].uData.lValue;
				if(0 != pQuestInfo->arrAcquisition_EffectID[iTotalCnt])
				{
					if(!GetEffectManager()->CheckValidEffect(pQuestInfo->arrAcquisition_EffectID[iTotalCnt]))
					{
						assert(false && "LoadQuestInfoList() -- if(!arrAcquisition_EffectID)");
						char szError[512] = {0,};
						sprintf(szError, "LoadQuestInfoList() -- if(!arrAcquisition_EffectID)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiQuestID = %u, EffectID = %d\n", pQuestInfo->uiQuestID, pQuestInfo->arrAcquisition_EffectID[iTotalCnt]);
						SC_ERROR(szError);

						SAFE_DELETE(pQuestInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}
					iTotalCnt++;
				}
			}
			pQuestInfo->iTotalCnt_Acquisition_EffectID = iTotalCnt;
			//"_Acquisition_ItemID1",
			//"_Acquisition_StackCount1",
			//"_Acquisition_Rare1",
			//"_Acquisition_ItemID2",
			//"_Acquisition_StackCount2",
			//"_Acquisition_Rare2",
			iTotalCnt = 0;
			for(int i=0; i<QUEST_MAX_ACQUISITION_ITEM; i++)
			{
				pQuestInfo->arrAcquisition_Item[iTotalCnt].ItemID = (ITEMID)ldtField[j++].uData.lValue;
				if(0 != pQuestInfo->arrAcquisition_Item[iTotalCnt].ItemID)
				{
					pQuestInfo->arrAcquisition_Item[iTotalCnt].uiCount = (UINT8)ldtField[j++].uData.lValue;
					pQuestInfo->arrAcquisition_Item[iTotalCnt].uiRare = (UINT8)ldtField[j++].uData.lValue;

					// 아이템 유효성 / 캐쉬아이템 검사
					ITEMID uiItemID = pQuestInfo->arrAcquisition_Item[iTotalCnt].ItemID;
					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
					if(!pItemInfo
						|| 1 > pQuestInfo->arrAcquisition_Item[iTotalCnt].uiCount
						|| 1 > pQuestInfo->arrAcquisition_Item[iTotalCnt].uiRare
						|| pItemInfo->m_bCash)
					{
						char szError[512] = {0,};
						sprintf(szError, "LoadQuestInfoList() -- if(!arrAcquisition_Item)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiQuestID = %u, uiItemID = %u, uiCount = %d, uiRare = %d \n", pQuestInfo->uiQuestID, uiItemID, pQuestInfo->arrAcquisition_Item[iTotalCnt].uiCount, pQuestInfo->arrAcquisition_Item[iTotalCnt].uiRare);
						SC_ERROR(szError);

						SAFE_DELETE(pQuestInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}

					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pQuestInfo->iTotalCnt_Acquisition_Item = iTotalCnt;
			//"_Mission_Type1",
			//"_Mission_ID1",
			//"_Mission_Count1",
			//"_Mission_Type2",
			//"_Mission_ID2",
			//"_Mission_Count2",
			//"_Mission_Type3",
			//"_Mission_ID3",
			//"_Mission_Count3",
			//"_Mission_Type4",
			//"_Mission_ID4",
			//"_Mission_Count4",
			iTotalCnt = 0;
			for(int i=0; i<QUEST_MAX_MISSION; i++)
			{
				pQuestInfo->arrMission[iTotalCnt].uiType = (UINT8)ldtField[j++].uData.lValue;
				pQuestInfo->arrMission[iTotalCnt].uiID = (UINT32)ldtField[j++].uData.lValue;
				if(0 != pQuestInfo->arrMission[iTotalCnt].uiType && 0 != pQuestInfo->arrMission[iTotalCnt].uiID)
				{
					pQuestInfo->arrMission[iTotalCnt].iCount = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
				}
			}
			pQuestInfo->iTotalCnt_Mission = iTotalCnt;
			//"_Complete_NPCID",
			pQuestInfo->iComplete_NPCID = ldtField[j++].uData.lValue;
			//"_Consumption_ItemID1",
			//"_Consumption_ItemCount1",
			//"_Consumption_ItemID2",
			//"_Consumption_ItemCount2",
			//"_Consumption_ItemID3",
			//"_Consumption_ItemCount3",
			//"_Consumption_ItemID4",
			//"_Consumption_ItemCount4",
			//"_Consumption_ItemID5",
			//"_Consumption_ItemCount5",
			iTotalCnt = 0;
			for(int i=0; i<QUEST_MAX_CONSUMPTION_ITEM; i++)
			{
				pQuestInfo->arrConsumption_Item[iTotalCnt].ItemID = (ITEMID)ldtField[j++].uData.lValue;
				if(0 != pQuestInfo->arrConsumption_Item[iTotalCnt].ItemID)
				{
					pQuestInfo->arrConsumption_Item[iTotalCnt].uiCount = (UINT8)ldtField[j++].uData.lValue;

					// 아이템 유효성 / 캐쉬아이템 검사
					ITEMID uiItemID = pQuestInfo->arrConsumption_Item[iTotalCnt].ItemID;
					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
					if(!pItemInfo
						|| 1 > pQuestInfo->arrConsumption_Item[iTotalCnt].uiCount)
						// 20080704 mijin 
						//퀘스트 필요 아이템에 캐시 아이템이 들어가 있을 경우 서버가 다운되는 현상(중국쪽요청)
						//|| pItemInfo->m_bCash)
					{
						assert(false && "LoadQuestInfoList() -- if(!arrConsumption_Item)");
						char szError[512] = {0,};
						sprintf(szError, "LoadQuestInfoList() -- if(!arrConsumption_Item)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiQuestID = %u, uiItemID = %u, uiCount = %d \n", pQuestInfo->uiQuestID, uiItemID, pQuestInfo->arrConsumption_Item[iTotalCnt].uiCount);
						SC_ERROR(szError);

						SAFE_DELETE(pQuestInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}

					iTotalCnt++;
				}
				else
				{
					j++;
				}
			}
			pQuestInfo->iTotalCnt_Consumption_Item = iTotalCnt;
			//"_Rank1_Require1_Type",
			//"_Rank1_Require1_ID",
			//"_Rank1_Require1_Value1",
			//"_Rank1_Require1_Value2",
			//"_Rank1_Require2_Type",
			//"_Rank1_Require2_ID",
			//"_Rank1_Require2_Value1",
			//"_Rank1_Require2_Value2",
			//"_Rank2_Require1_Type",
			//"_Rank2_Require1_ID",
			//"_Rank2_Require1_Value1",
			//"_Rank2_Require1_Value2",
			//"_Rank2_Require2_Type",
			//"_Rank2_Require2_ID",
			//"_Rank2_Require2_Value1",
			//"_Rank2_Require2_Value2",
			//"_Rank3_Require1_Type",
			//"_Rank3_Require1_ID",
			//"_Rank3_Require1_Value1",
			//"_Rank3_Require1_Value2",
			//"_Rank3_Require2_Type",
			//"_Rank3_Require2_ID",
			//"_Rank3_Require2_Value1",
			//"_Rank3_Require2_Value2",
			for(int i=0; i<QUEST_MAX_RANK; i++)
			{
				iTotalCnt = 0;
				for(int k=0; k<QUEST_MAX_RANK_REQUIRE; k++)
				{
					int iType = ldtField[j++].uData.lValue;
					int iID = ldtField[j++].uData.lValue;
					// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
					pQuestInfo->arrRank[i].arrRequire[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
					// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
					if(0 != iType && 0 != iID)
					{
						pQuestInfo->arrRank[i].arrRequire[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
						pQuestInfo->arrRank[i].arrRequire[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
						iTotalCnt++;
					}
					else
					{
						j++;
						j++;
					}
				}
				pQuestInfo->arrRank[i].iTotalCnt_Require = iTotalCnt;
			}
			//"_Rank1_Type",
			//"_Rank1_ID1",
			//"_Rank1_Probability1",
			//"_Rank1_ID2",
			//"_Rank1_Probability2",
			//"_Rank1_ID3",
			//"_Rank1_Probability3",
			//"_Rank2_Type",
			//"_Rank2_ID1",
			//"_Rank2_Probability1",
			//"_Rank2_ID2",
			//"_Rank2_Probability2",
			//"_Rank2_ID3",
			//"_Rank2_Probability3",
			//"_Rank3_Type",
			//"_Rank3_ID1",
			//"_Rank3_Probability1",
			//"_Rank3_ID2",
			//"_Rank3_Probability2",
			//"_Rank3_ID3",
			//"_Rank3_Probability3",
			for(int i=0; i<QUEST_MAX_RANK; i++)
			{
				pQuestInfo->arrRank[i].byRewardType = (UINT8)ldtField[j++].uData.lValue;
				for(int k=0; k<QUEST_MAX_REWARD; k++)
				{
					pQuestInfo->arrRank[i].arrReward[k].iRewardID = ldtField[j++].uData.lValue;
					pQuestInfo->arrRank[i].arrReward[k].iProbability = ldtField[j++].uData.lValue;
				}
			}
			//"_Quest_Type",
			pQuestInfo->byAcceptType = (UINT8)ldtField[j++].uData.lValue;

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetQuestInfoList()->Add(pQuestInfo->uiQuestID, pQuestInfo))
			{
				SAFE_DELETE(pQuestInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_QUESTREWARDINFO
//
bool CLDPLoader::LoadQuestRewardInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 26;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Reward_EXP",
		"_Reward_Ely",
		"_Reward_Fame",
		"_Reward_EffectID1",
		"_Reward_EffectID2",
		"_Reward_EffectID3",
		"_Reward_EffectID4",
		"_Reward_ItemID1",
		"_Reward_StackCount1",
		"_Reward_Rare1",
		"_Reward_ItemID2",
		"_Reward_StackCount2",
		"_Reward_Rare2",
		"_Reward_ItemID3",
		"_Reward_StackCount3",
		"_Reward_Rare3",
		"_Reward_ItemID4",
		"_Reward_StackCount4",
		"_Reward_Rare4",
		"_Reward_ItemID5",
		"_Reward_StackCount5",
		"_Reward_Rare5",
		"_Reward_ItemID6",
		"_Reward_StackCount6",
		"_Reward_Rare6",
		"_Reward_Gpoint",
	};

	int	iKey, j;
	QUESTREWARDINFO* pQuestRewardInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("QUESTREWARDINFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pQuestRewardInfo = new QUESTREWARDINFO;

		if(pQuestRewardInfo)
		{
			pQuestRewardInfo->uiQuestRewardID = (UINT32)iKey;
			//"_Reward_EXP",
			pQuestRewardInfo->iExp = ldtField[j++].uData.lValue;
			//"_Reward_Ely",
			pQuestRewardInfo->iEly = ldtField[j++].uData.lValue;
			//"_Reward_Fame",
			pQuestRewardInfo->iFame = ldtField[j++].uData.lValue;
			//"_Reward_EffectID1",
			//"_Reward_EffectID2",
			//"_Reward_EffectID3",
			//"_Reward_EffectID4",
			iTotalCnt = 0;
			for(int i=0; i<QUESTREWARD_MAX_EFFECTID; i++)
			{
				pQuestRewardInfo->arrEffectID[iTotalCnt] = ldtField[j++].uData.lValue;
				if(0 != pQuestRewardInfo->arrEffectID[iTotalCnt])
				{
					if(!GetEffectManager()->CheckValidEffect(pQuestRewardInfo->arrEffectID[iTotalCnt]))
					{
						char szError[512] = {0,};
						sprintf(szError, "LoadQuestRewardInfoList() -- if(!arrEffectID)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiQuestRewardID = %u, EffectID = %d\n", pQuestRewardInfo->uiQuestRewardID, pQuestRewardInfo->arrEffectID[iTotalCnt]);
						SC_ERROR(szError);

						SAFE_DELETE(pQuestRewardInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}
					iTotalCnt++;
				}
			}
			pQuestRewardInfo->iTotalCnt_EffectID = iTotalCnt;
			//"_Reward_ItemID1",
			//"_Reward_StackCount1",
			//"_Reward_Rare1",
			//"_Reward_ItemID2",
			//"_Reward_StackCount2",
			//"_Reward_Rare2",
			//"_Reward_ItemID3",
			//"_Reward_StackCount3",
			//"_Reward_Rare3",
			//"_Reward_ItemID4",
			//"_Reward_StackCount4",
			//"_Reward_Rare4",
			//"_Reward_ItemID5",
			//"_Reward_StackCount5",
			//"_Reward_Rare5",
			//"_Reward_ItemID6",
			//"_Reward_StackCount6",
			//"_Reward_Rare6",
			iTotalCnt = 0;
			for(int i=0; i<QUESTREWARD_MAX_ITEM; i++)
			{
				pQuestRewardInfo->arrItem[iTotalCnt].ItemID = (ITEMID)ldtField[j++].uData.lValue;
				if(0 != pQuestRewardInfo->arrItem[iTotalCnt].ItemID)
				{
					pQuestRewardInfo->arrItem[iTotalCnt].uiCount = (UINT8)ldtField[j++].uData.lValue;
					pQuestRewardInfo->arrItem[iTotalCnt].uiRare = (UINT8)ldtField[j++].uData.lValue;

					// 아이템 유효성 / 캐쉬아이템 검사
					ITEMID uiItemID = pQuestRewardInfo->arrItem[iTotalCnt].ItemID;
					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
					if(!pItemInfo
						|| 1 > pQuestRewardInfo->arrItem[iTotalCnt].uiCount
						|| 1 > pQuestRewardInfo->arrItem[iTotalCnt].uiRare)
						// || pItemInfo->m_bCash) 2007.01.29 dhpark 퀘스트의 보상으로 캐쉬아이템이 지급되도록 정책이 변경되었습니다. 퀘스트 수락시나 완료시 삭제템에는 캐쉬템 여전히 불가.
					{
						char szError[512] = {0,};
						sprintf(szError, "LoadQuestRewardInfoList() -- if(!arrItem)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiQuestRewardID = %u, uiItemID = %u, uiCount = %d, uiRare = %d \n", pQuestRewardInfo->uiQuestRewardID, uiItemID, pQuestRewardInfo->arrItem[iTotalCnt].uiCount, pQuestRewardInfo->arrItem[iTotalCnt].uiRare);
						SC_ERROR(szError);

						SAFE_DELETE(pQuestRewardInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}

					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pQuestRewardInfo->iTotalCnt_Item = iTotalCnt;
			//"_Reward_Gpoint",
			pQuestRewardInfo->iGPoint = ldtField[j++].uData.lValue;
	
			// 리스트에 추가
			if(!GetQuestRewardInfoList()->Add(pQuestRewardInfo->uiQuestRewardID, pQuestRewardInfo))
			{
				SAFE_DELETE(pQuestRewardInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_QUESTGROUP
//
bool CLDPLoader::LoadQuestGroupList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 33;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_CutInImage",
		"_Message",
		"_Name",
		"_QuestID1",
		"_QuestID2",
		"_QuestID3",
		"_QuestID4",
		"_QuestID5",
		"_QuestID6",
		"_QuestID7",
		"_QuestID8",
		"_QuestID9",
		"_QuestID10",
		"_QuestID11",
		"_QuestID12",
		"_QuestID13",
		"_QuestID14",
		"_QuestID15",
		"_QuestID16",
		"_QuestID17",
		"_QuestID18",
		"_QuestID19",
		"_QuestID20",
		"_QuestID21",
		"_QuestID22",
		"_QuestID23",
		"_QuestID24",
		"_QuestID25",
		"_QuestID26",
		"_QuestID27",
		"_QuestID28",
		"_QuestID29",
		"_QuestID30",
	};

	int	iKey, j;
	QUESTGROUP* pQuestGroup;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("QUEST GROUP: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pQuestGroup = new QUESTGROUP;

		if(pQuestGroup)
		{
			pQuestGroup->uiQuestGroupID = (UINT32)iKey;
			//"_CutInImage"
			j++;
			//"_Message",
			j++;
			//"_Name",
			_tcsncpy(pQuestGroup->szName,ldtField[j++].uData.pValue, QUEST_MAX_GROUP_NAME);
			//"_QuestID1",
			//"_QuestID2",
			//"_QuestID3",
			//"_QuestID4",
			//"_QuestID5",
			//"_QuestID6",
			//"_QuestID7",
			//"_QuestID8",
			//"_QuestID9",
			//"_QuestID10",
			//"_QuestID11",
			//"_QuestID12",
			//"_QuestID13",
			//"_QuestID14",
			//"_QuestID15",
			//"_QuestID16",
			//"_QuestID17",
			//"_QuestID18",
			//"_QuestID19",
			//"_QuestID20",
			//"_QuestID21",
			//"_QuestID22",
			//"_QuestID23",
			//"_QuestID24",
			//"_QuestID25",
			//"_QuestID26",
			//"_QuestID27",
			//"_QuestID28",
			//"_QuestID29",
			//"_QuestID30",
			for(int i=0; i<QUEST_MAX_GROUP_QUESTID; i++)
			{
				pQuestGroup->arrQuestID[i] = (UINT32)ldtField[j++].uData.lValue;
			}

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetQuestGroupList()->Add(pQuestGroup->uiQuestGroupID, pQuestGroup))
			{
				SAFE_DELETE(pQuestGroup);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadMOBMotionInfo(TCHAR* pszDescriptor)
{

	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
			return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 31;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_ActiveType",
		"_RequireStat1",
		"_RequireStatValue1",
		"_RequireStat2",
		"_RequireStatValue2",
		"_ConsumptionStat1",
		"_ConsumptionStatValue1",
		"_ConsumptionStat2",
		"_ConsumptionStatValue2",
		"_ConditionCheckTime",
		"_Buff_Check",
		"_Speed_Delay",
		"_Speed_X",
		"_Speed_Time",
		"_Speed_Y",
		"_TargetType",
		"_TargetMaxCount",
		"_LoopCheck",
		"_Effect_Start_Delay",
		"_Effect_Delay1",
		"_Effect_Self1",
		"_Effect_Target1",
		"_Effect_Delay2",
		"_Effect_Self2",
		"_Effect_Target2",
		"_Effect_Delay3",
		"_Effect_Self3",
		"_Effect_Target3",
		"_Effect_Delay4",
		"_Effect_Self4",
		"_Effect_Target4",
	};


	int	iKey;
	CMotionInfo *pMotion;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("MOB MOTION INFO: [%s]\n",pszDescriptor);


	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pMotion = new CMotionInfo;

		if(pMotion)
		{
			pMotion->m_iMotionID = iKey;
			pMotion->m_iActiveType				= (ACTIVE_TYPE) ldtField[j].uData.lValue;//_MotionType

			int iTotal = 0; // 유효 총갯수
			for(int i=0; i < MAX_SKILL_USE_REQUIRE; ++i)
			{
				pMotion->m_UseRequireStatInfo[iTotal].Type		= 0;//
				pMotion->m_UseRequireStatInfo[iTotal].SubType	= ldtField[++j].uData.lValue;//
				pMotion->m_UseRequireStatInfo[iTotal].iValue	= ldtField[++j].uData.lValue;//
				pMotion->m_UseRequireStatInfo[iTotal].iValueSlv	= 0;
				pMotion->m_UseRequireStatInfo[iTotal].iValue2	= 0;//
				pMotion->m_UseRequireStatInfo[iTotal].iValueSlv2= 0;
				iTotal++;
			}

			pMotion->m_iTotRequireStatInfo = iTotal;

			pMotion->m_iConsumptionStatInfoCount = 0;
			for(int i=0; i< MAX_SKILL_CONSUME_STAT; ++i)
			{
				CONSUME_STAT StatInfo = {0,}; 

				StatInfo.iStat		= ldtField[++j].uData.lValue;//_ConsumptionStat1
				StatInfo.iValue		= ldtField[++j].uData.lValue;//_ConsumptionStatValue1

				if(StatInfo.iStat > 0 && StatInfo.iValue > 0)
				{
					pMotion->m_ConsumptionStatInfo[pMotion->m_iConsumptionStatInfoCount] = StatInfo;
					pMotion->m_iConsumptionStatInfoCount++;
				}
			}

			pMotion->m_iRequireCheckTime	= ldtField[++j].uData.lValue;//_ConsumptionStatValueSlv1

			pMotion->m_bBuffCheck			= (bool)ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedDelayTime	= ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedX		= ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedTime	= ldtField[++j].uData.lValue;
			pMotion->m_MoveInfo.iSpeedY		= ldtField[++j].uData.lValue;

			pMotion->m_TargetInfo.iType		= ldtField[++j].uData.lValue;//_TargetType
			pMotion->m_TargetInfo.iMaxCount	= ldtField[++j].uData.lValue;//_TargetMaxCount
			pMotion->m_bLoop				= (bool)ldtField[++j].uData.lValue;
			pMotion->m_iEffectStartDelay	= ldtField[++j].uData.lValue;

			pMotion->m_iTotalEffectInfo = 0;
			pMotion->m_iTotalSelfEffect = 0;

			for( int i = 0; i < MAX_SKILL_EFFECT_REPEAT; ++i )
			{
				CMotionInfo::MOTION_EFFECT EffectInfo = {0,};

				EffectInfo.iDelay = ldtField[++j].uData.lValue;
				EffectInfo.iSelfEffectID = ldtField[++j].uData.lValue;
				EffectInfo.iTargetEffectID = ldtField[++j].uData.lValue;

				CEffectInfo* pSelfEffectInfo = GetEffectManager()->GetEffectInfo(EffectInfo.iSelfEffectID);
				CEffectInfo* pTargetEffectInfo = GetEffectManager()->GetEffectInfo(EffectInfo.iTargetEffectID);

				if(pSelfEffectInfo || pTargetEffectInfo)
				{
					if(pSelfEffectInfo)
					{
						pMotion->m_SelfEffectList[pMotion->m_iTotalSelfEffect] = EffectInfo.iSelfEffectID;	// 링크용 데이타일뿐
						pMotion->m_iTotalSelfEffect++; 
					}

					pMotion->m_EffectInfo[pMotion->m_iTotalEffectInfo] = EffectInfo;
					pMotion->m_iTotalEffectInfo++;
				}
			}

			GetMotionMgr()->SetMOBMotionInfo(pMotion);
		}

	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_SKILL
bool CLDPLoader::LoadGiftInfo(TCHAR* pszDescriptor)
{
	int j = 0;

	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	// 
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 5;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		//"_EventGroup",
		"_Subject",
		//"_Description",
		"_ItemID",
		//"_ItemName",
		"_ItemRare",
		"_ItemCount",
		"_Ely",
	};


	int	iKey;
	CGiftInfo *pGift;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("GIFT INFO: [%s]\n",pszDescriptor);


	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pGift = new CGiftInfo;

		if(pGift)
		{
			pGift->m_iGiftID = iKey;
			_tcsncpy(pGift->m_strName,ldtField[j].uData.pValue,50);//_Subject
			pGift->m_GiftItem.iItemID = ldtField[++j].uData.lValue;
			pGift->m_GiftItem.iRare = ldtField[++j].uData.lValue;
			pGift->m_GiftItem.iStackCount = ldtField[++j].uData.lValue;
			pGift->m_iGiftEly= ldtField[++j].uData.lValue;

			if(!GetGiftInfoManager()->SetGiftInfo(pGift))
			{
				assert(false && "GetGiftInfoManager()->SetGiftInfo(pGift)");
				SAFE_DELETE(pGift);
				SAFE_RELEASE(pLDTFile);
				return false;
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}
// pszDescriptor = RES_FNAME_LDT_MOBLVFACTOR
//
bool CLDPLoader::LoadMobLvFactorList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 26;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Mob_Lv_Factor1",
		"_Mob_Lv_Factor2",
		"_Mob_Lv_Factor3",
		"_Mob_Lv_Factor4",
		"_Mob_Lv_Factor5",
		"_Mob_Lv_Factor6",
		"_Mob_Lv_Factor7",
		"_Mob_Lv_Factor8",
		"_Mob_Lv_Factor9",
		"_Mob_Lv_Factor10",
		"_Mob_Lv_Factor11",
		"_Mob_Lv_Factor12",
		"_Mob_Lv_Factor13",
		"_Mob_Lv_Factor14",
		"_Mob_Lv_Factor15",
		"_Mob_Lv_Factor16",
		"_Mob_Lv_Factor17",
		"_Mob_Lv_Factor18",
		"_Mob_Lv_Factor19",
		"_Mob_Lv_Factor20",
		"_Mob_Lv_Factor21",
		"_Mob_Lv_Factor22",
		"_Mob_Lv_Factor23",
		"_Mob_Lv_Factor24",
		"_Mob_Lv_Factor25",
		"_Mob_Lv_Factor26",
	};

	int	iKey, j;
	MOBLVFACTOR* pMobLvFactor;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("MOBLVFACTOR: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pMobLvFactor = new MOBLVFACTOR;

		if(pMobLvFactor)
		{
			pMobLvFactor->iID = iKey;
			//"_Mob_Lv_Factor1",
			//"_Mob_Lv_Factor2",
			//"_Mob_Lv_Factor3",
			//"_Mob_Lv_Factor4",
			//"_Mob_Lv_Factor5",
			//"_Mob_Lv_Factor6",
			//"_Mob_Lv_Factor7",
			//"_Mob_Lv_Factor8",
			//"_Mob_Lv_Factor9",
			//"_Mob_Lv_Factor10",
			//"_Mob_Lv_Factor11",
			//"_Mob_Lv_Factor12",
			//"_Mob_Lv_Factor13",
			//"_Mob_Lv_Factor14",
			//"_Mob_Lv_Factor15",
			//"_Mob_Lv_Factor16",
			//"_Mob_Lv_Factor17",
			//"_Mob_Lv_Factor18",
			//"_Mob_Lv_Factor19",
			//"_Mob_Lv_Factor20",
			//"_Mob_Lv_Factor21",
			//"_Mob_Lv_Factor22",
			//"_Mob_Lv_Factor23",
			//"_Mob_Lv_Factor24",
			//"_Mob_Lv_Factor25",
			//"_Mob_Lv_Factor26",
			for(int i=0; i<LOOT_MAX_MOBLVFACTOR; i++)
			{
				pMobLvFactor->arrFactor[i] = ldtField[j++].uData.lValue;
			}

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetMobLvFactorList()->Add(pMobLvFactor->iID, pMobLvFactor))
			{
				SAFE_DELETE(pMobLvFactor);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_TEAMFACTOR
//
bool CLDPLoader::LoadTeamFactorList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
		"_Team_Factor",
	};

	int	iKey, j;
	TEAMFACTOR* pTeamFactor;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("TEAMFACTOR: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pTeamFactor = new TEAMFACTOR;

		if(pTeamFactor)
		{
			pTeamFactor->iID = iKey;
			//"_Team_Factor",
			pTeamFactor->iFactor = ldtField[j++].uData.lValue;

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetTeamFactorList()->Add(pTeamFactor->iID, pTeamFactor))
			{
				SAFE_DELETE(pTeamFactor);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_TEAMLVFACTOR
//
bool CLDPLoader::LoadTeamLvFactorList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 26;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Team_Lv_Factor1",
		"_Team_Lv_Factor2",
		"_Team_Lv_Factor3",
		"_Team_Lv_Factor4",
		"_Team_Lv_Factor5",
		"_Team_Lv_Factor6",
		"_Team_Lv_Factor7",
		"_Team_Lv_Factor8",
		"_Team_Lv_Factor9",
		"_Team_Lv_Factor10",
		"_Team_Lv_Factor11",
		"_Team_Lv_Factor12",
		"_Team_Lv_Factor13",
		"_Team_Lv_Factor14",
		"_Team_Lv_Factor15",
		"_Team_Lv_Factor16",
		"_Team_Lv_Factor17",
		"_Team_Lv_Factor18",
		"_Team_Lv_Factor19",
		"_Team_Lv_Factor20",
		"_Team_Lv_Factor21",
		"_Team_Lv_Factor22",
		"_Team_Lv_Factor23",
		"_Team_Lv_Factor24",
		"_Team_Lv_Factor25",
		"_Team_Lv_Factor26",
	};

	int	iKey, j;
	TEAMLVFACTOR* pTeamLvFactor;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("TEAMLVFACTOR: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pTeamLvFactor = new TEAMLVFACTOR;

		if(pTeamLvFactor)
		{
			pTeamLvFactor->iID = iKey;
			//"_Team_Lv_Factor1",
			//"_Team_Lv_Factor2",
			//"_Team_Lv_Factor3",
			//"_Team_Lv_Factor4",
			//"_Team_Lv_Factor5",
			//"_Team_Lv_Factor6",
			//"_Team_Lv_Factor7",
			//"_Team_Lv_Factor8",
			//"_Team_Lv_Factor9",
			//"_Team_Lv_Factor10",
			//"_Team_Lv_Factor11",
			//"_Team_Lv_Factor12",
			//"_Team_Lv_Factor13",
			//"_Team_Lv_Factor14",
			//"_Team_Lv_Factor15",
			//"_Team_Lv_Factor16",
			//"_Team_Lv_Factor17",
			//"_Team_Lv_Factor18",
			//"_Team_Lv_Factor19",
			//"_Team_Lv_Factor20",
			//"_Team_Lv_Factor21",
			//"_Team_Lv_Factor22",
			//"_Team_Lv_Factor23",
			//"_Team_Lv_Factor24",
			//"_Team_Lv_Factor25",
			//"_Team_Lv_Factor26",
			for(int i=0; i<LOOT_MAX_TEAMLVFACTOR; i++)
			{
				pTeamLvFactor->arrFactor[i] = ldtField[j++].uData.lValue;
			}

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetTeamLvFactorList()->Add(pTeamLvFactor->iID, pTeamLvFactor))
			{
				SAFE_DELETE(pTeamLvFactor);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadLOGINEVENT(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
	//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 43;


	LDT_Field ldtField[fieldCount];


	const char * FieldList[]=
	{
		"_Class",
		"_Gender",
		"_Lv",
		"_Effect1",
		"_Probability1",
		"_Effect2",
		"_Probability2",
		"_Effect3",
		"_Probability3",
		"_Effect4",
		"_Probability4",
		"_Effect5",
		"_Probability5",
		"_Effect6",
		"_Probability6",
		"_Effect7",
		"_Probability7",
		"_Effect8",
		"_Probability8",
		"_Effect9",
		"_Probability9",
		"_Effect10",
		"_Probability10",
		"_Effect11",
		"_Probability11",
		"_Effect12",
		"_Probability12",
		"_Effect13",
		"_Probability13",
		"_Effect14",
		"_Probability14",
		"_Effect15",
		"_Probability15",
		"_Effect16",
		"_Probability16",
		"_Effect17",
		"_Probability17",
		"_Effect18",
		"_Probability18",
		"_Effect19",
		"_Probability19",
		"_Effect20",
		"_Probability20",
	};

	int	iKey;
	//CLoginEventInfo *pInfo  = NULL;
	//
	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );
		int j=0;

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iClassType = ldtField[j++].uData.lValue;//"_Class",;
		int iGender = ldtField[j++].uData.lValue;//"_Gender",

		CLoginEventInfo::LOGIN_EFFECT LoginEffect ;
		ZeroMemory(&LoginEffect,sizeof(CLoginEventInfo::LOGIN_EFFECT));

		LoginEffect.m_iLv = ldtField[j++].uData.lValue;//"_Lv",
				
		int iTotalEffectCount = 0;
		for(int i=0; i<MAX_LOGIN_EFFECT; i++)//"_Effect1"~"_Effect20",
		{
			int iEffectID = ldtField[j++].uData.lValue;;
			int iProb	= ldtField[j++].uData.lValue;
			if(GetEffectManager()->CheckValidEffect(iEffectID) && 
				iProb)
			{
				LoginEffect.m_iEffectID[iTotalEffectCount] = iEffectID;
				LoginEffect.m_iEffectProb[iTotalEffectCount] = iProb;

				++iTotalEffectCount;
			}
		}
		LoginEffect.m_iTotalEffectCount = iTotalEffectCount;
		if(!GetFestivalMgr()->SetData(iClassType, iGender, LoginEffect))
		{
			/** Logging */	

			SAFE_RELEASE(pLDTFile);
			return false;
		}


	}

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

//bool CLDPLoader::LoadCashShop(TCHAR* pszDescriptor)
//{
//	assert(m_pLDTManager && pszDescriptor);
//	if(!m_pLDTManager || !pszDescriptor) return false;
//
//	SPLDTFile* pLDTFile;
//	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
//	if(pLDTFile == NULL) 
//	{
//#ifdef _DEBUG
//		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
//#endif		
//		return false;
//	}
//	//
//	int recordCount = pLDTFile->GetItemCount();
//	const int fieldCount = 38;
//	LDT_Field ldtField[fieldCount];
//	const char * FieldList[]=
//	{
//		"_Name",
//		"_CategoryView",
//		"_CashPrice",
//		"_SalePrice",
//		"_MaxOz",
//		"_MaxMile",
//		"_ItemID1",
//		"_ItemRare1",
//		"_ItemCount1",
//		"_PriceRate1",
//		"_ItemID2",
//		"_ItemRare2",
//		"_ItemCount2",
//		"_PriceRate2",
//		"_ItemID3",
//		"_ItemRare3",
//		"_ItemCount3",
//		"_PriceRate3",
//		"_ItemID4",
//		"_ItemRare4",
//		"_ItemCount4",
//		"_PriceRate4",
//		"_ItemID5",
//		"_ItemRare5",
//		"_ItemCount5",
//		"_PriceRate5",
//		"_ItemID6",
//		"_ItemRare6",
//		"_ItemCount6",
//		"_PriceRate6",
//		"_ItemID7",
//		"_ItemRare7",
//		"_ItemCount7",
//		"_PriceRate7",
//		"_ItemID8",
//		"_ItemRare8",
//		"_ItemCount8",
//		"_PriceRate8",
//	};
//
//	int	iKey;
//	CCashShopInfo tCashShopInfo;
//
//	for( int record = 0; record < recordCount; record++ )
//	{
//		iKey = pLDTFile->GetPrimaryKey( record );
//		int j=0;
//
//		for( int field = 0; field < fieldCount ; ++ field)
//		{
//			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
//		}
//	
//		tCashShopInfo.Reset();
//		tCashShopInfo.m_iPackageID = iKey;
//		_tcsncpy(tCashShopInfo.m_szName,ldtField[j].uData.pValue,MAX_ITEM_NAME);	//_Name
//		tCashShopInfo.m_bEnable			= ldtField[++j].uData.lValue;				//_CashPrice
//		tCashShopInfo.m_iCashPrice		= ldtField[++j].uData.lValue;				//_CashPrice
//		tCashShopInfo.m_iSalePrice		= ldtField[++j].uData.lValue;				//_SaleRate"
//		tCashShopInfo.m_iMaxOz			= ldtField[++j].uData.lValue;				//_OzRate",
//		tCashShopInfo.m_iMaxMileage		= ldtField[++j].uData.lValue;				//_MileRate"
//
//		for(int i=0; i < MAX_CASHSHOP_TRADE_ITEM; ++i)
//		{
//			CASH_ITEM tCashItem = {0,};
//			tCashItem.Item.iItemID		= ldtField[++j].uData.lValue;
//			tCashItem.Item.iRare		= ldtField[++j].uData.lValue;
//			tCashItem.Item.iStackCount	= ldtField[++j].uData.lValue;
//			tCashItem.iPriceRate		= ldtField[++j].uData.lValue;
//
//			if(tCashItem.Item.iItemID > 0 && !tCashShopInfo.SetItems(tCashItem))
//			{
//				assert(false && "GetCashShopInfoManager()->SetData(pCashShopInfo)");
//				SAFE_RELEASE(pLDTFile);
//				return false;
//
//			}
//		}
//
//		if(!GetCashShopInfoManager()->SetData(tCashShopInfo))
//		{
//			assert(false && "GetCashShopInfoManager()->SetData(pCashShopInfo)");
//			SAFE_RELEASE(pLDTFile);
//			return false;
//		}
//
//	}
//
//	//DebugPrint("=======================================================================================\n");
//
//	SAFE_RELEASE(pLDTFile);
//
//	return true;
//}


bool CLDPLoader::LoadBeautyShop(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
	const char * FieldList[fieldCount] =
	{
		"_ServiceType",
		"_Name",
		"_ItemID",
		"_RequireItem1",
		"_RequireItem2",
		"_PosID",
	};

	int		iKey		= 0;
	int		i			= 0;
	int		iItemID		= 0;

	CBeautyShopInfo *pBeautyShopInfo = NULL;
	for( int record = 0; record < recordCount; record++ )
	{
		iKey = pLDTFile->GetPrimaryKey( record );
		int j=0;

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pBeautyShopInfo = new CBeautyShopInfo;

		if(pBeautyShopInfo && (iKey > 0))
		{
			pBeautyShopInfo->m_iBeautyShopID = iKey;
			pBeautyShopInfo->m_iServiceType = ldtField[j].uData.lValue;
			_tcsncpy(pBeautyShopInfo->m_szName,ldtField[++j].uData.pValue,LEN_BEAUTY_SHOP_NAME);	//_Name
			pBeautyShopInfo->m_iResultValue		= ldtField[++j].uData.lValue;				

			for( i = 0; i<MAX_BEAUTY_SHOP_ITEM ; ++i)
			{
				int iItemID = ldtField[++j].uData.lValue;				
				if(GetItemInfoManager()->GetInfo(iItemID))
				{
					pBeautyShopInfo->m_iUseItemID[pBeautyShopInfo->m_iUseItemCount] = iItemID;
					pBeautyShopInfo->m_iUseItemCount ++;
				}
			}

			pBeautyShopInfo->m_iFigureSlotIndex		= ldtField[++j].uData.lValue;				
	
			if(!GetBeautyShopInfoManager()->SetData(pBeautyShopInfo))
			{
				assert(false && "GetBeautyShopInfoManager()->SetData(pBeautyShopInfo)");
				SAFE_DELETE(pBeautyShopInfo);
				SAFE_RELEASE(pLDTFile);
				return false;
			}
		}
	}

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_TITLEINFO
//
bool CLDPLoader::LoadTitleInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 13;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Name",
		"_StatusType1",
		"_StatusValue1",
		"_StatusType2",
		"_StatusValue2",
		"_StatusType3",
		"_StatusValue3",
		"_StatusType4",
		"_StatusValue4",
		"_EffectID1",
		"_EffectID2",
		"_EffectID3",
		"_EffectID4",
	};

	int	iKey, j;
	TITLEINFO* pTitleInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("TITLE INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pTitleInfo = new TITLEINFO;

		if(pTitleInfo)
		{
			pTitleInfo->uiTitleID = (UINT32)iKey;
			//"_Name",
			_tcsncpy(pTitleInfo->szName,ldtField[j++].uData.pValue, TITLE_MAX_NAME);
			//"_StatusType1",
			//"_StatusValue1",
			//"_StatusType2",
			//"_StatusValue2",
			//"_StatusType3",
			//"_StatusValue3",
			//"_StatusType4",
			//"_StatusValue4",
			iTotalCnt = 0;
			for(int i=0; i<TITLE_MAX_STATUS; i++)
			{		
				int Type = STAT_CMD;
				int SubType	= ldtField[j].uData.lValue;j++;

				if(Type && SubType)
				{
					pTitleInfo->arrStatus[i].CommandID	= MakeApplyCmdID(Type, SubType);
					iTotalCnt++;
				}
				pTitleInfo->arrStatus[i].Param.iValue[0]	= ldtField[j].uData.lValue;j++;
				pTitleInfo->arrStatus[i].Param.iValue[1]	= 0;
			}
			pTitleInfo->iTotalCnt_Status = iTotalCnt;
			//"_EffectID1",
			//"_EffectID2",
			//"_EffectID3",
			//"_EffectID4",
			iTotalCnt = 0;
			for(int i=0; i<TITLE_MAX_EFFECTID; i++)
			{
				pTitleInfo->arrEffectID[iTotalCnt] = ldtField[j++].uData.lValue;
				if(0 != pTitleInfo->arrEffectID[iTotalCnt])
				{
					if(!GetEffectManager()->CheckValidEffect(pTitleInfo->arrEffectID[iTotalCnt]))
					{
						assert(false && "LoadTitleInfoList() -- if(!arrEffectID)");
						char szError[512] = {0,};
						sprintf(szError, "LoadTitleInfoList() -- if(!arrEffectID)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiTitleID = %u, EffectID = %d\n", pTitleInfo->uiTitleID, pTitleInfo->arrEffectID[iTotalCnt]);
						SC_ERROR(szError);

						SAFE_DELETE(pTitleInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}
					iTotalCnt++;
				}
			}
			pTitleInfo->iTotalCnt_EffectID = iTotalCnt;
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetTitleInfoList()->Add(pTitleInfo->uiTitleID, pTitleInfo))
			{
				SAFE_DELETE(pTitleInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_QUEST_DROP_ITEM
//
bool CLDPLoader::LoadQuestDropItemInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 16;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_ItemID1",
		"_ItemProbability1",
		"_ItemID2",
		"_ItemProbability2",
		"_ItemID3",
		"_ItemProbability3",
		"_ItemID4",
		"_ItemProbability4",
		"_ItemID5",
		"_ItemProbability5",
		"_ItemID6",
		"_ItemProbability6",
		"_ItemID7",
		"_ItemProbability7",
		"_ItemID8",
		"_ItemProbability8",
	};

	int	iKey, j;
	QUESTDROPITEMINFO* pQuestDropItemInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("QUEST_DROP_ITEM INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pQuestDropItemInfo = new QUESTDROPITEMINFO;

		if(pQuestDropItemInfo)
		{
			pQuestDropItemInfo->uiMonsterID = (UINT32)iKey;
			//"_ItemID1",
			//"_ItemProbability1",
			//"_ItemID2",
			//"_ItemProbability2",
			//"_ItemID3",
			//"_ItemProbability3",
			//"_ItemID4",
			//"_ItemProbability4",
			//"_ItemID5",
			//"_ItemProbability5",
			//"_ItemID6",
			//"_ItemProbability6",
			//"_ItemID7",
			//"_ItemProbability7",
			//"_ItemID8",
			//"_ItemProbability8",
			iTotalCnt = 0;
			for(int i=0; i<QUEST_MAX_DROP_ITEM; i++)
			{
				pQuestDropItemInfo->arrDrop_Item[iTotalCnt].uiItemID = (ITEMID)ldtField[j++].uData.lValue;
				if(0 != pQuestDropItemInfo->arrDrop_Item[iTotalCnt].uiItemID)
				{
					pQuestDropItemInfo->arrDrop_Item[iTotalCnt].uiProbability = (UINT32)ldtField[j++].uData.lValue;

					// 아이템 유효성 / 캐쉬아이템 / 확률유효성(최대값 1000000) 검사
					ITEMID uiItemID = pQuestDropItemInfo->arrDrop_Item[iTotalCnt].uiItemID;
					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
					if(!pItemInfo
						|| QUEST_DROP_ITEM_MAX_PROBABILITY < pQuestDropItemInfo->arrDrop_Item[iTotalCnt].uiProbability
						|| pItemInfo->m_bCash)
					{
						char szError[512] = {0,};
						sprintf(szError, "LoadQuestDropItemInfoList() -- if(!arrDrop_Item)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiMonsterID = %u, uiItemID = %u, uiProbability = %u \n", pQuestDropItemInfo->uiMonsterID, uiItemID, pQuestDropItemInfo->arrDrop_Item[iTotalCnt].uiProbability);
						SC_ERROR(szError);

						SAFE_DELETE(pQuestDropItemInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}

					iTotalCnt++;
				}
				else
				{
					j++;
				}
			}
			pQuestDropItemInfo->iTotalCnt_Drop_Item = iTotalCnt;
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetQuestDropItemInfoList()->Add(pQuestDropItemInfo->uiMonsterID, pQuestDropItemInfo))
			{
				SAFE_DELETE(pQuestDropItemInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_USER_SHOP
//
bool CLDPLoader::LoadFreeMarketInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 23;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Type",
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_Value2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_Value2",
		"_Require3_Type",
		"_Require3_ID",
		"_Require3_Value1",
		"_Require3_Value2",
		"_Require4_Type",
		"_Require4_ID",
		"_Require4_Value1",
		"_Require4_Value2",
		"_Require_Left",
		"_Require_Top",
		"_Require_Right",
		"_Require_Bottom",
		"_Slot_Count",
		"_Motion",
	};

	int	iKey, j;
	FMINFO* pFreeMarketInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("FREEMARKET INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pFreeMarketInfo = new FMINFO;

		if(pFreeMarketInfo)
		{
			//"_Type",
			pFreeMarketInfo->byFMType = (UINT8)ldtField[j++].uData.lValue;
			//"_Require1_Type",
			//"_Require1_ID",
			//"_Require1_Value1",
			//"_Require1_Value2",
			//"_Require2_Type",
			//"_Require2_ID",
			//"_Require2_Value1",
			//"_Require2_Value2",
			//"_Require3_Type",
			//"_Require3_ID",
			//"_Require3_Value1",
			//"_Require3_Value2",
			//"_Require4_Type",
			//"_Require4_ID",
			//"_Require4_Value1",
			//"_Require4_Value2",
			iTotalCnt = 0;
			for(int i=0; i<FM_MAX_REQUIRE; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pFreeMarketInfo->arrRequire[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pFreeMarketInfo->arrRequire[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pFreeMarketInfo->arrRequire[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pFreeMarketInfo->iTotalCnt_Require = iTotalCnt;
			//"_Require_Left",
			pFreeMarketInfo->iArea_Left = ldtField[j++].uData.lValue;
			//"_Require_Top",
			pFreeMarketInfo->iArea_Top = ldtField[j++].uData.lValue;
			//"_Require_Right",
			pFreeMarketInfo->iArea_Right = ldtField[j++].uData.lValue;
			//"_Require_Bottom",
			pFreeMarketInfo->iArea_Bottom = ldtField[j++].uData.lValue;
			//"_Slot_Count",
			pFreeMarketInfo->byPageCnt = (UINT8)ldtField[j++].uData.lValue;
			//"_Motion",
			pFreeMarketInfo->byMotion = (UINT8)ldtField[j++].uData.lValue;
	
			// 리스트에 추가
			if(!GetFreeMarketInfoList()->Add(pFreeMarketInfo->byFMType, pFreeMarketInfo))
			{
				SAFE_DELETE(pFreeMarketInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_WAY_POINT
//
bool CLDPLoader::LoadWayPointInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 24;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Name",
		"_Type",
		"_Rank1_Require1_Type",
		"_Rank1_Require1_ID",
		"_Rank1_Require1_Value1",
		"_Rank1_Require1_Value2",
		"_Rank1_Require2_Type",
		"_Rank1_Require2_ID",
		"_Rank1_Require2_Value1",
		"_Rank1_Require2_Value2",
		"_Rank1_Consumption_Item",
		"_Rank1_Consumption_ItemCount",
		"_Rank2_Require1_Type",
		"_Rank2_Require1_ID",
		"_Rank2_Require1_Value1",
		"_Rank2_Require1_Value2",
		"_Rank2_Require2_Type",
		"_Rank2_Require2_ID",
		"_Rank2_Require2_Value1",
		"_Rank2_Require2_Value2",
		"_Rank2_Consumption_Item",
		"_Rank2_Consumption_ItemCount",
		"_EffectID1",
		"_EffectID2",
	};

	int	iKey, j;
	WAYPOINTINFO* pWayPointInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("WAYPOINT INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pWayPointInfo = new WAYPOINTINFO;

		if(pWayPointInfo)
		{
			pWayPointInfo->iWayPointID = iKey;
			//"_Name",
			_tcsncpy(pWayPointInfo->szName,ldtField[j++].uData.pValue, WAYPOINT_MAX_NAME);
			//"_Type",
			pWayPointInfo->iType = ldtField[j++].uData.lValue;
			//"_Rank1_Require1_Type",
			//"_Rank1_Require1_ID",
			//"_Rank1_Require1_Value1",
			//"_Rank1_Require1_Value2",
			//"_Rank1_Require2_Type",
			//"_Rank1_Require2_ID",
			//"_Rank1_Require2_Value1",
			//"_Rank1_Require2_Value2",
			//"_Rank1_Consumption_Item",
			//"_Rank1_Consumption_ItemCount",
			//"_Rank2_Require1_Type",
			//"_Rank2_Require1_ID",
			//"_Rank2_Require1_Value1",
			//"_Rank2_Require1_Value2",
			//"_Rank2_Require2_Type",
			//"_Rank2_Require2_ID",
			//"_Rank2_Require2_Value1",
			//"_Rank2_Require2_Value2",
			//"_Rank2_Consumption_Item",
			//"_Rank2_Consumption_ItemCount",
			for(int i=0; i<WAYPOINT_MAX_RANK; i++)
			{
				iTotalCnt = 0;
				for(int k=0; k<WAYPOINT_MAX_RANK_REQUIRE; k++)
				{
					int iType = ldtField[j++].uData.lValue;
					int iID = ldtField[j++].uData.lValue;
					// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
					pWayPointInfo->arrRank[i].arrRequire[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
					// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
					if(0 != iType && 0 != iID)
					{
						pWayPointInfo->arrRank[i].arrRequire[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
						pWayPointInfo->arrRank[i].arrRequire[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
						iTotalCnt++;
					}
					else
					{
						j++;
						j++;
					}
				}
				pWayPointInfo->arrRank[i].iTotalCnt_Require = iTotalCnt;

				iTotalCnt = 0;
				for(int k=0; k<WAYPOINT_MAX_CONSUMPTION_ITEM; k++)
				{
					pWayPointInfo->arrRank[i].arrConsumption_Item[iTotalCnt].ItemID = (ITEMID)ldtField[j++].uData.lValue;
					if(0 != pWayPointInfo->arrRank[i].arrConsumption_Item[iTotalCnt].ItemID)
					{
						pWayPointInfo->arrRank[i].arrConsumption_Item[iTotalCnt].uiCount = (UINT8)ldtField[j++].uData.lValue;

						// 아이템 유효성 / 캐쉬아이템 검사
						// 2007.04.30 dhpark 캐쉬아이템도 소모 가능하게 변경. 유명상팀장 요청(중국, 일본때문)
						ITEMID uiItemID = pWayPointInfo->arrRank[i].arrConsumption_Item[iTotalCnt].ItemID;
						CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
						if(!pItemInfo
							|| 1 > pWayPointInfo->arrRank[i].arrConsumption_Item[iTotalCnt].uiCount)
						{
							assert(false && "LoadWayPointInfoList() -- if(!arrConsumption_Item)");
							char szError[512] = {0,};
							sprintf(szError, "LoadWayPointInfoList() -- if(!arrConsumption_Item)\n");
							SC_ERROR(szError);
							sprintf(szError, "    iWayPointID = %d, uiItemID = %u, uiCount = %d \n", pWayPointInfo->iWayPointID, uiItemID, pWayPointInfo->arrRank[i].arrConsumption_Item[iTotalCnt].uiCount);
							SC_ERROR(szError);

							SAFE_DELETE(pWayPointInfo);
							SAFE_RELEASE(pLDTFile);
							return false;
						}

						iTotalCnt++;
					}
					else
					{
						j++;
					}
				}
				pWayPointInfo->arrRank[i].iTotalCnt_Consumption_Item = iTotalCnt;
			}
			//"_EffectID1",
			//"_EffectID2",
			iTotalCnt = 0;
			for(int i=0; i<WAYPOINT_MAX_FIND_EFFECTID; i++)
			{
				pWayPointInfo->arrFind_EffectID[iTotalCnt] = ldtField[j++].uData.lValue;
				if(0 != pWayPointInfo->arrFind_EffectID[iTotalCnt])
				{
					if(!GetEffectManager()->CheckValidEffect(pWayPointInfo->arrFind_EffectID[iTotalCnt]))
					{
						assert(false && "LoadWayPointInfoList() -- if(!arrAcquisition_EffectID)");
						char szError[512] = {0,};
						sprintf(szError, "LoadWayPointInfoList() -- if(!arrAcquisition_EffectID)\n");
						SC_ERROR(szError);
						sprintf(szError, "    iWayPointID = %d, EffectID = %d\n", pWayPointInfo->iWayPointID, pWayPointInfo->arrFind_EffectID[iTotalCnt]);
						SC_ERROR(szError);

						SAFE_DELETE(pWayPointInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}
					iTotalCnt++;
				}
			}
			pWayPointInfo->iTotalCnt_Find_EffectID = iTotalCnt;
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetWayPointInfoList()->Add(pWayPointInfo->iWayPointID, pWayPointInfo))
			{
				SAFE_DELETE(pWayPointInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_ITEMADDTIMEINFO
//
bool CLDPLoader::LoadItemAddTimeInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
		"_Result",
		"_Material",
		"_Material_Count",
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_Value2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_Value2",
		"_Require3_Type",
		"_Require3_ID",
		"_Require3_Value1",
		"_Require3_Value2",
		"_Require4_Type",
		"_Require4_ID",
		"_Require4_Value1",
		"_Require4_Value2",
	};

	int	iKey, j;
	ITEMADDTIMEINFO* pItemAddTimeInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("ITEMADDTIME INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pItemAddTimeInfo = new ITEMADDTIMEINFO;

		if(pItemAddTimeInfo)
		{
			pItemAddTimeInfo->iItemAddTimeID = iKey;
			//"_Result"
			int iResult = ldtField[j++].uData.lValue;
			pItemAddTimeInfo->iAddTime = iResult * 60 * 60; // 시간단위를 초단위로 저장함
			//"_Material"
			pItemAddTimeInfo->iMeterialItemID = ldtField[j++].uData.lValue;
			//"_Material_Count"
			pItemAddTimeInfo->iMeterialItemCount = ldtField[j++].uData.lValue;
			//"_Require1_Type",
			//"_Require1_ID",
			//"_Require1_Value1",
			//"_Require1_Value2",
			//"_Require2_Type",
			//"_Require2_ID",
			//"_Require2_Value1",
			//"_Require2_Value2",
			//"_Require3_Type",
			//"_Require3_ID",
			//"_Require3_Value1",
			//"_Require3_Value2",
			//"_Require4_Type",
			//"_Require4_ID",
			//"_Require4_Value1",
			//"_Require4_Value2",
			iTotalCnt = 0;
			for(int i=0; i<ITEMADDTIME_MAX_REQUIRE; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pItemAddTimeInfo->arrRequire[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pItemAddTimeInfo->arrRequire[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pItemAddTimeInfo->arrRequire[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pItemAddTimeInfo->iTotalCnt_Require = iTotalCnt;
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetItemAddTimeInfoList()->Add(pItemAddTimeInfo->iItemAddTimeID, pItemAddTimeInfo))
			{
				SAFE_DELETE(pItemAddTimeInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_GUILDINFO
//
bool CLDPLoader::LoadGuildInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 36;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Guild_Personality",
		"_Guild_Rank",
		"_Creat_Require1_Type",
		"_Creat_Require1_ID",
		"_Creat_Require1_Value1",
		"_Creat_Require1_Value2",
		"_Creat_Require2_Type",
		"_Creat_Require2_ID",
		"_Creat_Require2_Value1",
		"_Creat_Require2_Value2",
		"_Creat_Require3_Type",
		"_Creat_Require3_ID",
		"_Creat_Require3_Value1",
		"_Creat_Require3_Value2",
		"_Creat_Require4_Type",
		"_Creat_Require4_ID",
		"_Creat_Require4_Value1",
		"_Creat_Require4_Value2",
		"_Creat_Require5_Type",
		"_Creat_Require5_ID",
		"_Creat_Require5_Value1",
		"_Creat_Require5_Value2",
		"_Creat_Money",
		"_Creat_ItemID1",
		"_Creat_ItemCount1",
		"_Guild_Max_Num",
		"_Ind_Id_Num",
		"_StatusType1",
		"_StatusValue1",
		"_StatusType2",
		"_StatusValue2",
		"_StatusType3",
		"_StatusValue3",
		"_StatusType4",
		"_StatusValue4",
		"_Gp_Level_Limit",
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
			//"_Creat_Require1_Type",
			//"_Creat_Require1_ID",
			//"_Creat_Require1_Value1",
			//"_Creat_Require1_Value2",
			//"_Creat_Require2_Type",
			//"_Creat_Require2_ID",
			//"_Creat_Require2_Value1",
			//"_Creat_Require2_Value2",
			//"_Creat_Require3_Type",
			//"_Creat_Require3_ID",
			//"_Creat_Require3_Value1",
			//"_Creat_Require3_Value2",
			//"_Creat_Require4_Type",
			//"_Creat_Require4_ID",
			//"_Creat_Require4_Value1",
			//"_Creat_Require4_Value2",
			//"_Creat_Require5_Type",
			//"_Creat_Require5_ID",
			//"_Creat_Require5_Value1",
			//"_Creat_Require5_Value2",
			iTotalCnt = 0;
			for(int i=0; i<GUILD_MAX_REQUIRE_CREATE; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pGuildInfo->arrRequire_Create[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pGuildInfo->arrRequire_Create[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pGuildInfo->arrRequire_Create[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pGuildInfo->iTotalCnt_Require_Create = iTotalCnt;
			//"_Creat_Money",
			pGuildInfo->iCreateEly = ldtField[j++].uData.lValue;
			//"_Creat_ItemID1",
			//"_Creat_ItemCount1",
			iTotalCnt = 0;
			for(int i=0; i<GUILD_MAX_CONSUMPTION_ITEM_CREATE; i++)
			{
				pGuildInfo->arrConsumption_Item_Create[iTotalCnt].ItemID = (ITEMID)ldtField[j++].uData.lValue;
				if(0 != pGuildInfo->arrConsumption_Item_Create[iTotalCnt].ItemID)
				{
					pGuildInfo->arrConsumption_Item_Create[iTotalCnt].uiCount = (UINT8)ldtField[j++].uData.lValue;

					// 아이템 유효성 / 캐쉬아이템 검사
					ITEMID uiItemID = pGuildInfo->arrConsumption_Item_Create[iTotalCnt].ItemID;
					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
					if(!pItemInfo
						|| 1 > pGuildInfo->arrConsumption_Item_Create[iTotalCnt].uiCount)
					{
						assert(false && "LoadGuildInfoList() -- if(!arrConsumption_Item_Create)");
						char szError[512] = {0,};
						sprintf(szError, "LoadGuildInfoList() -- if(!arrConsumption_Item_Create)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiGuildID = %u, uiItemID = %u, uiCount = %d \n", pGuildInfo->uiGuildID, uiItemID, pGuildInfo->arrConsumption_Item_Create[iTotalCnt].uiCount);
						SC_ERROR(szError);

						SAFE_DELETE(pGuildInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}

					iTotalCnt++;
				}
				else
				{
					j++;
				}
			}
			pGuildInfo->iTotalCnt_Consumption_Item_Create = iTotalCnt;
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

				SAFE_DELETE(pGuildInfo);
				SAFE_RELEASE(pLDTFile);
				return false;
			}
			//"_Ind_Id_Num",
			pGuildInfo->uiIndunLDTID = ldtField[j++].uData.lValue;
			//"_StatusType1",
			//"_StatusValue1",
			//"_StatusType2",
			//"_StatusValue2",
			//"_StatusType3",
			//"_StatusValue3",
			//"_StatusType4",
			//"_StatusValue4",
			iTotalCnt = 0;
			for(int i=0; i<GUILD_MAX_STATUS; i++)
			{		
				int Type = STAT_CMD;
				int SubType	= ldtField[j].uData.lValue;j++;

				if(Type && SubType)
				{
					pGuildInfo->arrStatus[i].CommandID	= MakeApplyCmdID(Type, SubType);
					iTotalCnt++;
				}
				pGuildInfo->arrStatus[i].Param.iValue[0]	= ldtField[j].uData.lValue;j++;
				pGuildInfo->arrStatus[i].Param.iValue[1]	= 0;
			}
			pGuildInfo->iTotalCnt_Status = iTotalCnt;
			//"_Gp_Level_Limit",
			pGuildInfo->iGPoint = ldtField[j++].uData.lValue;

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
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

// pszDescriptor = RES_FNAME_LDT_INDUNINFO
//
bool CLDPLoader::LoadIndunInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
#ifdef __ADD_INDUN_DESTROY_TIME
	const int fieldCount = 30;
#else
	const int fieldCount = 29;
#endif

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Ind_Map_Type",
		"_Ind_Mapin_Stage",
		"_Ind_Mapin_Group",
		"_Ind_Mapin_X",
		"_Ind_Mapin_Y",
		"_Ind_Mapout_Stage",
		"_Ind_Mapout_Group",
		"_Ind_Mapout_X",
		"_Ind_Mapout_Y",
		"_Ind_Require1_Type",
		"_Ind_Require1_ID",
		"_Ind_Require1_Value1",
		"_Ind_Require1_Value2",
		"_Ind_Require2_Type",
		"_Ind_Require2_ID",
		"_Ind_Require2_Value1",
		"_Ind_Require2_Value2",
		"_Ind_Require3_Type",
		"_Ind_Require3_ID",
		"_Ind_Require3_Value1",
		"_Ind_Require3_Value2",
		"_Ind_Require4_Type",
		"_Ind_Require4_ID",
		"_Ind_Require4_Value1",
		"_Ind_Require4_Value2",
		"_Ind_Require5_Type",
		"_Ind_Require5_ID",
		"_Ind_Require5_Value1",
		"_Ind_Require5_Value2",
#ifdef __ADD_INDUN_DESTROY_TIME
		"_Ind_Destroy_Time",
#endif
	};

	int	iKey, j;
	INDUNINFO* pIndunInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("INDUN INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pIndunInfo = new INDUNINFO;

		if(pIndunInfo)
		{
			pIndunInfo->uiIndunID = (UINT32)iKey;
			//"_Ind_Map_Type",
			pIndunInfo->byType = ldtField[j++].uData.lValue;
			//"_Ind_Mapin_Stage",
			//"_Ind_Mapin_Group",
			//"_Ind_Mapin_X",
			//"_Ind_Mapin_Y",
			pIndunInfo->stInPos.iStageID = ldtField[j++].uData.lValue;
			pIndunInfo->stInPos.iMapGroupID = ldtField[j++].uData.lValue;
			pIndunInfo->stInPos.fPosX = (float)ldtField[j++].uData.lValue;
			pIndunInfo->stInPos.fPosY = (float)ldtField[j++].uData.lValue;
			//"_Ind_Mapout_Stage",
			//"_Ind_Mapout_Group",
			//"_Ind_Mapout_X",
			//"_Ind_Mapout_Y",
			pIndunInfo->stOutPos.iStageID = ldtField[j++].uData.lValue;
			pIndunInfo->stOutPos.iMapGroupID = ldtField[j++].uData.lValue;
			pIndunInfo->stOutPos.fPosX = (float)ldtField[j++].uData.lValue;
			pIndunInfo->stOutPos.fPosY = (float)ldtField[j++].uData.lValue;
			//"_Ind_Require1_Type",
			//"_Ind_Require1_ID",
			//"_Ind_Require1_Value1",
			//"_Ind_Require1_Value2",
			//"_Ind_Require2_Type",
			//"_Ind_Require2_ID",
			//"_Ind_Require2_Value1",
			//"_Ind_Require2_Value2",
			//"_Ind_Require3_Type",
			//"_Ind_Require3_ID",
			//"_Ind_Require3_Value1",
			//"_Ind_Require3_Value2",
			//"_Ind_Require4_Type",
			//"_Ind_Require4_ID",
			//"_Ind_Require4_Value1",
			//"_Ind_Require4_Value2",
			//"_Ind_Require5_Type",
			//"_Ind_Require5_ID",
			//"_Ind_Require5_Value1",
			//"_Ind_Require5_Value2",
			iTotalCnt = 0;
			for(int i=0; i<INDUN_MAX_REQUIRE_IN; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pIndunInfo->arrRequire_In[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pIndunInfo->arrRequire_In[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pIndunInfo->arrRequire_In[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pIndunInfo->iTotalCnt_Require_In = iTotalCnt;

			// 인던 스테이지 아이디는 입장 스테이지아이디와 동일합니다. 편의를 위해서 별도저장합니다. ^^
			pIndunInfo->iStageID = pIndunInfo->stInPos.iStageID;

#ifdef __ADD_INDUN_DESTROY_TIME
			pIndunInfo->iDestroyTime = ldtField[j++].uData.lValue;;
#endif
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetIndunInfoList()->Add(pIndunInfo->uiIndunID, pIndunInfo))
			{
				SAFE_DELETE(pIndunInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_GUILDAUTHORITYINFO
//
bool CLDPLoader::LoadGuildAuthorityInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
		"_Guild_Class",
		"_Guild_Authority1",
		"_Guild_Authority2",
		"_Guild_Authority3",
		"_Guild_Authority4",
		"_Guild_Authority5",
		"_Guild_Authority6",
		"_Guild_Authority7",
		"_Guild_Authority8",
		"_Guild_Authority9",
		"_Guild_Authority10",
	};

	int	iKey, j;
	GUILDAUTHORITYINFO* pGuildAuthorityInfo;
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
		pGuildAuthorityInfo = new GUILDAUTHORITYINFO;

		if(pGuildAuthorityInfo)
		{
			//"_Guild_Class",
			pGuildAuthorityInfo->byGrade = (UINT8)ldtField[j++].uData.lValue;
			//"_Guild_Authority1",
			//"_Guild_Authority2",
			//"_Guild_Authority3",
			//"_Guild_Authority4",
			//"_Guild_Authority5",
			//"_Guild_Authority6",
			//"_Guild_Authority7",
			//"_Guild_Authority8",
			//"_Guild_Authority9",
			//"_Guild_Authority10",
			for(int i=0; i<GUILD_MAX_AUTHORITY; i++)
			{
				pGuildAuthorityInfo->arrAuthority[i] = (UINT8)ldtField[j++].uData.lValue;
			}

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetGuildAuthorityInfoList()->Add(pGuildAuthorityInfo->byGrade, pGuildAuthorityInfo))
			{
				SAFE_DELETE(pGuildAuthorityInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_CROPINFO
//
bool CLDPLoader::LoadCropInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
		"_Crop_Require1_Type",
		"_Crop_Require1_ID",
		"_Crop_Require1_Value1",
		"_Crop_Require1_Value2",
		"_Crop_Require2_Type",
		"_Crop_Require2_ID",
		"_Crop_Require2_Value1",
		"_Crop_Require2_Value2",
		"_Crop_Require3_Type",
		"_Crop_Require3_ID",
		"_Crop_Require3_Value1",
		"_Crop_Require3_Value2",
		"_Crop_ItemID1",
		"_Crop_ItemCount1",
		"_Crop_Create_Event1",
		"_Crop_Create_Event2",
		"_Crop_Time",
		"_Crop_Level2_Time",
		"_Crop_Level3_Time",
		"_Crop_Hasten_Time",
		"_Crop_Harvest_Call",
	};

	int	iKey, j;
	CROPINFO* pCropInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("CROP INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pCropInfo = new CROPINFO;

		if(pCropInfo)
		{
			pCropInfo->uiCropID = (UINT32)iKey;
			//"_Crop_Require1_Type",
			//"_Crop_Require1_ID",
			//"_Crop_Require1_Value1",
			//"_Crop_Require1_Value2",
			//"_Crop_Require2_Type",
			//"_Crop_Require2_ID",
			//"_Crop_Require2_Value1",
			//"_Crop_Require2_Value2",
			//"_Crop_Require3_Type",
			//"_Crop_Require3_ID",
			//"_Crop_Require3_Value1",
			//"_Crop_Require3_Value2",
			iTotalCnt = 0;
			for(int i=0; i<CROP_MAX_REQUIRE_CREATE; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pCropInfo->arrRequire_Create[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pCropInfo->arrRequire_Create[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pCropInfo->arrRequire_Create[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pCropInfo->iTotalCnt_Require_Create = iTotalCnt;
			//"_Crop_ItemID1",
			//"_Crop_ItemCount1",
			iTotalCnt = 0;
			for(int i=0; i<CROP_MAX_CONSUMPTION_ITEM_CREATE; i++)
			{
				pCropInfo->arrConsumption_Item_Create[iTotalCnt].ItemID = (ITEMID)ldtField[j++].uData.lValue;
				if(0 != pCropInfo->arrConsumption_Item_Create[iTotalCnt].ItemID)
				{
					pCropInfo->arrConsumption_Item_Create[iTotalCnt].uiCount = (UINT8)ldtField[j++].uData.lValue;

					// 아이템 유효성 / 캐쉬아이템 통과
					ITEMID uiItemID = pCropInfo->arrConsumption_Item_Create[iTotalCnt].ItemID;
					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
					if(!pItemInfo
						|| 1 > pCropInfo->arrConsumption_Item_Create[iTotalCnt].uiCount)
					{
						assert(false && "LoadCropInfoList() -- if(!arrConsumption_Item_Create)");
						char szError[512] = {0,};
						sprintf(szError, "LoadCropInfoList() -- if(!arrConsumption_Item_Create)\n");
						SC_ERROR(szError);
						sprintf(szError, "    uiCropID = %u, uiItemID = %u, uiCount = %d \n", pCropInfo->uiCropID, uiItemID, pCropInfo->arrConsumption_Item_Create[iTotalCnt].uiCount);
						SC_ERROR(szError);

						SAFE_DELETE(pCropInfo);
						SAFE_RELEASE(pLDTFile);
						return false;
					}

					iTotalCnt++;
				}
				else
				{
					j++;
				}
			}
			pCropInfo->iTotalCnt_Consumption_Item_Create = iTotalCnt;
			//"_Crop_Create_Event1",
			//"_Crop_Create_Event2",
			iTotalCnt = 0;
			for(int i=0; i<CROP_MAX_EVENTID_CREATE; i++)
			{
				int iEventID = ldtField[j++].uData.lValue;
				if(0 != iEventID)
				{
					pCropInfo->arrEventID_Create[iTotalCnt] = iEventID;
					iTotalCnt++;
				}
			}
			pCropInfo->iTotalCnt_EventID_Create = iTotalCnt;
			//"_Crop_Time",
			pCropInfo->iRemainTime = ldtField[j++].uData.lValue;
			//"_Crop_Level2_Time",
			pCropInfo->iRemainTimeLv2 = ldtField[j++].uData.lValue;
			//"_Crop_Level3_Time",
			pCropInfo->iRemainTimeLv3 = ldtField[j++].uData.lValue;
			//"_Crop_Hasten_Time",
			pCropInfo->iHastenSumTime = ldtField[j++].uData.lValue;
			//"_Crop_Harvest_Call",
			pCropInfo->uiRecallID = ldtField[j++].uData.lValue;

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetCropInfoList()->Add(pCropInfo->uiCropID, pCropInfo))
			{
				SAFE_DELETE(pCropInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_BOOSTERINFO
//
bool CLDPLoader::LoadBoosterInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 3;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Corp_Item_Id",
		"_Corp_Type",
		"_Crop_Booster_Time",
	};

	int	iKey, j;
	BOOSTERINFO* pBoosterInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("BOOSTER INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pBoosterInfo = new BOOSTERINFO;

		if(pBoosterInfo)
		{
			pBoosterInfo->uiBoosterID = iKey;
			//"_Corp_Item_Id",
			pBoosterInfo->uiItemID = ldtField[j++].uData.lValue;
			//"_Corp_Type",
			pBoosterInfo->byType = (UINT8)ldtField[j++].uData.lValue;
			//"_Crop_Booster_Time",
			pBoosterInfo->iTime = ldtField[j++].uData.lValue;

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetBoosterInfoList()->Add(pBoosterInfo->uiBoosterID, pBoosterInfo))
			{
				SAFE_DELETE(pBoosterInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_INDUNMISSIONINFO
//
bool CLDPLoader::LoadIndunMissionInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 22;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Indun_Num",
		"_Map_Group",
		"_Indun_Ruequire1_Type",
		"_Indun_Require1_Id",
		"_Indun_Require1_Value1",
		"_Indun_Require1_Value2",
		"_Indun_Ruquire2_Type",
		"_Indun_Require2_Id",
		"_Indun_Require2_Value1",
		"_Indun_Require2_Value2",
		"_Indun_Mission1_Type",
		"_Indun_Mission1_Id",
		"_Indun_Mission1_Count",
		"_Indun_Mission2_Type",
		"_Indun_Mission2_Id",
		"_Indun_Mission2_Count",
		"_Indun_Result1_Type",
		"_Indun_Result1_Id",
		"_Indun_Result2_Type",
		"_Indun_Result2_Id",
		"_Indun_Result3_Type",
		"_Indun_Result3_Id",
	};

	int	iKey, j;
	INDUNMISSIONINFO* pIndunMissionInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("INDUNMISSION INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pIndunMissionInfo = new INDUNMISSIONINFO;

		if(pIndunMissionInfo)
		{
			pIndunMissionInfo->uiIndunMissionID = (UINT32)iKey;
			//"_Indun_Num",
			pIndunMissionInfo->uiIndunID = ldtField[j++].uData.lValue;
			//"_Map_Group",
			pIndunMissionInfo->iMapGroupID = ldtField[j++].uData.lValue;
			//"_Indun_Ruequire1_Type",
			//"_Indun_Require1_Id",
			//"_Indun_Require1_Value1",
			//"_Indun_Require1_Value2",
			//"_Indun_Ruquire2_Type",
			//"_Indun_Require2_Id",
			//"_Indun_Require2_Value1",
			//"_Indun_Require2_Value2",
			iTotalCnt = 0;
			for(int i=0; i<INDUNMISSION_MAX_REQUIRE; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pIndunMissionInfo->arrRequire[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pIndunMissionInfo->arrRequire[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pIndunMissionInfo->arrRequire[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pIndunMissionInfo->iTotalCnt_Require = iTotalCnt;
			//"_Indun_Mission1_Type",
			//"_Indun_Mission1_Id",
			//"_Indun_Mission1_Count",
			//"_Indun_Mission2_Type",
			//"_Indun_Mission2_Id",
			//"_Indun_Mission2_Count",
			iTotalCnt = 0;
			for(int i=0; i<INDUNMISSION_MAX_MISSION; i++)
			{
				pIndunMissionInfo->arrMission[iTotalCnt].byType = (UINT8)ldtField[j++].uData.lValue;
				pIndunMissionInfo->arrMission[iTotalCnt].uiID = (UINT32)ldtField[j++].uData.lValue;
				if(0 != pIndunMissionInfo->arrMission[iTotalCnt].byType && 0 != pIndunMissionInfo->arrMission[iTotalCnt].uiID)
				{
					pIndunMissionInfo->arrMission[iTotalCnt].iFinishCnt = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
				}
			}
			pIndunMissionInfo->iTotalCnt_Mission = iTotalCnt;
			//"_Indun_Result1_Type",
			//"_Indun_Result1_Id",
			//"_Indun_Result2_Type",
			//"_Indun_Result2_Id",
			//"_Indun_Result3_Type",
			//"_Indun_Result3_Id",
			iTotalCnt = 0;
			for(int i=0; i<INDUNMISSION_MAX_REWARD; i++)
			{
				pIndunMissionInfo->arrReward[iTotalCnt].byType = (UINT8)ldtField[j++].uData.lValue;
				pIndunMissionInfo->arrReward[iTotalCnt].uiID = (UINT32)ldtField[j++].uData.lValue;
				if(0 != pIndunMissionInfo->arrReward[iTotalCnt].byType && 0 != pIndunMissionInfo->arrReward[iTotalCnt].uiID)
				{
					iTotalCnt++;
				}
			}
			pIndunMissionInfo->iTotalCnt_Reward = iTotalCnt;
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetIndunMissionInfoList()->Add(pIndunMissionInfo->uiIndunMissionID, pIndunMissionInfo))
			{
				SAFE_DELETE(pIndunMissionInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_RECALLINFO
//
bool CLDPLoader::LoadRecallInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 91;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Recall_Type",
		"_Recall_Probability1",
		"_MobID1",
		"_Recall_Count1",
		"_Recall_Probability2",
		"_MobID2",
		"_Recall_Count2",
		"_Recall_Probability3",
		"_MobID3",
		"_Recall_Count3",
		"_Recall_Probability4",
		"_MobID4",
		"_Recall_Count4",
		"_Recall_Probability5",
		"_MobID5",
		"_Recall_Count5",
		"_Recall_Probability6",
		"_MobID6",
		"_Recall_Count6",
		"_Recall_Probability7",
		"_MobID7",
		"_Recall_Count7",
		"_Recall_Probability8",
		"_MobID8",
		"_Recall_Count8",
		"_Recall_Probability9",
		"_MobID9",
		"_Recall_Count9",
		"_Recall_Probability10",
		"_MobID10",
		"_Recall_Count10",
		"_Recall_Probability11",
		"_MobID11",
		"_Recall_Count11",
		"_Recall_Probability12",
		"_MobID12",
		"_Recall_Count12",
		"_Recall_Probability13",
		"_MobID13",
		"_Recall_Count13",
		"_Recall_Probability14",
		"_MobID14",
		"_Recall_Count14",
		"_Recall_Probability15",
		"_MobID15",
		"_Recall_Count15",
		"_Recall_Probability16",
		"_MobID16",
		"_Recall_Count16",
		"_Recall_Probability17",
		"_MobID17",
		"_Recall_Count17",
		"_Recall_Probability18",
		"_MobID18",
		"_Recall_Count18",
		"_Recall_Probability19",
		"_MobID19",
		"_Recall_Count19",
		"_Recall_Probability20",
		"_MobID20",
		"_Recall_Count20",
		"_Recall_Probability21",
		"_MobID21",
		"_Recall_Count21",
		"_Recall_Probability22",
		"_MobID22",
		"_Recall_Count22",
		"_Recall_Probability23",
		"_MobID23",
		"_Recall_Count23",
		"_Recall_Probability24",
		"_MobID24",
		"_Recall_Count24",
		"_Recall_Probability25",
		"_MobID25",
		"_Recall_Count25",
		"_Recall_Probability26",
		"_MobID26",
		"_Recall_Count26",
		"_Recall_Probability27",
		"_MobID27",
		"_Recall_Count27",
		"_Recall_Probability28",
		"_MobID28",
		"_Recall_Count28",
		"_Recall_Probability29",
		"_MobID29",
		"_Recall_Count29",
		"_Recall_Probability30",
		"_MobID30",
		"_Recall_Count30",
	};

	int	iKey, j;
	RECALLINFO* pRecallInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("RECALL INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pRecallInfo = new RECALLINFO;

		if(pRecallInfo)
		{
			pRecallInfo->uiRecallID = (UINT32)iKey;
			//"_Recall_Type",
			pRecallInfo->byType = (UINT8)ldtField[j++].uData.lValue;
			//"_Recall_Probability1",
			//"_MobID1",
			//"_Recall_Count1",
			//"_Recall_Probability2",
			//"_MobID2",
			//"_Recall_Count2",
			//"_Recall_Probability3",
			//"_MobID3",
			//"_Recall_Count3",
			//"_Recall_Probability4",
			//"_MobID4",
			//"_Recall_Count4",
			//"_Recall_Probability5",
			//"_MobID5",
			//"_Recall_Count5",
			//"_Recall_Probability6",
			//"_MobID6",
			//"_Recall_Count6",
			//"_Recall_Probability7",
			//"_MobID7",
			//"_Recall_Count7",
			//"_Recall_Probability8",
			//"_MobID8",
			//"_Recall_Count8",
			//"_Recall_Probability9",
			//"_MobID9",
			//"_Recall_Count9",
			//"_Recall_Probability10",
			//"_MobID10",
			//"_Recall_Count10",
			//"_Recall_Probability11",
			//"_MobID11",
			//"_Recall_Count11",
			//"_Recall_Probability12",
			//"_MobID12",
			//"_Recall_Count12",
			//"_Recall_Probability13",
			//"_MobID13",
			//"_Recall_Count13",
			//"_Recall_Probability14",
			//"_MobID14",
			//"_Recall_Count14",
			//"_Recall_Probability15",
			//"_MobID15",
			//"_Recall_Count15",
			//"_Recall_Probability16",
			//"_MobID16",
			//"_Recall_Count16",
			//"_Recall_Probability17",
			//"_MobID17",
			//"_Recall_Count17",
			//"_Recall_Probability18",
			//"_MobID18",
			//"_Recall_Count18",
			//"_Recall_Probability19",
			//"_MobID19",
			//"_Recall_Count19",
			//"_Recall_Probability20",
			//"_MobID20",
			//"_Recall_Count20",
			//"_Recall_Probability21",
			//"_MobID21",
			//"_Recall_Count21",
			//"_Recall_Probability22",
			//"_MobID22",
			//"_Recall_Count22",
			//"_Recall_Probability23",
			//"_MobID23",
			//"_Recall_Count23",
			//"_Recall_Probability24",
			//"_MobID24",
			//"_Recall_Count24",
			//"_Recall_Probability25",
			//"_MobID25",
			//"_Recall_Count25",
			//"_Recall_Probability26",
			//"_MobID26",
			//"_Recall_Count26",
			//"_Recall_Probability27",
			//"_MobID27",
			//"_Recall_Count27",
			//"_Recall_Probability28",
			//"_MobID28",
			//"_Recall_Count28",
			//"_Recall_Probability29",
			//"_MobID29",
			//"_Recall_Count29",
			//"_Recall_Probability30",
			//"_MobID30",
			//"_Recall_Count30",
			iTotalCnt = 0;
			for(int i=0; i<RECALL_MAX_MOB; i++)
			{
				INT32	iProbability	= ldtField[j++].uData.lValue;
				UINT32	uiMobID			= ldtField[j++].uData.lValue;
				INT32	iMobCnt			= ldtField[j++].uData.lValue;

				// 정상적인 데이터일때만 적용합니다.
				if(0 < iProbability && 0 != uiMobID && 0 < iMobCnt)
				{
					pRecallInfo->arrMob[iTotalCnt].iProbability = iProbability;
					pRecallInfo->arrMob[iTotalCnt].uiMobID = uiMobID;
					pRecallInfo->arrMob[iTotalCnt].iMobCnt = iMobCnt;
					iTotalCnt++;
				}
			}
			pRecallInfo->iTotalCnt_Mob = iTotalCnt;
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetRecallInfoList()->Add(pRecallInfo->uiRecallID, pRecallInfo))
			{
				SAFE_DELETE(pRecallInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_GUILDMARKINFO
//
bool CLDPLoader::LoadGuildMarkInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 17;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"Ci_Type",
		"Ci_Require1_Type",
		"Ci_Require1_Id",
		"Ci_Require1_Value1",
		"Ci_Require1_Value2",
		"Ci_Require2_Type",
		"Ci_Require2_Id",
		"Ci_Require2_Value1",
		"Ci_Require2_Value2",
		"Ci_Require3_Type",
		"Ci_Require3_Id",
		"Ci_Require3_Value1",
		"Ci_Require3_Value2",
		"Ci_Use_Ely",
		"Ci_Use_ItemId",
		"Ci_Use_ItmeCount",
		"Ci_IconIndex",
	};

	int	iKey, j;
	GUILDMARKINFO* pGuildMarkInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("GUILDMARK INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pGuildMarkInfo = new GUILDMARKINFO;

		if(pGuildMarkInfo)
		{
			pGuildMarkInfo->uiGuildMarkID = (UINT32)iKey;
			//"Ci_Type",
			pGuildMarkInfo->byType = (UINT8)ldtField[j++].uData.lValue;
			// 타입검사
			if(GMARK_TYPE_ICON > pGuildMarkInfo->byType || GMARK_TYPE_EFFECT < pGuildMarkInfo->byType)
			{
				assert(false && "LoadGuildMarkInfoList() -- if(GMARK_TYPE_ICON > pGuildMarkInfo->byType || GMARK_TYPE_EFFECT < pGuildMarkInfo->byType) ");
				char szError[512] = {0,};
				sprintf(szError, "LoadGuildMarkInfoList() -- if(GMARK_TYPE_ICON > pGuildMarkInfo->byType || GMARK_TYPE_EFFECT < pGuildMarkInfo->byType) \n");
				SC_ERROR(szError);
				sprintf(szError, "    uiGuildMarkID = %u, byType = %d \n", pGuildMarkInfo->uiGuildMarkID, pGuildMarkInfo->byType);
				SC_ERROR(szError);

				SAFE_DELETE(pGuildMarkInfo);
				SAFE_RELEASE(pLDTFile);
				return false;
			}
			//"Ci_Require1_Type",
			//"Ci_Require1_Id",
			//"Ci_Require1_Value1",
			//"Ci_Require1_Value2",
			//"Ci_Require2_Type",
			//"Ci_Require2_Id",
			//"Ci_Require2_Value1",
			//"Ci_Require2_Value2",
			//"Ci_Require3_Type",
			//"Ci_Require3_Id",
			//"Ci_Require3_Value1",
			//"Ci_Require3_Value2",
			iTotalCnt = 0;
			for(int i=0; i<GUILDMARK_MAX_REQUIRE; i++)
			{
				int iType = ldtField[j++].uData.lValue;
				int iID = ldtField[j++].uData.lValue;
				// 제한조건아이디를 코드내부에서 정의된 커맨드아이디로 변환하여 저장합니다.
				pGuildMarkInfo->arrRequire[iTotalCnt].CommandID = MakeCheckCmdID(iType, iID);
				// LDT의 값을 빈공간이 없도록 정리하고 실데이터의 수를 저장합니다.
				if(0 != iType && 0 != iID)
				{
					pGuildMarkInfo->arrRequire[iTotalCnt].Param.iValue[0] = ldtField[j++].uData.lValue;
					pGuildMarkInfo->arrRequire[iTotalCnt].Param.iValue[1] = ldtField[j++].uData.lValue;
					iTotalCnt++;
				}
				else
				{
					j++;
					j++;
				}
			}
			pGuildMarkInfo->iTotalCnt_Require = iTotalCnt;
			//"Ci_Use_Ely",
			pGuildMarkInfo->iEly = ldtField[j++].uData.lValue;
			//"Ci_Use_ItemId",
			//"Ci_Use_ItmeCount",
			ITEMID uiItemID = ldtField[j++].uData.lValue;
			UINT8 byItemCount = (UINT8)ldtField[j++].uData.lValue;
			if(0 != uiItemID)
			{
				// 아이템검사
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(uiItemID);
				if(!pItemInfo || 1 > byItemCount)
				{
					assert(false && "LoadGuildMarkInfoList() -- if(!pItemInfo || ...) ");
					char szError[512] = {0,};
					sprintf(szError, "LoadGuildMarkInfoList() -- if(!pItemInfo || ...) \n");
					SC_ERROR(szError);
					sprintf(szError, "    uiGuildMarkID = %u, uiItemID = %u, byItemCount = %d \n", pGuildMarkInfo->uiGuildMarkID, uiItemID, byItemCount);
					SC_ERROR(szError);

					SAFE_DELETE(pGuildMarkInfo);
					SAFE_RELEASE(pLDTFile);
					return false;
				}
				pGuildMarkInfo->uiConsumptionItemID = uiItemID;
				pGuildMarkInfo->byConsumptionItemCount = byItemCount;
			}
			//"Ci_IconIndex",
			pGuildMarkInfo->byIndex = (UINT8)ldtField[j++].uData.lValue;

			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetGuildMarkInfoList()->Add(pGuildMarkInfo->uiGuildMarkID, pGuildMarkInfo))
			{
				SAFE_DELETE(pGuildMarkInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_PVPINDUNINFO
//
bool CLDPLoader::LoadPVPIndunInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
#ifdef __ADD_INDUN_DESTROY_TIME
	const int fieldCount = 26;
#else
	const int fieldCount = 25;
#endif

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Ind_Map_Type",
		"_Ind_Mapin_Stage",
		"_Ind_Mapin_Group",
		"_Ind_Mapin_X1",
		"_Ind_Mapin_Y1",
		"_Ind_Mapin_X2",
		"_Ind_Mapin_Y2",
		"_Ind_Mapin_X3",
		"_Ind_Mapin_Y3",
		"_Ind_Mapin_X4",
		"_Ind_Mapin_Y4",
		"_Ind_Mapin_X5",
		"_Ind_Mapin_Y5",
		"_Ind_Mapin_X6",
		"_Ind_Mapin_Y6",
		"_Ind_Mapin_X7",
		"_Ind_Mapin_Y7",
		"_Ind_Mapin_X8",
		"_Ind_Mapin_Y8",
		"_Ind_Mapout_Stage",
		"_Ind_Mapout_Group",
		"_Ind_Mapout_X",
		"_Ind_Mapout_Y",
		"_Pvp_Result_Num",
		"_Pvp_View_Time",
#ifdef __ADD_INDUN_DESTROY_TIME
		"_Ind_Destroy_Time",
#endif
	};

	int	iKey, j;
	PVPINDUNINFO* pPVPIndunInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("PVPINDUN INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pPVPIndunInfo = new PVPINDUNINFO;

		if(pPVPIndunInfo)
		{
			pPVPIndunInfo->uiPVPIndunID = (UINT32)iKey;
			//"_Ind_Map_Type",
			pPVPIndunInfo->byType = (UINT8)ldtField[j++].uData.lValue;
			//"_Ind_Mapin_Stage",
			//"_Ind_Mapin_Group",
			//"_Ind_Mapin_X1",
			//"_Ind_Mapin_Y1",
			//"_Ind_Mapin_X2",
			//"_Ind_Mapin_Y2",
			//"_Ind_Mapin_X3",
			//"_Ind_Mapin_Y3",
			//"_Ind_Mapin_X4",
			//"_Ind_Mapin_Y4",
			//"_Ind_Mapin_X5",
			//"_Ind_Mapin_Y5",
			//"_Ind_Mapin_X6",
			//"_Ind_Mapin_Y6",
			//"_Ind_Mapin_X7",
			//"_Ind_Mapin_Y7",
			//"_Ind_Mapin_X8",
			//"_Ind_Mapin_Y8",
			int iStageID = ldtField[j++].uData.lValue;
			int iMapGroupID = ldtField[j++].uData.lValue;
			for(int i=0; i<PVP_MAX_STARTPOS; i++)
			{
				float fPosX = (float)ldtField[j++].uData.lValue;
				float fPosY = (float)ldtField[j++].uData.lValue;

				pPVPIndunInfo->arrInPos[i].iStageID = iStageID;
				pPVPIndunInfo->arrInPos[i].iMapGroupID = iMapGroupID;
				pPVPIndunInfo->arrInPos[i].fPosX = fPosX;
				pPVPIndunInfo->arrInPos[i].fPosY = fPosY;
			}
			//"_Ind_Mapout_Stage",
			//"_Ind_Mapout_Group",
			//"_Ind_Mapout_X",
			//"_Ind_Mapout_Y",
			pPVPIndunInfo->stOutPos.iStageID = ldtField[j++].uData.lValue;
			pPVPIndunInfo->stOutPos.iMapGroupID = ldtField[j++].uData.lValue;
			pPVPIndunInfo->stOutPos.fPosX = (float)ldtField[j++].uData.lValue;
			pPVPIndunInfo->stOutPos.fPosY = (float)ldtField[j++].uData.lValue;
			//"_Pvp_Result_Num",
			pPVPIndunInfo->iValueForWin = ldtField[j++].uData.lValue;
			//"_Pvp_View_Time",
			pPVPIndunInfo->iAlarmTime = ldtField[j++].uData.lValue;
			
			// 알람시간을 검사합니다. 킬수관련 규칙이 작업되면 별도처리해야합니다. 현재는 일괄적으로 검사
			if(0 >= pPVPIndunInfo->iAlarmTime || pPVPIndunInfo->iValueForWin < pPVPIndunInfo->iAlarmTime)
			{
				char szError[512] = {0,};
				sprintf(szError, "LoadPVPIndunInfoList() -- if(0 >= pPVPIndunInfo->iAlarmTime || ... ) \n");
				SC_ERROR(szError);
				sprintf(szError, "    uiPVPIndunID = %u, iValueForWin = %d, iAlarmTime = %d \n", pPVPIndunInfo->uiPVPIndunID, pPVPIndunInfo->iValueForWin, pPVPIndunInfo->iAlarmTime);
				SC_ERROR(szError);

				//delete pPVPIndunInfo;
				//SAFE_RELEASE(pLDTFile);
				//return false;
			}

			// 인던 스테이지 아이디는 입장 스테이지아이디와 동일합니다. 편의를 위해서 별도저장합니다. ^^
			pPVPIndunInfo->iStageID = iStageID;
	
#ifdef __ADD_INDUN_DESTROY_TIME
			pPVPIndunInfo->iDestroyTime = ldtField[j++].uData.lValue;;
#endif
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetPVPIndunInfoList()->Add(pPVPIndunInfo->uiPVPIndunID, pPVPIndunInfo))
			{
				SAFE_DELETE(pPVPIndunInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_PVPPOINTINFO
//
bool CLDPLoader::LoadPVPPointInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();
	const int fieldCount = 10;

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Pvp_Type",
		"_Pvp_Num",
		"_Pvp_1st",
		"_Pvp_2nd",
		"_Pvp_3rd",
		"_Pvp_4th",
		"_Pvp_5th",
		"_Pvp_6th",
		"_Pvp_7th",
		"_Pvp_8th",
	};

	int	iKey, j;
	PVPPOINTINFO* pPVPPointInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("PVPPOINT INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		int iTotalCnt = 0;
		pPVPPointInfo = new PVPPOINTINFO;

		if(pPVPPointInfo)
		{
			pPVPPointInfo->uiPVPPointID = (UINT32)iKey;
			//"_Pvp_Type",
			pPVPPointInfo->byType = (UINT8)ldtField[j++].uData.lValue;
			//"_Pvp_Num",
			pPVPPointInfo->iMemberCnt = ldtField[j++].uData.lValue;
			//"_Pvp_1st",
			//"_Pvp_2nd",
			//"_Pvp_3rd",
			//"_Pvp_4th",
			//"_Pvp_5th",
			//"_Pvp_6th",
			//"_Pvp_7th",
			//"_Pvp_8th",
			for(int i=0; i<PVP_MAX_RANK; i++)
			{
				pPVPPointInfo->arrPoint[i] = ldtField[j++].uData.lValue;
			}
	
			// 2008.05.23 dhpark 실패시 메모리해제 추가. 메모리릭 방지
			// 리스트에 추가
			if(!GetPVPPointInfoList()->Add(pPVPPointInfo->uiPVPPointID, pPVPPointInfo))
			{
				SAFE_DELETE(pPVPPointInfo);
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// pszDescriptor = RES_FNAME_LDT_BUGLE
//
bool CLDPLoader::LoadBugleInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 3;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"bugle_itemid",
		"bugletype",
		"buglePrice",
	};

	int	iKey, j;
	BUGLEINFO*	pInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("BUGLE INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pInfo = new BUGLEINFO;

		if(pInfo)
		{
			//"bugle_itemid",
			pInfo->uiItemID			= (UINT32)ldtField[j++].uData.lValue;
			//"bugletype",
			pInfo->byType			= (UINT8)ldtField[j++].uData.lValue;
			//"buglePrice",
			pInfo->uiPrice			= (UINT32)ldtField[j++].uData.lValue;
			//
			GetBugleInfoList()->Add(pInfo->uiItemID, pInfo);
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

//	侊價츰 우醵뭔찜，2008－8－26
bool CLDPLoader::LoadQuickBuyInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 3;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_RequireLevel",
		"_Arrange",
		"_CashID",
	};

	int	iKey, j;
	t_QuickBuyInfo info;	
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("Quick Buy INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		memset(&info, 0, sizeof(info));
		

		info.m_nLevel	  = (int)ldtField[j++].uData.lValue;
		info.m_nOrder	  = (int)ldtField[j++].uData.lValue;
		info.m_iPackageID = (int)ldtField[j++].uData.lValue;

		if (info.m_nLevel == 0 || info.m_iPackageID == 0 || info.m_nOrder == 0)
		{
			continue;
		}
		GetQuickBuyInfoList()->SetQuickBuyInfo(info);
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


// pszDescriptor = RES_FNAME_LDT_EFFECTITEM
//
bool CLDPLoader::LoadEffectItemInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 16;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_UpgradeID",
		"_ID",
		"_MaterialID",
		"_Chance",
		"_FirstChance",
		"_FirstProperID",
		"_FirstNum",
		"_SecondChance",
		"_SecondProperID",
		"_SecondNum",
		"_ThirdChance",
		"_ThirdProperID",
		"_ThirdNum",
		"_FourthChance",
		"_FourthProperID",
		"_FourthNum",
	};

	int	iKey, j;
	EFFECTITEMINFO*	pInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("EFFECTITEM INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pInfo = new EFFECTITEMINFO;

		if(pInfo)
		{
			//	"_UpgradeID"
			pInfo->uiUpgradeID			= (UINT32)ldtField[j++].uData.lValue;
			//	"_ID"
			pInfo->uiItemID				= (UINT32)ldtField[j++].uData.lValue;
			//	"_MaterialID",
			pInfo->uiMaterialID			= (UINT32)ldtField[j++].uData.lValue;
			//	"_Chance",
			pInfo->iChance				= (int)ldtField[j++].uData.lValue;
			//	"_FirstChance",
			pInfo->result[0].iChance	= (int)ldtField[j++].uData.lValue;
			//	"_FirstProperID",
			pInfo->result[0].iProperID	= (int)ldtField[j++].uData.lValue;
			//	"_FirstNum",
			pInfo->result[0].iNum		= (int)ldtField[j++].uData.lValue;
			//	"_SecondChance",
			pInfo->result[1].iChance	= (int)ldtField[j++].uData.lValue;
			//	"_SecondProperID",
			pInfo->result[1].iProperID	= (int)ldtField[j++].uData.lValue;
			//	"_SecondNum",
			pInfo->result[1].iNum		= (int)ldtField[j++].uData.lValue;
			//	"_ThirdChance",
			pInfo->result[2].iChance	= (int)ldtField[j++].uData.lValue;
			//	"_ThirdProperID",
			pInfo->result[2].iProperID	= (int)ldtField[j++].uData.lValue;
			//	"_ThirdNum",
			pInfo->result[2].iNum		= (int)ldtField[j++].uData.lValue;
			//	"_FourthChance",
			pInfo->result[3].iChance	= (int)ldtField[j++].uData.lValue;
			//	"_FourthProperID",
			pInfo->result[3].iProperID	= (int)ldtField[j++].uData.lValue;
			//	"_FourthNum",
			pInfo->result[3].iNum		= (int)ldtField[j++].uData.lValue;

			if (pInfo->uiUpgradeID == 0)
			{
				SAFE_DELETE(pInfo);
				continue;
			}
			if (false == GetEffectItemInfoList()->Add(pInfo->uiUpgradeID, pInfo))
			{
				SAFE_DELETE(pInfo);
				assert(false && "Invalid upgrade id");
				return false;
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

// RES_FNAME_LDT_MAILNOTIFY
bool CLDPLoader::LoadMailNotifyList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 5;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"itemID",
		"BoardcastType",
		"DelayTime",
		"MsgType",
		"Message",
	};

	int	iKey, j;
	MAILNOTIFY*	pInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("MAILNOTIFY INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pInfo = new MAILNOTIFY;

		if(pInfo)
		{
			//	"itemID",
			pInfo->uiItemID				= (UINT32)ldtField[j++].uData.lValue;
			//	"BoardcastType",
			pInfo->uiBroadcastType		= (UINT8)ldtField[j++].uData.lValue;
			//	"DelayTime",
			pInfo->uiDelayTime			= (UINT8)ldtField[j++].uData.lValue;
			//	"MsgType",
			pInfo->uiOptionFlags		= (UINT8)ldtField[j++].uData.lValue;
			//	"Message",
			_tcsncpy(pInfo->szMessage, ldtField[j].uData.pValue, sizeof(pInfo->szMessage));
			pInfo->szMessage[sizeof(pInfo->szMessage)-1]		= 0;

			if (pInfo->uiItemID == 0)
			{
				SAFE_DELETE(pInfo);
				continue;
			}
			if (false == GetMailNotifyList()->Add(pInfo->uiItemID, pInfo))
			{
				SAFE_DELETE(pInfo);
				assert(false && "Invalid item id");
				return false;
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


//	侊價츰 劤겟괜芎溝固 2008－10－9, 겟괜芎膠틔죗깊
bool CLDPLoader::LoadGambleItem(TCHAR* pszDescriptor)				// DATA/LDT/PRIZE_LIST.LDT
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 7;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Lv",
		"_Use",
		"_Id",
		"_RareLimit",
		"_Opt_Min",
		"_Opt_Max",
		"_Prize_Count",
	};

	int	iKey, j;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("Gamble Item INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}
		t_Gamble_Item gambleItem;
		gambleItem.nLevel	= (int)ldtField[j++].uData.lValue;
		int nUse			= (int)ldtField[j++].uData.lValue;
		gambleItem.itemID	= (ITEMID)ldtField[j++].uData.lValue;
		gambleItem.nRareLimit	= (int)ldtField[j++].uData.lValue;
		gambleItem.nOptMin	= (int)ldtField[j++].uData.lValue;
		gambleItem.nOptMax	= (int)ldtField[j++].uData.lValue;
		gambleItem.nCount	= (int)ldtField[j++].uData.lValue;

		if (nUse == 0)
		{
			continue;
		}
		CGambleItemCollection* pGambleCol = CGambleItemManagerCH::Instance()->GetItemCollection(gambleItem.nLevel);
		if (pGambleCol == NULL)
		{
			pGambleCol = new CGambleItemCollection;
			CGambleItemManagerCH::Instance()->SetItemCollection(gambleItem.nLevel, pGambleCol);
		}
		pGambleCol->SetItem(gambleItem);		
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}
// 侊價츰 劤겟괜芎溝固 2008－10－9, 겟괜芎몹膠틔돨매쪽	   
bool CLDPLoader::LoadGambleItemProbability(TCHAR* pszDescriptor)   // DATA/LDT/PRIZE_DETAIL.LDT
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 16;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Description",
		"_Probability1",
		"_Probability2",
		"_Probability3",
		"_Probability4",
		"_Probability5",
		"_Probability6",
		"_Probability7",
		"_Probability8",
		"_Probability9",
		"_Probability10",
		"_Probability11",
		"_Probability12",
		"_Probability13",
		"_Probability14",
		"_Probability15",
	};

	int	iKey, j;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("Gamble Probability INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		AwardType type = (AwardType)ldtField[j++].uData.lValue;

		GGambleProbabilityItem *pProbability = new GGambleProbabilityItem;
		for (int nIndex = 1; nIndex < fieldCount; ++nIndex)
		{
			t_Item_Probability itemPro;
			itemPro.itemID			= 0;
			itemPro.nProbability	= (int)ldtField[j++].uData.lValue;
			itemPro.nLevel			= nIndex;
			pProbability->SetItemProbability(itemPro);
		}
		if (pProbability->GetTotalCount() < 0)
		{
			return false;
		}
		int nStart = 0;
		for (size_t nIndex = 0; nIndex < (size_t)pProbability->GetTotalCount(); ++nIndex)
		{
			t_Item_Probability *pItemPro = pProbability->GetItemProbability(nIndex);
			if (pItemPro == NULL)
			{
				continue;
			}
			if (pItemPro->nProbability != 0)
			{
				pItemPro->nMin = nStart;
				pItemPro->nMax = pItemPro->nMin + pItemPro->nProbability;
				nStart = nStart + pItemPro->nProbability;
			}			
		}

		CGambleProbabilityCollection *pProCol = CGambleProbabiltyManagerCH::Instance()->GetCollection(type);
		if (pProCol == NULL)
		{
			pProCol = new CGambleProbabilityCollection;
			CGambleProbabiltyManagerCH::Instance()->SetCollection(type, pProCol);
		}
		pProCol->SetItem(pProbability);
	}
	DebugPrint("=======================================================================================\n");
	SAFE_RELEASE(pLDTFile);
	return true;
}
//	겟괜芎쉽틔섞북
bool CLDPLoader::LoadGambleItemSet(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 70;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_ITEMID1",
		"_ITEMID2",
		"_ITEMID3",
		"_ITEMID4",
		"_ITEMID5",
		"_ITEMID6",
		"_ITEMID7",
		"_ITEMID8",
		"_ITEMID9",
		"_ITEMID10",
		"_ITEMID11",
		"_ITEMID12",
		"_ITEMID13",
		"_ITEMID14",
		"_ITEMID15",
		"_ITEMID16",
		"_ITEMID17",
		"_ITEMID18",
		"_ITEMID19",
		"_ITEMID20",
		"_ITEMID21",
		"_ITEMID22",
		"_ITEMID23",
		"_ITEMID24",
		"_ITEMID25",
		"_ITEMID26",
		"_ITEMID27",
		"_ITEMID28",
		"_ITEMID29",
		"_ITEMID30",
		"_ITEMID31",
		"_ITEMID32",
		"_ITEMID33",
		"_ITEMID34",
		"_ITEMID35",
		"_ITEMID36",
		"_ITEMID37",
		"_ITEMID38",
		"_ITEMID39",
		"_ITEMID40",
		"_ITEMID41",
		"_ITEMID42",
		"_ITEMID43",
		"_ITEMID44",
		"_ITEMID45",
		"_ITEMID46",
		"_ITEMID47",
		"_ITEMID48",
		"_ITEMID49",
		"_ITEMID50",
		"_ITEMID51",
		"_ITEMID52",
		"_ITEMID53",
		"_ITEMID54",
		"_ITEMID55",
		"_ITEMID56",
		"_ITEMID57",
		"_ITEMID58",
		"_ITEMID59",
		"_ITEMID60",
		"_ITEMID61",
		"_ITEMID62",
		"_ITEMID63",
		"_ITEMID64",
		"_ITEMID65",
		"_ITEMID66",
		"_ITEMID67",
		"_ITEMID68",
		"_ITEMID69",
		"_ITEMID70",
	};

	int	iKey, j;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("LoadGambleItemSet INFO: [%s]\n",pszDescriptor);

	CGambleItemSetManager *pInstance = CGambleItemSetManager::Instance();

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}
		UINT32 uSetID = (UINT32)iKey;
		CGambleItemSet* pItemSet = pInstance->GetItemSet(uSetID);
		if (pItemSet == NULL)
		{
			pItemSet = new CGambleItemSet;
			pInstance->AddItemSet(uSetID, pItemSet);
		}
		for (UINT32 uIndex = 0; uIndex < fieldCount; ++uIndex)
		{
			ITEMID itemID = (ITEMID)ldtField[j++].uData.lValue;
			pItemSet->PushBackItem(itemID);
		}
	}
	DebugPrint("=======================================================================================\n");
	SAFE_RELEASE(pLDTFile);
	return true;
}

bool CLDPLoader::LoadMapInfo(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 22;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Map",
		"_Name",
		"_TimeScan",
		"_Time1_open",
		"_Time1_off",
		"_Time2_open",
		"_Time2_off",
		"_Time3_open",
		"_Time3_off",
		"_Time4_open",
		"_Time4_off",
		"_Time5_open",
		"_Time5_off",
		"_Nummax",
		"_Timeoverportal_StageID",
		"_Timeoverportal_MAPGROUPID",
		"_Timeoverportal_MapID",
		"_Timeoverportal_Map_X",
		"_Timeoverportal_Map_Y",
		"_ItemNotice",
		"_ItemBelong",
		"_GetItemNoticeSet",
	};

	int	iKey, j;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("LoadMapInfo INFO: [%s]\n",pszDescriptor);

	CMapSetting*		pMapSetting		= NULL;
	char				szMap[100];
	int					nTemp			= 0;

	CMapManager*		pInstance		= GetMapManager();
	if (pInstance == NULL)
	{
		assert(false, "GetMapManager() == NULL");
		return false;
	}

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = (int)pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}
		pMapSetting			= new CMapSetting;
		memset(szMap, 0, sizeof(szMap));

		_tcsncpy(szMap, ldtField[j++].uData.pValue, sizeof(szMap));			// "_Map"
		szMap[sizeof(szMap)-1]		= 0;
		// 矜狼셕炬寧苟뒈暠돨stage id뵨map id
		if (2 != sscanf(szMap, "%d-%d", &pMapSetting->m_uiStageID, &pMapSetting->m_uiMapID))
		{
			assert(false && "Get MapInfo.ldt StateID, MapID failed");
			SAFE_DELETE(pMapSetting);
			SAFE_RELEASE(pLDTFile);
			return false;
		}

		pMapSetting->m_strName				= ldtField[j++].uData.pValue;			// "_Name",
		pMapSetting->m_uiCheckTime			= ldtField[j++].uData.lValue;			// "_TimeScan",
		pMapSetting->m_tTime1.uiTimeBegin	= (UINT32)ldtField[j++].uData.lValue;	// "_Time1_open",
		pMapSetting->m_tTime1.uiTimeEnd		= (UINT32)ldtField[j++].uData.lValue;	// "_Time1_off",
		pMapSetting->m_tTime2.uiTimeBegin	= (UINT32)ldtField[j++].uData.lValue;	// "_Time2_open",
		pMapSetting->m_tTime2.uiTimeEnd		= (UINT32)ldtField[j++].uData.lValue;	// "_Time2_off",
		pMapSetting->m_tTime3.uiTimeBegin	= (UINT32)ldtField[j++].uData.lValue;	// "_Time3_open",
		pMapSetting->m_tTime3.uiTimeEnd		= (UINT32)ldtField[j++].uData.lValue;	// "_Time3_off",
		pMapSetting->m_tTime4.uiTimeBegin	= (UINT32)ldtField[j++].uData.lValue;	// "_Time4_open",
		pMapSetting->m_tTime4.uiTimeEnd		= (UINT32)ldtField[j++].uData.lValue;	// "_Time4_off",
		pMapSetting->m_tTime5.uiTimeBegin	= (UINT32)ldtField[j++].uData.lValue;	// "_Time5_open",
		pMapSetting->m_tTime5.uiTimeEnd		= (UINT32)ldtField[j++].uData.lValue;	// "_Time5_off",
		pMapSetting->m_uiMaxNum				= (UINT32)ldtField[j++].uData.lValue;	// "_Nummax",
		pMapSetting->m_uiJumpStageID		= (UINT32)ldtField[j++].uData.lValue;	//"_Timeoverportal_StageID",
		pMapSetting->m_uiJumpMapGroupID		= (UINT32)ldtField[j++].uData.lValue;	// "_Timeoverportal_MAPGROUPID",
		pMapSetting->m_uiJumpMapID			= (UINT32)ldtField[j++].uData.lValue;	// "_Timeoverportal_MapID",
		pMapSetting->m_uiJumpMapX			= (UINT32)ldtField[j++].uData.lValue;	// "_Timeoverportal_Map_X",
		pMapSetting->m_uiJumpMapY			= (UINT32)ldtField[j++].uData.lValue;	// "_Timeoverportal_Map_Y",
		pMapSetting->m_uiNoticeItem			= (UINT32)ldtField[j++].uData.lValue;	// "_ItemNotice",
		pMapSetting->m_uiItemPublicFlag		= (UINT32)ldtField[j++].uData.lValue;	// "_ItemBelong",
		pMapSetting->m_uiNoticeItemSet		= (UINT32)ldtField[j++].uData.lValue;	// "_GetItemNoticeSet",

		if (!pInstance->SetInfo(pMapSetting))
		{
			assert(false && "GetMapManager()->SetInfo(pMapSetting)");
			SAFE_DELETE(pMapSetting);
			SAFE_RELEASE(pLDTFile);
			return false;
		}
	}
	DebugPrint("=======================================================================================\n");
	SAFE_RELEASE(pLDTFile);
	return true;
}

// RES_FNAME_LDT_SERVERNOTICE
bool CLDPLoader::LoadServerNoticeList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
		"BoardcastType",
		"DelayTime",
		"MsgType",
		"Message",
	};

	int	iKey, j;
	SERVERNOTICE*	pInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("SERVERNOTICE INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pInfo = new SERVERNOTICE;

		if(pInfo)
		{
			//	"ItemID",
			pInfo->uiItemID				= (UINT32)iKey;
			//	"BoardcastType",
			pInfo->uiBroadcastType		= (UINT8)ldtField[j++].uData.lValue;
			//	"DelayTime",
			pInfo->uiDelayTime			= (UINT8)ldtField[j++].uData.lValue;
			//	"MsgType",
			pInfo->uiOptionFlags		= (UINT8)ldtField[j++].uData.lValue;
			//	"Message",
			_tcsncpy(pInfo->szMessage, ldtField[j].uData.pValue, sizeof(pInfo->szMessage));
			pInfo->szMessage[sizeof(pInfo->szMessage)-1]		= 0;

			if (pInfo->uiItemID == 0)
			{
				SAFE_DELETE(pInfo);
				continue;
			}
			if (false == GetServerNoticeList()->Add(pInfo->uiItemID, pInfo))
			{
				SAFE_DELETE(pInfo);
				assert(false && "Invalid item id");
				return false;
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

bool CLDPLoader::LoadUpgradeJewInfoList(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 7;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_Jew_id",
		"_Jew_name",
		"_Upgrade_sort",
		"_Upgrade_set",
		"_Level_SET",
		"_Upgrade_proba1",
		"_Upgrade_proba2",
	};

	int	iKey, j;
	UpgradeJewInfo*	pInfo;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("SERVERNOTICE INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}

		pInfo = new UpgradeJewInfo;

		if(pInfo)
		{
			//	"_Jew_id",
			pInfo->uiItemID				= (UINT32)ldtField[j++].uData.lValue;
			//	"_Jew_name",
			_tcsncpy(pInfo->strItemName, ldtField[j++].uData.pValue, sizeof(pInfo->strItemName));
			pInfo->strItemName[sizeof(pInfo->strItemName)-1]		= 0;
			//	"_Upgrade_sort",
			pInfo->uiSort				= (UINT32)ldtField[j++].uData.lValue;
			//	"_Upgrade_set",
			pInfo->uiSet				= (UINT32)ldtField[j++].uData.lValue;
			//	"_Level_SET",
			pInfo->uiLevel				= (UINT32)ldtField[j++].uData.lValue;
			//	"_Upgrade_proba1",
			pInfo->uiProb1				= (UINT32)ldtField[j++].uData.lValue;
			//	"_Upgrade_proba2",
			pInfo->uiProb2				= (UINT32)ldtField[j++].uData.lValue;

			if (pInfo->uiItemID == 0)
			{
				SAFE_DELETE(pInfo);
				continue;
			}
			if (false == GetUpgradeJewInfoList()->Add(pInfo->uiItemID, pInfo))
			{
				SAFE_DELETE(pInfo);
				assert(false && "Invalid item id");
				return false;
			}
		}
	}

	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);
	return true;
}




bool CLDPLoader::LoadPetFood(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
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
		"_ItemID",
		"_ReCruit",		
	};

	int	iKey, j;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("Gamble Item INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}
		t_Pet_Food petFood;
		petFood.itemID = (ITEMID)ldtField[j++].uData.lValue;
		petFood.nCanAddSsp = (int)ldtField[j++].uData.lValue;
		CPetSSpFoodManager::Instance()->AddPetFood(petFood);
	}
	DebugPrint("=======================================================================================\n");
	SAFE_RELEASE(pLDTFile);
	return true;
}

bool CLDPLoader::LoadPetLevel(TCHAR* pszDescriptor)
{
	assert(m_pLDTManager && pszDescriptor);
	if(!m_pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile;
	m_pLDTManager->LoadLDTFileFromFile(pszDescriptor, &pLDTFile);	
	if(pLDTFile == NULL) 
	{
#ifdef _DEBUG
		_RPTF1(_CRT_ASSERT,"[%s] does not found.\n",pszDescriptor);
#endif		
		return false;
	}
//
	int recordCount = pLDTFile->GetItemCount();

	const int fieldCount = 3;
	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_PetLV",
		"_Max_EXP",
		"_Limit_EXP",
	};

	int	iKey, j;
	//
	DebugPrint("=======================================================================================\n");
	DebugPrint("Gamble Item INFO: [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		j = 0;
		iKey = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iKey, FieldList[field] ,ldtField[field]); 	
		}
		t_Pet_Level_Attr petLevelAttr;
		petLevelAttr.m_nCurLevel = (int)ldtField[j++].uData.lValue;
		petLevelAttr.m_nUpgradeLevelNeedExp = (int)ldtField[j++].uData.lValue;
		petLevelAttr.m_nCurLevelExp = (int)ldtField[j++].uData.lValue;
		CPetLevelManager::Instance()->AddPetLevel(petLevelAttr);
	}
	DebugPrint("=======================================================================================\n");
	SAFE_RELEASE(pLDTFile);
	return true;
}