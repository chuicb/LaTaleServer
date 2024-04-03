#pragma once 

#include "PacketID.h"
#include "ItemStruct.h"

#define LOOT_ITEM_TOTAL_PROB			1000000
#define LOOT_ITEM_SET_TOTAL_PROB		1000000
#define LOOT_MONEY_TOTAL_PROB			1000000

class CLoot
{
public:

	CLoot();
	~CLoot();


	int m_iMobID;

	// °æÇèÄ¡
	int m_iExp; //

	// µ·
	int m_iProbMoney;
	int m_iMinMoney;
	int m_iMaxMoney;

	// ¾ÆÀÌÅÛ

	ITEM_PROB		m_LootingItem[MAX_LOOT_ITEM];
	ITEM_SET_PROB	m_LootingItemSet[MAX_LOOT_ITEM_SET];
	
	int				m_ProbItemRare[MAX_ITEM_RARE][PROBABILITY_MAX]; // 0: È®·ü 1: ´©Àû È®·ü
	//int				m_iMaxOptLvLimit;


	UINT8 GetLootingItem(ITEM_DATA LootingItemList[], int iItemLootProbRatio, int iFetigueRatio, int iItemRareProbRatio);
	UINT8 GetItemRare(ITEMID iItemID, int iItemRareProbRatio); // rare 
	int GetLootingMoney();
	int GetExp();
	bool SetProbAcc(int i);
	bool IsValid();

	void Reset();
};