#include "stdafx.h"


#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCManager.h"

#include "GeoObject.h"
#include "NPCManager.h"
#include "NPC.h"
#include "PCMain.h"
#include "../LataleGameLogic/ItemUpgradeInfoManager.h"
#include "../LataleGameLogic/ItemMixManager.h"
#include "./pet.h"
#include "./petmanager.h"
#include ".\petshop.h"
#include ".\petshopmanager.h"
#include "ConnectorGS2MS.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//////////////////////////////////////////////////////////////////////////
//
// 酒捞袍 风泼
extern CConnectorGS2MS g_Connector2MS;

DEFINE_PACKET_PROC2(ITEM_CS_LOOTING,pPC)
{
	GU_ID iLootingBagID = 0;
	LOOTING_ITEM tLootingItem = {0,};

	GETVALUE(iLootingBagID);
	GETDATA(&tLootingItem, sizeof(LOOTING_ITEM));

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_LOOTING,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		CPCMain::SendPacket_LOOTING(pPC, iLootingBagID, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_LOOTING,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		
		CPCMain::SendPacket_LOOTING(pPC, iLootingBagID, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_LOOTING,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		CPCMain::SendPacket_LOOTING(pPC, iLootingBagID, DEFAULT_ERROR_ID, NULL);
		return;
	}

	CLootingBag *pLootingBag = (CLootingBag*)GetDynamicObjectManager()->Find(GetGUID2InstanceID(iLootingBagID));
	CLTAutoPtr<CLootingBag> apLootingBag(pLootingBag);
	if(!pLootingBag)
	{
		CPCMain::SendPacket_LOOTING(pPC, iLootingBagID, DEFAULT_ERROR_ID, NULL);
		return;
	}

	CLTAutoPtr<CPC> apPC(pPC);
	int iError = CPCMain::Looting(pPC, pLootingBag, &tLootingItem);
	if( iError != ErrNoError)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : %d Looting %I64u %d %d \n", 
			iError, pPC->GetCharID(), iLootingBagID, tLootingItem.iItemID, tLootingItem.iSlotIndex);
		SC_ERROR(szError);
		CPCMain::SendPacket_LOOTING(pPC, iLootingBagID, DEFAULT_ERROR_ID, NULL);
	}
}
DEFINE_PACKET_END()

//////////////////////////////////////////////////////////////////////////
//	酒捞袍 滚府扁(颇鲍)

DEFINE_PACKET_PROC2(ITEM_CS_TRASH,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	TRASH_ITEM tItem;
	memset(&tItem,0,sizeof(tItem));

	GETVALUE(tItem);

	// 惑怕 八荤
	if(pPC->CheckDoing(DOING_NOTPLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_TRASH,pPC) -- if(pPC->CheckDoing(DOING_NOTPLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_TRASH,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_TRASH,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	CPCMain::Trash(pPC, &tItem);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_DESTROY_BY_TIME,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	TRASH_ITEM tItem;
	memset(&tItem,0,sizeof(tItem));

	GETVALUE(tItem);

	// 惑怕 八荤
	if(pPC->CheckDoing(DOING_NOTPLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_TRASH,pPC) -- if(pPC->CheckDoing(DOING_NOTPLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_TRASH,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_TRASH,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	CPCMain::Trash(pPC, &tItem);
}
DEFINE_PACKET_END()

//////////////////////////////////////////////////////////////////////////
// 
//	1. 困摹捞悼
//  2. 捍钦 
//  3. 厘馒/呕馒
//

DEFINE_PACKET_PROC2(ITEM_CS_CHANGE_SLOT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	CHANGE_SLOT tChangeInfo;
	ZeroMemory(&tChangeInfo,sizeof(tChangeInfo));

	GETDATA(&tChangeInfo, sizeof(CHANGE_SLOT));

	//-------------------------------------------------------------------------
	//	菩哦 单捞鸥 八荤

	// 困摹啊 鞍篮瘤 八荤
	if( tChangeInfo.DestSlotInfo.ContainerType == tChangeInfo.SrcSlotInfo.ContainerType && 
		tChangeInfo.DestSlotInfo.SlotIndex == tChangeInfo.SrcSlotInfo.SlotIndex	) return;

	// PC 啊 酒捞袍 捞悼捞 阂啊惑怕牢瘤
	if( !pPC->AvailableItemChange(tChangeInfo.DestSlotInfo.ContainerType) || 
		!pPC->AvailableItemChange(tChangeInfo.SrcSlotInfo.ContainerType)) return ;

	// 肮荐 眉农
	if( tChangeInfo.iCount == 0 ) return ;
	
	//--------------------------------------------------------------------------
	// 惑怕/喉废/磷菌绰瘤 八荤
	if(pPC->CheckDoing(DOING_NOTPLAY)|| pPC->IsBlock() || pPC->IsDead())
	{
		char szError[1000] = {0,};
		sprintf(szError, "ITEM_CS_CHANGE_SLOT [%d,%d,%s] %d %d %d\n",  pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->IsDead());
		SC_ERROR(szError);
		return;
	}

	CItem * pItem = pPC->GetItem(tChangeInfo.SrcSlotInfo.ContainerType, tChangeInfo.SrcSlotInfo.SlotIndex);	

	if(!pItem || pItem->GetStackNow() != tChangeInfo.iCount ) return ;  //
	
	// 厘馒牢版快. DestSlot棺 厘馒 墨抛绊府 犁沥厚
	if(CPCMain::IsEquipProc(tChangeInfo.DestSlotInfo.ContainerType) 
		||CPCMain::IsEquipProc(tChangeInfo.SrcSlotInfo.ContainerType) )
	{
		// 呕馒窍绰 版快绰 八荤窍瘤 臼澜. 呕馒窍搁辑 厘馒窍绰 版快绰 厘馒屈侥栏肺 贸府凳
		if(!CPCMain::IsEquipProc(tChangeInfo.SrcSlotInfo.ContainerType))
		{
			// 2006.10.26 dhpark 蜡瓤扁埃 父丰 酒捞袍 厘馒阂啊
			// 厘馒牢 版快俊绰 家胶绰 牢亥配府狼 酒捞袍父 棵荐乐嚼聪促.
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
			if(!pItemInfo) return;
			if(0 < pItemInfo->m_iTimeType && 0 >= pItem->GetLifeTime()) return;
		}
		//	如果是将宠物放回仓库，那么，从任务的Petmanager将该宠物删除
		if (tChangeInfo.SrcSlotInfo.ContainerType == FIGURE_PET)
		{			
			CPet *pPet = pPC->GetPetManager().GetPet(pItem->GetItemNo());
			if (pPet != NULL)
			{
				t_Pet_Attr petAttr = pPet->GetPetAttr();
				if (petAttr.m_ePetStatus != enum_pet_playing)
				{
					return ;
				}
				if (pPC->GetPetManager().RemovePet(pPet) != 0)
				{
					return ;
				}
			}
		}
		if (tChangeInfo.DestSlotInfo.ContainerType == FIGURE_PET)
		{	
			CItem *pDesOldItem = pPC->GetItem(tChangeInfo.DestSlotInfo.ContainerType, tChangeInfo.DestSlotInfo.SlotIndex);
			if (pDesOldItem != NULL)
			{
				CPet *pPet = pPC->GetPetManager().GetPet(pDesOldItem->GetItemNo());
				if (pPet != NULL)
				{
					t_Pet_Attr petAttr = pPet->GetPetAttr();
					if (petAttr.m_ePetStatus != enum_pet_playing)
					{
						return ;
					}
					if (pPC->GetPetManager().RemovePet(pPet) != 0)
					{
						return ;
					}
				}
			}
		}

		CPCMain::EquipProc(pPC,&tChangeInfo);
		CPCMain::SendPacketForEffect(pPC);

		//	如果时装备宠物的话,添加宠物获取详细信息的功能
		if (tChangeInfo.DestSlotInfo.ContainerType == FIGURE_PET)
		{
			//	投递一个数据库事件
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
			if(!pItemInfo) return;
			if (pItemInfo->m_uIsOldPet == 0)		//	老宠物直接从LDT读取信息
			{
				CPCMain::AddPetFromLDT(pPC, pItem, (UINT8)tChangeInfo.DestSlotInfo.SlotIndex);
			}
			else
			{
				//	如果是新宠物，那么投递一个数据库事件，老宠物直接从LDT里面读取
				CDBJobMsg* pMsg1 = GetDBJobQueueEx()->AllocDBJobMsg();
				if(!pMsg1) return;
				pMsg1->Init(ITEM_SD_GET_PET_DETAIL);
				pMsg1->PushBack(pItem->GetItemNo());
				pMsg1->PushBack(pPC->GetUserID());
				pMsg1->PushBack(pPC->GetCharID());
				UINT8 uSlotIndex = (UINT8)tChangeInfo.DestSlotInfo.SlotIndex;
				*pMsg1 << uSlotIndex;
				*pMsg1 << pItemInfo->m_iItemID;
				if(!GetDBJobQueueEx()->AddDBJob(pMsg1))
				{
					GetDBJobQueueEx()->Free(pMsg1);
				}	
			}
		}

	}
	else // 捍钦 棺 困摹 捞悼
	{
		CPCMain::ChangeSlot(pPC,&tChangeInfo);
	}
}
DEFINE_PACKET_END()

/////////////////////////////////////////////////////////////////////////
//
// 唱穿扁: 牢亥配府俊辑 酒捞袍阑 后浇吩俊 唱穿扁.
//

DEFINE_PACKET_PROC2(ITEM_CS_DIVIDE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	CHANGE_SLOT tChangeInfo;
	memset(&tChangeInfo,0,sizeof(tChangeInfo));

	GETVALUE(tChangeInfo);

	// 1. PC 惑怕 八荤 ( 喉钒/磷澜)
	if(pPC->CheckDoing(DOING_NOTPLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[1000] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_DIVIDE,pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d, IsBlock() = %d IsDead() = %d \n ", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC->IsBlock(), pPC->IsDead());
		SC_ERROR(szError);

		CPCMain::SendPacket_ITEM_SC_DIVIDE(pPC, DEFAULT_ERROR_ID, NULL, NULL);
		return;
	}


	// 2. 唱喘 酒捞袍 八荤
	CItem * pItem = pPC->GetItem(tChangeInfo.SrcSlotInfo.ContainerType, tChangeInfo.SrcSlotInfo.SlotIndex);
	if(!pItem)
	{
		CPCMain::SendPacket_ITEM_SC_DIVIDE(pPC, DEFAULT_ERROR_ID, NULL, NULL);
		return;
	}

	// 3. 颗败具且困摹俊 酒捞袍捞 粮犁窍绊 乐绰瘤 八荤
	CItem * pDestItem = pPC->GetItem(tChangeInfo.DestSlotInfo.ContainerType, tChangeInfo.DestSlotInfo.SlotIndex);
	if(pDestItem)
	{
		CPCMain::SendPacket_ITEM_SC_DIVIDE(pPC, DEFAULT_ERROR_ID, NULL, NULL);
		return;
	}

	if( pItem->GetStackNow() <= tChangeInfo.iCount || tChangeInfo.iCount == 0)
	{
#ifdef _DEBUG
		assert(tChangeInfo.iCount);
#endif
		CPCMain::SendPacket_ITEM_SC_DIVIDE(pPC, DEFAULT_ERROR_ID, NULL, NULL);
		return; 

	}

	// 3. 
	if( !pPC->AvailableItemChange(tChangeInfo.DestSlotInfo.ContainerType) || 
		!pPC->AvailableItemChange(tChangeInfo.SrcSlotInfo.ContainerType))
	{
		CPCMain::SendPacket_ITEM_SC_DIVIDE(pPC, DEFAULT_ERROR_ID, NULL, NULL);
		return;
	}

	// 酒捞袍 唱穿扁
	if(!CPCMain::DivideItem(pPC,&tChangeInfo))
	{
		CPCMain::SendPacket_ITEM_SC_DIVIDE(pPC, DEFAULT_ERROR_ID, NULL, NULL);
		return;
	}
}
DEFINE_PACKET_END()

//////////////////////////////////////////////////////////////////////////
// 
// 公扁悸 函版: 困摹函版篮 绝栏搁辑 瓤苞 函版.
//

DEFINE_PACKET_PROC2(ITEM_CS_TOGGLE_USE_WEAPON_SET,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);


	//CPCMain pcMain;
	if( pPC->IsDead() || !pPC->AvailableItemChange(FIGURE_EQUIP) ||
		!pPC->AvailableItemChange(FIGURE_FASHION)) 
	{
		CPCMain::SendToggleWeaponSet(pPC, LT_ERROR_FAILED, 0);
		return ;
	}
	
	CPCMain::ToggleWeaponSet(pPC);
}
DEFINE_PACKET_END()


//ITEM_CS_USING = 419,
//// GU_ID				鸥百 浚萍萍 酒捞叼
//// CONTAINER_SLOT		困摹沥焊
//// ITEMID				酒捞袍 沥焊


DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			iGlobalID = 0;
	CONTAINER_SLOT	SrcSlotInfo ;
	//ITEMID			iItemID = 0; // 八刘侩

	GETVALUE(iGlobalID);
	GETVALUE(SrcSlotInfo);

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	//CPCMain pcMain;
	int Error = CPCMain::UseItem(pPC,pPC,SrcSlotInfo);
	if( Error != ErrNoError)
	{
		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %d  UseItem ContainerInfo(%d,%d) \n", 
			Error, pPC->GetCharID(), 
			SrcSlotInfo.ContainerType, 
			SrcSlotInfo.SlotIndex );
		SC_ERROR(szError);

	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_CHAT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CONTAINER_SLOT		UsingItemPos;		// 荤侩且 酒捞袍 困摹沥焊
	ITEMNO				iUsingItemNo;		// 荤侩且 酒捞袍 虐锅龋
	BROADCAST_SCOPE		iScope;				// 宏肺靛某胶泼 裹困
	UINT8				iMsgLen;				// 皋技瘤 辨捞
	TCHAR				szMsg[LEN_CASHITEM_NORMAL_MSG+1] = {0,};	

	
	GETVALUE(UsingItemPos);		// 荤侩且 酒捞袍 困摹沥焊
	GETVALUE(iUsingItemNo);		// 荤侩且 酒捞袍 虐锅龋
	GETVALUE(iScope);				// 宏肺靛某胶泼 裹困
	GETVALUE(iMsgLen);				// 皋技瘤 辨捞 澄力寇茄 辨捞
	
	if(iMsgLen > LEN_CASHITEM_NORMAL_MSG) 
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_CHAT,pPC) -- if(iMsgLen > MAX_CHATMSG_LEN)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iMsgLen = %d\n", pPC->GetName(), pPC->GetCharID(), iMsgLen);
		SC_ERROR(szError);
		iMsgLen = LEN_CASHITEM_NORMAL_MSG;
	}

	GETDATA(szMsg,iMsgLen);	

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_CHAT,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_CHAT,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_CHAT,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	int Error = CPCMain::UseChatItem(pPC, UsingItemPos, iUsingItemNo, iScope, szMsg);

	if( Error != ErrNoError)
	{
		CPacketComposer packet(ITEM_SC_CHAT);
		packet << pPC->GetGUID();
		packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID; // 己傍
		//packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %s %d  UseItemChat Info(%d,%d) %d, %d, %s\n", 
			Error, pPC->GetName(), pPC->GetCharID(), 
			UsingItemPos.ContainerType, 
			UsingItemPos.SlotIndex,
			iScope, 
			iMsgLen,
			szMsg);
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

///add by chenhao 08.8.29
DEFINE_PACKET_PROC2(ITEM_CS_WHERE,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			iGlobalID = 0;
	CONTAINER_SLOT	SrcSlotInfo ;
	UINT32			uiWhereID = 0;
	UINT32			uiSeq = 0;
	DECLARE_VAR(TCHAR,szTargetCharName,MAX_LEN_NAME);

	GETVALUE(iGlobalID);
	GETVALUE(SrcSlotInfo);
	GETVALUE(uiWhereID);
	GETVALUE(uiSeq);
	GETDATA(szTargetCharName,LEN_NAME+1);

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM | DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	int Error = CPCMain::UseCheatItem_Where(pPC, szTargetCharName, SrcSlotInfo, uiSeq, uiWhereID);

	if( Error != ErrNoError)
	{
		CPacketComposer packet(ITEM_SC_WHERE);
		packet << (GLOBAL_STRING_ID) Error; // 己傍
		packet << (int)0;
		packet << uiSeq;
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %s %d  UseCheatItem Info(%d,%d) where!\n", 
			Error, pPC->GetName(), pPC->GetCharID(), 
			SrcSlotInfo.ContainerType, 
			SrcSlotInfo.SlotIndex);
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_MSGBOARD,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			iGlobalID = 0;
	CONTAINER_SLOT	SrcSlotInfo ;
	INT				iPosX = 0;
	INT				iPosY = 0;
	UINT			uiType = 0;
	UINT8			len = 0;
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);

	GETVALUE(iGlobalID);
	GETVALUE(SrcSlotInfo);
	GETVALUE(iPosX);
	GETVALUE(iPosY);
	GETVALUE(uiType);
	GETVALUE(len);

	if(len > MAX_CHATMSG_LEN) 
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_MSGBOARD,pPC) -- if(iMsgLen > MAX_CHATMSG_LEN)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iMsgLen = %d\n", pPC->GetName(), pPC->GetCharID(), len);
		SC_ERROR(szError);
		return;
	}

	GETDATA(szMsg,len);

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	int Error = CPCMain::UseItem_MsgBoard(pPC, SrcSlotInfo, iPosX, iPosY, uiType, szMsg);

	if( Error != ErrNoError)
	{
		CPacketComposer packet(ITEM_SC_MSGBOARD);
		packet << (GLOBAL_STRING_ID) Error; // 己傍
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %s %d  ITEM_SC_MSGBOARD Info(%d,%d)!\n", 
			Error, pPC->GetName(), pPC->GetCharID(), 
			SrcSlotInfo.ContainerType, 
			SrcSlotInfo.SlotIndex);
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_TRACK,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			iGlobalID = 0;
	CONTAINER_SLOT	SrcSlotInfo ;
	DECLARE_VAR(TCHAR,szTargetCharName,MAX_LEN_NAME);

	GETVALUE(iGlobalID);
	GETVALUE(SrcSlotInfo);
	GETDATA(szTargetCharName,LEN_NAME+1);

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM | DOING_CUTIN | DOING_GAMBLE_CH))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_USING,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	int Error = CPCMain::UseCheatItem_Trace(pPC, szTargetCharName, SrcSlotInfo);

	if( Error != ErrNoError)
	{
		//CPacketComposer packet(ITEM_SC_TRACK);
		//packet << iGlobalID;
		//packet << (GLOBAL_STRING_ID) Error; // 己傍
		//SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %s %d  ITEM_CS_TRACK Info(%d,%d) where!\n", 
			Error, pPC->GetName(), pPC->GetCharID(), 
			SrcSlotInfo.ContainerType, 
			SrcSlotInfo.SlotIndex);
		SC_ERROR(szError);
	}

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_DEL_MSGBOARD,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			iGlobalID = 0;
	CONTAINER_SLOT	SrcSlotInfo ;
	GU_ID			iMsgBoardID = 0;

	GETVALUE(iGlobalID);
	GETVALUE(SrcSlotInfo);
	GETVALUE(iMsgBoardID);

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_DEL_MSGBOARD,pPC) -- if(!pPC->CheckDoing(DOING_PLAY | DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_DEL_MSGBOARD,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_DEL_MSGBOARD,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	int Error = CPCMain::UseItem_DelMsgBoard(pPC, SrcSlotInfo, iMsgBoardID);

	if( Error != ErrNoError)
	{
		CPacketComposer packet(ITEM_SC_DEL_MSGBOARD);
		packet << (GLOBAL_STRING_ID) Error; // 己傍
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, 
			"Error[%d] : %s %d  ITEM_SC_DEL_MSGBOARD Info(%d,%d)!\n", 
			Error, pPC->GetName(), pPC->GetCharID(), 
			SrcSlotInfo.ContainerType, 
			SrcSlotInfo.SlotIndex);
		SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

//	2008－8－18 温胜名 使用点卷聊天
DEFINE_PACKET_PROC2(MONEY_CS_CHAT,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CONTAINER_SLOT		UsingItemPos;		// 荤侩且 酒捞袍 困摹沥焊
	ITEMNO				iUsingItemNo;		// 荤侩且 酒捞袍 虐锅龋
	BROADCAST_SCOPE		scope;
	ITEMID				itemID;
	UINT8				iMsgLen;				// 皋技瘤 辨捞
	TCHAR				szMsg[LEN_CASHITEM_NORMAL_MSG+1] = {0,};

	GETVALUE(UsingItemPos);		// 荤侩且 酒捞袍 困摹沥焊
	GETVALUE(iUsingItemNo);		// 荤侩且 酒捞袍 虐锅龋
	GETVALUE(scope);
	GETVALUE(itemID);
	GETVALUE(iMsgLen);

	if(iMsgLen > LEN_CASHITEM_NORMAL_MSG) 
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(MONEY_CS_CHAT,pPC) -- if(iMsgLen > MAX_CHATMSG_LEN)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iMsgLen = %d\n", pPC->GetName(), pPC->GetCharID(), iMsgLen);
		SC_ERROR(szError);
		iMsgLen = LEN_CASHITEM_NORMAL_MSG;
	}

	GETDATA(szMsg,iMsgLen);

	int Error = CPCMain::ChatUseCash(pPC, pSessionContext, UsingItemPos, iUsingItemNo, scope, szMsg, itemID);	

	if( Error != ErrNoError)
	{
		//	发送错误，不用销毁物品
		CPacketComposer packet(MONEY_SC_CHAT);
		packet << pPC->GetGUID();
		if (Error == 60000004)
		{
			packet << (GLOBAL_STRING_ID) 60000004; // 己傍
		}
		else
		{
			packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID; // 己傍
		}
		TRASH_ITEM tTrashItem;
		memset(&tTrashItem, 0, sizeof(tTrashItem));
		tTrashItem.iContainerSlot.ContainerType = CONTAINER_MAX;
		packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pPC, packet);

		//char szError[512] = {0,};
		//sprintf(szError, 
		//	"Error[%d] : %s %d  UseItemChat Info(%d,%d) %d, %d, %s\n", 
		//	Error, pPC->GetName(), pPC->GetCharID(), 
		//	UsingItemPos.ContainerType, 
		//	UsingItemPos.SlotIndex,
		//	iScope, 
		//	iMsgLen,
		//	szMsg);
		//SC_ERROR(szError);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_CONTAINER_INFOS, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			iTargetGlobalID = 0;
	CONTAINER_TYPE	iTargetContainer;
	
	GETVALUE(iTargetGlobalID);
	GETVALUE(iTargetContainer);

	UINT32 uiCharID = GetGUID2InstanceID(iTargetGlobalID);
	CPC* pTargetPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apTarget(pTargetPC);

	if(pPC->IsDead()) return;
	if(pTargetPC->IsDead()) return ;


	//CPCMain pcMain;
	CPCMain::ReqContainerInfos(pPC, pTargetPC, iTargetContainer);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_FIGURE_INFOS_FOR_SINGLE, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	GU_ID			iTargetGlobalID = 0;
	INT8			iNumOfContainer ;
	CONTAINER_TYPE	iTargetContainer[CONTAINER_MAX];

	GETVALUE(iTargetGlobalID);
	GETVALUE(iNumOfContainer);

	for(int i=0; i<iNumOfContainer; ++i)
	{
		GETVALUE(iTargetContainer[i]);
	}

	UINT32 uiInstanceID = GetGUID2InstanceID(iTargetGlobalID);
	CPC* pTargetPC = GetPCMgr()->Find(uiInstanceID);
	CLTAutoPtr<CPC> apTarget(pTargetPC);

	if(!pTargetPC) return;
	if(pPC->IsDead()) return;
	if(pTargetPC->IsDead()) return ;


	//CPCMain pcMain;
	CPCMain::ReqFigureInfos(pPC, pTargetPC, iNumOfContainer ,iTargetContainer);
}
DEFINE_PACKET_END()


//////////////////////////////////////////////////////////////////////////
//
//

//NPC_SHOP_CS_SELL = 431, // NPC俊霸 迫扁. PC -> NPC
//
//// INSTANCE_ID iNpcID 
//// CONTAINTER_ITEM tContainerItem;



DEFINE_PACKET_PROC2(NPC_SHOP_CS_SELL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	
	int iNpcID = 0;
	int iShopID = 0;

	CONTAINER_ITEM tContainerItem = {CONTAINER_TYPE_INVALID,0,};

	GETVALUE(iNpcID);
	GETVALUE(iShopID);
	GETVALUE(tContainerItem);

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(NPC_SHOP_CS_SELL,pPC) -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(NPC_SHOP_CS_SELL,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(NPC_SHOP_CS_SELL,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	CNPC *pNpc = GetNPCMgr()->GetNPCInfo(iNpcID);
	if(pNpc)
	{
		// global id 裹困 八刘
		LogicError ErrorID = (LogicError)CPCMain::SellToNPC(pPC, pNpc, iShopID, tContainerItem);
		if( ErrorID != ErrNoError)
		{
			char szError[512] = {0,};

			if(!pPacketMsg)
			{
				sprintf(szError, "[Error %d] PC(%d) Sell ContainerItem(%d,%d,%d,%d) To NPC(%d) Shop(%d). MsgTime=[%d] MsgID=[%d]\n", 
					ErrorID, pPC->GetCharID(), tContainerItem.SlotInfo.ContainerType, 
					tContainerItem.SlotInfo.SlotIndex,
					tContainerItem.Item.iItemID,
					tContainerItem.Item.iStackCount,
					iNpcID, iShopID,
					pPacketMsg->GetCreateTime(),pPacketMsg->GetMsgID()
					);
			}
			else
			{
				sprintf(szError, "[Error %d] PC(%d) Sell ContainerItem(%d,%d,%d,%d) To NPC(%d) Shop(%d) \n", 
					ErrorID, pPC->GetCharID(), tContainerItem.SlotInfo.ContainerType, 
					tContainerItem.SlotInfo.SlotIndex,
					tContainerItem.Item.iItemID,
					tContainerItem.Item.iStackCount,
					iNpcID, iShopID);
			}
			SC_ERROR(szError);
		}
	}
}
DEFINE_PACKET_END()


//NPC_SHOP_CS_BUY,  // NPC俊霸 荤扁.	NPC -> PC
//// INSTANCE_ID	iNpcID;			 // 穿备俊霸辑 魂巴牢啊
//// UINT8		iSlotIndex;      // 绢蠢沫俊 乐绰 酒捞袍阑 混巴牢啊.
//// ITEM			tItem;			 // ITEMID / COUNT  绢恫 酒捞袍阑 割俺 混巴牢啊.

DEFINE_PACKET_PROC2(NPC_SHOP_CS_BUY,pPC)
{
	int			iNpcID;			 // 穿备俊霸辑 魂巴牢啊
	int			iShopID;
	UINT8		iSlotIndex;      // 绢蠢沫俊 乐绰 酒捞袍阑 混巴牢啊.
	ITEM		tItem = {0,};	 // ITEMID / COUNT  绢恫 酒捞袍阑 割俺 混巴牢啊.

	GETVALUE(iNpcID);
	GETVALUE(iShopID);
	GETVALUE(iSlotIndex);
	GETVALUE(tItem);

	CLTAutoPtr<CPC> apPC(pPC);

	//CPCMain pcMain;

	// 惑怕 八荤
	if(!pPC->CheckDoing(DOING_CUTIN))
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(NPC_SHOP_CS_BUY,pPC) -- if(!pPC->CheckDoing(DOING_CUTIN))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		CPCMain::SendPacket_NPC_SHOP_SC_BUY(pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 喉废吝牢瘤 八荤
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(NPC_SHOP_CS_BUY,pPC) -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		
		CPCMain::SendPacket_NPC_SHOP_SC_BUY(pPC, DEFAULT_ERROR_ID);
		return;
	}

	// 磷菌绰瘤 八荤
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(NPC_SHOP_CS_BUY,pPC) -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		CPCMain::SendPacket_NPC_SHOP_SC_BUY(pPC, DEFAULT_ERROR_ID);
		return;
	}

	CNPC *pNpc = GetNPCMgr()->GetNPCInfo(iNpcID);
	if(!pNpc)
	{
		CPCMain::SendPacket_NPC_SHOP_SC_BUY(pPC, DEFAULT_ERROR_ID);
		return;
	}

	int iError = CPCMain::BuyFromNPC(pPC,pNpc,iShopID,iSlotIndex,tItem);
	if( iError != ErrNoError)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : PC(%d) Buy Item(%d,%d) To NPC(%d) Shop(%d, %d) \n", 
			iError, 
			pPC->GetCharID(), 
			tItem.iItemID,
			tItem.iStackCount,
            iNpcID, 
			iShopID,
			iSlotIndex	);
		SC_ERROR(szError);
		CPCMain::SendPacket_NPC_SHOP_SC_BUY(pPC, DEFAULT_ERROR_ID);
	}
}
DEFINE_PACKET_END()

//ITEM_CS_ENCHANT,  
// int				iEnchantID;				// ITEM_ENCHANT.LDT::PrimaryKey
//----------------------------------------------------------
// ContainerType	iMainContainerType;			// 皋牢
// UINT8			iMainContainerSlot;			// 皋牢
// ITEM_NO			iMainItemNo;				// 皋牢

// ContainerType	iMetarialContainerType;		// 犁丰 酒捞袍 困摹  
// UINT8			iMetarialContainerSlot;		// 犁丰 酒捞袍 困摹
// ITEM_NO			iMetarialItemNo;			// 犁丰 酒捞袍 锅龋
// UINT8			iMetarialItemCount;			// 犁丰 酒捞袍 夸备肮荐.  -- 曼炼侩

DEFINE_PACKET_PROC2(ITEM_CS_ENCHANT,pPC)
{
	 int			iEnchantID			= 0;				// ITEM_ENCHANT.LDT::PrimaryKey
	 CONTAINER_TYPE	iMainContainerType	= CONTAINER_TYPE_INVALID;			// 皋牢
	 UINT8			iMainContainerSlot	= 0;			// 皋牢
	 ITEMNO			iMainItemNo			= 0;				// 皋牢

	 CONTAINER_TYPE	iMaterialContainerType	= CONTAINER_TYPE_INVALID;		// 犁丰 酒捞袍 困摹  
	 UINT8			iMaterialContainerSlot	= 0;		// 犁丰 酒捞袍 困摹
	 ITEMNO			iMaterialItemNo			= 0;			// 犁丰 酒捞袍 锅龋
	 UINT8			iMaterialItemCount		= 0;			// 犁丰 酒捞袍 夸备肮荐.  -- 曼炼侩
#ifdef __OPTIONAL_UPGRADE
	UINT8			iNumOfOpt			= 0;
	MATERIAL_DATA	OptItemData[MAX_ITEM_UPGRADE_OPT_METERIALS] = {CONTAINER_TYPE_INVALID,0,0,};
#endif


	 GETVALUE(iEnchantID			);				// ITEM_ENCHANT.LDT::PrimaryKey
	 GETVALUE(iMainContainerType	);			// 皋牢
	 GETVALUE(iMainContainerSlot	);			// 皋牢
	 GETVALUE(iMainItemNo			);				// 皋牢
	 GETVALUE(iMaterialContainerType);		// 犁丰 酒捞袍 困摹  
	 GETVALUE(iMaterialContainerSlot);		// 犁丰 酒捞袍 困摹
	 GETVALUE(iMaterialItemNo		);			// 犁丰 酒捞袍 锅龋
	 GETVALUE(iMaterialItemCount	);		

#ifdef __OPTIONAL_UPGRADE
	GETVALUE(iNumOfOpt);
	if(iNumOfOpt>MAX_ITEM_UPGRADE_OPT_METERIALS) iNumOfOpt = MAX_ITEM_UPGRADE_OPT_METERIALS;
	GETDATA(OptItemData,sizeof(MATERIAL_DATA)*iNumOfOpt);
#endif

	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// 惑怕/喉废/磷澜 八荤
	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_ENCHANT,pPC)  CharName = %s[%d], iDoing = %d, IsBlock() = %d\n, IsDead() = %d\n", 
			pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(),pPC->IsBlock(),pPC->IsDead());
		SC_ERROR(szError);
		CPCMain::SendPacket_ITEM_SC_ENCHANT(pPC, DEFAULT_ERROR_ID, iEnchantID);
		return;
	}

#ifdef __OPTIONAL_UPGRADE
	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_ENCHANT( pPC,iEnchantID, iMainContainerType, iMainContainerSlot,iMainItemNo, iMaterialContainerType, iMaterialContainerSlot, iMaterialItemNo, iMaterialItemCount, iNumOfOpt, OptItemData);
#else
	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_ENCHANT( pPC,iEnchantID, iMainContainerType, iMainContainerSlot,iMainItemNo, iMaterialContainerType, iMaterialContainerSlot, iMaterialItemNo, iMaterialItemCount);
#endif

	if( iErrorMsg != 0)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : PC(%d) Item Enchant (%d) [%d %d %I64d][%d %d %I64d %d]\n", 
			iErrorMsg, 
			pPC->GetCharID(), 
			iEnchantID,
			iMainContainerType,
			iMainContainerSlot,
			iMainItemNo,
			iMaterialContainerType,
			iMaterialContainerSlot,
			iMaterialItemNo,
			iMaterialItemCount
		);
		SC_ERROR(szError);

		CPCMain::SendPacket_ITEM_SC_ENCHANT(pPC, iErrorMsg,iEnchantID);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_UPGRADE,pPC)
{
	int				iUpgradeID			= 0;			// ITEM_UPGRADE.LDT::PrimaryKey
	CONTAINER_TYPE	iMainContainerType	= CONTAINER_TYPE_INVALID;			// 皋牢
	UINT8			iMainContainerSlot	= 0;			// 皋牢
	ITEMNO			iMainItemNo			= 0;			
	UINT8			iNumOfMaterial		= 0;
	MATERIAL_DATA	MaterialItemData[MAX_ITEM_UPGRADE_MATERIALS] = {CONTAINER_TYPE_INVALID,0,0,};

#ifdef __OPTIONAL_UPGRADE
	ITEMNO			iResultItemID		= 0;
	UINT8			iNumOfOpt			= 0;
	MATERIAL_DATA	OptItemData[MAX_ITEM_UPGRADE_OPT_METERIALS] = {CONTAINER_TYPE_INVALID,0,0,};
#endif

	GETVALUE(iUpgradeID);				// ITEM_ENCHANT.LDT::PrimaryKey
	GETVALUE(iMainContainerType);			// 皋牢
	GETVALUE(iMainContainerSlot);			// 皋牢
	GETVALUE(iMainItemNo);				// 皋牢
	GETVALUE(iNumOfMaterial);		// 犁丰 酒捞袍 困摹 
	if(iNumOfMaterial>MAX_ITEM_UPGRADE_MATERIALS) iNumOfMaterial = MAX_ITEM_UPGRADE_MATERIALS;
	GETDATA(MaterialItemData,sizeof(MATERIAL_DATA)*iNumOfMaterial);		// 犁丰 酒捞袍 困摹

#ifdef __OPTIONAL_UPGRADE
	GETVALUE(iResultItemID);
	GETVALUE(iNumOfOpt);
	if(iNumOfOpt>MAX_ITEM_UPGRADE_OPT_METERIALS) iNumOfOpt = MAX_ITEM_UPGRADE_OPT_METERIALS;
	GETDATA(OptItemData,sizeof(MATERIAL_DATA)*iNumOfOpt);
#endif

	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// 惑怕/喉废/磷澜 八荤
	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_UPGRADE,pPC)  CharName = %s[%d], iDoing = %d, IsBlock() = %d\n, IsDead() = %d\n", 
			pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(),pPC->IsBlock(),pPC->IsDead());
		SC_ERROR(szError);
		CPCMain::SendPacket_ITEM_SC_UPGRADE(pPC, DEFAULT_ERROR_ID, iUpgradeID);
		return;
	}

#ifdef __OPTIONAL_UPGRADE
	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_UPGRADE	( pPC,iUpgradeID, iMainContainerType, iMainContainerSlot,iMainItemNo, iNumOfMaterial, MaterialItemData, iNumOfOpt, OptItemData);
#else
	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_UPGRADE	( pPC,iUpgradeID, iMainContainerType, iMainContainerSlot,iMainItemNo, iNumOfMaterial, MaterialItemData);
#endif

	if( iErrorMsg != 0)
	{
		char szError[1000] = {0,};
		sprintf(szError, "Error[%d] : PC(%d) Item Upgrade (%d) [%d %d %I64d][%d %d %I64d %d][%d %d %I64d %d][%d %d %I64d %d][%d %d %I64d %d]\n", 
			iErrorMsg, 
			pPC->GetCharID(), 
			iUpgradeID,
			iMainContainerType,
			iMainContainerSlot,
			iMainItemNo,
			MaterialItemData[0].iContainerType,
			MaterialItemData[0].iContainerSlot,
			MaterialItemData[0].iItemNo,
			MaterialItemData[0].iItemCount,
			MaterialItemData[1].iContainerType,
			MaterialItemData[1].iContainerSlot,
			MaterialItemData[1].iItemNo,
			MaterialItemData[1].iItemCount,
			MaterialItemData[2].iContainerType,
			MaterialItemData[2].iContainerSlot,
			MaterialItemData[2].iItemNo,
			MaterialItemData[2].iItemCount,
			MaterialItemData[3].iContainerType,
			MaterialItemData[3].iContainerSlot,
			MaterialItemData[3].iItemNo,
			MaterialItemData[3].iItemCount
		);
		SC_ERROR(szError);

		CPCMain::SendPacket_ITEM_SC_UPGRADE(pPC, iErrorMsg,iUpgradeID);
	}
}
DEFINE_PACKET_END()

//ITEM_CS_ADDTIME,  
// int				iItemAddTimeID;				// ITEM_ADD_TIME.LDT::PrimaryKey
//----------------------------------------------------------
// ContainerType	iMainContainerType;			// 皋牢
// UINT8			iMainContainerSlot;			// 皋牢
// ITEM_NO			iMainItemNo;				// 皋牢

// ContainerType	iMetarialContainerType;		// 犁丰 酒捞袍 困摹  
// UINT8			iMetarialContainerSlot;		// 犁丰 酒捞袍 困摹
// ITEM_NO			iMetarialItemNo;			// 犁丰 酒捞袍 锅龋
// UINT8			iMetarialItemCount;			// 犁丰 酒捞袍 夸备肮荐.  -- 曼炼侩

DEFINE_PACKET_PROC2(ITEM_CS_ADDTIME,pPC)
{
	 int			iItemAddTimeID			= 0;				// ITEM_ADDTIME.LDT::PrimaryKey
	 CONTAINER_TYPE	iMainContainerType	= CONTAINER_TYPE_INVALID;			// 皋牢
	 UINT8			iMainContainerSlot	= 0;			// 皋牢
	 ITEMNO			iMainItemNo			= 0;				// 皋牢

	 CONTAINER_TYPE	iMaterialContainerType	= CONTAINER_TYPE_INVALID;		// 犁丰 酒捞袍 困摹  
	 UINT8			iMaterialContainerSlot	= 0;		// 犁丰 酒捞袍 困摹
	 ITEMNO			iMaterialItemNo			= 0;			// 犁丰 酒捞袍 锅龋
	 UINT8			iMaterialItemCount		= 0;			// 犁丰 酒捞袍 夸备肮荐.  -- 曼炼侩


	 GETVALUE(iItemAddTimeID			);				// ITEM_ADDTIME.LDT::PrimaryKey
	 GETVALUE(iMainContainerType	);			// 皋牢
	 GETVALUE(iMainContainerSlot	);			// 皋牢
	 GETVALUE(iMainItemNo			);				// 皋牢
	 GETVALUE(iMaterialContainerType);		// 犁丰 酒捞袍 困摹  
	 GETVALUE(iMaterialContainerSlot);		// 犁丰 酒捞袍 困摹
	 GETVALUE(iMaterialItemNo		);			// 犁丰 酒捞袍 锅龋
	 GETVALUE(iMaterialItemCount	);		

	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// 惑怕/喉废/磷澜 八荤
	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_ADDTIME,pPC)  CharName = %s[%d], iDoing = %d, IsBlock() = %d\n, IsDead() = %d\n", 
			pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(),pPC->IsBlock(),pPC->IsDead());
		SC_ERROR(szError);
		CPCMain::SendPacket_ITEM_SC_ADDTIME(pPC, iItemAddTimeID, DEFAULT_ERROR_ID);
		return;
	}

	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_ADDTIME	( pPC,iItemAddTimeID, iMainContainerType, iMainContainerSlot,iMainItemNo, iMaterialContainerType, iMaterialContainerSlot, iMaterialItemNo, iMaterialItemCount);

	if( iErrorMsg != 0)
	{
		char szError[512] = {0,};
		sprintf(szError, "Error[%d] : PC(%d) Item ItemAddTime (%d) [%d %d %I64d][%d %d %I64d %d]\n", 
			iErrorMsg, 
			pPC->GetCharID(), 
			iItemAddTimeID,
			iMainContainerType,
			iMainContainerSlot,
			iMainItemNo,
			iMaterialContainerType,
			iMaterialContainerSlot,
			iMaterialItemNo,
			iMaterialItemCount
		);
		SC_ERROR(szError);

		CPCMain::SendPacket_ITEM_SC_ADDTIME(pPC, iItemAddTimeID, iErrorMsg);
	}
}
DEFINE_PACKET_END()

//ITEM_CS_ADDSP,
// CONTAINER_SLOT		stMainItemPos;
// ITEMNO				iMainItemNo;
// CONTAINER_SLOT		stMaterialItemPos;
// ITEMNO				iMaterialItemNo;
DEFINE_PACKET_PROC2(ITEM_CS_ADDSP,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CONTAINER_SLOT		stMainItemPos;
	ITEMNO				iMainItemNo;
	CONTAINER_SLOT		stMaterialItemPos;
	ITEMNO				iMaterialItemNo;

	GETDATA(&stMainItemPos, sizeof(CONTAINER_SLOT));
	GETVALUE(iMainItemNo);
	GETDATA(&stMaterialItemPos, sizeof(CONTAINER_SLOT));
	GETVALUE(iMaterialItemNo);

	CPCMain::Proc_ITEM_CS_ADDSP(pPC, &stMainItemPos, iMainItemNo, &stMaterialItemPos, iMaterialItemNo);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(ITEM_CS_BASIC_FIGURE_CHANGE, pPC)
{
	// int					iBeautyShopID; // BEAUTY_SHOP.LDT::ItemID #
	// CONTAINER_SLOT		UsingItemPos1;  // 荤侩等捻迄酒捞袍困摹
	// ITEMNO				iUsingItemNo1;  // 荤侩等捻迄酒捞袍虐
	// CONTAINER_SLOT		UsingItemPos2;  // 荤侩等捻迄酒捞袍困摹
	// ITEMNO				iUsingItemNo2;  // 荤侩等捻迄酒捞袍虐

	int				iBeautyShopID		= 0;			// ITEM_UPGRADE.LDT::PrimaryKey
	UINT8			iBasicFigureSlot	= 0;
	CONTAINER_SLOT	tUseItemPos[2]	= {CONTAINER_TYPE_INVALID,0,CONTAINER_TYPE_INVALID,0};
	ITEMNO			iUseItemNo[2]	= {0,};

	GETVALUE(iBeautyShopID);				// ITEM_ENCHANT.LDT::PrimaryKey
	GETVALUE(iBasicFigureSlot);
	GETDATA(&tUseItemPos[0],sizeof(CONTAINER_SLOT));		// 犁丰 酒捞袍 困摹
	GETVALUE(iUseItemNo[0]);				// 皋牢
	GETDATA(&tUseItemPos[1],sizeof(CONTAINER_SLOT));		// 犁丰 酒捞袍 困摹
	GETVALUE(iUseItemNo[1]);				// 皋牢

	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// 惑怕/喉废/磷澜 八荤
	if(!pPC->CheckDoing(DOING_CUTIN) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_BASIC_FIGURE_CHANGE,pPC)  CharName = %s[%d], iDoing = %d, IsBlock() = %d\n, IsDead() = %d\n", 
			pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(),pPC->IsBlock(),pPC->IsDead());
		SC_ERROR(szError);
		CPCMain::SendPacket_ITEM_SC_BASIC_FIGURE_CHANGE(pPC, DEFAULT_ERROR_ID);
		return;
	}

	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_BASIC_FIGURE_CHANGE	( pPC, iBeautyShopID, tUseItemPos, iUseItemNo);

	if( iErrorMsg != 0)
	{
		char szError[1000] = {0,};
		sprintf(szError, "Error[%d] : PC(%d) Item Figure Basic Change(%d) [%d %d %I64d][%d %d %I64d]\n", 
			iErrorMsg, 
			pPC->GetCharID(), 
			iBeautyShopID,
			tUseItemPos[0].ContainerType,
			tUseItemPos[0].SlotIndex,
			iUseItemNo[0],
			tUseItemPos[1].ContainerType,
			tUseItemPos[1].SlotIndex,
			iUseItemNo[1]			);
		SC_ERROR(szError);

		CPCMain::SendPacket_ITEM_SC_BASIC_FIGURE_CHANGE(pPC, iErrorMsg );
	}
}
DEFINE_PACKET_END()

//////////////////////////////////////////////////////////////////////////
//
// Proc Msg From DataBase
//
//
DEFINE_PACKET_PROC(ITEM_DS_SET_CONTAINER_ITEM)
{
	CHARID			iCharID		= 0;
	DBPCItem		tDBPCItem	= {0,};
	GETVALUE(iCharID);
	GETDATA(&tDBPCItem, sizeof(DBPCItem));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	// Log
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem.ItemData.iItemID);
	if(pItemInfo)
	{
		int iCreateCount = tDBPCItem.ItemData.iStackCount;

		CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType, (UINT8)tDBPCItem.ContainerInfo.SlotIndex);
		if(pItem)
		{
			// 盎脚.
			if(pItem->GetItemNo() == tDBPCItem.ItemData.iItemNo)
			{	
				iCreateCount = iCreateCount - pItem->GetStackNow();
			}
		}

		if(pPC->SetItemInfo(&tDBPCItem))
		{
			//CPCMain::LoggingCreateItem(pPC, tDBPCItem.ItemData, ITEM_CREATE_TYPE_OP ,iCreateCount);
			CPCMain::SendContainerSlotItemInfo(pPC,(CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType, tDBPCItem.ContainerInfo.SlotIndex);
		}
	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(ITEM_DS_LOOTING)
{
	CHARID			iCharID;
	GU_ID			iBagID;
	LOOTING_ITEM	tLootItem;
	DBPCItem		tDBPCItem;
	UINT8			uiResult;

	GETVALUE(uiResult);
	GETVALUE(iCharID);
	GETVALUE(iBagID);
	GETDATA(&tLootItem, sizeof(LOOTING_ITEM));
	GETDATA(&tDBPCItem, sizeof(DBPCItem));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	// 喉废惑怕甫 秦力钦聪促.
	pPC->UnsetBlock();

	//CPCMain pcMain;
	if(!uiResult) // 角菩
	{
		CLootingBag *pLootingBag = (CLootingBag*)GetDynamicObjectManager()->Find(GetGUID2InstanceID(iBagID));
		CLTAutoPtr<CLootingBag> apLootingBag(pLootingBag);
		if(pLootingBag)
		{
			// 秦寸 酒捞袍狼 DB累诀吝 惑怕甫 秦力钦聪促.
			pLootingBag->SetDBWorking(tLootItem.iSlotIndex, false);
		}

		CPCMain::SendPacket_LOOTING(pPC, iBagID, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// 酒捞袍阑 PC俊 持绢凛聪促.
	CPCMain::DSLooting(pPC, iBagID, &tLootItem, &tDBPCItem);
}
DEFINE_PACKET_END()

//	2008-10-14 给玩家仓库添加物品，温胜名
DEFINE_PACKET_PROC(ITEM_DS_ADD_ITEM)
{
	USERID			iUID;
	CHARID			iCharID;
	DBPCItem		tDBPCItem;
	UINT8			uiResult;

	GETVALUE(uiResult);
	GETVALUE(iUID);
	GETVALUE(iCharID);
	GETDATA(&tDBPCItem, sizeof(DBPCItem));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	if (pPC->CheckDoing(DOING_LOGOUT)) return ;	
	//CPCMain pcMain;
	if(!uiResult) // 角菩
	{

		return;
	}
	// 酒捞袍阑 PC俊 持绢凛聪促.
	CPCMain::DSAddItem(pPC, &tDBPCItem);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(ITEM_DS_BUY_FROM_NPC)
{
	CHARID		iCharID;
	int			iNpcID;
	int			iShopID;
	UINT8		iSlot;
	__int64		iGMoney; // current moeny
	DBPCItem	tDBPCItem;
	UINT8		uiResult;

	GETVALUE(uiResult);
	GETVALUE(iCharID);
	GETVALUE(iNpcID);
	GETVALUE(iShopID);
	GETVALUE(iSlot);
	GETVALUE(iGMoney);
	GETDATA(&tDBPCItem, sizeof(DBPCItem));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	// 喉废惑怕甫 秦力钦聪促.
	pPC->UnsetBlock();

	//CPCMain pcMain;
	if(!uiResult) // 角菩
	{
		CPCMain::SendPacket_NPC_SHOP_SC_BUY(pPC, DEFAULT_ERROR_ID);
		return;
	}

	CPCMain::DSBuyFromNPC(pPC, iNpcID, iShopID, iSlot, iGMoney, &tDBPCItem);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_SELL_TO_NPC)
{
	int			iError;
	CHARID		iCharID;
	__int64		iGMoney;
	DBPCItem	tDBPCItem;
	TRASH_ITEM	tTrashItem;


	GETVALUE(iError);
	GETVALUE(iCharID);
	GETVALUE(iGMoney);
	GETDATA(&tDBPCItem,sizeof(DBPCItem));
	GETDATA(&tTrashItem, sizeof(TRASH_ITEM));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;
	//if(pPC->IsDead()) return;

	//CPCMain pcMain;
	//if(!iError)
	//	pcMain.DSSellToNPC(pPC, iGMoney, &tTrashItem);


}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_DIVIDE)
{
	CHARID		iCharID;
	DBPCItem	NewDBItem;
	DBPCItem	SrcDBItem;
	TRASH_ITEM	TrashItem;
	UINT8		uiResult;

	GETVALUE(uiResult);
	GETVALUE(iCharID);
	GETDATA(&NewDBItem, sizeof(DBPCItem));
	GETDATA(&SrcDBItem, sizeof(DBPCItem));
	GETDATA(&TrashItem, sizeof(TRASH_ITEM));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr <CPC> apPC(pPC);
	if(!pPC) return;

	// 喉废惑怕甫 秦力钦聪促.
	pPC->UnsetBlock();

	//CPCMain pcMain;
	if(!uiResult) // 角菩
	{
		CPCMain::SendPacket_ITEM_SC_DIVIDE(pPC, DEFAULT_ERROR_ID, NULL, NULL);
		return;
	}

	CPCMain::DSDivideItem(pPC, &NewDBItem, &SrcDBItem, &TrashItem);
}
DEFINE_PACKET_END()

// 酒捞袍胶懦阑 捞侩茄 酒捞袍魄概. 搬苞绰 STAT_SC_CHANGE_EX, ITEM_SC_TRASH 菩哦栏肺 努扼捞攫飘俊 价脚钦聪促.(泅犁 酒捞袍惑痢魄概 备炼客 悼老)
//ITEMSKILL_CS_SELL, 
// CONTAINER_SLOT	stSkillItemPos;	// 惑痢魄概漂荐胶懦阑 啊瘤绊 乐绰 厘馒茄酒捞袍沥焊
// int				iSkillID;		// 惑痢魄概 加己阑 啊瘤绊 乐绰 胶懦锅龋
// CONTAINER_ITEM	stSellItem;		// 魄概且 酒捞袍沥焊
DEFINE_PACKET_PROC2(ITEMSKILL_CS_SELL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	CONTAINER_SLOT	stSkillItemPos;	// 惑痢魄概漂荐胶懦阑 啊瘤绊 乐绰 厘馒茄酒捞袍沥焊
	int				iSkillID;		// 惑痢魄概 加己阑 啊瘤绊 乐绰 胶懦锅龋
	CONTAINER_ITEM	stSellItem;		// 魄概且 酒捞袍沥焊

	GETDATA(&stSkillItemPos, sizeof(CONTAINER_SLOT));
	GETVALUE(iSkillID);
	GETDATA(&stSellItem, sizeof(CONTAINER_ITEM));

	CPCMain::Proc_ITEMSKILL_CS_SELL(pPC, &stSkillItemPos, iSkillID, &stSellItem);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(ITEM_CS_MIX,pPC)
{
	int				iMixID			= 0;			// ITEM_MIX.LDT::PrimaryKey
	UINT8			iNumOfMaterial		= 0;
	MATERIAL_DATA	MaterialItemData[MAX_ITEM_MIX_MATERIALS] = {CONTAINER_TYPE_INVALID,0,0,};

	GETVALUE(iMixID);				// ITEM_ENCHANT.LDT::PrimaryKey
	GETVALUE(iNumOfMaterial);		// 犁丰 酒捞袍 困摹 
	if(iNumOfMaterial>MAX_ITEM_MIX_MATERIALS) iNumOfMaterial = MAX_ITEM_MIX_MATERIALS;
	GETDATA(MaterialItemData,sizeof(MATERIAL_DATA)*iNumOfMaterial);		// 犁丰 酒捞袍 困摹

	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	// 惑怕/喉废/磷澜 八荤
	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_MIX,pPC)  CharName = %s[%d], iDoing = %d, IsBlock() = %d\n, IsDead() = %d\n", 
			pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(),pPC->IsBlock(),pPC->IsDead());
		SC_ERROR(szError);
		CPCMain::SendPacket_ITEM_SC_MIX(pPC, DEFAULT_ERROR_ID, 0);
		return;
	}

	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_MIX	( pPC,iMixID, iNumOfMaterial, MaterialItemData);

	if( iErrorMsg != 0)
	{
		char szError[1000] = {0,};
		sprintf(szError, "Error[%d] : PC(%d) Item Mix (%d) [%d %d %I64d %d][%d %d %I64d %d][%d %d %I64d %d][%d %d %I64d %d][%d %d %I64d %d]\n", 
			iErrorMsg, 
			pPC->GetCharID(), 
			iMixID,
			MaterialItemData[0].iContainerType,
			MaterialItemData[0].iContainerSlot,
			MaterialItemData[0].iItemNo,
			MaterialItemData[0].iItemCount,
			MaterialItemData[1].iContainerType,
			MaterialItemData[1].iContainerSlot,
			MaterialItemData[1].iItemNo,
			MaterialItemData[1].iItemCount,
			MaterialItemData[2].iContainerType,
			MaterialItemData[2].iContainerSlot,
			MaterialItemData[2].iItemNo,
			MaterialItemData[2].iItemCount,
			MaterialItemData[3].iContainerType,
			MaterialItemData[3].iContainerSlot,
			MaterialItemData[3].iItemNo,
			MaterialItemData[3].iItemCount,
			MaterialItemData[4].iContainerType,
			MaterialItemData[4].iContainerSlot,
			MaterialItemData[4].iItemNo,
			MaterialItemData[4].iItemCount

		);
		SC_ERROR(szError);

		CPCMain::SendPacket_ITEM_SC_MIX(pPC, iErrorMsg,0);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_MIX)
{
	CHARID			iCharID			= 0;
	UINT8			iSuccessed		= 0;
	int				iMixID			= 0;
	UINT8			iNumOfMaterial	= 0;
	DBPCItem		tNewResult		= {0,};
	DBPCItem		tNewMaterial[MAX_ITEM_MIX_MATERIALS] = {0,	};
	TRASH_ITEM		tMaterialTrash[MAX_ITEM_MIX_MATERIALS] = {CONTAINER_TYPE_INVALID,0,0,};
	ITEMMIX_INFO	stItemMixInfo = {0,};

	GETVALUE(iCharID);
	GETVALUE(iSuccessed);
	GETVALUE(iMixID);
	GETDATA(&tNewResult, sizeof(DBPCItem));
	GETVALUE(iNumOfMaterial);
	if(iNumOfMaterial > MAX_ITEM_MIX_MATERIALS ) iNumOfMaterial = MAX_ITEM_MIX_MATERIALS;
	GETDATA(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
	GETDATA(tMaterialTrash, sizeof(TRASH_ITEM)*iNumOfMaterial);
	GETDATA(&stItemMixInfo, sizeof(ITEMMIX_INFO));

	CPC *pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC)
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC(ITEM_DS_MIX) -- if(!pPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharID = %d, uiResult = %d\n", iCharID, iSuccessed);
		SC_ERROR(szError);
		return;
	}

	CPCMain::Proc_ITEM_DS_MIX(pPC, iSuccessed, iMixID, tNewResult, iNumOfMaterial, tNewMaterial, tMaterialTrash);


}
DEFINE_PACKET_END()

// 惑磊蝶扁
DEFINE_PACKET_PROC2(GAMBLE_CS_REQ, pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);
	int				iGambleID			= 0;					// GAMBLE.LDT::_ITEM_ID
	UINT8			iBattingCount		= 0;				// 
	UINT8			iNumOfUseItem		= 0;				// 家葛且 酒捞袍
	TRASH_ITEM		tTrashItem[MAX_GAMBLE_MATERIALS] ;				// 荤侩且 酒捞袍 困摹沥焊
	UINT8			iNumOfAutoSell		= 0;
	int				aryAutoSellReward[MAX_GAMBLE_REWARD];			// 磊悼酒捞袍 迫扁

	// int				iGambleID;					// GAMBLE.LDT::_ITEM_ID
	// UINT8			iBettingCount;				// 
	// UINT8			iNumOfUseItem;				// 家葛且 酒捞袍
	// TRASH_ITEM		TrashItem[];				// 荤侩且 酒捞袍 困摹沥焊
	// UINT8			iNumOfAutoSell;				// 磊悼酒捞袍 迫扁
	// int				iAutoSellRewardID[];

	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iGambleID);
	GETVALUE(iBattingCount);
	GETVALUE(iNumOfUseItem);
	GETDATA(tTrashItem, sizeof(TRASH_ITEM)*iNumOfUseItem);
	GETVALUE(iNumOfAutoSell);
	GETDATA(aryAutoSellReward, sizeof(int)*iNumOfAutoSell);

		// 惑怕/喉废/磷澜 八荤
	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(GAMBLE_CS_REQ,pPC)  CharName = %s[%d], iDoing = %d, IsBlock() = %d\n, IsDead() = %d\n", 
			pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(),pPC->IsBlock(),pPC->IsDead());
		SC_ERROR(szError);

		CPacketComposer packet(GAMBLE_SC_REQ);
		packet << pPC->GetGUID();
		packet << DEFAULT_ERROR_ID;
		SENDPACKET2(pPC, packet);
		return;
	}

	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_GAMBLE_CS_REQ(pPC, iGambleID, iBattingCount, iNumOfUseItem,tTrashItem, iNumOfAutoSell, aryAutoSellReward);		
	if(iErrorMsg)
	{
		CPacketComposer packet(GAMBLE_SC_REQ);
		packet << pPC->GetGUID();
		packet << iErrorMsg;
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, "GAMBLE_SC_REQ %d [%d,%d,%s] %d %d %d %d %d\n", iErrorMsg, pPC->GetUserID(), pPC->GetCharID(), pPC->GetName(), pPC->GetDoing(), pPC->IsBlock(), pPC->GetStageID(), pPC->GetMapGroupID(), pPC->IsSetCounter(MASK(BATTLE)));
		SC_ERROR(szError);

	}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(GAMBLE_DS_REQ)
{

	int			iError		= LT_NO_ERROR;

	CHARID		iCharID		= 0;
	__int64		iGMoney		= 0; // CurrentEly
	UINT8		iNumOfMaterial	= 0;
	DBPCItem	tDBTrashItem[MAX_GAMBLE_MATERIALS]= {0,};
	UINT8		iNumOfItem		= 0;
#if 0
	DBPCItem	tDBPCItem[MAX_GAMBLE_BETTING]	= {0,};
#else
	DBPCItem	tDBPCItem[MAX_GAMBLE_RESULT]	= {0,};
#endif
	TRASH_ITEM	tTrashItem[MAX_GAMBLE_MATERIALS]	;
	int			iGambleID	= 0;
	UINT8		iNumOfBetting	= 0;
	int			aryRewardID[MAX_GAMBLE_BETTING] = {0,};
	UINT8		aryRewardAutoSell[MAX_GAMBLE_BETTING] = {0,};
	
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iError);
	GETVALUE(iCharID);

	CPC* pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(iError == LT_NO_ERROR )
		{
			GETVALUE(iGMoney);
			GETVALUE(iNumOfMaterial);
			GETDATA(tDBTrashItem, sizeof(DBPCItem)*iNumOfMaterial);
			GETVALUE(iNumOfItem);
			GETDATA(tDBPCItem, sizeof(DBPCItem)*iNumOfItem);
			// ---------------------------------------------------------------
			GETDATA(tTrashItem, sizeof(TRASH_ITEM)*iNumOfMaterial);
			GETVALUE(iGambleID);
			GETVALUE(iNumOfBetting);
			GETDATA(aryRewardID, sizeof(int)*iNumOfBetting);
			GETDATA(aryRewardAutoSell, sizeof(UINT8)*iNumOfBetting);

			CPacketComposer packet(GAMBLE_SC_REQ);
			packet << pPC->GetGUID();
			if(CPCMain::Proc_GAMBLE_DS_REQ(pPC, iNumOfItem, tDBPCItem, iNumOfMaterial,tDBTrashItem, tTrashItem))
			{
				pPC->UnsetBlock();

#if 0
				CONTAINER_ITEM aryContainerItem[MAX_GAMBLE_BETTING];
#else
				CONTAINER_ITEM aryContainerItem[MAX_GAMBLE_RESULT];
#endif
				ZeroMemory(aryContainerItem, sizeof(aryContainerItem));

				for(int i = 0; i< iNumOfItem; ++i)
				{
					aryContainerItem[i].SlotInfo.ContainerType	= (CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType;
					aryContainerItem[i].SlotInfo.SlotIndex		= tDBPCItem[i].ContainerInfo.SlotIndex;

					CPCMain::ConvertItemDataToItem(&tDBPCItem[i].ItemData, &aryContainerItem[i].Item);
				}

				packet << (GLOBAL_STRING_ID)0;
				packet << iGambleID;							// ErrorID啊 0版快父 傈价
				packet << iNumOfBetting;
				packet.PushBack(aryRewardID, sizeof(int)*iNumOfBetting);
				packet.PushBack(aryRewardAutoSell, sizeof(UINT8)*iNumOfBetting);
				packet << iNumOfItem;
				packet.PushBack(aryContainerItem, sizeof(CONTAINER_ITEM)*iNumOfItem);
				packet << iGMoney;
				packet << iNumOfMaterial;
				packet.PushBack(tTrashItem, sizeof(TRASH_ITEM)*iNumOfMaterial);

#ifdef _USE_COOLTIME_SAVE
				// mijin 20080707 白喉酒捞袍俊档 酿鸥烙 利侩夸没, 酿鸥烙 利侩
				CItemInfo *pInfo = GetItemInfoManager()->GetInfo(iGambleID);
				pPC->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);
#endif
			
			}
			else
			{
				packet << DEFAULT_ERROR_ID;
			}

			SENDPACKET2(pPC, packet);
		}
		else
		{

			//// Error
			//CPacketComposer packet(LOTTERY_DS_CHOICE);
			//packet << pPC->GetGUID();
			//packet << DEFAULT_ERROR_ID;
			//SENDPACKET2(pPC, packet);
		}
	}
}
DEFINE_PACKET_END()

// {{{ add by zjp 2008-09-04
DEFINE_PACKET_PROC2(ITEM_CS_EFFECTUPGRADE,pPC)
{
	int				iUpgradeID			= 0;
	CONTAINER_TYPE	iMainContainerType	= CONTAINER_TYPE_INVALID;
	UINT8			iMainContainerSlot	= 0;
	ITEMNO			iMainItemNo			= 0;
	MATERIAL_DATA	MaterialItemData	= {CONTAINER_TYPE_INVALID, 0, 0, 0};

	GETVALUE(iUpgradeID);
	GETVALUE(iMainContainerType);
	GETVALUE(iMainContainerSlot);
	GETVALUE(iMainItemNo);
	GETDATA(&MaterialItemData,sizeof(MATERIAL_DATA));

	CLTAutoPtr<CPC> apPC(pPC);
	if(!pPC) return;

	if(!pPC->CheckDoing(DOING_PLAY) || pPC->IsBlock() || pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "DEFINE_PACKET_PROC2(ITEM_CS_EFFECTUPGRADE,pPC)  CharName = %s[%d], iDoing = %d, IsBlock() = %d\n, IsDead() = %d\n", 
			pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(),pPC->IsBlock(),pPC->IsDead());
		SC_ERROR(szError);
		CPCMain::SendPacket_ITEM_SC_EFFECTUPGRADE(pPC, DEFAULT_ERROR_ID, iUpgradeID);
		return;
	}

	GLOBAL_STRING_ID iErrorMsg = CPCMain::Proc_ITEM_CS_EFFECTUPGRADE( pPC,iUpgradeID, iMainContainerType, iMainContainerSlot,iMainItemNo, 1, &MaterialItemData);

	if( iErrorMsg != 0)
	{
		char szError[1000] = {0,};
		sprintf(szError, "Error[%d] : PC(%d) Item Upgrade (%d) [%d %d %I64d][%d %d %I64d %d]\n", 
			iErrorMsg, 
			pPC->GetCharID(), 
			iUpgradeID,
			iMainContainerType,
			iMainContainerSlot,
			iMainItemNo,
			MaterialItemData.iContainerType,
			MaterialItemData.iContainerSlot,
			MaterialItemData.iItemNo,
			MaterialItemData.iItemCount
		);
		SC_ERROR(szError);

		CPCMain::SendPacket_ITEM_SC_EFFECTUPGRADE(pPC, iErrorMsg, iUpgradeID);
	}
}
DEFINE_PACKET_END()
// }}} add by zjp 2008-09-04

//	2008-11-03 获取宠物的详细信息
DEFINE_PACKET_PROC(ITEM_DS_GET_PET_DETAIL)
{
	ITEMNO			iItemNo = 0;
	USERID			iUID = 0;
	CHARID			iCharID = 0;
	UINT8			uSlotIndex = 0;
	UINT8			uiResult = 0;
	ITEMID			itemID = 0;
	t_PetAttr_Info	info;
	memset(&info, 0, sizeof(info));

	int				nSkillCount = 0;
	t_Pet_Skill		petSkill[4];
	memset(petSkill, 0, sizeof(petSkill));

	GETVALUE(uiResult);
	GETVALUE(iItemNo);
	GETVALUE(iUID);
	GETVALUE(iCharID);
	GETVALUE(uSlotIndex);
	GETVALUE(itemID);
	GETDATA(&info, sizeof(info));
	GETVALUE(nSkillCount);
	
	if (nSkillCount > 4)
	{
		GETDATA(petSkill, sizeof(petSkill));
	}
	else
	{
		GETDATA(petSkill, sizeof(petSkill[0]) * nSkillCount);
	}

	CPC* pPC = GetPCMgr()->FindByCharID(iCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		if(uiResult == LT_NO_ERROR )
		{
			// ... ... add CPetManager
			t_Pet_Attr		attr;
			memset(&attr, 0, sizeof(attr));

			attr.m_ItemNo			= iItemNo;
			attr.m_ePetStatus		= (ePetStatus)info.uPetStatus;
			attr.m_nShopInServerID	= info.uStayServerID;
			strncpy(attr.m_szName, info.szPetName, sizeof(attr.m_szName)-1);
			attr.m_nLevel			= info.lv;
			attr.m_nHp				= info.hp;
			attr.m_nSp				= info.sp;
			attr.m_nExp				= info.exp;
			attr.m_nSSp				= info.ssp;
			attr.m_itemID			= itemID;
			attr.m_nSlotIndex		= uSlotIndex;

			pPC->GetPetManager().AddPet(attr);

			//	添加宠物的技能
			CPet *pPet = pPC->GetPetManager().GetPet(iItemNo);
			if (pPet != NULL)
			{
				if (nSkillCount > 4)
				{
					for (int i = 0; i < 4; ++i)
					{
						pPet->AddSkill(petSkill[i]);
					}
				}
				else
				{
					for (int i = 0; i < nSkillCount; ++i)
					{
						pPet->AddSkill(petSkill[i]);
					}
				}
			}

			t_PetAttr_Info petInfoToClient;
			memset(&petInfoToClient, 0, sizeof(petInfoToClient));
			petInfoToClient.exp = attr.m_nExp;
			petInfoToClient.hp	= attr.m_nHp;
			petInfoToClient.lv	= attr.m_nLevel;
			petInfoToClient.sp	= attr.m_nSp;
			petInfoToClient.ssp	= attr.m_nSSp;
			memcpy(petInfoToClient.szPetName, attr.m_szName, sizeof(petInfoToClient.szPetName));
			petInfoToClient.uPetStatus = attr.m_ePetStatus;
			petInfoToClient.uStayServerID = attr.m_nShopInServerID;

			//	向客户端发送数据包
			CPacketComposer packet(PET_SC_GET_INFO);
			packet << uSlotIndex;
			packet << iItemNo;
			packet.PushBack(&petInfoToClient, sizeof(petInfoToClient));
			
			t_Pet_Skill_To_Client petSkillToClient[4];
			memset(petSkillToClient, 0, sizeof(petSkillToClient));
			int nSkillCountToClient = 0;

			for (size_t sIndex = 0; sIndex < pPet->GetSkillCount(); ++sIndex)
			{
				t_Pet_Skill petSkillTemp;
				memset(&petSkillTemp, 0, sizeof(petSkillTemp));

				bool bRes = pPet->GetSkill(sIndex, petSkillTemp);
				if (!bRes)
				{
					break;
				}
				petSkillToClient[nSkillCountToClient].nSkillID	= petSkillTemp.nSkillID;
				petSkillToClient[nSkillCountToClient].nLevel	= petSkillTemp.nSkillLevel;
				nSkillCountToClient++;
				if (nSkillCountToClient >= 4)
				{
					break;
				}
			}
			packet << nSkillCountToClient;
			packet.PushBack(petSkillToClient, sizeof(petSkillToClient[0]) * nSkillCountToClient);

			SENDPACKET2(pPC, packet);

			//	广播给别的玩家，当前宠物的信息
			CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
			packetPetAttrToClient << pPC->GetGUID();
			packetPetAttrToClient << (UINT8)uSlotIndex;
			packetPetAttrToClient << iItemNo;
			t_PetAttr_Info petAttrInfoToclient;
			memset(&petAttrInfoToclient, 0, sizeof(petAttrInfoToclient));
			petAttrInfoToclient.exp = attr.m_nExp;
			petAttrInfoToclient.hp  = attr.m_nHp;
			petAttrInfoToclient.lv	= attr.m_nLevel;
			petAttrInfoToclient.sp	= attr.m_nSp;
			petAttrInfoToclient.ssp	= attr.m_nSSp;
			memcpy(petAttrInfoToclient.szPetName, attr.m_szName, LEN_NAME);
			petAttrInfoToclient.uPetStatus = attr.m_ePetStatus;
			petAttrInfoToclient.uStayServerID = attr.m_nShopInServerID;
			packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));
			CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);

			if (attr.m_ePetStatus == enum_pet_playing)
			{
				CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
				if(pMsg)
				{				
					pMsg->Init(ITEM_SD_PET_ADD_ADDSSP_TO_SSP);
					*pMsg << attr.m_ItemNo;
					*pMsg << pPC->GetCharID();
					if(!GetDBJobQueueEx()->AddDBJob(pMsg))
					{
						GetDBJobQueueEx()->Free(pMsg);						
					}	
				}
			}
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_OPEN_SHOP)
{
	UINT8 uSuccess = 1;		//0为成功，1为失败
	USERID userID = 0;
	CHARID charID = 0;
	ITEMNO itemNo = 0; 
	UINT16 serverID = 0;
	UINT8 uShopStyle = 0;
	char szShopName[LEN_NAME];
	memset(szShopName, 0, sizeof(szShopName));
	UINT8 uItemCount = 0;
	FM_VIEWITEM items[MAX_SLOT];
	memset(items, 0, sizeof(items));
	TRASH_ITEM  trashItem[MAX_SLOT];	//	需要销毁的玩家身上的物品
	memset(trashItem, 0, sizeof(trashItem));

	GETVALUE(uSuccess);
	GETVALUE(userID);
	GETVALUE(charID);

	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC == NULL)
	{
		//	玩家此时下线，那么将商店添加到商店管理器中，因为此时添加，那么玩家下线，商店还开着
		return ;
	}
	if (uSuccess != 0)
	{
		//	开商店不成功,	发送不成功的包
		CPacketComposer packet(PET_SC_OPEN_PET_SHOP);
		packet << 1;
		SENDPACKET2(pPC, packet);
		pPC->UnsetBlock();
		return ;
	}
	GETVALUE(itemNo);
	GETVALUE(serverID);
	GETVALUE(uShopStyle);
	GETDATA(szShopName, sizeof(szShopName));
	GETVALUE(uItemCount);

	if (uItemCount > MAX_SLOT)
	{
		//SZ_ERROR("");
		pPC->UnsetBlock();
		return ;
	}
	GETDATA(items, sizeof(items[0]) * MAX_SLOT);
	GETDATA(trashItem, sizeof(trashItem));

	//	从玩家身上将物品删除
	for (int nIndex = 0; nIndex < MAX_SLOT; ++nIndex)
	{
		if (items[nIndex].stItem.iItemNo != 0)
		{
			CItem *pItem = pPC->GetItem(trashItem[nIndex].iContainerSlot.ContainerType, trashItem[nIndex].iContainerSlot.SlotIndex);
			if (pItem == NULL)
			{
				//SZ_ERROR("");
				continue;
			}
			if (pPC->TrashItem(pItem->GetPosContainer(), pItem->GetPosSlot(), pItem->GetStackNow()) <= 0) 
			{
				//SZ_ERROR("");
                continue;				
			}
			//	发送删除道具的包
			CPCMain::SendPacket_TRASH(pPC,1,&trashItem[nIndex]);
		}
	}
	//	向宠物商店管理器添加宠物商店

	//	更新宠物的状态为开店状态
	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	t_Pet_Attr petAttr;
	if (pPet != NULL)
	{
		petAttr = pPet->GetPetAttr();
		petAttr.m_ePetStatus = enum_pet_shop;
		petAttr.m_nShopInServerID = serverID;
		pPet->UpdatePetAttr(petAttr);

		//	广播玩家的宠物信息给周围的玩家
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

		CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);
	}
	else
	{
		pPC->UnsetBlock();
		return ;
	}

	//	商店的位置
	t_Pet_Shop_Pos shopPos;
	memset(&shopPos, 0, sizeof(shopPos));	
	
	shopPos.m_iIndunID		= pPC->GetIndunID();
	shopPos.m_iMapGroupID	= pPC->GetMapGroupID();
	shopPos.m_iStageID		= pPC->GetStageID();
	shopPos.m_PosX			= pPC->GetPosX();
	shopPos.m_PosY			= pPC->GetPosY();
	shopPos.m_uiRegionID	= pPC->GetRegionID();

	//	商店的外观
	t_Pet_Shop_Frame shopFrame;
	shopFrame.nStyleType	= uShopStyle;
	memcpy(shopFrame.szShopName, szShopName, sizeof(shopFrame.szShopName) - 1);

	char szPetNameTemp[LEN_NAME];
	char szCharNameTemp[LEN_NAME];
	memset(szPetNameTemp , 0, sizeof(szPetNameTemp));
	memset(szCharNameTemp, 0, sizeof(szCharNameTemp));
	memcpy(szPetNameTemp, petAttr.m_szName, LEN_NAME);
	memcpy(szCharNameTemp, pPC->GetName(), LEN_NAME);

	//	商店的物品
	CPetShopManager* pPetShopManager = CPetShopManager::Instance();
	if (!pPetShopManager->AddPetShop(userID, charID, itemNo, petAttr.m_itemID, petAttr.m_nLevel, shopPos, shopFrame, items, uItemCount, petAttr.m_nSSp, szPetNameTemp, szCharNameTemp))
	{
		//	添加商店不成功,	发送不成功的包
		CPacketComposer packet(PET_SC_OPEN_PET_SHOP);
		packet << 1;
		SENDPACKET2(pPC, packet);
		pPC->UnsetBlock();
		return ;
	}
	//	给玩家发送商店开成功
	CPacketComposer packet(PET_SC_OPEN_PET_SHOP);
	packet << 0;
	SENDPACKET2(pPC, packet);
	pPC->UnsetBlock();
}

DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_SHOP_BUY_ITEM)
{
	UINT8 uSuccess		= 2;			//	0为成功，1为失败
	ITEMNO itemNo		= 0;
	UINT8  uSlotIndex	= 0;		//	宠物商店的哪个位置
	CHARID	charID		= 0;			//	得到物品的玩家的ID
	__int64  moneyForAdd= 0;		//	玩家应该加回来的金钱
	DBPCItem dbPcItem;	//	得到的物品	
	memset(&dbPcItem, 0, sizeof(dbPcItem));

	GETVALUE(uSuccess);
	GETVALUE(itemNo);
	GETVALUE(uSlotIndex);
	GETVALUE(charID);
	GETVALUE(moneyForAdd);
	GETDATA(&dbPcItem, sizeof(dbPcItem));

	CPC *pPC = GetPCMgr()->FindByCharID(charID);

	if (uSuccess != 0)
	{
		//	如果玩家下线，那么不用通知了，因为数据库已经操作了
		if (pPC == NULL)
		{	
		}
		else
		{
			//	通知玩家购买不成功, 给玩家把金钱加回来
			pPC->UnsetBlock();
			CPCMain::AddMoney(pPC, moneyForAdd);

			//	通知玩家购买失败
			CPacketComposer packet(PET_SC_BUY_ITEM);
			packet << 1;
			SENDPACKET2(pPC, packet);
		}
		return ;
	}

	//	购买成功，但是玩家不在，那么，不需要通知玩家购买已经成功
	if (pPC != NULL)
	{
		//	通知玩家购买成功
		CPacketComposer packet(PET_SC_BUY_ITEM);
		packet << 0;
		SENDPACKET2(pPC, packet);
		//	通知玩家获得物品
		CPCMain::DSAddItem(pPC, &dbPcItem);
		pPC->UnsetBlock();
	}

	//	在宠物商城上广播消息，告诉其他买家,某个位置的物品已经被购买
	CPetShop *pPetShop = CPetShopManager::Instance()->GetPetShopByItemNo(itemNo);
	if (pPetShop != NULL)
	{
		//	更新宠物商城物品的信息
		pPetShop->UpdateSelledFlag(uSlotIndex - 1);
		//	广播消息
		CPacketComposer packet(PET_SC_UPDATE_PET_SHOP_ITEM);
		packet << pPetShop->GetGUID();
		packet << uSlotIndex;
		pPetShop->BroadCastMsg(packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_CLOSE_PET_SHOP)
{
	UINT8 uSuccess = 2;			//	0为成功，1为失败
	ITEMNO itemNo = 0;			//	宠物的ID	
	CHARID charID = 0;

	GETVALUE(uSuccess);
	GETVALUE(itemNo);
	GETVALUE(charID);

	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC == NULL)
	{
		return ;
	}
	CPacketComposer packet(PET_SC_CLOSE_PET_SHOP);

	if (uSuccess != 0)
	{
		pPC->UnsetBlock();
		//	关闭失败,发送关闭失败的数据包
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}	

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	//	更新宠物状态
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	petAttr.m_ePetStatus = enum_pet_shop_closing;
	pPet->SetPetAttr(petAttr);

	//	广播玩家的宠物信息给周围的玩家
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

	CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);

	//	向Mgmt发送关闭商店的数据包
	CPacketComposer packetToMGMT(GM_CLOSE_PET_SHOP);
	packetToMGMT << pPet->GetPetAttr().m_ItemNo;
	packetToMGMT << pPet->GetUserID();
	packetToMGMT << pPet->GetCharID();
	if(g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packetToMGMT.GetBuffer(), packetToMGMT.GetLength());		
	}

	//	发送结算数据包到DB
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) 
	{
		//	无法创建数据库操作，返回
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	pMsg->Init(ITEM_SD_PET_SHOP_TO_HOUSING);
	*pMsg << pPC->GetCharID();
	*pMsg << itemNo;

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_SHOP_TO_HOUSING)
{
	CHARID	charID = 0;			//	得到物品的玩家的ID
	ITEMNO  itemNo = 0;
	t_Pet_Shop_Info	dbInfo[MAX_SLOT];	//	得到的物品
	memset(dbInfo, 0, sizeof(dbInfo));

	GETVALUE(itemNo);
	GETVALUE(charID);
	GETDATA(dbInfo, sizeof(dbInfo));

	//	
	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC == NULL)
	{
		return ;
	}
	//int nTotalCount = 0;
	//ITEM itemPack[MAX_SLOT];
	//memset(itemPack, 0, sizeof(itemPack));
	//for (int i = 0; i < MAX_SLOT; ++i)
	//{
	//	if (dbInfo[i].viewItem.stItem.iItemID > 0 && dbInfo[i].uSelledFlag == 0)
	//	{
	//		memcpy(&itemPack[nTotalCount], &dbInfo[i].viewItem.stItem, sizeof(itemPack[0]));
	//		nTotalCount++;
	//	}
	//}

	//DBPCItem dbItems[MAX_SLOT];
	//memset(dbItems, 0, sizeof(dbItems));

	
	//if (pPC->ReserveContainerSlotItem(nTotalCount, itemPack, dbItems) != nTotalCount)
	//{
	//	//	仓库已满，无法完成, 发送消息给玩家，叫玩家去清理仓库
	//	pPC->UnsetBlock();
	//	GLOBAL_STRING_ID	iErrorID = 1;
	//	packet << iErrorID;
	//	SENDPACKET2(pPC, packet);
	//	return ;
	//}

	CPacketComposer packet(PET_SC_CLOSE_PET_SHOP);

	t_Pet_Shop_Info_To_House InfoToHouse[MAX_SLOT];
	memset(InfoToHouse, 0, sizeof(InfoToHouse));

	//	取出对应的物品放置的仓库位置
	int nCanAddItemIndex = 0;
	vector<CONTAINER_TYPE> vecConType;	//	用来记录需要调用哪个ContainerType的ClearEmptySlotForCircle()函数
	vecConType.clear();

	for (int i = 0; i < MAX_SLOT; ++i)
	{
		if (dbInfo[i].viewItem.stItem.iItemID > 0 && dbInfo[i].uSelledFlag == 0)
		{
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(dbInfo[i].viewItem.stItem.iItemID);
			if (!pItemInfo)
			{
				pPC->UnsetBlock();
				GLOBAL_STRING_ID	iErrorID = 1;
				packet << iErrorID;
				SENDPACKET2(pPC, packet);
				for (size_t sIndex = 0; sIndex < vecConType.size();++sIndex)
				{
					CContainer *pDestContainer = pPC->GetContainer(vecConType.at(sIndex));
					if (pDestContainer != NULL)
					{
						pDestContainer->ClearEmptySlotForCircle();
					}
				}
				return ;
			}
			CContainer *pDestContainer = pPC->GetContainer((CONTAINER_TYPE)pItemInfo->m_InventoryType);
			if(!pDestContainer)
			{
				pPC->UnsetBlock();
				GLOBAL_STRING_ID	iErrorID = 1;	//	仓库的位置不对	
				packet << iErrorID;
				SENDPACKET2(pPC, packet);
				for (size_t sIndex = 0; sIndex < vecConType.size();++sIndex)
				{
					CContainer *pDestContainer = pPC->GetContainer(vecConType.at(sIndex));
					if (pDestContainer != NULL)
					{
						pDestContainer->ClearEmptySlotForCircle();
					}
				}
				return ;
			}
			UINT8 uSlotIndex = pDestContainer->GetEmptySlotForCircle();
			if (uSlotIndex == 0)
			{
				pPC->UnsetBlock();
				GLOBAL_STRING_ID	iErrorID = 13001449;	//	仓库满了
				packet << iErrorID;
				SENDPACKET2(pPC, packet);
				for (size_t sIndex = 0; sIndex < vecConType.size();++sIndex)
				{
					CContainer *pDestContainer = pPC->GetContainer(vecConType.at(sIndex));
					if (pDestContainer != NULL)
					{
						pDestContainer->ClearEmptySlotForCircle();
					}
				}
				return ;
			}
			
			bool bFinded = false;
			for (size_t sIndex = 0; sIndex < vecConType.size();++sIndex)
			{
				if (vecConType.at(sIndex) == (CONTAINER_TYPE)pItemInfo->m_InventoryType)
				{
					bFinded = true;
					break;
				}
			}
			if (!bFinded)
			{
				vecConType.push_back((CONTAINER_TYPE)pItemInfo->m_InventoryType);
			}
			InfoToHouse[i].slot.ContainerType	= (CONTAINER_TYPE)pItemInfo->m_InventoryType;
			InfoToHouse[i].slot.SlotIndex		= uSlotIndex;
			nCanAddItemIndex++;
		}
		InfoToHouse[i].itemNo = dbInfo[i].viewItem.stItem.iItemNo;
	}
	//	清空使用的SLOT
	for (size_t sIndex = 0; sIndex < vecConType.size();++sIndex)
	{
		CContainer *pDestContainer = pPC->GetContainer(vecConType.at(sIndex));
		if (pDestContainer != NULL)
		{
			pDestContainer->ClearEmptySlotForCircle();
		}
	}
	__int64 nGettedmoney = 0;
	//	计算卖出物品的金钱
	for (int i = 0; i < MAX_SLOT; ++i)
	{
		if (dbInfo[i].uSelledFlag == 1)
		{
			nGettedmoney = nGettedmoney + dbInfo[i].viewItem.stFM_Item.uiPrice;
		}
	}
	__int64 nNowMoney = pPC->GetMoney() + nGettedmoney;

	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) 
	{
		//	无法创建数据库操作，返回
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	pMsg->Init(ITEM_SD_PET_SHOP_TO_HOUSING_ACT);
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << itemNo;
	*pMsg << nGettedmoney;
	*pMsg << nNowMoney;
	pMsg->PushBack(InfoToHouse, sizeof(InfoToHouse));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		//	无法创建数据库操作，返回
		pPC->UnsetBlock();
		GetDBJobQueueEx()->Free(pMsg);
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_SHOP_TO_HOUSING_ACT)
{
	UINT8 uSuccess		= 2;
	CHARID charID		= 0;
	UINT8 uItemCount	= 0;
	ITEMNO itemNo		= 0;
	__int64 nGettedMoney = 0;
	DBPCItem dbItems[MAX_SLOT];		//	得到的物品
	memset(dbItems, 0, sizeof(dbItems));
	
	GETVALUE(uSuccess);
	GETVALUE(charID);
	GETVALUE(itemNo);
	GETVALUE(nGettedMoney);
	GETVALUE(uItemCount);
	GETDATA(dbItems, sizeof(dbItems[0]) * uItemCount);


	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC == NULL)
	{
		return ;
	}

	CPacketComposer packet(PET_SC_CLOSE_PET_SHOP);
	if (uSuccess != 0)
	{
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		//	不成功
		return ;
	}

	for (UINT8 uIndex = 0; uIndex < uItemCount; ++uIndex)
	{
		CPCMain::DSAddItem(pPC, &dbItems[uIndex]);
	}

	CPCMain::AddMoney(pPC, nGettedMoney);

	//	更新宠物的状态为非摆摊状态
	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		//	解除玩家的锁定
		pPC->UnsetBlock();
		GLOBAL_STRING_ID	iErrorID = 1;
		packet << iErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	petAttr.m_ePetStatus = enum_pet_playing;
	pPet->SetPetAttr(petAttr);

	////	广播玩家的宠物信息给周围的玩家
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
	CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);

	GLOBAL_STRING_ID	iErrorID = 0;
	packet << iErrorID;
	SENDPACKET2(pPC, packet);
	//	解除玩家的锁定
	pPC->UnsetBlock();

	//	投递数据库事件，获取宠物的信息,重新从数据库中获取最新的宠物信息，避免发生数据错误
	//CDBJobMsg* pMsg1 = GetDBJobQueueEx()->AllocDBJobMsg();
	//if(!pMsg1) return;
	//pMsg1->Init(ITEM_SD_GET_PET_DETAIL);
	//pMsg1->PushBack(itemNo);
	//pMsg1->PushBack(pPC->GetUserID());
	//pMsg1->PushBack(charID);
	//UINT8 uSlotIndex = (UINT8)pPet->GetPetAttr().m_nSlotIndex;
	//*pMsg1 << uSlotIndex;
	//*pMsg1 << pPet->GetPetAttr().m_itemID;
	//if(!GetDBJobQueueEx()->AddDBJob(pMsg1))
	//{
	//	GetDBJobQueueEx()->Free(pMsg1);
	//}	
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_LEARN_SKILL)
{
	UINT8 uSuccess = 0;
	CHARID charID = 0;
	ITEMNO	itemNo = 0;
	int		nSkillID = 0;
	int		nLevel = 0;

	GETVALUE(uSuccess);
	GETVALUE(charID);
	GETVALUE(itemNo);
	GETVALUE(nSkillID);
	GETVALUE(nLevel);

	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC == NULL)
	{
		//	玩家不存在，不用通知了
		return ;
	}
	CPacketComposer packet(PET_SC_LEARN_SKILL);
	GLOBAL_STRING_ID ErrorID = 0;
	if (uSuccess != 0)
	{
		//	学习技能失败，发送失败的通知
		ErrorID = 1;
		packet << ErrorID;
		SENDPACKET2(pPC, packet);
		return ;
	}

	//	学习技能成功，发送成功的通知包
	packet << ErrorID;
	packet << itemNo;
	packet << nSkillID;
	packet << nLevel;
	SENDPACKET2(pPC, packet);

	//	给宠物添加技能
	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		//	宠物不存在
		return ;
	}

	t_Pet_Skill petSkill;
	petSkill.nSkillID		= nSkillID;
	petSkill.nSkillLevel	= nLevel;
	pPet->AddSkill(petSkill);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_DISCARD_SKILL)
{
	UINT8 uSuccess		= 0;
	CHARID	charID		= 0;
	ITEMNO	itemNo		= 0;
	int		nSkillID	= 0;
	int		nLevel		= 0;

	GETVALUE(uSuccess);
	GETVALUE(charID);
	GETVALUE(itemNo);
	GETVALUE(nSkillID);
	GETVALUE(nLevel);

	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC == NULL)
	{
		return ;
	}
	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		return ;
	}
	CPacketComposer packet(PET_SC_DISCARD_SKILL);
	GLOBAL_STRING_ID errorID = 0;
	if (uSuccess != 0)
	{
		errorID = 1;
		SENDPACKET2(pPC, packet);
		return ;
	}

	packet << itemNo;
	packet << nSkillID;
	packet << nLevel;
	SENDPACKET2(pPC, packet);

	//	去掉宠物技能
	t_Pet_Skill petSkill;
	petSkill.nSkillID = nSkillID;
	petSkill.nSkillLevel = nLevel;
	pPet->DiscardSkill(petSkill);	

}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC(ITEM_DS_PET_DEDUCT_SSP)
{
	UINT8   uSuccess = 0;
	ITEMNO  itemNo = 0;
	int		nPoint = 0;	//	当前的ssp点数
	CHARID  charID = 0;	//	用来给玩家发送数据包
	BYTE	byType = 0;
	
	GETVALUE(uSuccess);
	GETVALUE(itemNo);
	GETVALUE(nPoint);
	GETVALUE(charID);
	GETVALUE(byType);


	//	扣点不成功，关闭商店
	if (uSuccess != 0)
	{
		CPetShop *pPetShop = CPetShopManager::Instance()->GetPetShopByItemNo(itemNo);
		if (pPetShop != NULL)
		{
			CPetShopManager::Instance()->ClosePetShop(itemNo);			
		}
		return ;
	}

	//	向mgmt发送扣点信息，通知给客户端显示用
	CPacketComposer packet(GM_PET_USE_SSP);
	packet << charID;
	packet << itemNo;
	packet << nPoint;
	if(g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());		
	}    

	if (nPoint <= 0)
	{
		//	没有点了，关闭商店
		CPetShopManager::Instance()->ClosePetShop(itemNo);
		return ;
	}	
	//	设置扣费时间
	if (byType == 1)
	{
		CPetShop *pPetShop = CPetShopManager::Instance()->GetPetShopByItemNo(itemNo);
		//	设置当前的SSP
		pPetShop->SetCurSSP(nPoint);
		if (pPetShop != NULL)
		{
			//pPetShop->SetShopDeduceTime(time(NULL));
		}
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_ADD_ADDSSP)
{
	UINT8 uSuccess = 0;
	ITEMNO itemNo = 0;
	int		nPoint = 0;	 //	添加的点数
	CHARID  charID = 0;

	GETVALUE(uSuccess);
	GETVALUE(itemNo);
	GETVALUE(nPoint);
	GETVALUE(charID);

	if (uSuccess != 0)
	{
		return ;
	}
	
	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC != NULL)
	{	
		CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
		if (pPet != NULL)
		{
			t_Pet_Attr petAttr = pPet->GetPetAttr();
			if (petAttr.m_ePetStatus == enum_pet_playing)
			{
				//	调用存储过程，将两个值相加
				CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
				if(!pMsg)
				{
					return;
				}
				pMsg->Init(ITEM_SD_PET_ADD_ADDSSP_TO_SSP);
				*pMsg << itemNo;
				*pMsg << charID;
				if(!GetDBJobQueueEx()->AddDBJob(pMsg))
				{
					GetDBJobQueueEx()->Free(pMsg);
					return;
				}
				return ;
			}
		}
	}
	
	//	向MGMT发送冲值信息，通知其他的服务器
	CPacketComposer packet(GM_PET_ADD_SSP);
	packet << charID;
	packet << itemNo;
	packet << nPoint;		//	添加的SSP点数
	if(g_Connector2MS.IsConnected())
	{
		g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());		
	}    
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(ITEM_DS_PET_ADD_ADDSSP_TO_SSP)
{
	UINT8 uSuccess = 0;
	ITEMNO itemNO = 0;
	int    nPoint = 0;
	CHARID charID = 0;	
		
	GETVALUE(uSuccess);
	GETVALUE(itemNO);
	GETVALUE(nPoint);
	GETVALUE(charID);

	if (uSuccess != 0)
	{
		return ;
	}

	CPC *pPC = GetPCMgr()->FindByCharID(charID);
	if (pPC == NULL)
	{	
		//	通知其他的服务器，玩家的SSP已经改变
		CPacketComposer packet(GM_PET_USE_SSP);
		packet << charID;
		packet << itemNO;
		packet << nPoint;
		if(g_Connector2MS.IsConnected())
		{
			g_Connector2MS.SendBufferEx(packet.GetBuffer(), packet.GetLength());		
		}    
		return ;
	}

	CPet *pPet = pPC->GetPetManager().GetPet(itemNO);
	if (pPet == NULL)
	{
		return ;
	}
	t_Pet_Attr petAttr = pPet->GetPetAttr();
	petAttr.m_nSSp = nPoint;
	pPet->SetPetAttr(petAttr);

	//	发送信息给玩家，SSP改变	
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
}
DEFINE_PACKET_END()