#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "./pet.h"
#include "./petmanager.h"
#include ".\petshop.h"
#include ".\petshopmanager.h"
#include "../LataleGameLogic/SkillManager.h"
#include "ConnectorGS2MS.h"
#include "../LataleGameLogic/petsspfoodmanager.h"

extern CConnectorGS2MS g_Connector2MS;

DEFINE_PACKET_PROC2(PET_CS_OPEN_PET_SHOP, pPC)
{
	UINT8	slotIndex	= 0;				//	摆摊宠物在装备栏的位置
	ITEMNO	itemNo		= 0;					//	摆摊宠物的物品编号

	char	szShopName[LEN_NAME];	//	商店的名称
	memset(szShopName, 0, sizeof(szShopName));

	UINT8	uShopStyle	= 0;				//	商店的装饰，待确定??????
	UINT8	uItemCount	= 0;				//	商品的数量				

	FM_SELLITEM items[MAX_SLOT];		//	物品的位置
	memset(items, 0, sizeof(items)); 
	TRASH_ITEM  trashItem[MAX_SLOT];	//	需要销毁的玩家身上的物品
	memset(trashItem, 0, sizeof(trashItem));

	GETVALUE(slotIndex);
	GETVALUE(itemNo);
	GETDATA(szShopName, LEN_NAME);
	GETVALUE(uShopStyle);
	GETVALUE(uItemCount);

	CPacketComposer packet(PET_SC_OPEN_PET_SHOP);
	

	if (pPC == NULL)
	{
		return ;
	}
	if (uItemCount > MAX_SLOT)
	{
		//	开商店的物品太多
		GLOBAL_STRING_ID errorID = 13001455;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	GETDATA(items, sizeof(items[0]) * uItemCount);

	CItem *pItemPet = pPC->GetItem(FIGURE_PET, slotIndex + 1);
	if (pItemPet == NULL)
	{
		GLOBAL_STRING_ID errorID = 13001453;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	CItemInfo *pItemInfoPet = GetItemInfoManager()->GetInfo(pItemPet->GetItemID());
	if (pItemInfoPet == NULL)
	{
		GLOBAL_STRING_ID errorID = 13001453;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	//	判断宠物是否过期
	if(0 < pItemInfoPet->m_iTimeType && 0 >= pItemPet->GetLifeTime())
	{
		GLOBAL_STRING_ID errorID = 13001473;	//	宠物已经过期，无法摆摊
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}

	//	====================检查玩家是否可以摆摊========================================
	if (pPC->IsBlock())
	{
		//	无法摆摊
		GLOBAL_STRING_ID errorID = 13001453;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (!pPC->CheckDoing(DOING_PLAY))
	{
		//	玩家不是在玩游戏，不可以摆摊
		GLOBAL_STRING_ID errorID = 13001457;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return;
	}

	if (pPC->IsDead())
	{
		//	玩家已经死亡，不可以摆摊
		GLOBAL_STRING_ID errorID = 13001453;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return;
	}
	
	UINT64 uiAction = ACTION_USERSHOP;
	if (!pPC->GetCoordPhysics()->IsActionChange(uiAction))
	{
		//	玩家非摆摊状态，无法摆摊
		GLOBAL_STRING_ID errorID = 13001453;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return;
	}

	FMINFO* pFMInfo = GetFreeMarketInfoList()->Find(uShopStyle);
	if (!pFMInfo)
	{
		//	版本的风格不存在，无法摆摊
		GLOBAL_STRING_ID errorID = 13001454;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return;
	}
	
	//if (pPC->CheckRequire(pFMInfo->arrRequire, pFMInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR)
	//{
	//	//	不满足要求
	//	return;
	//}

	FM_VIEWITEM itemsForView[MAX_SLOT];
	memset(itemsForView, 0, sizeof(itemsForView));

	//	检查玩家摆摊的物品,是否满足摆摊的要求
	for (int i = 0; i < uItemCount; i++)
	{
		if(FM_MIN_PRICE > items[i].stFM_Item.uiPrice
			|| MAX_MONEY < items[i].stFM_Item.uiPrice)
		{
			//	玩家的物品价格设置不对，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		ITEM stItem = {0,};
		CItem* pItem = pPC->GetItem(items[i].stInvenSlotInfo.ContainerType, items[i].stInvenSlotInfo.SlotIndex);
		if(!pItem)
		{
			//	商品不存在，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		if(!pItem->MakeITEM(&stItem))
		{
			//	无法生成物品，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		// 棵赴 酒捞袍沥焊客 牢亥狼 酒捞袍沥焊啊 鞍篮瘤 八荤
		if(stItem.iItemID != items[i].stFM_Item.uiItemID)
		{
			//	物品出错，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
		if(!pInfo)
		{
			//	商品信息不存在，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		// 酒捞袍八荤(飘饭捞靛啊瓷咯何八荤)
		if(!pInfo->CheckAvailable(ITEM_AVAILABLE_TRADE))
		{
			//	有商品无法交易，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		if(pInfo->m_iTimeType > 0)
		{
			//	物品有时间限制，不能摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		
		CContainer* pContainer = pPC->GetContainer(items[i].stInvenSlotInfo.ContainerType);
		if(!pContainer)
		{
			//	指定的物品所在的仓库类型不对，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		if(!pContainer->CheckAvailable(CONTAINER_AVAILABLE_TRADE))
		{
			//	该仓库栏的物品不可以交易，无法摆摊
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return;
		}

		//	客户端发送到服务器端的索引是从1开始的
		if (items[i].stFM_Item.bySlot > MAX_SLOT)
		{
			//	物品位置的设置错误
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return ;
		}
		int nSlotTemp = items[i].stFM_Item.bySlot;
		if (nSlotTemp - 1 < 0)
		{
			//	物品位置设置错误
			GLOBAL_STRING_ID errorID = 13001455;
			packet << errorID;
			SENDPACKET2(pPC, packet);
			return ;
		}
		itemsForView[items[i].stFM_Item.bySlot - 1].stItem		= stItem;
		itemsForView[items[i].stFM_Item.bySlot - 1].stFM_Item	= items[i].stFM_Item;	

		trashItem[items[i].stFM_Item.bySlot - 1].iContainerSlot.ContainerType	= items[i].stInvenSlotInfo.ContainerType;
		trashItem[items[i].stFM_Item.bySlot - 1].iContainerSlot.SlotIndex		= items[i].stInvenSlotInfo.SlotIndex;
		trashItem[items[i].stFM_Item.bySlot - 1].iCount							= pItem->GetStackNow();
	}

	//	检查是否存在相同itemNO的物品，如果存在，那么不让开店
	for (int i = 0; i < MAX_SLOT; ++i)
	{
		ITEMNO itemNo = itemsForView[i].stItem.iItemNo;
		if (itemNo == 0)
		{
			continue;
		}
		for (int j = 0; j < MAX_SLOT; ++j)
		{
			if (i == j)
			{
				continue;
			}
			ITEMNO itemNoCmp = itemsForView[j].stItem.iItemNo;
			if (itemNoCmp == 0)
			{
				continue;
			}
			if (itemNo == itemNoCmp)
			{
				GLOBAL_STRING_ID errorID = 13001456;
				packet << errorID;
				SENDPACKET2(pPC, packet);
				return ;
			}
		}
	}
	//	判断宠物的状态
	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		//	宠物不存在，无法开启宠物商店
		GLOBAL_STRING_ID errorID = 13001457;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	if (petAttr.m_nSSp < 100)
	{
		//	宠物不存在，无法开启宠物商店
		GLOBAL_STRING_ID errorID = 13001448;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (petAttr.m_ePetStatus != enum_pet_playing)
	{
		GLOBAL_STRING_ID errorID = 13001457;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	CItemInfo *pPetItemInfo = GetItemInfoManager()->GetInfo(petAttr.m_itemID);
	if (pPetItemInfo->m_uIsOldPet == 0)
	{
		GLOBAL_STRING_ID errorID = 13001458;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	t_Pet_Skill petSkill;
	petSkill.nSkillID		= 1004;
	petSkill.nSkillLevel	= 1;
	if (!pPet->IsLearnedSkill(petSkill))
	{
		GLOBAL_STRING_ID errorID = 13001451;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;		
	}
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) 
	{
		//	无法创建数据库操作，返回
		GLOBAL_STRING_ID errorID = 13001451;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}

	pMsg->Init(ITEM_SD_PET_OPEN_SHOP);
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << itemNo;
	*pMsg << g_ServerID;
	*pMsg << uShopStyle;
	pMsg->PushBack(szShopName, sizeof(szShopName));
	*pMsg << uItemCount;
	pMsg->PushBack(itemsForView, sizeof(itemsForView[0]) * MAX_SLOT);
	pMsg->PushBack(trashItem, sizeof(trashItem));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		GLOBAL_STRING_ID errorID = 13001451;
		packet << errorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	//	锁定玩家
	pPC->SetBlock();
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_GET_PET_SHOP_INFO, pPC)
{
	GU_ID shopGuid;
	GETVALUE(shopGuid);

	GLOBAL_STRING_ID errorStringID = 0;

	CPetShopManager* pPetShopManager = CPetShopManager::Instance();

	CPetShop *pPetShop = pPetShopManager->GetPetShopByGUID(shopGuid);
	if (pPetShop == NULL)
	{
		//	发送商店不存在的包
		errorStringID = 13001459;
		CPacketComposer packet(PET_SC_GET_PET_SHOP_INFO);
		packet << errorStringID;
		SENDPACKET2(pPC, packet);	
		return ;
	}
	bool bRes = pPetShop->EnterShop(pPC->GetCharID());
	if (!bRes)
	{
		errorStringID = 13001460;
		CPacketComposer packet(PET_SC_GET_PET_SHOP_INFO);
		packet << errorStringID;
		SENDPACKET2(pPC, packet);	
		return ;
	}
	FM_VIEWITEM fmViewItems[MAX_SLOT];
	memset(fmViewItems, 0, sizeof(fmViewItems));
	bRes = pPetShop->GetShopItems(fmViewItems);
	if (!bRes)
	{
		//	获取商品失败
		errorStringID = 13001461;
		CPacketComposer packet(PET_SC_GET_PET_SHOP_INFO);
		packet << errorStringID;
		SENDPACKET2(pPC, packet);	
		return ;
	}
	UINT32 uCount = MAX_SLOT;
	CPacketComposer packet(PET_SC_GET_PET_SHOP_INFO);
	packet << errorStringID;
	packet.PushBack(pPetShop->GetShopFram().szShopName, LEN_NAME);
	packet << uCount;
	packet.PushBack(fmViewItems, sizeof(fmViewItems));
	SENDPACKET2(pPC, packet);	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_ENTER_PET_SHOP, pPC)
{
	//GU_ID shopguid;
	//GETVALUE(shopguid);
	//CPetShopManager* pPetShopManager = CPetShopManager::Instance();
	//CPetShop *pPetShop = pPetShopManager->GetPetShopByGUID(shopguid);

	//GLOBAL_STRING_ID errorStringID = 0;
	//if (pPetShop == NULL)
	//{
	//	//	发送商店不存在的包	
	//	CPacketComposer packet(PET_SC_ENTER_PET_SHOP);
	//	errorStringID = 1;
	//	packet << errorStringID;
	//	SENDPACKET2(pPC, packet);
	//	return ;
	//}
	//bool bRes = pPetShop->EnterShop(pPC->GetCharID());
	//if (!bRes)
	//{
	//	errorStringID = 2;
	//}
	//CPacketComposer packet(PET_SC_ENTER_PET_SHOP);
	//packet << errorStringID;
	//SENDPACKET2(pPC, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_LEAVE_PET_SHOP, pPC)
{
	GU_ID shopguid;
	GETVALUE(shopguid);
	CPetShopManager* pPetShopManager = CPetShopManager::Instance();
	CPetShop *pPetShop = pPetShopManager->GetPetShopByGUID(shopguid);

	GLOBAL_STRING_ID errorStringID = 0;
	if (pPetShop == NULL)
	{
		errorStringID = 13001451;
		CPacketComposer packet(PET_SC_LEAVE_PET_SHOP);
		packet << errorStringID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	bool bRes = pPetShop->LeaveShop(pPC->GetCharID());
	if (!bRes)
	{
		errorStringID = 13001451;
	}
	CPacketComposer packet(PET_SC_LEAVE_PET_SHOP);
	packet << errorStringID;
	SENDPACKET2(pPC, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_BUY_ITEM, pPC)
{
	GU_ID	shopID			= 0;	//	商店编号
	UINT8	shopSlotIndex	= 0;	//	购买的位置
	FM_VIEWITEM viewItem;			//	购买商品的信息，用来检验用
	memset(&viewItem, 0, sizeof(viewItem));

	GETVALUE(shopID);
	GETVALUE(shopSlotIndex);
	GETDATA(&viewItem, sizeof(viewItem));

	CPacketComposer	packet(PET_SC_BUY_ITEM);

	if (pPC->IsBlock())
	{
		//	玩家锁定，无法购买
		GLOBAL_STRING_ID	iErrorID = 13001451;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	int nSlotIndex = shopSlotIndex;
	if (nSlotIndex > MAX_SLOT)
	{
		//	购买的位置不对
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (nSlotIndex - 1 < 0)
	{
		return ;
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
	}
	shopSlotIndex = shopSlotIndex - 1;
	CPetShopManager* pPetShopManager = CPetShopManager::Instance();
	CPetShop *pPetShop = pPetShopManager->GetPetShopByGUID(shopID);
	if (pPetShop == NULL)
	{
		//	商店不存在
		GLOBAL_STRING_ID	iErrorID = 13001459;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return ;
	}
	bool bSelledFlag = false;
	bool bRes = pPetShop->GetSelledFlag(shopSlotIndex, bSelledFlag);
	if (!bRes)
	{
		//	查询状态不成功
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return ;
	}
	if (bSelledFlag)
	{
		//	物品已经卖出
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return ;
	}
	FM_VIEWITEM viewItemTemp;
	memset(&viewItemTemp, 0, sizeof(viewItemTemp));
	bool bSuccess = pPetShop->GetShopItem(viewItemTemp, shopSlotIndex);
	if (!bSuccess)
	{
		//	数据获取不成功
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return;
	}
	if (viewItemTemp.stItem.iItemID == 0)
	{
		//	物品不存在
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return ;
	}
	if (viewItemTemp.stFM_Item.uiPrice > pPC->GetMoney())
	{
		//	金币不足
		GLOBAL_STRING_ID	iErrorID = 13001462;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return ;
	}
	
	//	计算物品应该放入玩家仓库的位置

	CItemInfo *pItem = GetItemInfoManager()->GetInfo(viewItemTemp.stItem.iItemID);
	if (pItem == NULL)
	{
		//	物品不存在
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return ;
	}
	//if (pPC->ReserveContainerSlotItem(1,  &itemForSell, &dbPcItem) != 1)
	//{
	//	//	保存位置不够，仓库满了
	//	GLOBAL_STRING_ID	iErrorID = 1;	//	是否购买成功	
	//	packet << iErrorID;
	//	SENDPACKET2(pPC, packet);

	//	return ;
	//}
	CContainer *pDestContainer = pPC->GetContainer((CONTAINER_TYPE)pItem->m_InventoryType);
	if(!pDestContainer)
	{
		GLOBAL_STRING_ID	iErrorID = 13001461;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	UINT8 uSlotIndex = pDestContainer->GetEmptySlot();
	if (uSlotIndex == 0)
	{
		GLOBAL_STRING_ID	iErrorID = 13001463;	//	仓库满了
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	//	锁定购买玩家
	pPC->SetBlock();

	CONTAINER_SLOT slot;
	slot.ContainerType	= (CONTAINER_TYPE)pItem->m_InventoryType;
	slot.SlotIndex		= uSlotIndex;
	//	投递购买的数据包到DB线程	
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		//	数据库操作不成功
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 13001451;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		return ;
	}
	pMsg->Init(ITEM_SD_PET_SHOP_BUY_ITEM);
	*pMsg << pPetShop->GetItemNo();
	*pMsg << viewItemTemp.stFM_Item.bySlot;
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << viewItemTemp.stFM_Item.uiPrice;
	*pMsg << (pPC->GetMoney() - viewItem.stFM_Item.uiPrice);
	pMsg->PushBack(&slot, sizeof(slot));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 13001451;	//	是否购买成功	
		packet << iErrorID;
		SENDPACKET2(pPC, packet);

		//	投递不成功
		return ;
	}
	//	投递成功，扣钱
	__int64 nDelMoney = 0 - viewItem.stFM_Item.uiPrice;
	CPCMain::AddMoney(pPC, nDelMoney);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_CLOSE_PET_SHOP, pPC)
{
	USERID  uID		= 0;		
	CHARID  charID	= 0;		
	ITEMNO  itemNo	= 0;			//	宠物的物品编号

	GETVALUE(uID);
	GETVALUE(charID);
	GETVALUE(itemNo);

	CPacketComposer packet(PET_SC_CLOSE_PET_SHOP);

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		GLOBAL_STRING_ID	iErrorID = 13001451;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}	

	if (pPC->IsBlock())
	{
		//	玩家锁定， 那么不能再关闭宠物商店
		GLOBAL_STRING_ID	iErrorID = 13001451;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;		
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	if (petAttr.m_ePetStatus != enum_pet_shop && petAttr.m_ePetStatus != enum_pet_shop_closing)
	{
		//	宠物不在
		GLOBAL_STRING_ID	iErrorID = 13001464;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}	
	//	投递购买的数据包到DB线程	
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		GLOBAL_STRING_ID	iErrorID = 13001451;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}

	pMsg->Init(ITEM_SD_CLOSE_PET_SHOP);
	*pMsg << pPet->GetPetAttr().m_ItemNo;
	*pMsg << (UINT8)enum_pet_shop_closing;
	*pMsg << pPC->GetCharID();

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		//	投递不成功
		GLOBAL_STRING_ID	iErrorID = 13001451;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}

	//	设置宠物商店为正在关闭中的状态
	//t_Pet_Attr petAttrTemp = pPet->GetPetAttr();
	//petAttrTemp.m_ePetStatus = enum_pet_shop_closing;
	//pPet->SetPetAttr(petAttrTemp);

	////	广播玩家的宠物信息给周围的玩家
	//CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
	//packetPetAttrToClient << pPC->GetGUID();
	//packetPetAttrToClient << (UINT8)petAttrTemp.m_nSlotIndex;
	//packetPetAttrToClient << petAttrTemp.m_ItemNo;
	//t_PetAttr_Info petAttrInfoToclient;
	//petAttrInfoToclient.exp = petAttrTemp.m_nExp;
	//petAttrInfoToclient.hp  = petAttrTemp.m_nHp;
	//petAttrInfoToclient.lv	= petAttrTemp.m_nLevel;
	//petAttrInfoToclient.sp	= petAttrTemp.m_nSp;
	//petAttrInfoToclient.ssp	= petAttrTemp.m_nSSp;
	//memcpy(petAttrInfoToclient.szPetName, petAttrTemp.m_szName, LEN_NAME);
	//petAttrInfoToclient.uPetStatus = petAttrTemp.m_ePetStatus;
	//petAttrInfoToclient.uStayServerID = petAttrTemp.m_nShopInServerID;
	//packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));

	//CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);

	//	设置玩家锁定状态, 正在进行关闭宠物商店的过程
	pPC->SetBlock();
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_LEARN_SKILL, pPC)
{
	CONTAINER_SLOT slot;
	ITEMNO itemNo = 0;
	int nSkillID = 0;
	int nBaseLevel = 0;

	GETDATA(&slot, sizeof(slot));
	GETVALUE(itemNo);
	GETVALUE(nSkillID);
	GETVALUE(nBaseLevel);

	CPacketComposer packetError(PET_SC_LEARN_SKILL);

	//	判断物品是否存在
	DBPCItem DBItem = {0,};
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // 肺弊甫 困窍咯 昏力登扁傈狼酒捞袍 沥焊甫 掘绢狄
	TRASH_ITEM tTrashItem = { slot, 1};

	// Item 八刘
	int nItemErrorID = 0;
	if(!pPC->MakeContainerItem(slot.ContainerType, slot.SlotIndex,&tSrcItem)) 
	{
		GLOBAL_STRING_ID errorID = ErrNotExistItem;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0)
	{	
		GLOBAL_STRING_ID errorID = ErrInvalidItem;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo )
	{
		GLOBAL_STRING_ID errorID = ErrInvalidItemInfo; // error
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 1)
	{
		GLOBAL_STRING_ID errorID = ErrNotExistEffect;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 2006.10.26 dhpark 蜡瓤扁埃 父丰 酒捞袍 荤侩阂啊
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime)
	{
		GLOBAL_STRING_ID errorID = ErrExpire;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 夸备炼扒
	if( pPC->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
	{
		GLOBAL_STRING_ID errorID = ErrCheckRequire;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// Buff 眉农
	if(!CPCMain::CheckBuff(pPC, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList))
	{
		GLOBAL_STRING_ID errorID = ErrCheckBuff;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 酿鸥烙
	if( !pPC->CheckCoolTime(pInfo->m_iCoolTimeID)) 
	{
		GLOBAL_STRING_ID errorID = ErrCheckCoolTime;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	//	设置好itemID
	//if (tSrcItem.Item.iItemID != 400000)
	//{
	//	nItemErrorID = ErrInvalidItem;
	//}
	if (nItemErrorID != 0)
	{
		GLOBAL_STRING_ID errorID = ErrInvalidItem;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	//	检查指定的只能是不是技能书上的技能
	if (pInfo->m_arrItemSkill[0].iSkillID != nSkillID)
	{
		GLOBAL_STRING_ID errorID = 13001466;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		GLOBAL_STRING_ID errorID =  13001465;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	CItemInfo *pPetItemInfo = GetItemInfoManager()->GetInfo(petAttr.m_itemID);
	if (pPetItemInfo == NULL)
	{
		GLOBAL_STRING_ID errorID = 13001442;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return;
	}
	if (pPetItemInfo->m_uIsOldPet == 0)		//	只有新宠物才可以学习技能
	{
		GLOBAL_STRING_ID errorID = 13001442;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	if (petAttr.m_ePetStatus != enum_pet_playing)
	{
		GLOBAL_STRING_ID errorID = 13001465;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	//	判断宠物是否过期
	CItem *pPetItem = pPC->GetItem(FIGURE_PET, petAttr.m_nSlotIndex);
	if (pPetItem == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001470;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return;
	}
	CItemInfo *pPetItemInfoTemp = GetItemInfoManager()->GetInfo(petAttr.m_itemID);
	if (pPetItemInfoTemp == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001470;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return;
	}
	if(0 < pPetItemInfoTemp->m_iTimeType && 0 >= pPetItem->GetLifeTime())
	{
		GLOBAL_STRING_ID errorID = 13001473;	//	宠物已经过期，无法摆摊
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	size_t sSkillCount = pPet->GetSkillCount();
	size_t sCanLearnSkillCount = 0;
	if (petAttr.m_nLevel >= 5 && petAttr.m_nLevel < 10)
	{
		sCanLearnSkillCount = 1;
	}
	else if (petAttr.m_nLevel >= 10 && petAttr.m_nLevel < 15)
	{
		sCanLearnSkillCount = 2;
	}
	else if (petAttr.m_nLevel >= 15 && petAttr.m_nLevel < 20)
	{
		sCanLearnSkillCount = 3;
	}
	else if (petAttr.m_nLevel >= 20)
	{
		sCanLearnSkillCount = 4;
	}

	if (sCanLearnSkillCount <= sSkillCount)
	{	
		//	目前学习的技能已经满了，无法再学习了
		GLOBAL_STRING_ID errorID = 13001440;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	
	CSkillManager* pSkillInstance = CSkillManager::GetInstance();

	CSkillInfo *pSkillInfo = pSkillInstance->GetSkillInfo(nSkillID);
	if (pSkillInfo == NULL)
	{
		//	要学习的技能不存在
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	t_Pet_Skill petSkill;
	petSkill.nSkillID		= pSkillInfo->m_iSkillID;
	petSkill.nSkillLevel	= pSkillInfo->m_iBaseSlv;

	if (pPetItemInfo->m_Kind < pSkillInfo->m_iRequirepet)
	{
		GLOBAL_STRING_ID errorID = 13001442;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	//pSkillInfo->m_iR
	if (pPet->IsLearnedSkill(petSkill))
	{
		//	已经学习的技能
		GLOBAL_STRING_ID errorID = 13001468;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	//	成功后，销毁物品
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
	if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
	if(!CPCMain::TrashItem(pPC, pInfo, &tTrashItem, iLogType, pInfo->m_bLog))
	{
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	CPCMain::SendPacket_TRASH(pPC,1,&tTrashItem);

	//	投递数据库事件，宠物学习技能
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	pMsg->Init(ITEM_SD_PET_LEARN_SKILL);
	*pMsg << pPC->GetCharID();
	*pMsg << petAttr.m_ItemNo;
	*pMsg << nSkillID;
	*pMsg << nBaseLevel;

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		//	投递不成功
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

}

DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_DISCARD_SKILL, pPC)
{
	ITEMNO	itemNo		= 0;
	int		nSkillID	= 0;			//	去掉技能的ID
	int		nBaseLevel	= 0;			//	去掉技能的等级

	GETVALUE(itemNo);
	GETVALUE(nSkillID);
	GETVALUE(nBaseLevel);

	CPacketComposer packetError(PET_SC_DISCARD_SKILL);

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001465;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	CItemInfo *pPetItemInfo = GetItemInfoManager()->GetInfo(petAttr.m_itemID);
	if (pPetItemInfo == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001451;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return;
	}
	if (pPetItemInfo->m_uIsOldPet == 0)		//	只有新宠物才可以放弃技能
	{
		GLOBAL_STRING_ID ErrorID = 13001442;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	if (petAttr.m_ePetStatus != enum_pet_playing)
	{
		GLOBAL_STRING_ID ErrorID = 13001465;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	t_Pet_Skill petSkill;
	petSkill.nSkillID = nSkillID;
	petSkill.nSkillLevel = nBaseLevel;

	if (!pPet->IsLearnedSkill(petSkill))
	{
		GLOBAL_STRING_ID ErrorID = 13001469;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		//	未学习，那么不能放弃
		return ;
	}

	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		GLOBAL_STRING_ID ErrorID = 13001451;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	pMsg->Init(ITEM_SD_PET_DISCARD_SKILL);
	*pMsg << pPC->GetCharID();
	*pMsg << itemNo;
	*pMsg << nSkillID;
	*pMsg << nBaseLevel;

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		//	投递不成功
		GLOBAL_STRING_ID ErrorID = 13001451;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_ADD_SSP, pPC)
{
	CONTAINER_SLOT slot;	//	现金道具的位置
	ITEMNO	itemNo;			//	宠物的编号

	GETDATA(&slot, sizeof(slot));
	GETVALUE(itemNo);

	CPacketComposer packetError(PET_SC_ADD_SSP);

	int nAddPoint = 0;
	if (pPC == NULL)
	{		
		return;
	}

	DBPCItem DBItem = {0,};
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // 肺弊甫 困窍咯 昏力登扁傈狼酒捞袍 沥焊甫 掘绢狄
	TRASH_ITEM tTrashItem = { slot, 1};
	//	检查物品是否存在
	int nItemErrorID = 0;
	if(!pPC->MakeContainerItem(slot.ContainerType, slot.SlotIndex,&tSrcItem)) 
	{
		GLOBAL_STRING_ID errorID = ErrNotExistItem;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0)
	{	
		GLOBAL_STRING_ID errorID = ErrInvalidItem;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo )
	{
		GLOBAL_STRING_ID errorID = ErrInvalidItemInfo; // error
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 1)
	{
		GLOBAL_STRING_ID errorID = ErrNotExistEffect;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 2006.10.26 dhpark 蜡瓤扁埃 父丰 酒捞袍 荤侩阂啊
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime)
	{
		GLOBAL_STRING_ID errorID = ErrExpire;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 夸备炼扒
	if( pPC->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
	{
		GLOBAL_STRING_ID errorID = ErrCheckRequire;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// Buff 眉农
	if(!CPCMain::CheckBuff(pPC, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList))
	{
		GLOBAL_STRING_ID errorID = ErrCheckBuff;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 酿鸥烙
	if( !pPC->CheckCoolTime(pInfo->m_iCoolTimeID)) 
	{
		GLOBAL_STRING_ID errorID = ErrCheckCoolTime;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}


	if (nItemErrorID != 0)
	{
		GLOBAL_STRING_ID errorID = 13001470;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	//	设置好itemID	
	nAddPoint = CPetSSpFoodManager::Instance()->GetPetFoodSsp(tSrcItem.Item.iItemID);
	if (nAddPoint == 0)
	{
		GLOBAL_STRING_ID errorID = 13001470;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)  // 宠物不存在
	{
		GLOBAL_STRING_ID errorID = 13001470;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	//	成功后，销毁物品
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
	if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
	if(!CPCMain::TrashItem(pPC, pInfo, &tTrashItem, iLogType, pInfo->m_bLog))
	{
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	CPCMain::SendPacket_TRASH(pPC,1,&tTrashItem);
	//	发送添加SSP的数据库操作
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	pMsg->Init(ITEM_SD_PET_ADD_ADDSSP);
	*pMsg << itemNo;
	*pMsg << nAddPoint;
	*pMsg << pPC->GetCharID();
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		//	投递不成功
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_CHANGE_NAME, pPC)
{
	CONTAINER_SLOT slot;	//	现金道具的位置
	ITEMNO itemNo;			//	宠物的编号
	char   szPetName[LEN_NAME];	//	宠物的新名称

	GETDATA(&slot, sizeof(slot));
	GETVALUE(itemNo);
	GETDATA(szPetName, LEN_NAME);

	if (pPC == NULL)
	{
		return;
	}

	CPacketComposer packetError(PET_SC_CHANGE_NAME);

	DBPCItem DBItem = {0,};
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // 肺弊甫 困窍咯 昏力登扁傈狼酒捞袍 沥焊甫 掘绢狄
	TRASH_ITEM tTrashItem = { slot, 1};
	//	检查物品是否存在
	int nItemErrorID = 0;
	if(!pPC->MakeContainerItem(slot.ContainerType, slot.SlotIndex,&tSrcItem)) 
	{
		GLOBAL_STRING_ID errorID = ErrNotExistItem;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0)
	{	
		GLOBAL_STRING_ID errorID = ErrInvalidItem;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo )
	{
		GLOBAL_STRING_ID errorID = ErrInvalidItemInfo; // error
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 1)
	{
		GLOBAL_STRING_ID errorID = ErrNotExistEffect;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 2006.10.26 dhpark 蜡瓤扁埃 父丰 酒捞袍 荤侩阂啊
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime)
	{
		GLOBAL_STRING_ID errorID = ErrExpire;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 夸备炼扒
	if( pPC->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
	{
		GLOBAL_STRING_ID errorID = ErrCheckRequire;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// Buff 眉农
	if(!CPCMain::CheckBuff(pPC, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList))
	{
		GLOBAL_STRING_ID errorID = ErrCheckBuff;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	// 酿鸥烙
	if( !pPC->CheckCoolTime(pInfo->m_iCoolTimeID)) 
	{
		GLOBAL_STRING_ID errorID = ErrCheckCoolTime;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}


	if (nItemErrorID != 0)
	{
		GLOBAL_STRING_ID errorID = 13001445;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	if (tSrcItem.Item.iItemID != 180130001)
	{
		GLOBAL_STRING_ID errorID = 13001445;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();

	if (petAttr.m_ePetStatus != enum_pet_playing)
	{
		//	宠物不在游戏状态，不让改名
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	//	判断宠物是否过期
	CItem *pPetItem = pPC->GetItem(FIGURE_PET, petAttr.m_nSlotIndex);
	if (pPetItem == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001470;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return;
	}
	CItemInfo *pPetItemInfo = GetItemInfoManager()->GetInfo(petAttr.m_itemID);
	if (pPetItemInfo == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001470;
		packetError << ErrorID;
		SENDPACKET2(pPC, packetError);
		return;
	}
	if(0 < pPetItemInfo->m_iTimeType && 0 >= pPetItem->GetLifeTime())
	{
		GLOBAL_STRING_ID errorID = 13001473;	//	宠物已经过期，无法摆摊
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}

	//	成功后，销毁物品
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
	if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
	if(!CPCMain::TrashItem(pPC, pInfo, &tTrashItem, iLogType, pInfo->m_bLog))
	{
		GLOBAL_STRING_ID errorID = 13001445;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	CPCMain::SendPacket_TRASH(pPC,1,&tTrashItem);

	memcpy(petAttr.m_szName, szPetName, LEN_NAME);
	pPet->SetPetAttr(petAttr);



	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg)
	{
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	pMsg->Init(ITEM_SD_PET_CHANGE_NAME);
	*pMsg << itemNo;
	pMsg->PushBack(petAttr.m_szName, sizeof(petAttr.m_szName));
	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		//	投递不成功
		GLOBAL_STRING_ID errorID = 13001451;
		packetError << errorID;
		SENDPACKET2(pPC, packetError);
		return ;
	}



	CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
	packetPetAttrToClient << pPC->GetGUID();
	packetPetAttrToClient << (UINT8)petAttr.m_nSlotIndex;
	packetPetAttrToClient << petAttr.m_ItemNo;
	t_PetAttr_Info petAttrInfoToclient;
	memset(&petAttrInfoToclient, 0, sizeof(petAttrInfoToclient));
	petAttrInfoToclient.exp = petAttr.m_nExp;
	petAttrInfoToclient.hp  = petAttr.m_nHp;
	petAttrInfoToclient.lv	= petAttr.m_nLevel;
	petAttrInfoToclient.sp	= petAttr.m_nSp;
	petAttrInfoToclient.ssp	= petAttr.m_nSSp;
	memcpy(petAttrInfoToclient.szPetName, petAttr.m_szName, LEN_NAME);
	petAttrInfoToclient.uPetStatus = petAttr.m_ePetStatus;
	petAttrInfoToclient.uStayServerID = petAttr.m_nShopInServerID;
	packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));
	SENDPACKET2(pPC, packetPetAttrToClient);
	CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(PET_CS_SHOUT, pPC)
{
	ITEMNO itemNo;		//	对应的宠物
	char   szContent[50];	//	喊话内容

	GETVALUE(itemNo);
	GETDATA(szContent, 50);

	
	if (pPC == NULL)
	{
		return;
	}
	CPacketComposer packetError(PET_SC_SHOUT);
	GU_ID guid= pPC->GetGUID();

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001470;
		packetError << guid;
		packetError << ErrorID;
		packetError << 0;
		SENDPACKET2(pPC, packetError);
		return;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	
	UINT8 uSlotIndex = (UINT8)petAttr.m_nSlotIndex;

	//	判断宠物是否过期
	CItem *pPetItem = pPC->GetItem(FIGURE_PET, uSlotIndex);
	if (pPetItem == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001470;
		packetError << guid;
		packetError << ErrorID;
		packetError << 0;
		SENDPACKET2(pPC, packetError);
		return;
	}
	CItemInfo *pPetItemInfo = GetItemInfoManager()->GetInfo(petAttr.m_itemID);
	if (pPetItemInfo == NULL)
	{
		GLOBAL_STRING_ID ErrorID = 13001470;
		packetError << guid;
		packetError << ErrorID;
		packetError << 0;
		SENDPACKET2(pPC, packetError);
		return;
	}
	if(0 < pPetItemInfo->m_iTimeType && 0 >= pPetItem->GetLifeTime())
	{
		GLOBAL_STRING_ID errorID = 13001473;	//	宠物已经过期，无法摆摊
		packetError << guid;
		packetError << errorID;
		packetError << 0;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	t_Pet_Skill petSkill;
	petSkill.nSkillID = 1005;
	petSkill.nSkillLevel = 1;
	if (!pPet->IsLearnedSkill(petSkill))
	{
		GLOBAL_STRING_ID ErrorID = 13001451;
		packetError << guid;
		packetError << ErrorID;
		packetError << uSlotIndex;		
		SENDPACKET2(pPC, packetError);
		return;
	}

	int nUseSSP = GET_GLOBAL_VALUE(LOGIC_VALUE_PET_SHOUT_USE_SSP);
	if (nUseSSP == 0)
	{
		nUseSSP = 20;
	}
	//	能量值不够，无法发送
	if (petAttr.m_nSSp < nUseSSP)
	{
		GLOBAL_STRING_ID ErrorID = 13001448;
		packetError << guid;
		packetError << ErrorID;
		packetError << uSlotIndex;
		SENDPACKET2(pPC, packetError);
		return ;
	}
	if (petAttr.m_ePetStatus == enum_pet_playing)
	{
		//	扣除能量值
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) 
		{
			GLOBAL_STRING_ID ErrorID = 13001451;
			packetError << guid;
			packetError << ErrorID;
			packetError << uSlotIndex;
			SENDPACKET2(pPC, packetError);
			return;
		}
		BYTE byType = 3;
		pMsg->Init(ITEM_SD_PET_DEDUCT_SSP);
		*pMsg << itemNo;
		*pMsg << nUseSSP;
		*pMsg << pPC->GetCharID();
		*pMsg << byType;

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			GLOBAL_STRING_ID ErrorID = 13001451;
			packetError << guid;
			packetError << ErrorID;
			packetError << uSlotIndex;
			SENDPACKET2(pPC, packetError);
			return;
		}

		GLOBAL_STRING_ID error = 0;

		CPacketComposer packet(PET_SC_SHOUT);
		packet << pPC->GetGUID();
		packet << error;
		packet << (UINT8)petAttr.m_nSlotIndex;
		packet.PushBack(szContent, sizeof(szContent)); 
		CPCMain::BroadCastPacket(pPC, packet);
	}
	else
	{
		//	向MGMT发送消息，在宠物摆摊的位置播放喊话的数据包
		CPacketComposer packet(GM_PET_SHOUT);
		packet << itemNo;
		packet.PushBack(szContent, sizeof(szContent));
		if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());
		}
	}
}
DEFINE_PACKET_END()