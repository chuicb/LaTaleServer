#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "PC.h"
#include "PCMain.h"
#include "PCManager.h"

#include "../LataleGameLogic/gamblemanagerch.h"
#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;

extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;
extern int g_iServerType;

//	温胜名 2008－9－22 购买百宝箱
DEFINE_PACKET_PROC2(GAMBLE_CS_GET_STATUS, pPC)
{
	CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
	if (pGambleManager == NULL)
	{
		return ;
	}
	if (!pGambleManager->IsInitialized())
	{
		return ;
	}
	UINT64 uGambleVersion = pGambleManager->GetGambleVersion();

	char szBuf[1024 * 2];
	memset(szBuf, 0, sizeof(szBuf));
	char* pszData = szBuf;

	UINT uCount = 0;
	unsigned short uFinished	= 0;

	for (UINT uIndex = 0; uIndex < GAMBLE_MAX; uIndex++)
	{
		t_Gamble_Info Info;
		pGambleManager->GetGambleInfo(uGambleVersion, uIndex, Info);

		t_Gamble_Status status;
		status.uGambleIndex		= uIndex;
		status.nBuyStep			= Info.nStep;
		status.itemID			= Info.itemID;
		status.uSetID			= Info.uSetID;

		memcpy(pszData + uCount * sizeof(t_Gamble_Status), &status, sizeof(t_Gamble_Status));
		uCount++;

		if (uCount * sizeof(t_Gamble_Status) > 2 * 1024 - sizeof(t_Gamble_Status) - 1)
		{
			CPacketComposer packet(GAMBLE_SC_GET_STATUS);
			packet << 0;
			if (uIndex + 1 == GAMBLE_MAX)
			{
				uFinished = 1;
			}
			packet << uFinished;
			packet << uGambleVersion;
			packet << pGambleManager->GetIsServerPoint();
			packet << uCount;
			packet.PushBack(szBuf, uCount * sizeof(t_Gamble_Status));
			SENDPACKET2(pPC, packet);

			uCount = 0;
			memset(szBuf, 0, sizeof(szBuf));
		}
	}
	if (uCount > 0)
	{
		uFinished = 1;
		CPacketComposer packet(GAMBLE_SC_GET_STATUS);		
		packet << 0;
		packet << uFinished;
		packet << uGambleVersion;
		packet << pGambleManager->GetIsServerPoint();
		packet << uCount;
		packet.PushBack(szBuf, uCount * sizeof(t_Gamble_Status));
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GAMBLE_CS_BUY, pPC)
{
	UINT64  gambleVersion			= 0;						//	版本号
	UINT32	uIndex					= GAMBLE_MAX;				//	位置
	CONTAINER_SLOT UsingItemPos		;	//	物品位置,CONTAINER_TYPE_INVALID表示用点卷购买
	ITEMNO	ItemNO					= 0;						//	物品的编号
	
	GETVALUE(gambleVersion);
	GETVALUE(uIndex);
	GETDATA(&UsingItemPos, sizeof(UsingItemPos));	
	GETVALUE(ItemNO);

	if(!pPC->CheckEmptySlotInInventory(1)) 
	{
		SC_ERROR("There is no EmptySlot In Some Inventory\n");
		//	发送消息，仓库已满
		CPacketComposer packet(GAMBLE_SC_BUY);
		GLOBAL_STRING_ID	iErrorID		= DEFAULT_ERROR_ID;
		UINT64				tgambleVersion	= gambleVersion;		//	版本号
		ITEMID				itemID			= 0;				
		unsigned short		usServerPoint	= 0;
		packet << iErrorID;
		packet << pPC->GetCharID();
		packet << tgambleVersion;
		packet << itemID;
		packet << usServerPoint;
		SENDPACKET2(pPC, packet);
		return ;
	}

	CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
	if (pGambleManager == NULL)
	{
		CPacketComposer packet(GAMBLE_SC_BUY);
		GLOBAL_STRING_ID	iErrorID		= 13001423;
		UINT64				tgambleVersion	= gambleVersion;		//	版本号
		ITEMID				itemID			= 0;				
		unsigned short		usServerPoint	= 0;
		packet << iErrorID;
		packet << pPC->GetCharID();
		packet << tgambleVersion;
		packet << itemID;
		packet << usServerPoint;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (!pGambleManager->IsInitialized())
	{
		CPacketComposer packet(GAMBLE_SC_BUY);
		GLOBAL_STRING_ID	iErrorID		= 13001423;
		UINT64				tgambleVersion	= gambleVersion;		//	版本号
		ITEMID				itemID			= 0;				
		unsigned short		usServerPoint	= 0;
		packet << iErrorID;
		packet << pPC->GetCharID();
		packet << tgambleVersion;
		packet << itemID;
		packet << usServerPoint;
		SENDPACKET2(pPC, packet);
		return ;
	}
	UINT64 uGambleVersion = pGambleManager->GetGambleVersion();
	if (gambleVersion != uGambleVersion)
	{
		//	发送数据包给客户端，百宝箱的版本号已经不对，需要更新百宝箱
		CPacketComposer packet(GAMBLE_SC_BUY);
		GLOBAL_STRING_ID	iErrorID		= 13001429;
		UINT64				tgambleVersion	= uGambleVersion;		//	版本号
		ITEMID				itemID			= 0;				
		unsigned short		usServerPoint	= 0;
		packet << iErrorID;
		packet << pPC->GetCharID();
		packet << tgambleVersion;
		packet << itemID;
		packet << usServerPoint;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (uIndex > GAMBLE_MAX)
	{
		//	购买的位置不对, 直接RETURN 
		CPacketComposer packet(GAMBLE_SC_BUY);
		GLOBAL_STRING_ID	iErrorID		= 13001426;
		UINT64				gambleVersion	= uGambleVersion;		//	版本号
		ITEMID				itemID			= 0;				
		unsigned short		usServerPoint	= 0;
		packet << iErrorID;
		packet << pPC->GetCharID();
		packet << gambleVersion;
		packet << itemID;
		packet << usServerPoint;
		SENDPACKET2(pPC, packet);
		return ;
	}
	t_Gamble_Info Info;
	pGambleManager->GetGambleInfo(uGambleVersion, uIndex, Info);
	if (Info.nStep > 0)
	{
		//	发送给客户端，该位置已经被购买
		CPacketComposer packet(GAMBLE_SC_BUY);
		GLOBAL_STRING_ID	iErrorID		= 13001427;
		UINT64				gambleVersion	= uGambleVersion;		//	版本号
		ITEMID				itemID			= 0;				
		unsigned short		usServerPoint	= 0;
		packet << iErrorID;
		packet << pPC->GetCharID();
		packet << gambleVersion;
		packet << itemID;
		packet << usServerPoint;
		SENDPACKET2(pPC, packet);
		return ;
	}
	//	判断玩家是否处于购买状态之下
	int nBuyStep = pPC->GetGambleInfo().GetBuyStep();
	if (nBuyStep > 0)
	{
		//	玩家的上一次购买还没有结束，不能进行下一次购买，给客户端发送消息
		CPacketComposer packet(GAMBLE_SC_BUY);
		GLOBAL_STRING_ID	iErrorID		= 13001428;
		UINT64				gambleVersion	= uGambleVersion;		//	版本号
		ITEMID				itemID			= 0;				
		unsigned short		usServerPoint	= 0;
		packet << iErrorID;
		packet << pPC->GetCharID();
		packet << gambleVersion;
		packet << itemID;
		packet << usServerPoint;
		SENDPACKET2(pPC, packet);
		return;
	}
	//	点卷购买
	if (UsingItemPos.ContainerType == CONTAINER_TYPE_INVALID)
	{
		//	判断点卷是否足够
		int nCash = pPC->GetCash();
		if (nCash < 300)
		{
			//	点卷不足，无法购买，发送给客户端
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= 13001424;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}
		//	发送购买消息给mgmt，玩家购买百宝箱		
		CPacketComposer packet(GM_GAMBLE_BUY);
		packet << g_WorldID;
		packet << g_ServerID;
		packet << gambleVersion;
		packet << pPC->GetCharID();
		packet << uIndex;
		packet.PushBack(&UsingItemPos, sizeof(UsingItemPos));
		packet << ItemNO;
        if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
		else
		{
			return ;
		}
		//	设置玩家的购买状态
		pPC->GetGambleInfo().SetBuyStep(1);
		pPC->GetGambleInfo().SetGambleIndex(uIndex);
		pPC->GetGambleInfo().SetGambleVersion(gambleVersion);		
	}
	//	道具购买
	else
	{
		DBPCItem DBItem = {0,};
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // 肺弊甫 困窍咯 昏力登扁傈狼酒捞袍 沥焊甫 掘绢狄
		TRASH_ITEM tTrashItem = { UsingItemPos, 1};

		//	错误内容
		LogicError leCurError = ErrNoError;
		// 甸绢柯单捞鸥 八刘
		if(!ItemNO) 
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrInvalidItem;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}
		// Item 八刘
		if(!pPC->MakeContainerItem(UsingItemPos.ContainerType, UsingItemPos.SlotIndex,&tSrcItem))
		{
			leCurError = ErrNotExistItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrNotExistItem;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}
		//	检查是不是百宝卷
		UINT32 uItemID = GET_GLOBAL_VALUE(41);
		if (uItemID != tSrcItem.Item.iItemID)
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrInvalidItem;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}

		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != ItemNO)
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrInvalidItem;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
		if(!pInfo )
		{
			leCurError = ErrInvalidItemInfo; // error
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrInvalidItemInfo;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}
		if(pInfo->m_Type != ITEM_TYPE_EVENT || pInfo->m_SubType != 0) 
		{
			leCurError = ErrNotExistEffect;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrNotExistEffect;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}

		// 2006.10.26 dhpark 蜡瓤扁埃 父丰 酒捞袍 荤侩阂啊
		if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime)
		{
			leCurError = ErrExpire;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrExpire;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}

		// 夸备炼扒
		if( pPC->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
		{
			leCurError = ErrCheckRequire;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrCheckRequire;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}

		// Buff 眉农
		if(!CPCMain::CheckBuff(pPC, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList))
		{
			leCurError = ErrCheckBuff;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrCheckBuff;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}

		// 酿鸥烙
		if( !pPC->CheckCoolTime(pInfo->m_iCoolTimeID))
		{
			leCurError = ErrCheckCoolTime;
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= ErrCheckCoolTime;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}
		if (leCurError == ErrNoError)
		{
			//	发送购买的消息给服务器端
			CPacketComposer packet(GM_GAMBLE_BUY);
			packet << g_WorldID;
			packet << g_ServerID;
			packet << gambleVersion;
			packet << pPC->GetCharID();
			packet << uIndex;
			packet.PushBack(&UsingItemPos, sizeof(UsingItemPos));
			packet << ItemNO;
			if(g_Connector2MS.IsConnected())
			{
				g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
			}
			else
			{
				return ;
			}
			//	设置好玩家的状态
			pPC->GetGambleInfo().SetBuyStep(1);
			pPC->GetGambleInfo().SetGambleIndex(uIndex);
			pPC->GetGambleInfo().SetGambleVersion(gambleVersion);		
		}
		else
		{
			//	玩家物品出错，发送消息给客户端
			CPacketComposer packet(GAMBLE_SC_BUY);
			GLOBAL_STRING_ID	iErrorID		= 13001425;
			UINT64				gambleVersion	= uGambleVersion;		//	版本号
			ITEMID				itemID			= 0;				
			unsigned short		usServerPoint	= 0;
			packet << iErrorID;
			packet << pPC->GetCharID();
			packet << gambleVersion;
			packet << itemID;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return ;
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GAMBLE_CS_ACCEPT_ITEM, pPC) // 玩家是否接受第一次购买的物品，如果不接受，那么启动第二次购买
{
	UINT64  gambleVersion = 0;		//	版本号
	UINT8	accept = 0;				//	是否接受第一次的商品	0为接受，1为不接受
	t_Gamble_Getted_Item  itemID;				//	第一次商品的ID
	memset(&itemID, 0, sizeof(itemID));
	CONTAINER_SLOT ContainerSlot;	//	物品位置,ContainerSlot.ContainerType为CONTAINER_TYPE_INVALID表示用点卷购买
	ITEMNO	ItemNO = 0;				//	物品的编号
	unsigned short usServerPoint = 0;

	GETVALUE(gambleVersion);
	GETVALUE(accept);
	GETDATA(&itemID, sizeof(itemID));
	GETDATA(&ContainerSlot, sizeof(ContainerSlot));
	GETVALUE(ItemNO);
	GETVALUE(usServerPoint);

	if (pPC->GetGambleInfo().GetBuyStep() < 3)
	{
		//	玩家没有进行第一次购买，为错误的数据包,直接返回
		return ;
	}
	if (accept == 0)
	{
		//	给玩家添加所得到的物品，返回
		t_Gamble_Getted_Item_Personal itemID = pPC->GetGambleInfo().GetItem();
		//	将物品添加到包裹中
		CPCMain::CheckGambleResultAndGiveItemToPC(pPC);


		//	更新百宝箱中的物品,发送消息给mgmt
		CPacketComposer packet(GM_GAMBLE_STATUS_UPDATE);
		packet << g_WorldID;
		packet << g_ServerID;
		packet << pPC->GetGambleInfo().GetGambleVersion();
		packet << pPC->GetGambleInfo().GetGambleIndex();
		packet << itemID.itemID;
		packet << pPC->GetGambleInfo().GetItemSet();
		packet.PushBack(pPC->GetName(), LEN_NAME);

		if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
		}
		UINT8 uAccept = 1;
		UINT8 uCount  = 1;
		GLOBAL_STRING_ID sID = 0;

		t_Gamble_Getted_Item acceptItem;
		acceptItem.itemID	= itemID.itemID;
		acceptItem.usCount	= itemID.uCount;
		acceptItem.uSetID	 = itemID.uSetID;

		CPacketComposer packetToClient(GAMBLE_SC_ACCEPT_ITEM);
		packetToClient << sID;
		packetToClient << uAccept;
		packetToClient.PushBack(&acceptItem,sizeof(acceptItem));
		SENDPACKET2(pPC, packetToClient);

		//	设置玩家的状态为未购买状态
		pPC->GetGambleInfo().ResetBuyStep();
	}
	else	//	玩家不同意第一次的奖品，继续抽奖
	{		
		int nRes = CPCMain::BuyGambleCHSecond(pPC, gambleVersion, pPC->GetGambleInfo().GetGambleIndex(), ContainerSlot, ItemNO, usServerPoint);
		if (nRes != 0)
		{
			//	第二次购买失败,发送消息给客户端

		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GAMBLE_CS_ENTER_GAMBLE, pPC)
{	
	CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
	if (pGambleManager == NULL)
	{
		// 百宝箱未开放，发送消息给客户端
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		packet << 13001423;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (!pGambleManager->IsInitialized())
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		packet << 13001423;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if(pPC->IsBlock())
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		GLOBAL_STRING_ID err = ErrInvalidBlocking;
		packet << err;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if(pPC->IsSetCounter(MASK(BATTLE))) 
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		GLOBAL_STRING_ID err = ErrIsBattle;
		packet << err;
		SENDPACKET2(pPC, packet);
		return ;		
	}
	if (PEERTYPE_SERVER_IDS == g_iServerType || PEERTYPE_SERVER_PS == g_iServerType)
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		GLOBAL_STRING_ID err = ErrInvalidDoing;
		packet << err;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (!pPC->CheckDoing(DOING_PLAY))
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		GLOBAL_STRING_ID err = ErrInvalidDoing;
		packet << err;
		SENDPACKET2(pPC, packet);
		return ;
	}
	CSynchMap *pMap = GetSynchManager()->GetSynchMap(pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetIndunID());
	if (pMap == NULL)
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		GLOBAL_STRING_ID err = ErrInvalidDoing;
		packet << err;
		SENDPACKET2(pPC, packet);
		return ;
	}
	if (!pMap->IsMapGroupType(GROUP_TYPE_CASH))	
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		GLOBAL_STRING_ID err = ErrInvalidDoing;
		packet << err;
		SENDPACKET2(pPC, packet);
		return ;
	}

	if (!pGambleManager->EnterGamble(pPC))
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		packet << 3;
		SENDPACKET2(pPC, packet);
		return ;
	}

	int nRes = CPCMain::FieldOutForCashShop(pPC);
	if (nRes != 0)
	{
		CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
		packet << 3;
		SENDPACKET2(pPC, packet);
		return ;
	}
	pPC->SetCounter(CASHSHOP_STATUS);
	pPC->SetDoing(DOING_CASHSHOP);

	if(0 < pPC->GetTeamID())
	{
		CPCMain::UpdateMemberForTeam(pPC);
	}

	CPacketComposer packet(GAMBLE_SC_ENTER_GAMBLE);
	packet << 0;
	SENDPACKET2(pPC, packet);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GAMBLE_CS_ACCEPT_SECOND_ITEM, pPC)
{
	ITEMID itemIDGetted = 0;
	GETVALUE(itemIDGetted);

	int nBuyStep = pPC->GetGambleInfo().GetBuyStep();
	if (nBuyStep < 5)
	{
		return ;
	}
	
	t_Gamble_Getted_Item_Personal itemIDInServer = pPC->GetGambleInfo().GetItemSecond();

	CPacketComposer packetToMgmt(GM_GAMBLE_STATUS_UPDATE);
	packetToMgmt << g_WorldID;
	packetToMgmt << g_ServerID;
	packetToMgmt << pPC->GetGambleInfo().GetGambleVersion();
	packetToMgmt << pPC->GetGambleInfo().GetGambleIndex();
	packetToMgmt << pPC->GetGambleInfo().GetItemSecond().itemID;
	packetToMgmt << pPC->GetGambleInfo().GetItemSetSecond();
	packetToMgmt.PushBack(pPC->GetName(), LEN_NAME);

	if (g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packetToMgmt.GetBuffer(), packetToMgmt.GetLength());
	}

	//将物品添加到玩家的包裹中去,现在不发，等玩家发送获取包的时候给玩家加入到仓库
	CPCMain::CheckGambleResultAndGiveItemToPC(pPC);
	//本次购买完成，清空玩家的状态,现在不重置，等玩家发送获取包的时候再重置
	pPC->GetGambleInfo().ResetBuyStep();

	//向玩家发送百宝箱的奖品所得
	GLOBAL_STRING_ID sID = 0;

	t_Gamble_Getted_Item acceptSecondItem;
	acceptSecondItem.itemID		= itemIDInServer.itemID;
	acceptSecondItem.usCount	= itemIDInServer.uCount;
	acceptSecondItem.uSetID		= itemIDInServer.uSetID;

	CPacketComposer packetToClient(GAMBLE_SC_ACCEPT_SECOND_ITEM);
	packetToClient << sID;
	packetToClient.PushBack(&acceptSecondItem,sizeof(acceptSecondItem));
	SENDPACKET2(pPC, packetToClient);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GAMBLE_CS_LEAVER_GAMBLE, pPC)
{
	CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
	if (pGambleManager == NULL)
	{
		return ;
	}
	bool bSuccess = pGambleManager->LeaveGamble(pPC);
	if (bSuccess)
	{
		CSynchMap* pSynchMapGroup = GetSynchManager()->GetSynchMap(pPC->GetStageID(), pPC->GetMapGroupID(), pPC->GetIndunID());
		if(!pSynchMapGroup)	return ;

		SynchRegionSet insight;
		pSynchMapGroup->CalcAroundRegions(pPC->GetRegionID(),insight,true);

		pPC->UnsetCounter(CASHSHOP_STATUS);
		OBJECT_LIST	vTemp = {0,};

		for(register int i=0;i<9;++i) 
		{
			// me == NAV_SC_INSIGHT==> aroundObjects
			if(insight.elements[i]>0)
			{
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_AVATAR,vTemp);
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MOB_FIRST,vTemp);
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_MAPEVENT_FIRST,vTemp);
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_LOOTING_BAG,vTemp);
#ifdef __ADD_CHATROOM
				pSynchMapGroup->GetBelongedObjects(insight.elements[i],CLASS_ID_CHATROOM_OBJECT,vTemp);
#endif

				if(!vTemp.empty())
				{
					pPC->SendInsightPacket2(pPC->GetSocketContext(),vTemp,pPC->GetID());
					vTemp.clear();
				}
			}
		}
		pPC->SetDoing(DOING_PLAY);
		if(0 < pPC->GetTeamID())
		{
			CPCMain::UpdateMemberForTeam(pPC);
		}
		CPacketComposer packet(GAMBLE_SC_LEAVER_GAMBLE);
		packet << 0;
		SENDPACKET2(pPC, packet);
	}
	else
	{
		CPacketComposer packet(GAMBLE_SC_LEAVER_GAMBLE);
		packet << 1;
		SENDPACKET2(pPC, packet);		
	}
}	
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GAMBLE_CS_GET_NAME, pPC)
{
	UINT64 uGambleVersion = 0;
	UINT32 uIndex = GAMBLE_MAX + 1;

	GETVALUE(uGambleVersion);
	GETVALUE(uIndex);
	CGambleManagerCH *pGambleManager = CGambleManagerCH::Instance();
	if (pGambleManager == NULL)
	{
		return ;
	}
	t_Gamble_Info gInfo;
	int nRes = pGambleManager->GetGambleInfo(uGambleVersion, uIndex, gInfo);
	if (nRes != 0)
	{
		return ;
	}
	if (gInfo.nStep < 1)
	{
		return ;
	}
	CPacketComposer packet(GAMBLE_SC_GET_NAME);
	packet << uIndex;
	char    szName[LEN_NAME + 1];
	memset(szName, 0, sizeof(szName));
	memcpy(szName, pGambleManager->m_GambleName[uIndex].szName, LEN_NAME);
	packet.PushBack(szName, sizeof(szName));
	SENDPACKET2(pPC, packet);
}	
DEFINE_PACKET_END()