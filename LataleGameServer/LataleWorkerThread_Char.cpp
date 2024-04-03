// LataleWorkerThread_Char.cpp

#include "stdafx.h"

#include "LataleGameLogicThread.h"

#include "pc.h"
#include "PCManager.h"

#include "PCMain.h"

#include "Util.h"

#include "WaitingListManager.h"

#include "../LataleGameLogic/ItemManager.h"
#include "../LataleGameLogic/ItemInfo.h"
#include "../LataleGameLogic/FetchLevel.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern WORLD_ID g_WorldID;

DEFINE_PACKET_PROC2(CHAR_CS_CHARINFO,pPC)
{
	RESULTCODE resultCode = LT_ERROR_FAILED;
	CHARID			charID = 0;

	GETVALUE(charID);

	CHARACTER_INFO2	charInfo2;
	memset(&charInfo2,0,sizeof(CHARACTER_INFO2));
	pPC->GetCharInfo2(&charInfo2);

	CPacketComposer packet(CHAR_SC_CHARINFO);
	packet.PushBack(resultCode);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(&charInfo2,sizeof(charInfo2));
	SENDPACKET2(pPC,packet);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(CHAR_CS_STATUSINFO,pPC)
{
	CHARID charID = 0;
	GETVALUE(charID);

	STATUS_INFO statusInfo;
	memset(&statusInfo,0,sizeof(STATUS_INFO));
	pPC->GetCharStatInfo(&statusInfo); // rowid

	CPacketComposer packet(CHAR_SC_STATUSINFO);
	packet.PushBack(pPC->GetGUID()); // rowid
	packet.PushBack(&statusInfo,sizeof(statusInfo));
	SENDPACKET2(pPC,packet);
}
DEFINE_PACKET_END()



DEFINE_PACKET_PROC2(CHAR_CS_ACTION,pPC)
{
	//ACTIONID		actionID = 0;
	//CHARID			charID = pPC->GetCharID();

	assert(false && "CHAR_CS_ACTION");

	//GETVALUE(actionID);

	//CPacketComposer packet(CHAR_SC_ACTION);
	//packet.PushBack(charID);
	//packet.PushBack(actionID);
	//SENDPACKET2(pPC,packet);

	//BROADCASTPACKET(packet,0);
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CHAR_CS_SET_QUICK_SLOT,pPC)
{
	UINT8			iNumOfQuickSlot;
	GETVALUE(iNumOfQuickSlot); // ±³È¯¿ëÀ¸·Î ÃÖ´ë µÎ°³±îÁö¸¸ Çã¿ë	

	QUICK_SLOT      tQuickSlotInfo[MAX_QUICK_SLOT] = {0,};

	CLTAutoPtr<CPC> apPC(pPC);

	//if (iNumOfQuickSlot > 2) return ;
	for(int i=0; i<iNumOfQuickSlot; ++i)
	{

		GETVALUE(tQuickSlotInfo[i]);

		pPC->GetQuickSlotInfo().SetSlotData(tQuickSlotInfo[i].iSlotIndex, tQuickSlotInfo[i].LinkedData);
	}


	CPacketComposer packet(CHAR_SC_QUICK_SLOT);

	packet << pPC->GetGUID();
	packet << iNumOfQuickSlot;
	packet.PushBack(tQuickSlotInfo, sizeof(QUICK_SLOT)*iNumOfQuickSlot);

	SENDPACKET2(pPC, packet);

}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CHAR_CS_FACING,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	unsigned char ucFacing;
	GETVALUE(ucFacing);

	FACING eFacing = FACING_LEFT;
	if( ucFacing > 1 )
		eFacing = FACING_RIGHT;

	pPC->GetCoordPhysics()->SetDirection(eFacing);
	
	CPacketComposer packet(CHAR_SC_FACING);
	packet << pPC->GetGUID();
	packet << ucFacing;

	CPCMain::SendPacketToAroundRegions(pPC,packet);
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(CHAR_CS_REVIVAL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int		iSavePointID;
	ITEMNO	iConsumeItemNO = 0;
	TRASH_ITEM ConsumeItem = {CONTAINER_TYPE_INVALID,0,0};

	GETVALUE(iSavePointID);		// MAPEVENT.LDT :: ITEM_ID
	GETVALUE(iConsumeItemNO);
	GETDATA(&ConsumeItem,sizeof(TRASH_ITEM));

	if(pPC->IsDead() && !pPC->CheckDoing(DOING_CASHSHOP))
	{
		UINT iEventTypeID = pPC->GetRevivalMap();
		if(iSavePointID == SAVEPOINT_TYPE_TOWN) iEventTypeID = pPC->GetTownMap();
		CPCMain::Revival(pPC, iEventTypeID, iConsumeItemNO, &ConsumeItem);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CHAR_CS_PVP_REVIVAL,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	if(pPC->GetRevivalTime() < GetTickCount()) 
	{
		CPCMain::Revival(pPC);
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(CHAR_CS_CHANGE_CLASS,pPC)
{
	CLTAutoPtr<CPC> apPC(pPC);

	int		iClassChangeID;
	TRASH_ITEM	tTrashItem ;

	GETVALUE(iClassChangeID);		// MAPEVENT.LDT :: ITEM_ID
	GETDATA(&tTrashItem,sizeof(TRASH_ITEM));

	LogicError iError = CPCMain::Proc_CHAR_CS_CHANGE_CLASS(pPC, iClassChangeID, tTrashItem);
	if(iError)
	{
		CPacketComposer packet(CHAR_SC_CHANGE_CLASS);
		packet << pPC->GetGUID();
		packet << DEFAULT_ERROR_ID;
		SENDPACKET2(pPC, packet);

		char szError[512] = {0,};
		sprintf(szError, " %d = Proc_CHAR_CS_CHANGE_CLASS(pPC, %d, tTrashItem) -- if(pPC->IsBlock())\n", iError, iClassChangeID);
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], GetDoing() = %d, IsBlock() = %d, IsDead() = %d \n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing(), pPC-pPC->IsBlock(), pPC->IsDead() );
		SC_ERROR(szError);

		// Send Packet

	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC(CHAR_DS_CHANGE_CLASS)
{
	int			iError		= LT_NO_ERROR;
	CHARID		uiCharID		= 0;
	int			iClassChangeID = 0;
	__int64		iGMoney		= 0; // CurrentEly
	UINT8		iItemCnt	= 0;
	DBPCItem	tDBPCItem[MAX_CLASS_CHANGE_ITEM]	= {0,};
	TRASH_ITEM	tTrashItem	;
	DBPCItem	tDBTrashItem= {0,};
	
	ZeroMemory(&tTrashItem, sizeof(TRASH_ITEM));

	GETVALUE(iError);
	GETVALUE(uiCharID);

	CPC* pPC = GetPCMgr()->FindByCharID(uiCharID);
	CLTAutoPtr<CPC> apPC(pPC);
	if(pPC)
	{
		pPC->UnsetBlock();
		if(iError == LT_NO_ERROR )
		{
			GETVALUE(iClassChangeID);
			GETVALUE(iGMoney);
			GETVALUE(iItemCnt);
			GETDATA(tDBPCItem, sizeof(DBPCItem)*iItemCnt);
			GETDATA(&tTrashItem, sizeof(TRASH_ITEM));
			GETDATA(&tDBTrashItem, sizeof(DBPCItem));

			CPacketComposer packet(CHAR_SC_CHANGE_CLASS);
			packet << pPC->GetGUID();
			if(CPCMain::Proc_CHAR_DS_CHANGE_CLASS(pPC, iItemCnt, tDBPCItem, tDBTrashItem, tTrashItem))
			{
				pPC->UnsetBlock();

				CONTAINER_ITEM aryContainerItem[MAX_CLASS_CHANGE_ITEM];
				ZeroMemory(aryContainerItem, sizeof(CONTAINER_ITEM)*MAX_CLASS_CHANGE_ITEM);

				for(int i = 0; i< iItemCnt; ++i)
				{
					aryContainerItem[i].SlotInfo.ContainerType	= (CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType;
					aryContainerItem[i].SlotInfo.SlotIndex		= tDBPCItem[i].ContainerInfo.SlotIndex;

					CPCMain::ConvertItemDataToItem(&tDBPCItem[i].ItemData, &aryContainerItem[i].Item);
				}


				STATUS_INFO		statInfo = {0,};
				pPC->GetCharStatInfo(&statInfo);

				packet << (GLOBAL_STRING_ID)0;
				packet << (UINT8) pPC->GetClass();
				packet << iGMoney;
				packet << (UINT16)pPC->GetSkillPoint();
				packet << (UINT8)0;
				packet.PushBack(&statInfo, sizeof(STATUS_INFO));
				packet << iItemCnt;
				packet.PushBack(aryContainerItem, sizeof(CONTAINER_ITEM)*iItemCnt);
				packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
				SENDPACKET2(pPC, packet);

			}

		}
		else
		{
			CPacketComposer packet(CHAR_SC_CHANGE_CLASS);
			packet << pPC->GetGUID();
			packet << DEFAULT_ERROR_ID;
			SENDPACKET2(pPC, packet);
		}
	}
}
DEFINE_PACKET_END()


//	2008-9-10 ·ÖÅú·¢ËÍÍæ¼ÒÐÅÏ¢£¬ÎÂÊ¤Ãû
DEFINE_PACKET_PROC2(NAV_CS_INSIGHT_GUID, pPC)
{
	UINT8 uPCCount = 0;
	UINT32 uTargetID = 0;
	GETVALUE(uPCCount);
	for (UINT8 i = 0; i < uPCCount; i++)
	{
		GETVALUE(uTargetID);
		CPC* pTarget = GetPCMgr()->Find(uTargetID);									// PC ¸ñ·Ï °ü¸®
		CLTAutoPtr<CPC> apPC2(pTarget);
		if (pTarget)
		{
			pTarget->SendSynchPacket(pPC->GetSocketContext(), NAV_SC_INSIGHT);	
		}		
	}
}
DEFINE_PACKET_END()

DEFINE_PACKET_PROC2(GREENERGUIDE_CS_FETCHAWARD, pPC)
{	
	CLTAutoPtr<CPC> apPC(pPC);

	UINT32 nLevel;
	GETVALUE(nLevel);

	GLOBAL_STRING_ID iError = GetFetchLvlMgr()->FetchLevelForPC(pPC, nLevel);

	CPacketComposer packet(GREENERGUIDE_SC_FETECHAWARD);
	packet << nLevel;
	packet << iError;
	SENDPACKET2(pPC, packet);
}
DEFINE_PACKET_END()