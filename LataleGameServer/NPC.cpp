#include "StdAfx.h"
#include "npc.h"
#include "NPCManager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

CNPC::CNPC(void) : 
	CMovingObject()
{
	Init();
}

CNPC::~CNPC(void)
{
	SAFE_DELETE(m_pkCoordPhysics);
}
NPC_TRADE* CNPC::GetShopInfo(int iShopID)	
{

	NPC_SHOP_LIST::iterator itrShop = m_ShopList.find(iShopID);

	if(itrShop != m_ShopList.end())
		return itrShop->second;

	return NULL;
}

bool CNPC::SetShopInfo(NPC_TRADE *pShop)
{
	if(!pShop )
	{
		//assert(false && "Shop is NULL !!");
		return false;
	}

	m_ShopList.insert(NPC_SHOP_LIST::value_type(pShop->iShopID, pShop));
	return true;
}

// from NPC to PC

bool CNPC::CheckShopInfo(int iShopID)
{
	NPC_TRADE *pNpcTradeInfo = GetShopInfo(iShopID);
	if(!pNpcTradeInfo) // 정보가 없는 경우
	{
		//CLogFile& log = GetWarningLogFile();
		//log << "Shop Info empty !!\n";
#ifdef _DEBUG
		DebugPrint("Shop Info empty !!\n");
#endif
		return false;
	}
	return true;
}


bool CNPC::CheckShopItem(int iShopID, const UINT8 iSlot)
{
	if(!CheckShopInfo(iShopID)) return false;
	if(!GetShopItemInfo(iShopID, iSlot)) return false;
	return true;
}

bool CNPC::CheckSellItem(int iShopID, const UINT8 iSlot, const ITEM &tItem)
{
	
	NPC_TRADE *pNpcShop = GetShopInfo(iShopID); 
	if(!pNpcShop) return false;

	NPC_TRADE_ITEM *pNpcTradeItem = GetNPCMgr()->GetShopItem(pNpcShop->iPackageID[iSlot]);
	if(!pNpcTradeItem) return false;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pNpcTradeItem->Item.iItemID);
	if(!pItemInfo ) return false;

	if(!CheckShopItem(iShopID,iSlot)) return false;
	if( pItemInfo->m_iStackCount < tItem.iStackCount) return false;
	if(pNpcTradeItem->Item.iItemID != tItem.iItemID ) return false;

	return true;
}

CItemInfo* CNPC::GetShopItemInfo(int iShopID, const UINT8 iSlot)
{
	if(!IsValidSlot(iSlot)) return NULL;

	NPC_TRADE* pNpcShop = GetShopInfo(iShopID);
	if(!pNpcShop) return false;
		
	NPC_TRADE_ITEM* pNpcShopItem = GetNPCMgr()->GetShopItem(pNpcShop->iPackageID[iSlot]);
	if(!pNpcShopItem) return false;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pNpcShopItem->Item.iItemID);
	return pItemInfo;
}

bool CNPC::IsValidSlot(UINT8 iSlot)
{
	if(iSlot >= MAX_NPC_TRADE_ITEM)
	{
		assert(false && "Invalid iSlot");
		return false;
	}
	return true;
}

bool CNPC::CheckPosition(UINT16 iTargetMapGroupID, UINT16 iTargetStageID, float TargetPosX, float TargetPosY, int iLimitDistance2 )
{
	// 임시로 맵그룹 막음. 2006. 1. 23 파이널 클베 이후 풀 예정임
	//if(GetMapGroupID() != iTargetMapGroupID) return false;
	if(GetStageID() != iTargetStageID) return false;

	int distance = (int)GETDISTANCE2(GetPosX(), GetPosY(),TargetPosX, TargetPosY);
	if(distance > iLimitDistance2 ) return false ;	// GETDISTANCE 유효거리.

	return true;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.15 dhpark
// Note		: 이벤트 정보(LDT에서 읽어온)를 저장합니다.
///////////////////////////////////////////////////////////////////////////////
void CNPC::SetEventInfo(int iIndex, UINT8 uiEventType, UINT32 uiEventID)
{
	if(0 > iIndex || NPC_MAX_EVENT <= iIndex) return;
	m_arrNPC_Event[iIndex].uiEventType = uiEventType;
	m_arrNPC_Event[iIndex].uiEventID = uiEventID;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.15 dhpark
// Note		: 퀘스트그룹이 있는지 검사합니다.
///////////////////////////////////////////////////////////////////////////////
bool CNPC::CheckQuestGroup(UINT32 uiQuestGroupID)
{
	for(int i=0; i<NPC_MAX_EVENT; i++)
	{
		if(NPC_EVENT_TYPE_QUEST == m_arrNPC_Event[i].uiEventType && uiQuestGroupID == m_arrNPC_Event[i].uiEventID) return true;
	}
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.15 dhpark
// Note		: NPC가 가지고 있는 특정 퀘스트그룹에 퀘스트아이디가 있는지 검사합니다.
///////////////////////////////////////////////////////////////////////////////
bool CNPC::CheckQuest(UINT32 uiQuestGroupID, UINT32 uiQuestID)
{
	if(!CheckQuestGroup(uiQuestGroupID)) return false;
	return GetQuestGroupList()->CheckQuest(uiQuestGroupID, uiQuestID);
}


QUESTGROUP* CNPC::GetQuestGroupInfo()
{
	for(int i=0; i<NPC_MAX_EVENT; i++)
	{
		if(NPC_EVENT_TYPE_QUEST == m_arrNPC_Event[i].uiEventType)
			return GetQuestGroupList()->Find(m_arrNPC_Event[i].uiEventID);
	}
	return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.15 dhpark
// Note		: NPC가 가지고 있는 퀘스트그룹들에 퀘스트아이디가 있는지 검사합니다.
///////////////////////////////////////////////////////////////////////////////
bool CNPC::CheckQuest(UINT32 uiQuestID)
{
	for(int i=0; i<NPC_MAX_EVENT; i++)
	{
		if(NPC_EVENT_TYPE_QUEST == m_arrNPC_Event[i].uiEventType
			&& GetQuestGroupList()->CheckQuest(m_arrNPC_Event[i].uiEventID, uiQuestID)) return true;
	}
	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007. 8. 1 rowid	
// Note		: NPC가 가지고 있는 PortalInfo
///////////////////////////////////////////////////////////////////////////////
int CNPC::GetPortalGroupID(int iNpcPortalGroupID)
{
	//if(iEventIndex >= NPC_MAX_EVENT) return 0;
	for(int i=0; i<NPC_MAX_EVENT; i++)
	{
		if(NPC_EVENT_TYPE_PORTAL == m_arrNPC_Event[i].uiEventType
			 && iNpcPortalGroupID == m_arrNPC_Event[i].uiEventID) return m_arrNPC_Event[i].uiEventID;
	}
	return  0;
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2007. 8. 8 rowid	
// Note		: NPC가 가지고 있는 RewardGroupInfo
///////////////////////////////////////////////////////////////////////////////
bool CNPC::CheckRewardGroup(int iNpcRewardGroupID)
{
	for(int i=0; i<NPC_MAX_EVENT; i++)
	{
		if(NPC_EVENT_TYPE_CHANGE == m_arrNPC_Event[i].uiEventType
			 && iNpcRewardGroupID == m_arrNPC_Event[i].uiEventID) 
			 return true;
	}
	return  false;
}
