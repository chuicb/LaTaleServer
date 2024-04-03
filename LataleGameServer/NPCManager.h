// NPCManager.h
#pragma  once

#include "NPC.h"
#include "../LataleGameLogic/DataStructure.h"

#include <map>

// npc 포탈
typedef struct _NPC_PORTAL
{
	int iNpcPortalD;
	int arrPortal[MAX_NPC_PORTAL];
}NPC_PORTAL, *PNPC_PORTAL;

// npc 이벤트 보상
typedef struct _NPC_REWARD : public ITEM_ACC_PROB
{
//	int		iRewardID;		//NPC_EVENT.LDT::_Item1
//	int		iProb;	//NPC_EVENT.LDT::_ItemProbability1
//	int		iProbAcc;
}NPC_REWARD;

#define MAX_NPC_REWARD 50
#define	MAX_NPC_REWARD_ITEM 4

// about Req 
#define MAX_NPC_REWARDGROUP_REQ 2 
#define MAX_NPC_REWARD_REQ 2 
#define MAX_NPC_REWARD_REQ_TOT (MAX_NPC_REWARDGROUP_REQ + MAX_NPC_REWARD_REQ) 

// about Req Item
#define MAX_NPC_REWARDGROUP_REQITEM 2
#define MAX_NPC_REWARD_REQITEM 2
#define	MAX_NPC_REWARD_REQITEM_TOT (MAX_NPC_REWARDGROUP_REQITEM + MAX_NPC_REWARD_REQITEM)

// 리워드 그룹타입 mijin 20071129
#define REWARD_GROUP_TYPE_SELECT 1 // 선택
#define REWARD_GROUP_TYPE_RANDOM 2 // 랜덤
#define REWARD_GROUP_TYPE_FIX 3 //고정

class CNPCRewardGroup 
{
public:
	CNPCRewardGroup();
	~CNPCRewardGroup(){;}

	int GetRewardInfoID(int iRewardInfoID[], int iSelectedRewardIndex = 0);

public:

	int				m_iRewardGroupID;
	int				m_iRewardGroupType;		//_RewardType
	int				m_iReqCount;
	REQUIRE_CMD		m_stReqCmd[MAX_NPC_REWARD_REQ]; //_Require1_Type ~ //_Require2_Value2
	int				m_iReqItemCount;
	CONSUME_ITEM	m_stReqItem[MAX_NPC_REWARDGROUP_REQITEM];
	int				m_iReqEly;		//_ReueireEly
	int				m_iRewardCount;
	NPC_REWARD		m_stReward[MAX_NPC_REWARD];

#ifdef __ADD_PVP
	int				m_iReqPpt;		//20071122 mijin require PVP포인트 추가
#endif
};

typedef struct _NPC_REWARD_INFO // NPC_EVENT_DETAIL.LDT
{
	int			iRewardID;
	ITEM		stRewardItem;	//_ItemID ~ //_ItemCount
	int			iRewardEly;		//_Ely
	int			iReqCount;
	REQUIRE_CMD	stReqCmd[MAX_NPC_REWARD_REQ]; //_Require1_Type ~ //_Require2_Value2
	int			iReqItemCount;
	CONSUME_ITEM stReqItem[MAX_NPC_REWARD_REQITEM];
	int			iReqEly;		//_ReueireEly

#ifdef __ADD_PVP
	int			iReqPpt;		//20071122 mijin _Require PVPPoint
#endif
}NPC_REWARD_INFO;


// npc manager
class CNPCManager
{
public :
	CNPCManager();
	~CNPCManager();
	
	typedef std::map<CHARID, CNPC* > NPC_LIST; // npc instance id, npc obj
	typedef std::map<int, NPC_TRADE > NPC_SHOP_LIST;
	typedef std::map<int, NPC_TRADE_ITEM* > NPC_SHOP_ITEM_LIST;
	typedef std::map<int, NPC_PORTAL* > NPC_PORTAL_LIST;
	typedef std::map<int, NPC_REWARD_INFO* > NPC_REWARD_INFO_LIST; // NPC_EVENT_DETAIL.LDT
	typedef std::map<int, CNPCRewardGroup* > NPC_REWARD_GROUP_LIST; //NPC_EVENT.LDT
    
	bool Init();

	int					GetPortalID(int iPortalGroupID, int iPortalIndex);
	CNPC*				GetNPCInfo(int iNpcID);
	NPC_TRADE*			GetShopInfo(int iShopID);
	NPC_TRADE_ITEM*		GetShopItem(int iPackageID);
	NPC_REWARD_INFO*	GetRewardInfo(int iRewardID);
	CNPCRewardGroup*	GetRewardGroup(int iRewardGroupID);

	NPC_SHOP_LIST		&GetShopList()		{ return m_ShopList;}
	NPC_PORTAL_LIST		&GetPortalList()	{ return m_NpcPortalList;}
	NPC_SHOP_ITEM_LIST	&GetShopItemList()	{ return m_ShopItemList;}
	NPC_LIST			&GetNPCList()		{ return m_NpcList;}

	bool				LoadNPCPortalLDT(TCHAR* pszDescriptor);
	bool				LoadNPCRewardGroupLDT(TCHAR* pszDescriptor); // NPC_EVENT.LDT
	bool				LoadNPCRewardLDT(TCHAR* pszDescriptor);			// NPC_EVENT_DETAIL.LDT

private :

	NPC_LIST			m_NpcList;
	NPC_PORTAL_LIST		m_NpcPortalList;
	NPC_SHOP_LIST		m_ShopList; 
	NPC_SHOP_ITEM_LIST	m_ShopItemList; 
	NPC_REWARD_GROUP_LIST	m_NpcRewardGroupList;
	NPC_REWARD_INFO_LIST    m_NpcRewardInfoList;

	static CNPCManager* m_pInstance;

public:
	static CNPCManager* GetInstance()
	{
		if(!m_pInstance)
		{
			if(!m_pInstance)
				m_pInstance = new CNPCManager;
		}
		return m_pInstance;
	}
};

#define GetNPCMgr() (CNPCManager::GetInstance())
