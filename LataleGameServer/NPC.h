#pragma once

#include "movingobject.h"
#include "../LataleGameLogic/DataStructure.h"
#include "../LataleGameLogic/QuestGroupList.h"
#include <vector>
#include <map>


#define MAX_NPC_PORTAL 20
class CNPC : public CMovingObject
{
public:

	CNPC(void);
	virtual ~CNPC(void);

	bool Init(void)
	{
		m_ShopList.clear();
		if( !m_pkCoordPhysics )
			m_pkCoordPhysics = new SPPlayerCoordPhysics(NULL);

		SetClassID(CLASS_ID_NULL); // for npc	

		// 2005.09.15 dhpark 퀘스트관련
		memset(m_arrNPC_Event, 0, sizeof(NPC_EVENT)*NPC_MAX_EVENT);
		
		return true;
	}

	void SetNpcID(int iNpcID ) { m_iNpcID = iNpcID;	}

public:

	// Guild 관련.
	// Quest 관련.

	// Shop 관련.
	int	 m_iNpcID;
	bool m_bStorage;

	// 상점은 (1:다) 일수 있음.
	typedef map<int, NPC_TRADE* > NPC_SHOP_LIST; //key : shopid 
	NPC_SHOP_LIST	m_ShopList;

	// 
	// 2005.09.15 dhpark 퀘스트관련
	NPC_EVENT		m_arrNPC_Event[NPC_MAX_EVENT];

	bool			SetShopInfo(NPC_TRADE *pShop);
	NPC_TRADE*		GetShopInfo(int iShopID);
	CItemInfo*		GetShopItemInfo(int iShopID, const UINT8 iSlot);
	int				GetPortalGroupID(int iEventIndex);
	bool			CheckShopInfo(int iShopID);
	bool			CheckShopItem(int iShopID, const UINT8 iSlot);
	bool			CheckSellItem(int iShopID, const UINT8 iSlot, const ITEM& tItem);
	//int				GetBuyPercent();
	bool			IsValidSlot(UINT8 iSlot);
	//iLimitDistance2값은 DISTANCE2(...)값과 비교됨
	bool			CheckPosition(UINT16 iTargetMapGroupID, UINT16 iTargetStageID, float TargetPosX, float TargetPosY, int iLimitDistance2 );
	// 2005.09.15 dhpark 퀘스트관련
	void			SetEventInfo(int iIndex, UINT8 uiEventType, UINT32 uiEventID);
	bool			CheckQuestGroup(UINT32 uiQuestGroupID);
	QUESTGROUP*		GetQuestGroupInfo();
	bool			CheckQuest(UINT32 uiQuestGroupID, UINT32 uiQuestID);
	bool			CheckQuest(UINT32 uiQuestID);
	bool			CheckRewardGroup(int iNpcRewardGroupID);

};
