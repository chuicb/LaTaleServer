#include "StdAfx.h"
#include "NPCManager.h"

#include "../LataleMapLoader/SPLDTFile.h"
#include "../LataleMapLoader/SPLDTManager.h"
#include "../LataleMapLoader/LDPLoader.h"
#include "../LataleMapLoader/SPResourceDEF.h"
#include "../LataleGameLogic/EventManager.h"
#include "NPCManager.h"
#include "PCMain.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CNPCManager* CNPCManager::m_pInstance = NULL;

CNPCManager::CNPCManager()
{
	m_NpcList.clear();
	m_ShopList.clear();
	m_ShopItemList.clear();
	m_NpcPortalList.clear();
	m_NpcRewardGroupList.clear();
	m_NpcRewardInfoList.clear();
}
CNPCManager::~CNPCManager()
{
	//
	NPC_LIST::iterator pos = m_NpcList.begin();
	while(pos != m_NpcList.end())
	{
		SAFE_DELETE((*pos).second);
		++pos;
	}

	NPC_SHOP_ITEM_LIST::iterator posShopItem = m_ShopItemList.begin();
	while(posShopItem != m_ShopItemList.end())
	{
		SAFE_DELETE((*posShopItem).second);
		++posShopItem;
	}

	NPC_PORTAL_LIST::iterator posNPCPortal = m_NpcPortalList.begin();
	while (posNPCPortal != m_NpcPortalList.end())
	{
		SAFE_DELETE((*posNPCPortal).second);
		++posNPCPortal;
	}

	NPC_REWARD_GROUP_LIST::iterator posRewardGroup = m_NpcRewardGroupList.begin();
	while(posRewardGroup != m_NpcRewardGroupList.end())
	{
		SAFE_DELETE((*posRewardGroup).second);
		++posRewardGroup;
	}


	NPC_REWARD_INFO_LIST::iterator posRewardInfo = m_NpcRewardInfoList.begin();
	while(posRewardInfo != m_NpcRewardInfoList.end())
	{
		SAFE_DELETE((*posRewardInfo).second);
		++posRewardInfo;
	}

	m_NpcList.clear();
	m_ShopList.clear();
	m_ShopItemList.clear();
	m_NpcPortalList.clear();
	m_NpcRewardGroupList.clear();
	m_NpcRewardInfoList.clear();
}

NPC_TRADE_ITEM* CNPCManager::GetShopItem(int iPackageID)	
{
	NPC_SHOP_ITEM_LIST::iterator itrShopItem = m_ShopItemList.find(iPackageID);

	if(itrShopItem != m_ShopItemList.end())
		return itrShopItem->second;

	return NULL;
}

bool CNPCManager::Init()
{

	// Shop  정보 로딩
	CLDPLoader ldtLoader;
	ldtLoader.Init();

	if(!ldtLoader.LoadNPCTradeItemLDT(RES_FNAME_LDT_NPCTRADE_DETAIL))
	{
		return false;
	}

	if(!ldtLoader.LoadNPCTradeLDT(RES_FNAME_LDT_NPCTRADE))
	{
		return false;
	}

	// NPC 정보 로딩
	if(!ldtLoader.LoadNPCLDT(RES_FNAME_LDT_NPC))
	{
		return false;
	}

	// npc portal
	if(!LoadNPCPortalLDT(RES_FNAME_LDT_NPCPORTAL))
	{
		return false;
	}

	// npc event reward
	if(!LoadNPCRewardLDT(RES_FNAME_LDT_NPCEVENT_DETAIL))
	{
		return false;
	}

	// npc event reward group
	if(!LoadNPCRewardGroupLDT(RES_FNAME_LDT_NPCEVENT))
	{
		return false;
	}

	// NPC 위치정보 세팅.

	CNPC *pNpc = NULL;
	

	CEventManager::hashmapMapEventInfo& hmMapEventInfo = GetEventManager()->GetMapEventInfo();
	CEventManager::hashmapMapEventInfo::iterator itrNpcEvent = hmMapEventInfo.begin();

	while(itrNpcEvent != hmMapEventInfo.end())
	{
	
		CEvent*pEvent = (*itrNpcEvent).second;

		if(pEvent->m_iType == EVENT_NPC)
		{
			
			pNpc = GetNPCInfo(pEvent->m_iTypeID);
			
			if(pNpc)
			{
				LT_POSITION Pos = {0,};
				Pos.fPosX = pEvent->m_PosX;
				Pos.fPosY = pEvent->m_PosY;

				pNpc->SetMapGroupID(pEvent->m_MapInfo.uiMapGroupID);
				pNpc->SetStageID(pEvent->m_MapInfo.uiStageID);
				pNpc->SetPosInfo(Pos);
				pNpc->SetClassID((CLASS_ID)pEvent->GetClassID()); // gid : class : event + eventtype id 
				pNpc->SetID(pEvent->GetID());	// gid : instance id 
			}
			else
			{
				// error
				/** Logging */

			}

		}
		++itrNpcEvent;
	}

	return true;
}
int	CNPCManager::GetPortalID(int iPortalGroupID, int iPortalIndex)
{
	if(iPortalIndex < 0 || iPortalIndex >= MAX_NPC_PORTAL) return 0;
	NPC_PORTAL* pNpcPortal = NULL;
	NPC_PORTAL_LIST::iterator pos  = m_NpcPortalList.find(iPortalGroupID);
	if(m_NpcPortalList.end() != pos)
	{
		pNpcPortal = (*pos).second;
		if(pNpcPortal)	
			return pNpcPortal->arrPortal[iPortalIndex];
	}

	return 0;
}

CNPCRewardGroup* CNPCManager::GetRewardGroup(int iNpcRewardGroupID)
{
	CNPCRewardGroup* pNpcRewardGroup = NULL;
	NPC_REWARD_GROUP_LIST::iterator pos  = m_NpcRewardGroupList.find(iNpcRewardGroupID);
	if(m_NpcRewardGroupList.end() != pos)
	{
		pNpcRewardGroup = (*pos).second;
		return pNpcRewardGroup;
	}
	return NULL;
}

NPC_REWARD_INFO* CNPCManager::GetRewardInfo(int iNpcRewardInfoID)
{
	NPC_REWARD_INFO* pNpcRewardInfo = NULL;
	NPC_REWARD_INFO_LIST::iterator pos  = m_NpcRewardInfoList.find(iNpcRewardInfoID);
	if(m_NpcRewardInfoList.end() != pos)
	{
		pNpcRewardInfo = (*pos).second;
		return pNpcRewardInfo;
	}
	return NULL;
}

CNPC* CNPCManager::GetNPCInfo(int iNpcID)
{
	CNPC *pNPC = NULL;

	NPC_LIST::iterator itrNpc = m_NpcList.find(iNpcID);

	if(m_NpcList.end() != itrNpc)
	{
		pNPC = (*itrNpc).second;
	}

	return pNPC;
}

NPC_TRADE* CNPCManager::GetShopInfo(int iShopID)
{
	NPC_TRADE *pNPCTrade = NULL;

	NPC_SHOP_LIST::iterator itrNpcShop = m_ShopList.find(iShopID);

	if(m_ShopList.end() != itrNpcShop)
	{
		pNPCTrade = (NPC_TRADE *)&((*itrNpcShop).second);
	}

	return pNPCTrade;
}

bool CNPCManager::LoadNPCPortalLDT(TCHAR* pszDescriptor)
{
	CLDPLoader ldtLoader;
	ldtLoader.Init();
	SPLDTManager* pLDTManager = ldtLoader.GetLDTManager();
	
	if(!pLDTManager) return false;

	assert(pLDTManager && pszDescriptor);
	if(!pLDTManager || !pszDescriptor) return false;

	SPLDTFile* pLDTFile = NULL;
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
	const int fieldCount = 20;

	LDT_Field ldtField[fieldCount];
	const char * FieldList[]=
	{
		"_PortalID1",
		"_PortalID2",
		"_PortalID3",
		"_PortalID4",
		"_PortalID5",
		"_PortalID6",
		"_PortalID7",
		"_PortalID8",
		"_PortalID9",
		"_PortalID10",
		"_PortalID11",
		"_PortalID12",
		"_PortalID13",
		"_PortalID14",
		"_PortalID15",
		"_PortalID16",
		"_PortalID17",
		"_PortalID18",
		"_PortalID19",
		"_PortalID20",
	};

	//DebugPrint("=======================================================================================\n");
	//DebugPrint("NPCTraceInfo : [%s]\n",pszDescriptor);
	
	for( int record = 0; record < recordCount; record++ )
	{
		NPC_PORTAL stNpcPortal = {0,};
		stNpcPortal.iNpcPortalD = pLDTFile->GetPrimaryKey( record );

		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( stNpcPortal.iNpcPortalD, FieldList[field] ,ldtField[field]); 	
		}

		int j = 0;
		for(int i = 0; i < MAX_NPC_PORTAL; ++i)
		{
			stNpcPortal.arrPortal[i] = ldtField[j++].uData.lValue;
			if(!stNpcPortal.arrPortal[i]) break;
		}
		if(i>0) 
		{
			NPC_PORTAL *pNpcPortal = new NPC_PORTAL;
			if(pNpcPortal)
			{
				*pNpcPortal = stNpcPortal;
				m_NpcPortalList.insert(NPC_PORTAL_LIST::value_type(pNpcPortal->iNpcPortalD, pNpcPortal));
			}
		}
	}

	//DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.31
// Note		: NPC_EVENT_DETAIL.LDT 로딩
///////////////////////////////////////////////////////////////////////////////
bool CNPCManager::LoadNPCRewardLDT(TCHAR* pszDescriptor)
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

	int recordCount = pLDTFile->GetItemCount();

#ifdef __ADD_PVP
	const int fieldCount = 18;
#else
	const int fieldCount = 17;
#endif

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_ItemID",
		"_ItemRare",
		"_ItemCount",
		"_Ely",
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_Value2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_Value2",
		"_RequireItem1",
		"_Count1",
		"_RequireItem2",
		"_Count2",
		"_ReueireEly",
#ifdef __ADD_PVP
		"_RequirePpt", //20071122 mijin Require PVPpoint 추가
#endif

	};

	int		iItemID;


	NPC_REWARD_INFO stRewardInfo = {0, };

	DebugPrint("=======================================================================================\n");
	DebugPrint("NPC_EVENT_DETAIL : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		int j=0;
		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iItemID, FieldList[field] ,ldtField[field]); 	
		}

		ZeroMemory(&stRewardInfo, sizeof(NPC_REWARD_INFO));
		stRewardInfo.iRewardID					= iItemID;
		stRewardInfo.stRewardItem.iItemID		= ldtField[j].uData.lValue;
		stRewardInfo.stRewardItem.iRare			= ldtField[++j].uData.lValue;
		stRewardInfo.stRewardItem.iStackCount	= ldtField[++j].uData.lValue;
		stRewardInfo.iRewardEly					= ldtField[++j].uData.lValue;

		for(int i= 0; i < MAX_NPC_REWARD_REQ; ++i)
		{
			REQUIRE_INFO requireInfo ;
			requireInfo.requireType		= ldtField[++j].uData.lValue;
			requireInfo.requireID		= ldtField[++j].uData.lValue;
			requireInfo.requireValue1	= ldtField[++j].uData.lValue;
			requireInfo.requireValue2	= ldtField[++j].uData.lValue;

			int iCommandID =  MakeCheckCmdID(requireInfo.requireType,requireInfo.requireID);
			if(GetCommandManager()->FindProc(iCommandID))
			{
				stRewardInfo.stReqCmd[stRewardInfo.iReqCount].CommandID				= iCommandID;
				stRewardInfo.stReqCmd[stRewardInfo.iReqCount].Param.iValue[0]		= requireInfo.requireValue1;
				stRewardInfo.stReqCmd[stRewardInfo.iReqCount].Param.iValue[1]		= requireInfo.requireValue2;
				++ stRewardInfo.iReqCount;
			}
		}
		
		for(int i = 0; i<MAX_NPC_REWARD_REQITEM; ++i)
		{
			CONSUME_ITEM stConsumeItem = {0,};
	
			stConsumeItem.iItemID			= ldtField[++j].uData.lValue;
			stConsumeItem.iItemCount		= ldtField[++j].uData.lValue;

			if(stConsumeItem.iItemID > 0)
			{
				stRewardInfo.stReqItem[stRewardInfo.iReqItemCount] = stConsumeItem;
				stRewardInfo.iReqItemCount++;
			}
		}
		stRewardInfo.iReqEly				= ldtField[++j].uData.lValue;
#ifdef __ADD_PVP
		stRewardInfo.iReqPpt				= ldtField[++j].uData.lValue;//20071122 mijin Require PVPpoint 추가
#endif
		if(stRewardInfo.stReqItem[0].iItemID && stRewardInfo.stReqItem[0].iItemID == stRewardInfo.stReqItem[1].iItemID)
		{
			SC_ERROR("NPC_EVENT_DETAIL.LDT::_RequireItem1 and _RequireItem2 are the same");
			return false;
		}
		else
		{
			NPC_REWARD_INFO* pNpcReward = new NPC_REWARD_INFO;
			if(pNpcReward)
			{
				memcpy(pNpcReward,&stRewardInfo,sizeof(NPC_REWARD_INFO));
				// 2008.05.23 dhpark 추가시 오류발생시 메모리해제 추가. 메모리릭 방지
				pair<typedef std::map<int, NPC_REWARD_INFO* >::iterator, bool> pr = m_NpcRewardInfoList.insert(NPC_REWARD_INFO_LIST::value_type(pNpcReward->iRewardID,pNpcReward));
				if(!pr.second)
				{
					SAFE_DELETE(pNpcReward);
				}
			}
		}

	}
	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}


///////////////////////////////////////////////////////////////////////////////
// Create	: 2007.07.31
// Note		: NPC_EVENT.LDT 로딩
///////////////////////////////////////////////////////////////////////////////
bool CNPCManager::LoadNPCRewardGroupLDT(TCHAR* pszDescriptor)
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

	int recordCount = pLDTFile->GetItemCount();
#ifdef __ADD_PVP
	const int fieldCount = 115;
#else
	const int fieldCount = 114;
#endif

	LDT_Field ldtField[fieldCount];
	const char* FieldList[]=
	{
		"_RewardType",
		"_Require1_Type",
		"_Require1_ID",
		"_Require1_Value1",
		"_Require1_Value2",
		"_Require2_Type",
		"_Require2_ID",
		"_Require2_Value1",
		"_Require2_Value2",
		"_RequireItem1",
		"_Count1",
		"_RequireItem2",
		"_Count2",
		"_ReueireEly",
		"_Item1",
		"_ItemProbability1",
		"_Item2",
		"_ItemProbability2",
		"_Item3",
		"_ItemProbability3",
		"_Item4",
		"_ItemProbability4",
		"_Item5",
		"_ItemProbability5",
		"_Item6",
		"_ItemProbability6",
		"_Item7",
		"_ItemProbability7",
		"_Item8",
		"_ItemProbability8",
		"_Item9",
		"_ItemProbability9",
		"_Item10",
		"_ItemProbability10",
		"_Item11",
		"_ItemProbability11",
		"_Item12",
		"_ItemProbability12",
		"_Item13",
		"_ItemProbability13",
		"_Item14",
		"_ItemProbability14",
		"_Item15",
		"_ItemProbability15",
		"_Item16",
		"_ItemProbability16",
		"_Item17",
		"_ItemProbability17",
		"_Item18",
		"_ItemProbability18",
		"_Item19",
		"_ItemProbability19",
		"_Item20",
		"_ItemProbability20",
		"_Item21",
		"_ItemProbability21",
		"_Item22",
		"_ItemProbability22",
		"_Item23",
		"_ItemProbability23",
		"_Item24",
		"_ItemProbability24",
		"_Item25",
		"_ItemProbability25",
		"_Item26",
		"_ItemProbability26",
		"_Item27",
		"_ItemProbability27",
		"_Item28",
		"_ItemProbability28",
		"_Item29",
		"_ItemProbability29",
		"_Item30",
		"_ItemProbability30",
		"_Item31",
		"_ItemProbability31",
		"_Item32",
		"_ItemProbability32",
		"_Item33",
		"_ItemProbability33",
		"_Item34",
		"_ItemProbability34",
		"_Item35",
		"_ItemProbability35",
		"_Item36",
		"_ItemProbability36",
		"_Item37",
		"_ItemProbability37",
		"_Item38",
		"_ItemProbability38",
		"_Item39",
		"_ItemProbability39",
		"_Item40",
		"_ItemProbability40",
		"_Item41",
		"_ItemProbability41",
		"_Item42",
		"_ItemProbability42",
		"_Item43",
		"_ItemProbability43",
		"_Item44",
		"_ItemProbability44",
		"_Item45",
		"_ItemProbability45",
		"_Item46",
		"_ItemProbability46",
		"_Item47",
		"_ItemProbability47",
		"_Item48",
		"_ItemProbability48",
		"_Item49",
		"_ItemProbability49",
		"_Item50",
		"_ItemProbability50",
#ifdef __ADD_PVP
		"_RequirePpt",					//20071122 mijin Require PVPpoint 추가
#endif
	};

	int		iItemID;


	CNPCRewardGroup RewardInfo ;

	DebugPrint("=======================================================================================\n");
	DebugPrint("NPC_EVENT : [%s]\n",pszDescriptor);

	for( int record = 0; record < recordCount; record++ )
	{
		iItemID = pLDTFile->GetPrimaryKey( record );

		int j=0;
		for( int field = 0; field < fieldCount ; ++ field)
		{
			pLDTFile->GetFieldFromLable( iItemID, FieldList[field] ,ldtField[field]); 	
		}

		ZeroMemory(&RewardInfo, sizeof(NPC_REWARD_INFO));
		RewardInfo.m_iRewardGroupID				= iItemID;
		RewardInfo.m_iRewardGroupType			= ldtField[j].uData.lValue;
		for(int i= 0; i < MAX_NPC_REWARD_REQ; ++i)
		{
			REQUIRE_INFO requireInfo ;
			requireInfo.requireType		= ldtField[++j].uData.lValue;
			requireInfo.requireID		= ldtField[++j].uData.lValue;
			requireInfo.requireValue1	= ldtField[++j].uData.lValue;
			requireInfo.requireValue2	= ldtField[++j].uData.lValue;

			int iCommandID =  MakeCheckCmdID(requireInfo.requireType,requireInfo.requireID);
			if(GetCommandManager()->FindProc(iCommandID))
			{
				RewardInfo.m_stReqCmd[RewardInfo.m_iReqCount].CommandID				= iCommandID;
				RewardInfo.m_stReqCmd[RewardInfo.m_iReqCount].Param.iValue[0]		= requireInfo.requireValue1;
				RewardInfo.m_stReqCmd[RewardInfo.m_iReqCount].Param.iValue[1]		= requireInfo.requireValue2;
				++ RewardInfo.m_iReqCount;
			}
		}
		
		for(int i = 0; i<MAX_NPC_REWARD_REQITEM; ++i)
		{
			CONSUME_ITEM stConsumeItem = {0,};
	
			stConsumeItem.iItemID			= ldtField[++j].uData.lValue;
			stConsumeItem.iItemCount		= ldtField[++j].uData.lValue;

			if(stConsumeItem.iItemID > 0)
			{
				RewardInfo.m_stReqItem[RewardInfo.m_iReqItemCount] = stConsumeItem;
				RewardInfo.m_iReqItemCount++;
			}
		}
		RewardInfo.m_iReqEly					= ldtField[++j].uData.lValue;


		for(int i= 0; i < MAX_NPC_REWARD; ++i)
		{
			NPC_REWARD stReward ;//= {0, };
			stReward.iItemID	= ldtField[++j].uData.lValue;
			stReward.iProb		= ldtField[++j].uData.lValue;
			stReward.iProbAcc	= stReward.iProb;
			
			if(stReward.iItemID)
			{
				if(RewardInfo.m_iRewardCount>0)
				{
					stReward.iProbAcc = RewardInfo.m_stReward[RewardInfo.m_iRewardCount-1].iProbAcc + stReward.iProbAcc;
				}
				RewardInfo.m_stReward[RewardInfo.m_iRewardCount] = stReward;
				++RewardInfo.m_iRewardCount;
			}
		}
#ifdef __ADD_PVP
		RewardInfo.m_iReqPpt					= ldtField[++j].uData.lValue; //20071122 mijin Require PVPpoint 추가
#endif
		if(RewardInfo.m_stReqItem[0].iItemID && RewardInfo.m_stReqItem[0].iItemID == RewardInfo.m_stReqItem[1].iItemID)
		{
			SC_ERROR("NPC_EVENT.LDT::_RequireItem1 and _RequireItem2 are the same");
			return false;
		}

		if(RewardInfo.m_iRewardCount <= 0)
		{
			SC_ERROR("NPC_EVENT.LDT::RewardInfo.iRewardCount <= 0");
			return false;
		}

		CNPCRewardGroup* pNpcReward = new CNPCRewardGroup;
		if(pNpcReward)
		{
			memcpy(pNpcReward,&RewardInfo,sizeof(CNPCRewardGroup));
			m_NpcRewardGroupList.insert(NPC_REWARD_GROUP_LIST::value_type(pNpcReward->m_iRewardGroupID,pNpcReward));
		}
	
	}
	DebugPrint("=======================================================================================\n");

	SAFE_RELEASE(pLDTFile);

	return true;
}

///////////////////////////////////////////////////////////////////////////////
//
//	CNPCGroupReward
//
///////////////////////////////////////////////////////////////////////////////

CNPCRewardGroup::CNPCRewardGroup()
{
	m_iRewardGroupID	= 0;
	m_iRewardGroupType	= 0;		//_RewardType
	m_iReqCount			= 0;
	ZeroMemory(m_stReqCmd, sizeof(REQUIRE_CMD)*MAX_NPC_REWARD_REQ); //_Require1_Type ~ //_Require2_Value2
	ZeroMemory(m_stReqItem, sizeof(CONSUME_ITEM)*MAX_NPC_REWARD_REQITEM);
	m_iReqEly			= 0;		//_ReueireEly
	m_iRewardCount		= 0;
	ZeroMemory(m_stReward, sizeof(NPC_REWARD)*MAX_NPC_REWARD);
}

int CNPCRewardGroup::GetRewardInfoID(int iRewardInfoID[], int iSelectedRewardIndex)
{
	int iRewardCount = 0;

	//1:선택,2:랜덤,3:고정
	if(m_iRewardGroupType == REWARD_GROUP_TYPE_SELECT)
	{
		// 50 개중 하나선택
		if(iSelectedRewardIndex < 0 || iSelectedRewardIndex >= MAX_NPC_REWARD) return 0;
		iRewardInfoID[iRewardCount] = m_stReward[iSelectedRewardIndex].iItemID;  
		++iRewardCount ;
	}
	else if( m_iRewardGroupType == REWARD_GROUP_TYPE_RANDOM)
	{
		// 50 개중 하나선택
		int iRangeNum = m_stReward[m_iRewardCount-1].iProbAcc;
		int iRandomNum = GetRandom(iRangeNum);
		for(int i = 0; i < MAX_NPC_REWARD; ++i)
		{
			if(m_stReward[i].iProbAcc > iRandomNum )
			{
				iRewardInfoID[iRewardCount] = m_stReward[i].iItemID;  
				iRewardCount ++;
				break;
			}
		}
	}
	else 
	{
		for(int i = 0; i < MAX_NPC_REWARD_ITEM; ++i)
		{
			if(m_stReward[i].iItemID > 0)
			{
				iRewardInfoID[iRewardCount] = m_stReward[i].iItemID;  
				iRewardCount ++;
			}
		}
	}

	return iRewardCount;
}
