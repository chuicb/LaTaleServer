#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"

#include "pcmain.h"

#include "ConnectorGS2MS.h"
extern CConnectorGS2MS g_Connector2MS;
extern WORLD_ID g_WorldID;
extern SERVER_ID g_ServerID;

//	2008-9-17 购买百宝箱， 温胜名
int CPCMain::BuyGambleCH(CPC *pPC, UINT64 uGambleVersion, UINT uIndex, CONTAINER_SLOT& UsingItemPos, ITEMNO& iUsingItemNo, unsigned short usServerPoint)
{
	if (pPC == NULL)
	{
		return -1;
	}
	//	发送扣费信息， 或者直接扣除道具
	if (UsingItemPos.ContainerType != CONTAINER_TYPE_INVALID)	//	扣道具
	{
		DBPCItem DBItem = {0,};
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // 肺弊甫 困窍咯 昏力登扁傈狼酒捞袍 沥焊甫 掘绢狄
		TRASH_ITEM tTrashItem = { UsingItemPos, 1};

		//	错误内容
		LogicError leCurError = ErrNoError;
		// 甸绢柯单捞鸥 八刘
		if(!iUsingItemNo) 
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}
		// Item 八刘
		if(!pPC->MakeContainerItem(UsingItemPos.ContainerType, UsingItemPos.SlotIndex,&tSrcItem))
		{
			leCurError = ErrNotExistItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}

		//	检查是不是百宝卷
		UINT32 uItemID = GET_GLOBAL_VALUE(41);
		if (uItemID != tSrcItem.Item.iItemID)
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}

		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != iUsingItemNo)
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
		if(!pInfo )
		{
			leCurError = ErrInvalidItemInfo; // error
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}
		if(pInfo->m_Type != ITEM_TYPE_EVENT || pInfo->m_SubType != 0) 
		{
			leCurError = ErrNotExistEffect;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}

		// 2006.10.26 dhpark 蜡瓤扁埃 父丰 酒捞袍 荤侩阂啊
		if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime)
		{
			leCurError = ErrExpire;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}

		// 夸备炼扒
		if( pPC->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
		{
			leCurError = ErrCheckRequire;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}

		// Buff 眉农
		if(!CheckBuff(pPC, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList))
		{
			leCurError = ErrCheckBuff;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}

		// 酿鸥烙
		if( !pPC->CheckCoolTime(pInfo->m_iCoolTimeID))
		{
			leCurError = ErrCheckCoolTime;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}
		if (leCurError == ErrNoError)
		{
			//	扣除物品，生成玩家的奖品
			int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
			if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
			if(!TrashItem(pPC, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) 
			{
				//	物品发生变化，不对 ,给客户端发送错误的信息包,向mgmt服务器发送取消购买的包
				unsigned short usServerPoint = 0;
				CPacketComposer packet(GAMBLE_SC_BUY);
				packet << ErrInvalidItem;
				packet << pPC->GetCharID();
				packet << uGambleVersion;
				packet << 0;
				packet << usServerPoint;
				SENDPACKET2(pPC, packet);
				//	设置玩家为未购买状态
				pPC->GetGambleInfo().ResetBuyStep();
				return -1;
			}
			pPC->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);
	

			CPCMain::SendPacket_TRASH(pPC, 1, &tTrashItem); 

			//	已经扣费，设置为已经扣费，但是没有生成物品
			pPC->GetGambleInfo().SetGambleVersion(uGambleVersion);
			pPC->GetGambleInfo().SetGambleIndex(uIndex);
			pPC->GetGambleInfo().SetBuyStep(2);
			
			//	增加玩家的购买的次数
			pPC->GetGambleInfo().IncrementBuyCount(1);

			t_Gamble_Getted_Item_Personal	getteditemID;
			memset(&getteditemID, 0, sizeof(getteditemID));

			pPC->GetGambleInfo().GenerateItemID(getteditemID, pPC->GetGambleInfo().GetBuyCount(), usServerPoint == 1 ? 1 :0);

			//	设置玩家的购买的状态，
			pPC->GetGambleInfo().SetBuyStep(3);		//	购买已经付费并且生成了第一个物品
			pPC->GetGambleInfo().SetItemID(getteditemID);	//	设置奖励物品

			t_Gamble_Getted_Item gettedItemForBuy;
			memset(&gettedItemForBuy, 0, sizeof(gettedItemForBuy));
			gettedItemForBuy.itemID		= getteditemID.itemID;
			gettedItemForBuy.usCount	= getteditemID.uCount;
			gettedItemForBuy.uSetID		= getteditemID.uSetID;

			//	向玩家发送百宝箱的奖品所得
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << 0;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet.PushBack(&gettedItemForBuy, sizeof(gettedItemForBuy));
			packet << usServerPoint;
			UINT8 uCount = 8;
			packet << uCount;
			for (UINT8 uIndex = 0; uIndex < uCount; ++uIndex)
			{
				t_Gamble_Getted_Item_Personal itemTempID;
				pPC->GetGambleInfo().GetSecondItemID(uIndex, itemTempID);

				t_Gamble_Getted_Item itemGettedTemp;
				itemGettedTemp.itemID	= itemTempID.itemID;
				itemGettedTemp.usCount	= itemTempID.uCount;
				itemGettedTemp.uSetID	= itemTempID.uSetID;

				packet.PushBack(&itemGettedTemp, sizeof(itemGettedTemp));
			}
			SENDPACKET2(pPC, packet);
			//	是否需要广播节点奖励
			if (usServerPoint == 1)
			{

			}
			return 0;
		}
		else		// 物品不存在，那么发送错误消息
		{
			//	给客户端发送错误消息
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}
	}
	else	//	扣费
	{
		int  nNeedMoney = 300;		//	目前假设只要300块

		if (pPC->GetCash() < nNeedMoney)
		{
			//	给客户端发送点卷不足的消息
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
			return -1;
		}
		
		//	处理扣除点卷的工作
		char  szData[1024];
		memset(szData, 0, sizeof(szData));
		char *pData		= szData;
		UINT uSize		= 0;

		t_Cash_Direct_Buy_Doing cdbd;
		memset(&cdbd, 0, sizeof(cdbd));
		cdbd.enumDoingType = DOING_BUY_GAMBLE_FIRST;
		
		memcpy(pData, &cdbd, sizeof(cdbd));
		pData += sizeof(cdbd);
		uSize += sizeof(cdbd);

		//	暂时不要了
		//UINT32 charID = pPC->GetCharID(); 
		//memcpy(pData, &charID, sizeof(charID));
		//pData += sizeof(charID);
		//uSize += sizeof(charID);

		//TCHAR* pName = pPC->GetName();
		//memcpy(pData, pName, LEN_NAME);
		//pData += LEN_NAME;
		//uSize += LEN_NAME;
		
		memcpy(pData, &uGambleVersion, sizeof(uGambleVersion));
		pData += sizeof(uGambleVersion);
		uSize += sizeof(uGambleVersion);

		memcpy(pData, &uIndex, sizeof(uIndex));
		pData += sizeof(uIndex);
		uSize += sizeof(uIndex);

		memcpy(pData, &usServerPoint, sizeof(usServerPoint));
		pData += sizeof(usServerPoint);
		uSize += sizeof(usServerPoint);

		cdbd.uFollowingDataLen = uSize - sizeof(cdbd);
		memcpy(szData, &cdbd, sizeof(cdbd));
		int nResult = CPCMain::PROC_CASHSHOP_CS_DIRECT_BUY(pPC, nNeedMoney, 0, szData, uSize, 0, NULL);
		if (nResult == 0)
		{
			//	设置玩家购买状态
			pPC->GetGambleInfo().SetGambleVersion(uGambleVersion);
			pPC->GetGambleInfo().SetGambleIndex(uIndex);
			pPC->GetGambleInfo().SetBuyStep(1);		//	只是购买，但是还没有付费			
		}
		else
		{
			//	给客户端发送错误信息			
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << DEFAULT_ERROR_ID;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			//	设置玩家为未购买状态
			pPC->GetGambleInfo().ResetBuyStep();
			return -1;
		}        
	}
	return 0;
}
int CPCMain::BuyGambleCHSecond(CPC *pPC, UINT64 uGambleVersion, UINT uIndex, CONTAINER_SLOT& UsingItemPos, ITEMNO& iUsingItemNo, unsigned short usServerPoint)
{
	if (pPC == NULL)
	{
		return -1;
	}
	if (UsingItemPos.ContainerType != CONTAINER_TYPE_INVALID)	//	扣道具
	{
		DBPCItem DBItem = {0,};
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // 肺弊甫 困窍咯 昏力登扁傈狼酒捞袍 沥焊甫 掘绢狄
		TRASH_ITEM tTrashItem = { UsingItemPos, 1};

		//	错误内容
		LogicError leCurError = ErrNoError;
		// 甸绢柯单捞鸥 八刘
		if(!iUsingItemNo) 
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}
		// Item 八刘
		if(!pPC->MakeContainerItem(UsingItemPos.ContainerType, UsingItemPos.SlotIndex,&tSrcItem))
		{
			leCurError = ErrNotExistItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}
		//	检查是不是百宝卷
		UINT32 uItemID = GET_GLOBAL_VALUE(41);
		if (uItemID != tSrcItem.Item.iItemID)
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}

		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != iUsingItemNo)
		{
			leCurError = ErrInvalidItem;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
		if(!pInfo )
		{
			leCurError = ErrInvalidItemInfo; // error
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}
		if(pInfo->m_Type != ITEM_TYPE_EVENT || pInfo->m_SubType != 0) 
		{
			leCurError = ErrNotExistEffect;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}

		// 2006.10.26 dhpark 蜡瓤扁埃 父丰 酒捞袍 荤侩阂啊
		if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime)
		{
			leCurError = ErrExpire;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}

		// 夸备炼扒
		if( pPC->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
		{
			leCurError = ErrCheckRequire;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}

		// Buff 眉农
		if(!CheckBuff(pPC, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList))
		{
			leCurError = ErrCheckBuff;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}

		// 酿鸥烙
		if( !pPC->CheckCoolTime(pInfo->m_iCoolTimeID))
		{
			leCurError = ErrCheckCoolTime;
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}
		if (leCurError == ErrNoError)
		{
			//	扣除物品，生成玩家的奖品
			int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
			if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
			if(!TrashItem(pPC, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) 
			{
				//	物品发生变化，不对 ,给客户端发送错误的信息包
				unsigned short usServerPoint = 0;
				CPacketComposer packet(GAMBLE_SC_BUY);
				packet << ErrInvalidItem;
				packet << pPC->GetCharID();
				packet << uGambleVersion;
				packet << 0;
				packet << usServerPoint;
				SENDPACKET2(pPC, packet);
				return -1;
			}
			pPC->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);
	
			CPCMain::SendPacket_TRASH(pPC, 1, &tTrashItem); 

			pPC->GetGambleInfo().SetGambleVersion(uGambleVersion);
			pPC->GetGambleInfo().SetGambleIndex(uIndex);
			pPC->GetGambleInfo().SetBuyStep(4);		//	购买已经付费,但是未生成第二个物品

			t_Gamble_Getted_Item_Personal	getteditemID;
			getteditemID = pPC->GetGambleInfo().GetItemSecond();
			//	pPC->GetGambleInfo().GenerateItemID(getteditemID, pPC->GetGambleInfo().GetBuyCount(), usServerPoint == 1 ? 1 :0);

			//	设置玩家的购买的状态，
			pPC->GetGambleInfo().SetBuyStep(5);		//	购买已经付费并且生成了第二个物品
			pPC->GetGambleInfo().SetItemIDSecond(getteditemID);	//	设置奖励物品


			//	发送第二此的物品
			UINT8 uAccept = 2;
			UINT8 uCount  = 8;
			GLOBAL_STRING_ID sID = 0;

			t_Gamble_Getted_Item acceptItem;
			acceptItem.itemID	= getteditemID.itemID;
			acceptItem.usCount	= getteditemID.uCount;
			acceptItem.uSetID	= getteditemID.uSetID;

			CPacketComposer packet(GAMBLE_SC_ACCEPT_ITEM);
			packet << sID;
			packet << uAccept;
			packet.PushBack(&acceptItem, sizeof(acceptItem));
			SENDPACKET2(pPC, packet);
			//	向mgmt发送更新道具的通知包,现在不发送，等客户端发送获取第二次物品的包时再发送
			//CPacketComposer packetToMgmt(GM_GAMBLE_STATUS_UPDATE);
			//packetToMgmt << g_WorldID;
			//packetToMgmt << g_ServerID;
			//packetToMgmt << uGambleVersion;
			//packetToMgmt << uIndex;
			//packetToMgmt << getteditemID;
			//if (g_Connector2MS.IsConnected())
			//{
			//	g_Connector2MS.SendBufferEx(packetToMgmt.GetBuffer(), packetToMgmt.GetLength());
			//}


			//	向玩家发送百宝箱的奖品所得
			//CPacketComposer packet(GAMBLE_SC_BUY);
			//packet << 0;
			//packet << pPC->GetCharID();
			//packet << uGambleVersion;
			//packet << getteditemID;
			//packet << usServerPoint;
			//SENDPACKET2(pPC, packet);
			//	将物品添加到玩家的包裹中去,现在不发，等玩家发送获取包的时候给玩家加入到仓库
			//	CPCMain::CheckGambleResultAndGiveItemToPC(pPC);

			//	本次购买完成，清空玩家的状态,现在不重置，等玩家发送获取包的时候再重置
			//	pPC->GetGambleInfo().ResetBuyStep();

			//	是否需要广播节点奖励
			if (usServerPoint == 1)
			{

			}
		}
		else		// 物品不存在，那么发送错误消息
		{
			//	给客户端发送错误消息
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << leCurError;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}
	}
	else	//	扣费
	{
		int  nNeedMoney = 300;		//	目前假设只要300块

		if (pPC->GetCash() < nNeedMoney)
		{
			//	给客户端发送点卷不足的消息
			
			return -1;
		}
		
		//	处理扣除点卷的工作
		char  szData[1024];
		memset(szData, 0, sizeof(szData));
		char *pData		= szData;
		UINT uSize		= 0;

		t_Cash_Direct_Buy_Doing cdbd;
		memset(&cdbd, 0, sizeof(cdbd));
		cdbd.enumDoingType = DOING_BUY_GAMBLE_SECOND;
		
		memcpy(pData, &cdbd, sizeof(cdbd));
		pData += sizeof(cdbd);
		uSize += sizeof(cdbd);

		//	暂时不要了
		//UINT32 charID = pPC->GetCharID(); 
		//memcpy(pData, &charID, sizeof(charID));
		//pData += sizeof(charID);
		//uSize += sizeof(charID);

		//TCHAR* pName = pPC->GetName();
		//memcpy(pData, pName, LEN_NAME);
		//pData += LEN_NAME;
		//uSize += LEN_NAME;
		
		memcpy(pData, &uGambleVersion, sizeof(uGambleVersion));
		pData += sizeof(uGambleVersion);
		uSize += sizeof(uGambleVersion);

		memcpy(pData, &uIndex, sizeof(uIndex));
		pData += sizeof(uIndex);
		uSize += sizeof(uIndex);

		memcpy(pData, &usServerPoint, sizeof(usServerPoint));
		pData += sizeof(usServerPoint);
		uSize += sizeof(usServerPoint);

		cdbd.uFollowingDataLen = uSize - sizeof(cdbd);
		memcpy(szData, &cdbd, sizeof(cdbd));
		int nResult = CPCMain::PROC_CASHSHOP_CS_DIRECT_BUY(pPC, nNeedMoney, 0, szData, uSize, 0, NULL);
		if (nResult == 0)
		{
			//	设置玩家购买状态，维持原来的状态不变
		}
		else
		{
			//	给客户端发送错误信息			
			CPacketComposer packet(GAMBLE_SC_BUY);
			packet << DEFAULT_ERROR_ID;
			packet << pPC->GetCharID();
			packet << uGambleVersion;
			packet << 0;
			packet << usServerPoint;
			SENDPACKET2(pPC, packet);
			return -1;
		}        
	}	
	return 0;
}
//	检查玩家的购买状态，并且将玩家的物品添加到玩家仓库中
void CPCMain::CheckGambleResultAndGiveItemToPC(CPC *pPC)
{
	if (pPC == NULL)
	{
		return ;
	}
	int nBuyStep = pPC->GetGambleInfo().GetBuyStep();
	if (nBuyStep < 2)		//	没有付过费用，返回
	{
		return ;
	}
	t_Gamble_Getted_Item_Personal	itemID;
	memset(&itemID, 0, sizeof(itemID));
	int		nLevel = 0;
	size_t  sIndex = 0;
	UINT32  uSetID = 0;
	if (nBuyStep < 5)
	{
		itemID = pPC->GetGambleInfo().GetItem();
		nLevel = pPC->GetGambleInfo().GetItemLevel();
		sIndex = pPC->GetGambleInfo().GetItemIndex();
		uSetID = pPC->GetGambleInfo().GetItemSet();
	}
	else
	{
		itemID = pPC->GetGambleInfo().GetItemSecond();
		nLevel = pPC->GetGambleInfo().GetItemLevelSecond();
		sIndex = pPC->GetGambleInfo().GetItemIndexSecond();
		uSetID = pPC->GetGambleInfo().GetItemSetSecond();
	}
	if (itemID.itemID == 0)
	{
		return ;
	}
	//	向玩家仓库添加物品
	int nResult = CPCMain::SDAddItem(pPC, itemID.itemID, 1, nLevel, sIndex);
	if (nResult != 0)
	{
		char szError[512] = {0,};
		sprintf(szError, "CheckGambleResultAndGiveItemToPC %d [%d,%d,%s] %d %d %d %d %d %d\n", nResult, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)), itemID);
		SC_ERROR(szError);
		return ;
	}
	//	发送玩家获得物品的消息

	CPacketComposer packet(GM_GAMBLE_BROADCAST_GETTED_ITEM);
	t_Gamble_Getted_Item ggItem;
	memset(&ggItem, 0, sizeof(ggItem));
	ggItem.itemID	= itemID.itemID;
	ggItem.usCount	= itemID.uCount;
	ggItem.uSetID	= uSetID;

	char szName[LEN_NAME + 1];
	memset(szName, 0, sizeof(szName));
	memcpy(szName, pPC->GetName(), LEN_NAME);
	packet.PushBack(szName, sizeof(szName));
	packet.PushBack(&ggItem, sizeof(ggItem));	
	if (g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());
	}
}