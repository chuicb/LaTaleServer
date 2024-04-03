#pragma once

#include "../LataleGameLogic/MobManager2.h"

class SPLDTManager;

class CLDPLoader
{
public:
	CLDPLoader(void);
	virtual ~CLDPLoader(void);

	bool Init();
	// 2007.06.07 dhpark Init() 捞饶俊 结具窃.
	SPLDTManager* GetLDTManager() { return m_pLDTManager; }


	bool LoadLDT(TCHAR* pszDescriptor);

	bool LoadMapEventLDT(TCHAR* pszDescriptor);				// RES_FNAME_LDT_MAP_EVENT
	//bool LoadEventPortalLDT(TCHAR* pszDescriptor);			// RES_FNAME_LDT_EVENT_PORTAL
	bool LoadMobLootLDT(TCHAR* pszDescriptor);				// RES_FNAME_LDT_MOBLOOT
	bool LoadItemSetDecisionLDT(int iOrder, TCHAR* pszDescriptor);	// RES_FNAME_LDT_ITEMSET_A/B
	bool LoadItemSetLDT(TCHAR* pszDescriptor);				// RES_FNAME_LDT_ITEMSET
	bool LoadNPCTradeLDT(TCHAR* pszDescriptor);				// RES_FNAME_LDT_NPCTRADE
	bool LoadNPCTradeItemLDT(TCHAR* pszDescriptor);				// RES_FNAME_LDT_NPCTRADE_DETAIL
	bool LoadNPCLDT(TCHAR* pszDescriptor);					// RES_FNAME_LDT_NPC
	
	bool LoadEXPERIENCE(TCHAR* pszDescriptor);				// RES_FNAME_LDT_EXPERIENCE
	bool LoadStatLv(TCHAR* pszDescriptor);					// RES_FNAME_LDT_StatLv
	bool LoadEffectStatus(TCHAR* pszDescriptor);			// RES_FNAME_LDT_EffectStatus
	bool LoadItemInfo(TCHAR* pszDescriptor);				// RES_FNAME_LDT_ITEM_CLUSTER
	bool LoadItemEnchant(TCHAR* pszDescriptor);				// RES_FNAME_LDT_ITEM_ENCHANT
	bool LoadItemUpgrade(TCHAR* pszDescriptor);				// RES_FNAME_LDT_ITEM_UPGRADE
	bool LoadItemOptKindGroup(TCHAR* pszDescriptor);		//RES_FNAME_LDT_ITEMOPT_KIND_GROUP
	bool LoadItemOptGroupList(TCHAR* pszDescriptor);		//RES_FNAME_LDT_ITEMOPT_GROUP_LIST
	bool LoadItemOptInfo(TCHAR* pszDescriptor);				//RES_FNAME_LDT_ITEM_OPTION
	bool LoadGiftInfo(TCHAR* pszDescriptor);				//RES_FNAME_LDT_GIFT

	bool LoadSkillInfo(TCHAR* pszDescriptor);				// RES_FNAME_LDT_SKILL
	bool LoadMotionInfo(TCHAR* pszDescriptor);				// RES_FNAME_LDT_MOTION_STATUS
	bool LoadKnockBackInfo(TCHAR* pszDescriptor);			// RES_FNAME_LDT_KNOCKBACK
	bool LoadTitleInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_TITLEINFO
	bool LoadQuestInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_QUESTINFO
	bool LoadQuestRewardInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_QUESTREWARDINFO
	bool LoadQuestDropItemInfoList(TCHAR* pszDescriptor);	// RES_FNAME_LDT_QUEST_DROP_ITEM
	bool LoadQuestGroupList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_QUESTGROUP
	bool LoadMobLvFactorList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_MOBLVFACTOR
	bool LoadTeamFactorList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_TEAMFACTOR
	bool LoadTeamLvFactorList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_TEAMLVFACTOR

	bool LoadMOBMotionInfo(TCHAR* pszDescriptor);			// RES_FNAME_LDT_MOB_MOTION_STATUS

	bool LoadMOBBase(TCHAR* pszDescripter,MOBInfo* pMobInfoList,int nMaxCount,int& nCount);						// RES_FNAME_LDT_MOBBASE
	bool LoadMOBArrange(TCHAR* pszDescripter,MOBArrangeInfo* pMobArrnageInfoList,int maxCount,int& nCount);		// RES_FNAME_LDT_MOBARRANGE
	bool LoadMOBAITable(TCHAR* pszDescripter, MOBAI_TABLE* pkMOBAITableList, int iMaxCount, int& iCount);
	bool LoadMOBAIAttackTable(TCHAR* pszDescripter, std::map< int, MOBAI_ATTACK_INFO >& mAttackTableList);
	bool LoadLOGINEVENT(TCHAR* pszDescripter);

	bool LoadCashShop(TCHAR* pszDescripter);				// RES_FNAME_LDT_CASH_SHOP
	bool LoadBeautyShop(TCHAR* pszDescripter);				// RES_FNAME_LDT_BEAUTY_SHOP
	bool LoadFreeMarketInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_USER_SHOP
	bool LoadWayPointInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_WAY_POINT
	bool LoadItemAddTimeInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_ITEMADDTIMEINFO
	bool LoadGuildInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_GUILDINFO
	bool LoadIndunInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_INDUNINFO
	bool LoadGuildAuthorityInfoList(TCHAR* pszDescriptor);	// RES_FNAME_LDT_GUILDAUTHORITYINFO
	bool LoadCropInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_CROPINFO
	bool LoadBoosterInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_BOOSTERINFO
	bool LoadIndunMissionInfoList(TCHAR* pszDescriptor);	// RES_FNAME_LDT_INDUNMISSIONINFO
	bool LoadRecallInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_RECALLINFO
	bool LoadGuildMarkInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_GUILDMARKINFO
	bool LoadPVPIndunInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_PVPINDUNINFO
	bool LoadPVPPointInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_PVPPOINTINFO
	bool LoadBugleInfoList(TCHAR* pszDescriptor);			// RES_FNAME_LDT_BUGLE

	//	温胜名 快速购买，2008－8－26
	bool LoadQuickBuyInfoList(TCHAR* pszDescriptor);
	// add by zjp 2008-09-05
	bool LoadEffectItemInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_EFFECTITEM
	// add by zjp 2008-10-22
	bool LoadMailNotifyList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_MAILNOTIFY

	//	温胜名 新百宝箱系统 2008－10－9, 百宝箱物品列表
	bool LoadGambleItem(TCHAR* pszDescriptor);				// DATA/LDT/PRIZE_LIST.LDT
	// 温胜名 新百宝箱系统 2008－10－9, 百宝箱各物品的概率	   
	bool LoadGambleItemProbability(TCHAR* pszDescriptor);   // DATA/LDT/PRIZE_DETAIL.LDT
	//	百宝箱奖品集合
	bool LoadGambleItemSet(TCHAR* pszDescriptor);
	// add by zjp 2008-11-17
	bool LoadMapInfo(TCHAR* pszDescriptor);					// RES_FNAME_LDT_MAP_INFO
	bool LoadServerNoticeList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_SERVERNOTICE
	// add by zjp 2008-11-25
	bool LoadUpgradeJewInfoList(TCHAR* pszDescriptor);		// RES_FNAME_LDT_SERVERNOTICE

	bool LoadPetFood(TCHAR* pszDescriptor);
	bool LoadPetLevel(TCHAR* pszDescriptor);
private:
	SPLDTManager* m_pLDTManager;
};

/*

#include "../LataleMapLoader/SPResourceDef.h"
#include "../LataleMapLoader/LDPLoader.h"

bool Load()
{
	CLDPLoader loader;
	loader.Init();
	loader.LoadLDT(RES_FNAME_LDT_LOGINSERVER_INFO);
}

*/