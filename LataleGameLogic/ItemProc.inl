
/*
// 생성자
CItemProc::CItemProc()
{
}

CItemProc::~CItemProc()
{
	SAFE_DELETE(m_pInstance);
}

inline 
void CItemProc::Test(CPC *pc)
{
	CONTAINER_ITEM tTest[5];
	tTest[0].SlotInfo.ContainerType=INVENTORY_EQUIP;
	tTest[0].SlotInfo.SlotIndex=3;
	tTest[0].Item.iItemID = 20;
	tTest[0].Item.iStackCount = 100;

	tTest[3].Item.iItemID = 3;
	tTest[3].Item.iStackCount =1;

	DebugPrint("SendPacket_CONTAINER_INFO\n");
	SendPacket_CONTAINER_INFO(pc, &tTest[0]);
	DebugPrint("SendPacket_CONTAINER_INFOS\n");
	SendPacket_CONTAINER_INFOS(pc,4,tTest);


	// 아이템 줍기 성공. (해당 몹 인벤의 슬롯을 클리어 해준다.)
	LOOTING_ITEM tLootItem;

	tLootItem.iMobID=222;
	tLootItem.iSlotIndex=3;
	SendPacket_LOOTING(pc,&tLootItem);

	TRASH_ITEM tTrashItem;

	tTrashItem.iContainerSlot.ContainerType=INVENTORY_EQUIP;
	tTrashItem.iCount = 0;
	SendPacket_TRASH(pc,&tTrashItem);

	SendPacket_ALARM(pc,NO_SPACE);
	// 아이템 파괴 성공 ( 해당 인벤의 슬롯을 클리어 해줌)


	CHANGE_SLOT tSlotItem;

	tSlotItem.SrcSlotInfo.ContainerType=INVENTORY_EQUIP;
	tSlotItem.SrcSlotInfo.SlotIndex=3;
	tSlotItem.iCount = 3;
	tSlotItem.DestSlotInfo.ContainerType = INVENTORY_EQUIP;
	tSlotItem.DestSlotInfo.SlotIndex=7;

	SendPacket_CHANGE_SLOT(pc,&tSlotItem);

}

inline 
void CItemProc::SendPacket_ALARM(CPC *pc, const EXCEPTION_CODE iCode)
{

	CPacketComposer packet(ITEM_SC_ALARM);
	packet.PushBack(pc->GetCharID());
	packet.PushBack(iCode);
	SendPacket(pc,packet.GetBuffer(),packet.GetLength());
}

inline 
void CItemProc::SendPacket_CONTAINER_INFO(CPC *pc, CONTAINER_ITEM *pContainerItem)
{
	CPacketComposer packet(ITEM_SC_CONTAINER_INFO);
	packet.PushBack(pc->GetCharID());
	//packet.PushBack(&CharInfo[i],sizeof(CharInfo[i]));
	packet.PushBack(pContainerItem, sizeof(CONTAINER_ITEM));
	SendPacket(pc,packet.GetBuffer(),packet.GetLength());
}

inline 
void CItemProc::SendPacket_CONTAINER_INFOS(CPC *pc,const UINT16 iTotalCount,CONTAINER_ITEM *pContainerItem)
{
	CPacketComposer packet(ITEM_SC_CONTAINER_INFOS);
	packet.PushBack(pc->GetCharID());
	packet.PushBack(iTotalCount);
	packet.PushBack(pContainerItem, sizeof(CONTAINER_ITEM)*iTotalCount);
	SendPacket(pc,packet.GetBuffer(),packet.GetLength());
}

inline 
void CItemProc::SendPacket_LOOTING(CPC *pc,LOOTING_ITEM *pLootingItem)
{
	CPacketComposer packet(ITEM_SC_LOOTING);
	packet.PushBack(pc->GetCharID());
	packet.PushBack(pLootingItem,sizeof(LOOTING_ITEM));
	SendPacket(pc,packet.GetBuffer(),packet.GetLength());
}

inline 
void CItemProc::SendPacket_CHANGE_SLOT(CPC *pc, CHANGE_SLOT *tSlotItem)
{
	CPacketComposer packet(ITEM_SC_TRASH);
	packet.PushBack(pc->GetCharID());
	packet.PushBack(tSlotItem,sizeof(CHANGE_SLOT));
	SendPacket(pc,packet.GetBuffer(),packet.GetLength());
}

inline 
void CItemProc::SendPacket_TRASH(CPC *pc, TRASH_ITEM *pTrashItem)
{
	CPacketComposer packet(ITEM_SC_TRASH);
	packet.PushBack(pc->GetCharID());
	packet.PushBack(pTrashItem,sizeof(TRASH_ITEM));
	SendPacket(pc,packet.GetBuffer(),packet.GetLength());
}


inline
void CItemProc::Looting(CPC *pc, LOOTING_ITEM *pLootingItem)
{ 
	if(!pLootingItem) return ; // error 처리
	
	int iResult = 0;
	EXCEPTION_CODE iCode;
	ITEMID iItemID;
	UINT8 iCount;
	CItemInfo *pItemInfo = NULL;	

	// 몹에서 루팅 아이템 정보 얻기 호출
		iItemID = 3;
		iCount = 5;
		CHANNELID iChannel=1;
	
	
	// 몹에서 루팅 아이템 정보 얻기

	pItemInfo = GetItemManager()->GetInfo(iItemID);

	iResult = pc->CreatItem2Inventory(pItemInfo, iCount,iChannel,ITEM_CREATE_TYPE_LOOTING );

	if(iResult > 0)
	{
		// 성공 
		SendPacket_LOOTING(pc,pLootingItem);

		// 자기 자신의 인벤 정보 보냄.
		CONTAINER_ITEM tContainerItem;
		memset(&tContainerItem,0,sizeof(tContainerItem));
		pc->MakeContainerItem(pItemInfo->m_InventoryType,iResult,&tContainerItem);
		SendPacket_CONTAINER_INFO(pc, &tContainerItem);
	}
	else
	{
		// iError-> Code 로 변환.
			
		SendPacket_ALARM(pc,UNKNOWN);
	}
}

inline
void CItemProc::Trash(CPC *pc, TRASH_ITEM *pTrashItem)
{ 
	if(!pTrashItem) return ; // error 처리
	if(!pc) return;

	bool Result;
	
	if(pc->TrashItem(pTrashItem->iContainerSlot.ContainerType,pTrashItem->iContainerSlot.SlotIndex,pTrashItem->iCount))
	{
		// 성공 
		SendPacket_TRASH(pc,pTrashItem);
	}
	else
	{
		// iError-> Code 로 변환.
		SendPacket_ALARM(pc,UNKNOWN);
	}
}

inline
void CItemProc::Init(CPC *pc, UINT8 iTotalItem)
{
	UINT8 iSlot ;
	UINT8 iLast  = 0;

	// 테스트
		iTotalItem = 200; // 방법을 모색해 보자.
	// 테스트

	if(iTotalItem > 0)
	{
		CONTAINER_ITEM *tContainerItem = new CONTAINER_ITEM[iTotalItem];
		memset(tContainerItem, 0, sizeof(CONTAINER_ITEM)*iTotalItem);

		for(UINT8 tType = INVENTORY_EQUIP; CONTAINER_MAX >= tType; ++tType)
		{
			iSlot = 1;

			for(iSlot ; iSlot < pc->GetMaxSlot((CONTAINER_TYPE)tType); ++iSlot)
			{

				if(pc->MakeContainerItem((CONTAINER_TYPE)tType,iSlot,&tContainerItem[iLast]))
				{
					++iLast;
				}
			}
		}

		SendPacket_CONTAINER_INFOS(pc, iTotalItem,tContainerItem); 
///		if(iLast == iTotalItem) // 검증용
//		{
//          이후 변경하자.
//			SendPacket_CONTAINER_INFOS(pc, iTotalItem,tContainerItem); 
//		}
//		else
//		{
//			DebugPrint("iLast: %d, iTotalItem: %d\n",iLast,iTotalItem);
//		}
//

	}



}


inline
void CItemProc::ChangeSlot(CPC *pc,CHANGE_SLOT *tChangeSlot)
{
		
	if(!pc) return;
	if(!tChangeSlot) return;

}

*/