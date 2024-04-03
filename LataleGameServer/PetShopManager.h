#pragma once
#include "./petshop.h"

#include "GlobalDefines_Share.h"
#include "MemoryPoolEx.h"

#include "BaseEntity.h"
#include "../LataleGameLogic/DynamicObjectManager.h"

class CPetShopManager
{
public:
	CPetShopManager(void);
	~CPetShopManager(void);
public:
	static CPetShopManager* Instance()
	{
		if (g_pPetShopManager == NULL)
		{
			g_pPetShopManager = new CPetShopManager();
		}
		return g_pPetShopManager;
	}
private:
	static CPetShopManager* g_pPetShopManager;

public:
	bool AddPetShop(USERID userID, CHARID charID, ITEMNO itemNo, ITEMID itemID, int nLevel, t_Pet_Shop_Pos& ShopPos, t_Pet_Shop_Frame& Frame, FM_VIEWITEM items[], UINT8 uItemCount, int nSSP, char szPetName[LEN_NAME], char szCharName[LEN_NAME]);
	bool ClosePetShop(ITEMNO m_itemNo);
	bool ClosePetShop(GU_ID guid);

	void Process();
public:
	CPetShop* GetPetShopByGUID(GU_ID guid);
	CPetShop* GetPetShopByItemNo(ITEMNO itemNo);
private:
	map<GU_ID, CPetShop*> m_pPetShopManager;
	map<ITEMNO, CPetShop*> m_pPetShopManagerForItemID;
};
