#include "StdAfx.h"

#include "PCManager.h"
#include "PCMain.h"
#include "MapManager.h"

#include "GeoObject.h"
#include "../LataleGameLogic/SystemManager.h"
#include "../LataleGameLogic/TeamManager.h"
#include "../LataleGameLogic/ItemUpgradeInfoManager.h"
#include "../LataleGameLogic/BeautyShopInfoManager.h"
#include "TimerQueue64.h"
#include "../LataleGameLogic/ItemAddTimeInfoList.h"
#include "../LataleGameLogic/Localize.h"
#include "../LataleGameLogic/GlobalSys.h"
#include "../LataleGameLogic/ItemMixManager.h"
#include "../LataleGameLogic/GambleManager.h"
#include "../LataleGameLogic/BugleInfoList.h"
#include "../LataleGameLogic/EffectItemInfoList.h"
#include "../LataleCheatSystem/CheatCommandManager.h "
#include "MsgBoard.h"
#include "../LataleGameLogic/gambleitemmanagerch.h"
#include "../LataleGameLogic/ServerNotice.h"
#include "../LataleGameLogic/ItemUpgradeJew.h"

//	2008-8-18 µ„æÌ¿Æ∞»£¨Œ¬ §√˚
#include "../LataleGameLogic/CashShopInfo.h"
#include "ConnectorGS2MS.h"

#include "./pet.h"
#include "./petmanager.h"
#include ".\petshop.h"
#include ".\petshopmanager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern CConnectorGS2MS g_Connector2MS;
extern WORLD_ID g_WorldID;

extern int g_iServerType;
bool CheckIPAddressForCheatCommand(CPC* pPC,CSessionContext* pSessionContext);

void CPCMain::SendPacket_CONTAINER_INFO(CPC *pc, CONTAINER_ITEM *pContainerItem)
{
	CPacketComposer packet(ITEM_SC_CONTAINER_INFO);
	packet.PushBack(pc->GetGUID());
	packet.PushBack(pContainerItem, sizeof(CONTAINER_ITEM));
	SENDPACKET2(pc,packet);
}
#if 0
// √÷¥Î 40∞≥æø∏∏ ∫∏≥ª¿⁄. ∆–≈∂ √÷¥Î ªÁ¿Ã¡Ó 4096 ¿Ãπ«∑Œ
void CPCMain::SendPacket_CONTAINER_INFOS(CPC *pc, CONTAINER_ITEM_LIST *pItemList)
{
	if(pItemList->empty()) return ;

	int iSetCount = pItemList->size() / 40 ; // 40∞≥¬•∏Æ∞° ∏Óºº∆Æ¿Œ¡ˆ √º≈©
	int iRemainCount = pItemList->size() % 40; // ≥™∏”¡ˆ
	
	CONTAINER_ITEM_ITOR itrCurr = pItemList->begin();
	for(int i=0; i<iSetCount;++i)
	{
		int iCount = 0;
		CPacketComposer packet(ITEM_SC_CONTAINER_INFOS);
		packet.PushBack(pc->GetGUID());
		packet.PushBack((UINT16)40);
		while(itrCurr != pItemList->end() && iCount < 40)
		{
			packet.PushBack((LPVOID)&(*itrCurr), (UINT16) sizeof(CONTAINER_ITEM));
			itrCurr++;
			iCount++;
		}
		SENDPACKET2(pc,packet);
	}

	// ≥≤¿∫∑Æ√≥∏Æ
	if(iRemainCount > 0)
	{
		CPacketComposer packet(ITEM_SC_CONTAINER_INFOS);
		packet.PushBack(pc->GetGUID());
		packet.PushBack((UINT16)iRemainCount);
		while(itrCurr != pItemList->end())
		{
			packet.PushBack((LPVOID)&(*itrCurr), (UINT16) sizeof(CONTAINER_ITEM));
			itrCurr++;
		}
		SENDPACKET2(pc,packet);
	}
}

#else

void CPCMain::SendPacket_CONTAINER_INFOS(CPC *pc, CONTAINER_ITEM_LIST *pItemList)
{
	if(pItemList->empty()) return ;

	CPacketComposer packet(ITEM_SC_CONTAINER_INFOS);

	packet.PushBack(pc->GetGUID());
	packet.PushBack((UINT16)pItemList->size());

	CONTAINER_ITEM_ITOR itrCurr = pItemList->begin();

	while(itrCurr != pItemList->end())
	{
		packet.PushBack((LPVOID)&(*itrCurr), (UINT16) sizeof(CONTAINER_ITEM));
		itrCurr++;
	}

	SENDPACKET2(pc,packet);
}
#endif
void CPCMain::SendPacket_LOOTING(CPC *pc, GU_ID iLootingBagID, GLOBAL_STRING_ID ErrorID, LOOTING_ITEM *pLootingItem, GU_ID ActCharGUID, UINT8 byRare)
{
	CPacketComposer packet(ITEM_SC_LOOTING);
	packet.PushBack(iLootingBagID);
	packet.PushBack(ErrorID);
	if(!ErrorID)
	{
		packet.PushBack(ActCharGUID);							// æ∆¿Ã≈€¿ª Ω¿µÊ«— PC¿« GUID
		packet.PushBack(pLootingItem, sizeof(LOOTING_ITEM));	// ≈¨∂Û¿Ãæ∆Æ ±∏¡∂¿« ∆Ì¿«º∫¿ª ¿ß«œø© æ∆¿Ã≈€¡§∫∏∏¶ «—π¯ ¥ı ≥÷æÓ¡›¥œ¥Ÿ. <-- ∏ﬁºº¡ˆøÎ
		packet.PushBack(byRare);
		packet.PushBack(pLootingItem, sizeof(LOOTING_ITEM));
	}

	SENDPACKET2(pc,packet);
}


void CPCMain::SendPacket_CHANGE_SLOT(CPC *pc, CHANGE_SLOT *tSlotItem)
{
	CPacketComposer packet(ITEM_SC_CHANGE_SLOT);
	packet.PushBack(pc->GetGUID());
	packet.PushBack(tSlotItem,sizeof(CHANGE_SLOT));
	SENDPACKET2(pc,packet);
}

void CPCMain::SendPacket_TRASH(CPC *pc, UINT8 iNumOfTrashItem, TRASH_ITEM pTrashItem[])
{
	CPacketComposer packet(ITEM_SC_TRASH);
	packet.PushBack(pc->GetGUID());
	packet << iNumOfTrashItem;
	packet.PushBack(pTrashItem,sizeof(TRASH_ITEM)*iNumOfTrashItem);
	SENDPACKET2(pc,packet);
}

void CPCMain::SendPacket_ITEM_SC_DESTROY_BY_TIME(CPC *pc, TRASH_ITEM* pTrashItem)
{
	CPacketComposer packet(ITEM_SC_DESTROY_BY_TIME);
	packet.PushBack(pc->GetGUID());
	packet.PushBack(pTrashItem,sizeof(TRASH_ITEM));
	SENDPACKET2(pc,packet);
}

void CPCMain::SendPacket_ITEM_SC_DIVIDE(CPC* pPC, GLOBAL_STRING_ID ErrorID, TRASH_ITEM* pTrashItem, CONTAINER_ITEM* pContainerItem)
{
	CPacketComposer packet(ITEM_SC_DIVIDE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(!ErrorID)
	{
		packet.PushBack(pTrashItem, sizeof(TRASH_ITEM));
		packet.PushBack(pContainerItem, sizeof(CONTAINER_ITEM));
	}
	SENDPACKET2(pPC, packet);
}

void CPCMain::SendPacket_NPC_SHOP_SC_BUY(CPC *pPC, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer packet(NPC_SHOP_SC_BUY);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	SENDPACKET2(pPC, packet);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.10.24 dhpark
// Note		: ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ«æ˙¿ª∂ß º€Ω≈
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacket_ITEM_SC_EXPIRE(CPC *pPC, CONTAINER_SLOT* pItemPos)
{
	CPacketComposer packet(ITEM_SC_EXPIRE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(pItemPos, sizeof(CONTAINER_SLOT));
	SENDPACKET2(pPC,packet);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.11.16 dhpark
// Note		: æ∆¿Ã≈€ ∞Ê«Ëƒ° ∫Ø∞Ê
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacket_ITEM_SC_ITEMEXP(CPC *pPC, ITEM_EXP* pItemExp)
{
	CPacketComposer packet(ITEM_SC_ITEMEXP);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(pItemExp, sizeof(ITEM_EXP));
	SENDPACKET2(pPC,packet);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.11.16 dhpark
// Note		: æ∆¿Ã≈€ ∞Ê«Ëƒ° ∫Ø∞Ê(DB)
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacket_ITEM_SD_ITEMEXP(INT64 iItemNo, INT64 iItemExp)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(ITEM_SD_ITEMEXP);
	pMsg->PushBack(iItemNo);
	pMsg->PushBack(iItemExp);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

///////////////////////////////////////////////////////////////////////////////
// Create	: 2006.11.16 dhpark
// Note		: æ∆¿Ã≈€ SP ∫Ø∞Ê(DB)
///////////////////////////////////////////////////////////////////////////////
void CPCMain::SendPacket_ITEM_SD_ITEMSP(INT64 iItemNo, INT16 sItemSP)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(ITEM_SD_ITEMSP);
	pMsg->PushBack(iItemNo);
	pMsg->PushBack(sItemSP);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// æ∆¿Ã≈€ ∏‘¿Ã¡÷±‚∏¶ ≈Î«— SP ∫Ø∞Ê / ∏‘¿Ãæ∆¿Ã≈€ ªË¡¶
//ITEM_SD_ADDSP,
// INT64			iMainItemNo;			// Mainæ∆¿Ã≈€DB≈∞
// INT16			sMainItemSP;			// Mainæ∆¿Ã≈€SP
// INT64			iMaterialItemNo;		// Materialæ∆¿Ã≈€DB≈∞
// UINT8			byMaterialItemCount;	// Materialæ∆¿Ã≈€Count
void CPCMain::SendPacket_ITEM_SD_ADDSP(INT64 iMainItemNo, INT16 sMainItemSP, INT64 iMaterialItemNo, UINT8 byMaterialItemCount)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(ITEM_SD_ADDSP);
	pMsg->PushBack(iMainItemNo);
	pMsg->PushBack(sMainItemSP);
	pMsg->PushBack(iMaterialItemNo);
	pMsg->PushBack(byMaterialItemCount);
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}



//void CPCMain::SendPacket_FIGURE_INFOS(CPC *pc, CONTAINER_ITEM_LIST *pItemList)
//{
//	if(pItemList->empty()) return ;
//
//	FIGURE_ITEM tFigureItem;
//	CONTAINER_ITEM *pContainerItem;
//
//
//	CPacketComposer packet(ITEM_SC_FIGURE_INFOS);
//	packet.PushBack(pc->GetGUID());
//	packet.PushBack((UINT16)pItemList->size());
//
//	CONTAINER_ITEM_ITOR itrCurr = pItemList->begin();
//
//	while(itrCurr != pItemList->end())
//	{
//		// «œ¥‹ø°º≠ ∏µÁ ø‰º“ø° ¥Î«— «“¥Á¿Ã ¿Ã∑ÁæÓ¡ˆπ«∑Œ ∫“« ø‰
//		//memset(&tFigureItem,0,sizeof(FIGURE_ITEM));
//
//		pContainerItem = &(*itrCurr);
//		tFigureItem.iItemID = pContainerItem->Item.iItemID;
//		tFigureItem.SlotInfo.ContainerType = pContainerItem->SlotInfo.ContainerType;
//		tFigureItem.SlotInfo.SlotIndex = pContainerItem->SlotInfo.SlotIndex;
//
//		packet.PushBack((LPVOID)&tFigureItem,sizeof(FIGURE_ITEM));
//
//		itrCurr++;
//	}
//
//	BroadCastPacket(pc,packet);
//}
//
bool CPCMain::SendContainerSlotItemInfo(CPC *pc,CONTAINER_TYPE ContainerType, UINT8 iSlot)
{
	CONTAINER_ITEM tContainerItem;
	memset(&tContainerItem,0,sizeof(tContainerItem));
	pc->MakeContainerItem(ContainerType,iSlot,&tContainerItem);
	SendPacket_CONTAINER_INFO(pc, &tContainerItem);
	return true;
}

int CPCMain::CreateItem(CPC *pc,CONTAINER_TYPE /*ContainerType*/, ITEM &rItem, bool bClear )
{
	CItemInfo *pItemInfo = NULL;	
	int iError = 0; // no error

	DBPCItem tContainerItem = {0,};

	pItemInfo = GetItemInfoManager()->GetInfo(rItem.iItemID);
	if(pItemInfo)
	{
		// 1. ø©¿Ø ΩΩ∑‘ √£±‚
		//	  2. øπæ‡ ¿€æ˜
		//       3. µ∫Òµ•¿Ã≈∏ ∏∏µÈ±‚.

		if(pc->ReserveContainerSlotItem(1,
			&rItem,
			&tContainerItem, bClear) > 0)
		{
			// DB Sending
			CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg) 
			{
				SC_ERROR("AllocDBJobMsg() failed.\n");
				return 0;
			}

			pMsg->Init(ITEM_SD_SET_CONTAINER_ITEM);
			*pMsg << pc->GetCharID();
			*pMsg << pc->GetUserID();
			pMsg->PushBack(&tContainerItem, sizeof(DBPCItem));	

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				iError = -1;

			}

		}
		else
			iError = -2; // ∫ÛΩΩ∑‘¿Ã æ¯∞≈≥™ ¥Ÿ∏• ¿Ã¿Ø∑Œ DBPCItem¿ª ∏∏µÈ¡ˆ ∏¯«— ∞ÊøÏ

	}
	else
		iError = -3 ;// Item Info ∞° æ¯¥¬ ∞ÊøÏ


	if(iError)
	{
#ifdef _DEBUG
		DebugPrint("Looting Error : %d \n", iError);
#endif
	}

	return iError;
}
GLOBAL_STRING_ID CPCMain::CheckEnchantMaterialItem(const ITEM& MaterialItem, CItemInfo *pMaterialItemInfo, CEnchantInfo *pEnchantInfo)
{
	if( !pMaterialItemInfo ) return 10000002;
	if( pMaterialItemInfo->m_Type != ITEM_TYPE_ETC || pMaterialItemInfo->m_SubType != 1 ) return  10000002; 

	//-------------------------------------------------------------------------
	// Material ø° ¿Œ√æ∆Æ «“ºˆ ¿÷¥¬¡ˆ ¡∂∞« ∞ÀªÁ
	if( MaterialItem.iItemID		!= pEnchantInfo->m_iMeterialItemID	)	return 10000011;
	if( MaterialItem.iStackCount	< pEnchantInfo->m_iMeterialItemCount)	return 10000012;

	return 0;
}

GLOBAL_STRING_ID CPCMain::CheckOptEnchantMainItem(CItem* pMainItem, CItemInfo *pMainItemInfo, CEnchantInfo *pEnchantInfo)
{

	if(!pMainItemInfo)  return 10000001;

	//-------------------------------------------------------------------------
	// Mainø° ¿Œ√æ∆Æ «“ºˆ ¿÷¥¬¡ˆ ¡∂∞« ∞ÀªÁ
	if( pMainItemInfo->m_iOptType	!= pEnchantInfo->m_iItemOptType		)	return 10000001;
	if( pMainItemInfo->m_iOptClass	< pEnchantInfo->m_iItemOptClass	)	return 10000013;

	//-------------------------------------------------------------------------
	// Main ø° ±‚¿˚øÎµ» ø…º«∞™ø° µ˚∏• ¡∂∞« ∞ÀªÁ
	int iOptPos = 0; // ø…º« √∑¿⁄
	bool bExistOpt = false;
	if(pEnchantInfo->m_iItemOptGroupCheck == 0) // Ω≈±‘√ﬂ∞°
	{
		int iCurrOptCount = 0;
		OPT_INFO *pOptInfo = NULL;
		for(int i = 0; i< MAX_ITEM_OPT; ++i)
		{
			PACK_OPT* pOpt = pMainItem->GetOpt(i);
			if(pOpt->iID == 0) break;
			++iCurrOptCount;			
			pOptInfo = GetItemInfoManager()->GetOptInfo(pOpt->iID);
			if( !pOptInfo) return DEFAULT_ERROR_ID;
			if( pOptInfo->iOptGroup == pEnchantInfo->m_iItemOptGroup) return 10000014;

		}
		
		if(iCurrOptCount >= pMainItem->GetRare() ) return 10000015;
		iOptPos = iCurrOptCount;
	}
	else if(pEnchantInfo->m_iItemOptGroupCheck == 1) // ∞ªΩ≈∫Ø∞Ê
	{
		OPT_INFO *pOptInfo = NULL;
		for(int i = 0; i< MAX_ITEM_OPT; ++i)
		{
			PACK_OPT* pOpt = pMainItem->GetOpt(i);
			if(pOpt->iID > 0)
			{
				pOptInfo = GetItemInfoManager()->GetOptInfo(pOpt->iID);
				if( !pOptInfo) return DEFAULT_ERROR_ID;
				if( pOptInfo->iOptGroup == pEnchantInfo->m_iItemOptGroup && pOptInfo->iOptLv == pEnchantInfo->m_iItemOptLv)
				{
					bExistOpt = true;
					iOptPos = i;
				}
			}
		}

		if(!bExistOpt )
		{
			return DEFAULT_ERROR_ID;
		}
	}
	else
	{
		TCHAR szError[1000] = {0,};
		sprintf(szError,"CheckEnchantMainItem - Proc_ITEM_CS_ENCHANT\n");
		SC_ERROR(szError);
		return DEFAULT_ERROR_ID;
	}
	if(iOptPos >= MAX_ITEM_OPT)	return DEFAULT_ERROR_ID;

	return 0;
}

GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_ENCHANT( CPC *pPC, int iEnchantID, 
								  CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
								  CONTAINER_TYPE iMaterialContainerType, UINT8 iMaterialContainerSlot, ITEMNO iMaterialItemNo, UINT8 iMaterialItemCount)
{
	CEnchantInfo *pEnchantInfo = GetEnchantInfoManager()->GetInfo(iEnchantID);
	if(!pEnchantInfo)	return DEFAULT_ERROR_ID;


	DBPCItem MainItem = {0,};
	GLOBAL_STRING_ID iErrorMsg = 0;
	ITEM	MaterialItem	= {0,};
	CItem*	pMainItem		= pPC->GetItem(iMainContainerType, iMainContainerSlot);
	if(!pMainItem) return DEFAULT_ERROR_ID;

	pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &MainItem);
	pPC->MakeItem(iMaterialContainerType, iMaterialContainerSlot, MaterialItem);

	//-----------------------------------------------------------------------
	// Mainø° ø√∏±ºˆ ¿÷¥¬ æ∆¿Ã≈€¿Œ¡ˆ ∞ÀªÁ
	if( pMainItem->GetItemNo() == 0 || pMainItem->GetItemID() == 0 || pMainItem->GetStackNow() < 1 ) return 100000001;
	CItemInfo *pMainItemInfo = GetItemInfoManager()->GetInfo(pMainItem->GetItemID());
	if( pMainItemInfo->m_Type != ITEM_TYPE_FIGURE && pMainItemInfo->m_Type != ITEM_TYPE_PET ) return  10000001; 
	if(pEnchantInfo->m_iResultOptID)
	{
		iErrorMsg = CheckOptEnchantMainItem(pMainItem, pMainItemInfo, pEnchantInfo);
		if(iErrorMsg) return iErrorMsg;
	}

	// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
	if(0 < pMainItemInfo->m_iTimeType && 0 >= pMainItem->GetLifeTime()) return DEFAULT_ERROR_ID;

	//-------------------------------------------------------------------------
	// Material ø° ø√∏±ºˆ ¿÷¥¬ æ∆¿Ã≈€¿Œ¡ˆ ∞ÀªÁ
	if( MaterialItem.iItemNo == 0 || MaterialItem.iItemID == 0 || MaterialItem.iStackCount <= 0 ) return 10000002;
	CItemInfo *pMaterialItemInfo = GetItemInfoManager()->GetInfo(MaterialItem.iItemID);
	iErrorMsg = CheckEnchantMaterialItem(MaterialItem, pMaterialItemInfo, pEnchantInfo);
	if(iErrorMsg) return iErrorMsg;
	// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
	if(0 < pMaterialItemInfo->m_iTimeType && 0 >= MaterialItem.iLifeTime) return DEFAULT_ERROR_ID;

	// Enchant Require Check 
	//---------------------------------------------------------------------------
	{
		// Material Req √º≈©
		if( pPC->CheckRequire(pMaterialItemInfo->m_RequireList, pMaterialItemInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
		{
			return DEFAULT_ERROR_ID;
		}

		// Enchant Req √º≈©
		if(pPC->CheckRequire(pEnchantInfo->m_ReqCmd, pEnchantInfo->m_iReqCount) < LT_COMMAND_NO_ERR)
		{
			return DEFAULT_ERROR_ID;
		}
	}

	//---------------------------------------------------------------------------
	// ø…º« ∫Œ¬¯
	bool bSuccess = false;
	//--------------------------------------------------------------------------------------
	/// º∫∞¯»Æ∑¸ √º≈©
	
	int iRandValue = GetRandom(100);
	int iSuccessProb = pMainItem->GetOptPoint() - pEnchantInfo->m_iProbMod + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	if(iSuccessProb < pEnchantInfo->m_iProbMin) iSuccessProb = pEnchantInfo->m_iProbMin;
	if(iSuccessProb > pEnchantInfo->m_iProbMax  + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB)) iSuccessProb = pEnchantInfo->m_iProbMax + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	if(iSuccessProb > iRandValue)	bSuccess = true;
	
	//---------------------------------------------------------------------------------------
	// ø…º« ∆˜¿Œ∆Æ º“∏

	short iConsumeOptPoint = GetRandom(pEnchantInfo->m_iConsumeMaxOptPoint - pEnchantInfo->m_iConsumeMinOptPoint + 1)+ pEnchantInfo->m_iConsumeMinOptPoint;
	if(iConsumeOptPoint > pMainItem->GetOptPoint()) iConsumeOptPoint = pMainItem->GetOptPoint();
	pMainItem->SetOptPoint(pMainItem->GetOptPoint() - iConsumeOptPoint);

	//---------------------------------------------------------------------------------------
	// º∫∞¯ Ω«∆– √≥∏Æ

	UINT8 iMainDel = 0; // 0: ªË¡¶ æ∆¥‘ 1: ªË¡¶
	DBPCItem tNewMain = {0,};
	DBPCItem tNewMaterial = {0,}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM tMaterialTrash = {iMaterialContainerType,iMaterialContainerSlot, pEnchantInfo->m_iMeterialItemCount};

	if(bSuccess)
	{
		// ø…º«∫Ÿ¿Ã±‚
		if(pEnchantInfo->m_iResultOptID)
		{
			OPT_INFO* pResOptInfo = GetItemInfoManager()->GetOptInfo(pEnchantInfo->m_iResultOptID);
			if(!pResOptInfo) return DEFAULT_ERROR_ID;
			OPT_INFO* pOptInfo = NULL;
			//-------------------------------------------------------------------------------------
			// º∫∞¯ø° µ˚∏• Main æ∆¿Ã≈€ ¡§∫∏ ∫Ø∞Ê

			int iResOptPos = 0;
			bool bResExistOpt = false;
			for(int i =0 ; i<MAX_ITEM_OPT; ++i)
			{
				PACK_OPT* pOpt = pMainItem->GetOpt(i)  ;
				if(pOpt->iID == 0) break;
				pOptInfo = GetItemInfoManager()->GetOptInfo(pOpt->iID);
				if( !pOptInfo) return DEFAULT_ERROR_ID;
				if( pOptInfo->iOptGroup == pResOptInfo->iOptGroup) 
				{
					bResExistOpt = true;
					iResOptPos = i;
					break;
				}
				iResOptPos = i+1;
			}

			if(iResOptPos > MAX_ITEM_OPT) return DEFAULT_ERROR_ID;


			PACK_OPT Opt = *pMainItem->GetOpt(iResOptPos);
			short iOptValue = GetRandom((pResOptInfo->iEnchMax - pResOptInfo->iEnchMin)+1) + pResOptInfo->iEnchMin; 
			if(bResExistOpt && !pResOptInfo->iMode) // ±‚¡∏∞™ø°√ﬂ∞°
			{
				iOptValue = Opt.iValue + iOptValue;
			}
			Opt.iID = pEnchantInfo->m_iResultOptID;
			Opt.iValue = iOptValue;
			pMainItem->SetOpt(iResOptPos, Opt);

		}

		//-------------------------------------------------------------------------------------
		// ¿Á∑· æ∆¿Ã≈€ ªË¡¶

		if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash, &tNewMaterial))
			return DEFAULT_ERROR_ID;
		
		pPC->TrashItem(tMaterialTrash.iContainerSlot.ContainerType, tMaterialTrash.iContainerSlot.SlotIndex, tMaterialTrash.iCount);
		SendPacket_TRASH(pPC, 1, &tMaterialTrash);
		if(pMaterialItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, tMaterialTrash.iCount, NULL, true, true, true);
		else
			LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, tMaterialTrash.iCount, NULL, true, true, false);
		
		//------------------------------------------------------------------------------------------------
		// MainItem ∆–≈∂ ¡§∫∏ ∞¸∑√

		// For DB øÎ
		pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);

		// For Client
		CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMaterialContainerType,iMaterialContainerSlot,0,};
		pPC->MakeContainerItem(iMainContainerType, iMainContainerSlot, &tNewClientItem);

		// SendPacket
		SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		SendPacket_ITEM_SC_ENCHANT(pPC, 0, pEnchantInfo->m_iEnchantID, 1);

		// Logging
		if(pMainItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, 1, NULL, true, false, true);		
		else
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, 1, NULL, true, false, false);		

	}
	else
	{
		GLOBAL_STRING_ID iErrorMsg = 10000023;
		if(pEnchantInfo->m_iFail == 1) iErrorMsg = 10000021;
		else if( pEnchantInfo->m_iFail == 2) iErrorMsg = 10000022;

		//------------------------------------------------------------------------------------------------
		// Main ªË¡¶

		if(pEnchantInfo->m_iFail & 1)
		{
			// For DB (ªË¡¶µ«±‚ ¿¸ø° ¡§∫∏∏∏µÈ±‚)
			pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);

			TRASH_ITEM tMainTrash = {iMainContainerType, iMainContainerSlot, 1};
			iMainDel = 1;
			pPC->TrashItem(tMainTrash.iContainerSlot.ContainerType, tMainTrash.iContainerSlot.SlotIndex, tMainTrash.iCount);
			SendPacket_TRASH(pPC,1, &tMainTrash);
			if(pMainItemInfo->m_bCash)
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, tMainTrash.iCount, NULL, false, true, true);
			else
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, tMainTrash.iCount, NULL, false, true, false);
		}
		else
		{
			CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMainContainerType,iMainContainerSlot,0,};
			pPC->MakeContainerItem(iMainContainerType, iMainContainerSlot, &tNewClientItem);
			SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		}

		//------------------------------------------------------------------------------------------------
		// ¿Á∑· ªË¡¶

		if(pEnchantInfo->m_iFail & 2)
		{
			if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash, &tNewMaterial))
				return DEFAULT_ERROR_ID;

			pPC->TrashItem(tMaterialTrash.iContainerSlot.ContainerType, tMaterialTrash.iContainerSlot.SlotIndex, tMaterialTrash.iCount);
			SendPacket_TRASH(pPC, 1, &tMaterialTrash);
			if(pMaterialItemInfo->m_bCash)
				LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, tMaterialTrash.iCount, NULL, false, true, true);
			else
				LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, tMaterialTrash.iCount, NULL, false, true, false);
		}

		SendPacket_ITEM_SC_ENCHANT(pPC, iErrorMsg,pEnchantInfo->m_iEnchantID, 1);
	}	

	//// DB Sending
	{
		
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return DEFAULT_ERROR_ID;

		pMsg->Init(ITEM_SD_ENCHANT);
		*pMsg << pPC->GetCharID();
		*pMsg << (UINT8)iMainDel;
		pMsg->PushBack(&tNewMain, sizeof(DBPCItem));	
		pMsg->PushBack(&tNewMaterial, sizeof(DBPCItem));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return DEFAULT_ERROR_ID;
		}
	}

	return 0;
}

// {{{ 2008-11-23 add by zjp
GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_ENCHANT( CPC *pPC, int iEnchantID, 
								  CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
								  CONTAINER_TYPE iMaterialContainerType, UINT8 iMaterialContainerSlot, ITEMNO iMaterialItemNo, UINT8 iMaterialItemCount,
								  UINT8 iNumOfOpt, MATERIAL_DATA OptItemData[])
{
	CEnchantInfo *pEnchantInfo = GetEnchantInfoManager()->GetInfo(iEnchantID);
	if(!pEnchantInfo)	return DEFAULT_ERROR_ID;


	DBPCItem MainItem = {0,};
	GLOBAL_STRING_ID iErrorMsg = 0;
	ITEM	MaterialItem	= {0,};
	ITEM OptItem[MAX_ITEM_UPGRADE_OPT_METERIALS] = {0,};
	CItemInfo *pOptItemInfo[MAX_ITEM_UPGRADE_OPT_METERIALS]	= {0,}; // ¿Á∑· æ∆¿Ã≈€

	CItem*	pMainItem		= pPC->GetItem(iMainContainerType, iMainContainerSlot);
	if(!pMainItem) return DEFAULT_ERROR_ID;

	pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &MainItem);
	pPC->MakeItem(iMaterialContainerType, iMaterialContainerSlot, MaterialItem);

	//-----------------------------------------------------------------------
	// Mainø° ø√∏±ºˆ ¿÷¥¬ æ∆¿Ã≈€¿Œ¡ˆ ∞ÀªÁ
	if( pMainItem->GetItemNo() == 0 || pMainItem->GetItemID() == 0 || pMainItem->GetStackNow() < 1 ) return 100000001;
	CItemInfo *pMainItemInfo = GetItemInfoManager()->GetInfo(pMainItem->GetItemID());
	if( pMainItemInfo->m_Type != ITEM_TYPE_FIGURE && pMainItemInfo->m_Type != ITEM_TYPE_PET ) return  10000001; 
	if(pEnchantInfo->m_iResultOptID)
	{
		iErrorMsg = CheckOptEnchantMainItem(pMainItem, pMainItemInfo, pEnchantInfo);
		if(iErrorMsg) return iErrorMsg;
	}

	// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
	if(0 < pMainItemInfo->m_iTimeType && 0 >= pMainItem->GetLifeTime()) return DEFAULT_ERROR_ID;

	//-------------------------------------------------------------------------
	// Material ø° ø√∏±ºˆ ¿÷¥¬ æ∆¿Ã≈€¿Œ¡ˆ ∞ÀªÁ
	if( MaterialItem.iItemNo == 0 || MaterialItem.iItemID == 0 || MaterialItem.iStackCount <= 0 ) return 10000002;
	CItemInfo *pMaterialItemInfo = GetItemInfoManager()->GetInfo(MaterialItem.iItemID);
	iErrorMsg = CheckEnchantMaterialItem(MaterialItem, pMaterialItemInfo, pEnchantInfo);
	if(iErrorMsg) return iErrorMsg;
	// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
	if(0 < pMaterialItemInfo->m_iTimeType && 0 >= MaterialItem.iLifeTime) return DEFAULT_ERROR_ID;

	//	OptMaterial Item
	//-------------------------------------------------------------------------
	// ±¶ Ø
	int			iOptProb	= 0;
	for (int i=0; i <iNumOfOpt; ++i)
	{
		// 1. Optional Material Item
		if(OptItemData[i].iContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(OptItemData[i].iContainerType,OptItemData[i].iContainerSlot, OptItem[i]);

		// 2. Optional Material Item
		if( OptItem[i].iItemNo == 0 || OptItem[i].iItemID == 0 || OptItem[i].iStackCount <= 0 ) return 11000012;
		pOptItemInfo[i] = GetItemInfoManager()->GetInfo(OptItem[i].iItemID);
		if(!pOptItemInfo[i]) return DEFAULT_ERROR_ID;
		
		// ºÏ≤È «∑Ò «±¶ Ø
		UpgradeJewInfo*	pJewInfo	= GetUpgradeJewInfoList()->Find(OptItem[i].iItemID);
		// ŒÔ∆∑—È÷§
		if (pJewInfo == NULL)		return 14000003;		// ‘› ±
		// ¿‡–Õ—È÷§
		if (pJewInfo->uiSort != 0 && pJewInfo->uiSort != 1)	return 14000004;
		// µ»º∂—È÷§
		if (pJewInfo->uiLevel < pMainItemInfo->GetLevel())		return 14000006;
		//  ˝¡ø—È÷§
		if(OptItem[i].iStackCount < OptItemData[i].iItemCount) return 14000007;
		// ”––ß∆⁄—È÷§
		if(0 < pOptItemInfo[i]->m_iTimeType && 0 >= OptItem[i].iLifeTime) return DEFAULT_ERROR_ID;
		iOptProb	+= pJewInfo->uiProb2;
	}

	// Enchant Require Check 
	//---------------------------------------------------------------------------
	{
		// Material Req √º≈©
		if( pPC->CheckRequire(pMaterialItemInfo->m_RequireList, pMaterialItemInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
		{
			return DEFAULT_ERROR_ID;
		}

		// Enchant Req √º≈©
		if(pPC->CheckRequire(pEnchantInfo->m_ReqCmd, pEnchantInfo->m_iReqCount) < LT_COMMAND_NO_ERR)
		{
			return DEFAULT_ERROR_ID;
		}
	}

	//---------------------------------------------------------------------------
	// ø…º« ∫Œ¬¯
	bool bSuccess = false;
	//--------------------------------------------------------------------------------------
	/// º∫∞¯»Æ∑¸ √º≈©
	
	int iRandValue = GetRandom(100);
	int iSuccessProb = pMainItem->GetOptPoint() - pEnchantInfo->m_iProbMod + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	if(iSuccessProb < pEnchantInfo->m_iProbMin) iSuccessProb = pEnchantInfo->m_iProbMin;
	if(iSuccessProb > pEnchantInfo->m_iProbMax  + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB)) iSuccessProb = pEnchantInfo->m_iProbMax + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	iSuccessProb		+= iOptProb;
	if(iSuccessProb > iRandValue)	bSuccess = true;
	
	//---------------------------------------------------------------------------------------
	// ø…º« ∆˜¿Œ∆Æ º“∏

	short iConsumeOptPoint = GetRandom(pEnchantInfo->m_iConsumeMaxOptPoint - pEnchantInfo->m_iConsumeMinOptPoint + 1)+ pEnchantInfo->m_iConsumeMinOptPoint;
	if(iConsumeOptPoint > pMainItem->GetOptPoint()) iConsumeOptPoint = pMainItem->GetOptPoint();
	pMainItem->SetOptPoint(pMainItem->GetOptPoint() - iConsumeOptPoint);

	//---------------------------------------------------------------------------------------
	// º∫∞¯ Ω«∆– √≥∏Æ

	UINT8 iMainDel = 0; // 0: ªË¡¶ æ∆¥‘ 1: ªË¡¶
	DBPCItem tNewMain = {0,};
	DBPCItem tNewMaterial = {0,}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM tMaterialTrash = {iMaterialContainerType,iMaterialContainerSlot, pEnchantInfo->m_iMeterialItemCount};
	DBPCItem	tNewOpt[MAX_ITEM_UPGRADE_OPT_METERIALS]		= {0,	}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM	tOptTrash[MAX_ITEM_UPGRADE_OPT_METERIALS]	= {CONTAINER_TYPE_INVALID,0,0,};

	if(bSuccess)
	{
		// ø…º«∫Ÿ¿Ã±‚
		if(pEnchantInfo->m_iResultOptID)
		{
			OPT_INFO* pResOptInfo = GetItemInfoManager()->GetOptInfo(pEnchantInfo->m_iResultOptID);
			if(!pResOptInfo) return DEFAULT_ERROR_ID;
			OPT_INFO* pOptInfo = NULL;
			//-------------------------------------------------------------------------------------
			// º∫∞¯ø° µ˚∏• Main æ∆¿Ã≈€ ¡§∫∏ ∫Ø∞Ê

			int iResOptPos = 0;
			bool bResExistOpt = false;
			for(int i =0 ; i<MAX_ITEM_OPT; ++i)
			{
				PACK_OPT* pOpt = pMainItem->GetOpt(i)  ;
				if(pOpt->iID == 0) break;
				pOptInfo = GetItemInfoManager()->GetOptInfo(pOpt->iID);
				if( !pOptInfo) return DEFAULT_ERROR_ID;
				if( pOptInfo->iOptGroup == pResOptInfo->iOptGroup) 
				{
					bResExistOpt = true;
					iResOptPos = i;
					break;
				}
				iResOptPos = i+1;
			}

			if(iResOptPos > MAX_ITEM_OPT) return DEFAULT_ERROR_ID;


			PACK_OPT Opt = *pMainItem->GetOpt(iResOptPos);
			short iOptValue = GetRandom((pResOptInfo->iEnchMax - pResOptInfo->iEnchMin)+1) + pResOptInfo->iEnchMin; 
			if(bResExistOpt && !pResOptInfo->iMode) // ±‚¡∏∞™ø°√ﬂ∞°
			{
				iOptValue = Opt.iValue + iOptValue;
			}
			Opt.iID = pEnchantInfo->m_iResultOptID;
			Opt.iValue = iOptValue;
			pMainItem->SetOpt(iResOptPos, Opt);

		}

		//-------------------------------------------------------------------------------------
		// ¿Á∑· æ∆¿Ã≈€ ªË¡¶

		if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash, &tNewMaterial))
			return DEFAULT_ERROR_ID;
		
		pPC->TrashItem(tMaterialTrash.iContainerSlot.ContainerType, tMaterialTrash.iContainerSlot.SlotIndex, tMaterialTrash.iCount);
		SendPacket_TRASH(pPC, 1, &tMaterialTrash);
		if(pMaterialItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, tMaterialTrash.iCount, NULL, true, true, true);
		else
			LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, tMaterialTrash.iCount, NULL, true, true, false);
		
		//-------------------------------------------------------------------------------------
		// …æ≥˝±¶ Ø
		for (int i=0; i <iNumOfOpt; ++i)
		{
			tOptTrash[i].iContainerSlot.ContainerType	= OptItemData[i].iContainerType;
			tOptTrash[i].iContainerSlot.SlotIndex		= OptItemData[i].iContainerSlot;
			tOptTrash[i].iCount							= OptItemData[i].iItemCount;

			if(!pPC->MakeContainerSlotItemForTrash(1, &tOptTrash[i], &tNewOpt[i]))
				return DEFAULT_ERROR_ID;
		}

		for(int i=0; i<iNumOfOpt; ++i)
		{
			pPC->TrashItem(tOptTrash[i].iContainerSlot.ContainerType, tOptTrash[i].iContainerSlot.SlotIndex, tOptTrash[i].iCount);
			SendPacket_TRASH(pPC, 1, &tOptTrash[i]);
			if(pOptItemInfo[i]->m_bCash)
				LoggingUpgradeItem(pPC, &OptItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tOptTrash[i].iCount, NULL, true, true, true);
			else
				LoggingUpgradeItem(pPC, &OptItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tOptTrash[i].iCount, NULL, true, true, false);
		}

		//------------------------------------------------------------------------------------------------
		// MainItem ∆–≈∂ ¡§∫∏ ∞¸∑√

		// For DB øÎ
		pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);

		// For Client
		CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMaterialContainerType,iMaterialContainerSlot,0,};
		pPC->MakeContainerItem(iMainContainerType, iMainContainerSlot, &tNewClientItem);

		// SendPacket
		SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		SendPacket_ITEM_SC_ENCHANT(pPC, 0, pEnchantInfo->m_iEnchantID, 1);

		// Logging
		if(pMainItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, 1, NULL, true, false, true);		
		else
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, 1, NULL, true, false, false);		

	}
	else
	{
		GLOBAL_STRING_ID iErrorMsg = 10000023;
		if(pEnchantInfo->m_iFail == 1) iErrorMsg = 10000021;
		else if( pEnchantInfo->m_iFail == 2) iErrorMsg = 10000022;

		//------------------------------------------------------------------------------------------------
		// Main ªË¡¶

		if(pEnchantInfo->m_iFail & 1)
		{
			// For DB (ªË¡¶µ«±‚ ¿¸ø° ¡§∫∏∏∏µÈ±‚)
			pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);

			TRASH_ITEM tMainTrash = {iMainContainerType, iMainContainerSlot, 1};
			iMainDel = 1;
			pPC->TrashItem(tMainTrash.iContainerSlot.ContainerType, tMainTrash.iContainerSlot.SlotIndex, tMainTrash.iCount);
			SendPacket_TRASH(pPC,1, &tMainTrash);
			if(pMainItemInfo->m_bCash)
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, tMainTrash.iCount, NULL, false, true, true);
			else
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, tMainTrash.iCount, NULL, false, true, false);
		}
		else
		{
			CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMainContainerType,iMainContainerSlot,0,};
			pPC->MakeContainerItem(iMainContainerType, iMainContainerSlot, &tNewClientItem);
			SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		}

		//------------------------------------------------------------------------------------------------
		// ¿Á∑· ªË¡¶

		if(pEnchantInfo->m_iFail & 2)
		{
			if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash, &tNewMaterial))
				return DEFAULT_ERROR_ID;

			pPC->TrashItem(tMaterialTrash.iContainerSlot.ContainerType, tMaterialTrash.iContainerSlot.SlotIndex, tMaterialTrash.iCount);
			SendPacket_TRASH(pPC, 1, &tMaterialTrash);
			if(pMaterialItemInfo->m_bCash)
				LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG, tMaterialTrash.iCount, NULL, false, true, true);
			else
				LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG, tMaterialTrash.iCount, NULL, false, true, false);
		}

		SendPacket_ITEM_SC_ENCHANT(pPC, iErrorMsg,pEnchantInfo->m_iEnchantID, 1);
	}	

	//// DB Sending
	{
		
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return DEFAULT_ERROR_ID;

		pMsg->Init(ITEM_SD_ENCHANT);
		*pMsg << pPC->GetCharID();
		*pMsg << (UINT8)iMainDel;
		pMsg->PushBack(&tNewMain, sizeof(DBPCItem));	
		pMsg->PushBack(&tNewMaterial, sizeof(DBPCItem));
		*pMsg << iNumOfOpt;
		pMsg->PushBack(tNewOpt, sizeof(DBPCItem)*iNumOfOpt);

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return DEFAULT_ERROR_ID;
		}
	}

	return 0;
}
// }}} 2008-11-23 add by zjp

GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_UPGRADE( CPC *pPC, int iUpgradeID, 
											   CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
											   UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[])
{
	CItemUpgradeInfo *pItemUpgradeInfo = GetItemUpgradeManager()->GetInfo(iUpgradeID);
	if(!pItemUpgradeInfo)	return DEFAULT_ERROR_ID;

	CItem* pMainItem = NULL;
	DBPCItem MainItem = {0,};
	ITEM MaterialItem[MAX_ITEM_UPGRADE_MATERIALS] = {0,};
	CItemInfo *pMainItemInfo		= NULL; // ∏ﬁ¿Œ æ∆¿Ã≈€
	CItemInfo *pResultItemInfo		= NULL; // ∞·∞˙ æ∆¿Ã≈€
	CItemInfo *pMaterialItemInfo[MAX_ITEM_UPGRADE_MATERIALS]	= {0,}; // ¿Á∑· æ∆¿Ã≈€

	// Result Itemø° ∞¸«— ¿€æ˜.
	pResultItemInfo = GetItemInfoManager()->GetInfo(pItemUpgradeInfo->m_iResultItemID);
	if(!pResultItemInfo) return 10000031;
	//-----------------------------------------------------------------------
	// Main Item ø° ∞¸«— ¿€æ˜.
	//

	// 1. Main Item µ•¿Ã≈∏ ∞°¡Æø¿±‚.
	if( iMainContainerType >= FIGURE_EQUIP) return 10000031;
	pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &MainItem);
	pMainItem = pPC->GetItem(iMainContainerType, iMainContainerSlot);
	if(!pMainItem) return false;
	
	// 2. Main Item ¡∂∞« √º≈©.
	if( pMainItem->GetItemNo() == 0 || pMainItem->GetItemID() == 0 || pMainItem->GetStackNow() < 1 )	return 10000001;
	if( pMainItem->GetItemID() != pItemUpgradeInfo->m_iMainItemID ) return 11000011;
	if( pMainItem->GetRare() != pItemUpgradeInfo->m_iMainItemRare) return 11000011;

	pMainItemInfo = GetItemInfoManager()->GetInfo(pMainItem->GetItemID());
	if(!pMainItemInfo)  return 10000001;
	if( pMainItemInfo->m_Type != ITEM_TYPE_FIGURE && pMainItemInfo->m_Type != ITEM_TYPE_PET ) return  10000001; 
	if( pMainItemInfo->m_Type != pResultItemInfo->m_Type) return 11000010;
	if( pMainItemInfo->m_iTimeType != pResultItemInfo->m_iTimeType ) return 10000001; // Ω√∞£¡¶ æ∆¿Ã≈€ ≈∏¿‘¿Ã ¥Ÿ∏•∞ÊøÏ ∫“∞°.
	// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
	if(0 < pMainItemInfo->m_iTimeType && 0 >= pMainItem->GetLifeTime()) return DEFAULT_ERROR_ID;
	// 2006.11.29 dhpark ∞Ê«Ëƒ° ∞ÀªÁ
	if(pMainItemInfo->m_iMaxExp > pMainItem->GetItemExp()) return DEFAULT_ERROR_ID;

	//----------------------------------------------------------------------------
	//	Material Item ø° ∞¸«— ¿€æ˜.
	//

	for(int i=0; i <iNumOfMaterial; ++i)
	{
		// 1. Material Item ∞°¡Æø¿±‚
		if(MaterialItemData[i].iContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(MaterialItemData[i].iContainerType,MaterialItemData[i].iContainerSlot, MaterialItem[i]);

		// 2. Material Item ¡∂∞« √º≈©
		if( MaterialItem[i].iItemNo == 0 || MaterialItem[i].iItemID == 0 || MaterialItem[i].iStackCount <= 0 ) return 11000012;
		pMaterialItemInfo[i] = GetItemInfoManager()->GetInfo(MaterialItem[i].iItemID);
		if(!pMaterialItemInfo[i]) return DEFAULT_ERROR_ID;
		if(!pItemUpgradeInfo->IsValidMaterialItem(MaterialItem[i].iItemID, MaterialItemData[i].iItemCount, MaterialItem[i].iRare)) return 11000012;
		if(MaterialItem[i].iStackCount < MaterialItemData[i].iItemCount) return 11000013;
		// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
		if(0 < pMaterialItemInfo[i]->m_iTimeType && 0 >= MaterialItem[i].iLifeTime) return DEFAULT_ERROR_ID;
	}

	// Upgrade Require Check 
	//---------------------------------------------------------------------------

	if(pPC->CheckRequire(pItemUpgradeInfo->m_ReqCmd, pItemUpgradeInfo->m_iReqCount) < LT_COMMAND_NO_ERR)
	{
		return DEFAULT_ERROR_ID;
	}

	//---------------------------------------------------------------------------
	// º∫∞¯ √º≈©

	bool bSuccess = false;
	
	int iRandValue = GetRandom(100);
	int iSuccessProb = pMainItem->GetOptPoint() - pItemUpgradeInfo->m_iProbMod + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	if(iSuccessProb < pItemUpgradeInfo->m_iProbMin) iSuccessProb = pItemUpgradeInfo->m_iProbMin;
	if(iSuccessProb > pItemUpgradeInfo->m_iProbMax + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB)) iSuccessProb = pItemUpgradeInfo->m_iProbMax + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	if(iSuccessProb > iRandValue)	bSuccess = true;

	//-------------------------------------------------------------------------------------
	// ø…º« ∆˜¿Ã∆Æ º“∏

	int iConsumeOptPoint = GetRandom(pItemUpgradeInfo->m_iConsumeMaxOptPoint - pItemUpgradeInfo->m_iConsumeMinOptPoint + 1) + pItemUpgradeInfo->m_iConsumeMinOptPoint;
	if(iConsumeOptPoint > pMainItem->GetOptPoint()) iConsumeOptPoint = pMainItem->GetOptPoint();
	pMainItem->SetOptPoint(pMainItem->GetOptPoint() - iConsumeOptPoint);

	//-------------------------------------------------------------------------------------
	// 2006.11.29 dhpark æ∆¿Ã≈€∞Ê«Ëƒ°∏¶ 0¿∏∑Œ √ ±‚»≠«’¥œ¥Ÿ.

	pMainItem->SetItemExp(0);

	//-------------------------------------------------------------------------------------
	// º∫∞¯ Ω«∆– √≥∏Æ

	UINT8		iMainDel = 0; // 0: ªË¡¶ æ∆¥‘ 1: ªË¡¶
	DBPCItem	tNewMain = {0,};
	DBPCItem	tNewMaterial[MAX_ITEM_UPGRADE_MATERIALS] = {0,	}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM	tMaterialTrash[MAX_ITEM_UPGRADE_MATERIALS] = {CONTAINER_TYPE_INVALID,0,0,};

	if(bSuccess)
	{

		//-------------------------------------------------------------------------------------
		// ¿Á∑·æ∆¿Ã≈€ ªË¡¶

		for(int i=0; i<iNumOfMaterial; ++i)
		{
			tMaterialTrash[i].iContainerSlot.ContainerType = MaterialItemData[i].iContainerType;
			tMaterialTrash[i].iContainerSlot.SlotIndex = MaterialItemData[i].iContainerSlot;
			tMaterialTrash[i].iCount = MaterialItemData[i].iItemCount;

			if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash[i], &tNewMaterial[i]))
				return DEFAULT_ERROR_ID;
		}

		for(int i=0; i<iNumOfMaterial; ++i)
		{
			pPC->TrashItem(tMaterialTrash[i].iContainerSlot.ContainerType, tMaterialTrash[i].iContainerSlot.SlotIndex, tMaterialTrash[i].iCount);
			SendPacket_TRASH(pPC, 1, &tMaterialTrash[i]);
			if(pMaterialItemInfo[i]->m_bCash)
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, true, true, true);
			else
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, true, true, false);
		}

		//-------------------------------------------------------------------------------------
		// MainItem ¡§∫∏ ∫Ø∞Ê.

		pMainItem->SetItemID( pResultItemInfo->m_iItemID );
		// For DB
		pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);
		// For Client
		CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMainContainerType,iMainContainerSlot,0,};
		pMainItem->MakeITEM(&tNewClientItem.Item);

		// SendPacket
		SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		SendPacket_ITEM_SC_UPGRADE(pPC, 0, pItemUpgradeInfo->m_iItemUpgradeID, 1);
		if(pMainItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, 1, NULL, true, false,true);
		else
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, 1, NULL, true, false,false);

	}
	else
	{
		GLOBAL_STRING_ID iErrorMsg = 11000023;
		if(pItemUpgradeInfo->m_iFail == 1) iErrorMsg = 11000021;
		else if( pItemUpgradeInfo->m_iFail == 2) iErrorMsg = 11000022;

		//-------------------------------------------------------------------------------------
		// Main ªË¡¶
		if(pItemUpgradeInfo->m_iFail & 1)
		{
			// For DB
			pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);
			TRASH_ITEM tMainTrash = {iMainContainerType, iMainContainerSlot, 1};
			iMainDel = 1;
			pPC->TrashItem(tMainTrash.iContainerSlot.ContainerType, tMainTrash.iContainerSlot.SlotIndex, tMainTrash.iCount);
			SendPacket_TRASH(pPC,1, &tMainTrash);
			if(pMainItemInfo->m_bCash)
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMainTrash.iCount, NULL, false, true, true);
			else
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMainTrash.iCount, NULL, false, true,false);
		}
		else
		{
			CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMainContainerType,iMainContainerSlot,0,};
			pPC->MakeContainerItem( (CONTAINER_TYPE)iMainContainerType,iMainContainerSlot, &tNewClientItem);
			SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		}

		//-------------------------------------------------------------------------------------
		// ¿Á∑· ªË¡¶
		if(pItemUpgradeInfo->m_iFail & 2)
		{
			// æ∆¿Ã≈€ æ∆¿Ãµ ∫Ø∞Ê
			for(int i=0; i<iNumOfMaterial; ++i)
			{
				tMaterialTrash[i].iContainerSlot.ContainerType = MaterialItemData[i].iContainerType;
				tMaterialTrash[i].iContainerSlot.SlotIndex = MaterialItemData[i].iContainerSlot;
				tMaterialTrash[i].iCount = MaterialItemData[i].iItemCount;

				// ¿Á∑· æ∆¿Ã≈€ ªË¡¶
				if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash[i], &tNewMaterial[i]))
					return DEFAULT_ERROR_ID;
			}

			for(int i=0; i<iNumOfMaterial; ++i)
			{
				pPC->TrashItem(tMaterialTrash[i].iContainerSlot.ContainerType, tMaterialTrash[i].iContainerSlot.SlotIndex, tMaterialTrash[i].iCount);
				SendPacket_TRASH(pPC, 1, &tMaterialTrash[i]);	
				if(pMaterialItemInfo[i]->m_bCash)
					LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, false, true, true);
				else
					LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, false, true,false);
			}
		}

		SendPacket_ITEM_SC_UPGRADE(pPC, iErrorMsg,pItemUpgradeInfo->m_iItemUpgradeID, 1);
	}	

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(ITEM_SD_UPGRADE);
	*pMsg << pPC->GetCharID();
	*pMsg << (UINT8)iMainDel;
	pMsg->PushBack(&tNewMain, sizeof(DBPCItem));	
	*pMsg << iNumOfMaterial;
	pMsg->PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}

	return 0;
}

// {{{ 2008-11-23 add by zjp
GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_UPGRADE( CPC *pPC, int iUpgradeID, 
											   CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
											   UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[],
											   UINT8 iNumOfOpt, MATERIAL_DATA OptItemData[])
{
	CItemUpgradeInfo *pItemUpgradeInfo = GetItemUpgradeManager()->GetInfo(iUpgradeID);
	if(!pItemUpgradeInfo)	return DEFAULT_ERROR_ID;

	CItem* pMainItem = NULL;
	DBPCItem MainItem = {0,};
	ITEM MaterialItem[MAX_ITEM_UPGRADE_MATERIALS] = {0,};
	CItemInfo *pMainItemInfo		= NULL; // ∏ﬁ¿Œ æ∆¿Ã≈€
	CItemInfo *pResultItemInfo		= NULL; // ∞·∞˙ æ∆¿Ã≈€
	CItemInfo *pMaterialItemInfo[MAX_ITEM_UPGRADE_MATERIALS]	= {0,}; // ¿Á∑· æ∆¿Ã≈€
	ITEM OptItem[MAX_ITEM_UPGRADE_OPT_METERIALS] = {0,};
	CItemInfo *pOptItemInfo[MAX_ITEM_UPGRADE_OPT_METERIALS]	= {0,}; // ¿Á∑· æ∆¿Ã≈€

	// Result Itemø° ∞¸«— ¿€æ˜.
	pResultItemInfo = GetItemInfoManager()->GetInfo(pItemUpgradeInfo->m_iResultItemID);
	if(!pResultItemInfo) return 10000031;
	//-----------------------------------------------------------------------
	// Main Item ø° ∞¸«— ¿€æ˜.
	//

	// 1. Main Item µ•¿Ã≈∏ ∞°¡Æø¿±‚.
	if( iMainContainerType >= FIGURE_EQUIP) return 10000031;
	pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &MainItem);
	pMainItem = pPC->GetItem(iMainContainerType, iMainContainerSlot);
	if(!pMainItem) return false;
	
	// 2. Main Item ¡∂∞« √º≈©.
	if( pMainItem->GetItemNo() == 0 || pMainItem->GetItemID() == 0 || pMainItem->GetStackNow() < 1 )	return 10000001;
	if( pMainItem->GetItemID() != pItemUpgradeInfo->m_iMainItemID ) return 11000011;
	if( pMainItem->GetRare() != pItemUpgradeInfo->m_iMainItemRare) return 11000011;

	pMainItemInfo = GetItemInfoManager()->GetInfo(pMainItem->GetItemID());
	if(!pMainItemInfo)  return 10000001;
	if( pMainItemInfo->m_Type != ITEM_TYPE_FIGURE && pMainItemInfo->m_Type != ITEM_TYPE_PET ) return  10000001; 
	if( pMainItemInfo->m_Type != pResultItemInfo->m_Type) return 11000010;
	if( pMainItemInfo->m_iTimeType != pResultItemInfo->m_iTimeType ) return 10000001; // Ω√∞£¡¶ æ∆¿Ã≈€ ≈∏¿‘¿Ã ¥Ÿ∏•∞ÊøÏ ∫“∞°.
	// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
	if(0 < pMainItemInfo->m_iTimeType && 0 >= pMainItem->GetLifeTime()) return DEFAULT_ERROR_ID;
	// 2006.11.29 dhpark ∞Ê«Ëƒ° ∞ÀªÁ
	if(pMainItemInfo->m_iMaxExp > pMainItem->GetItemExp()) return DEFAULT_ERROR_ID;

	//----------------------------------------------------------------------------
	//	Material Item ø° ∞¸«— ¿€æ˜.
	//

	for(int i=0; i <iNumOfMaterial; ++i)
	{
		// 1. Material Item ∞°¡Æø¿±‚
		if(MaterialItemData[i].iContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(MaterialItemData[i].iContainerType,MaterialItemData[i].iContainerSlot, MaterialItem[i]);

		// 2. Material Item ¡∂∞« √º≈©
		if( MaterialItem[i].iItemNo == 0 || MaterialItem[i].iItemID == 0 || MaterialItem[i].iStackCount <= 0 ) return 11000012;
		pMaterialItemInfo[i] = GetItemInfoManager()->GetInfo(MaterialItem[i].iItemID);
		if(!pMaterialItemInfo[i]) return DEFAULT_ERROR_ID;
		if(!pItemUpgradeInfo->IsValidMaterialItem(MaterialItem[i].iItemID, MaterialItemData[i].iItemCount, MaterialItem[i].iRare)) return 11000012;
		if(MaterialItem[i].iStackCount < MaterialItemData[i].iItemCount) return 11000013;
		// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
		if(0 < pMaterialItemInfo[i]->m_iTimeType && 0 >= MaterialItem[i].iLifeTime) return DEFAULT_ERROR_ID;
	}

	//	OptMaterial Item
	//---------------------------------------------------------------------------
	//
	int			iOptProb	= 0;
	for (int i=0; i <iNumOfOpt; ++i)
	{
		// 1. Optional Material Item
		if(OptItemData[i].iContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(OptItemData[i].iContainerType,OptItemData[i].iContainerSlot, OptItem[i]);

		// 2. Optional Material Item
		if( OptItem[i].iItemNo == 0 || OptItem[i].iItemID == 0 || OptItem[i].iStackCount <= 0 ) return 11000012;
		pOptItemInfo[i] = GetItemInfoManager()->GetInfo(OptItem[i].iItemID);
		if(!pOptItemInfo[i]) return DEFAULT_ERROR_ID;
		
		// ºÏ≤È «∑Ò «±¶ Ø
		UpgradeJewInfo*	pJewInfo	= GetUpgradeJewInfoList()->Find(OptItem[i].iItemID);
		// ŒÔ∆∑—È÷§
		if (pJewInfo == NULL)		return 14000003;		// ‘› ±
		// ¿‡–Õ—È÷§
		if (pJewInfo->uiSort != 0 && pJewInfo->uiSort != 2)	return 14000005;
		// µ»º∂—È÷§
		if (pJewInfo->uiLevel < pMainItemInfo->GetLevel())		return 14000006;
		//  ˝¡ø—È÷§
		if(OptItem[i].iStackCount < OptItemData[i].iItemCount) return 14000007;
		// ”––ß∆⁄—È÷§
		if(0 < pOptItemInfo[i]->m_iTimeType && 0 >= OptItem[i].iLifeTime) return DEFAULT_ERROR_ID;
		iOptProb	+= pJewInfo->uiProb2;
	}

	// Upgrade Require Check 
	//---------------------------------------------------------------------------

	if(pPC->CheckRequire(pItemUpgradeInfo->m_ReqCmd, pItemUpgradeInfo->m_iReqCount) < LT_COMMAND_NO_ERR)
	{
		return DEFAULT_ERROR_ID;
	}

	//---------------------------------------------------------------------------
	// º∫∞¯ √º≈©

	bool bSuccess = false;
	
	int iRandValue = GetRandom(100);
	int iSuccessProb = pMainItem->GetOptPoint() - pItemUpgradeInfo->m_iProbMod + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	if(iSuccessProb < pItemUpgradeInfo->m_iProbMin) iSuccessProb = pItemUpgradeInfo->m_iProbMin;
	if(iSuccessProb > pItemUpgradeInfo->m_iProbMax + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB)) iSuccessProb = pItemUpgradeInfo->m_iProbMax + pPC->GetCurrentValue(ABILITY_ENCHANT_PROB);
	iSuccessProb		+= iOptProb;
	if(iSuccessProb > iRandValue)	bSuccess = true;

	//-------------------------------------------------------------------------------------
	// ø…º« ∆˜¿Ã∆Æ º“∏

	int iConsumeOptPoint = GetRandom(pItemUpgradeInfo->m_iConsumeMaxOptPoint - pItemUpgradeInfo->m_iConsumeMinOptPoint + 1) + pItemUpgradeInfo->m_iConsumeMinOptPoint;
	if(iConsumeOptPoint > pMainItem->GetOptPoint()) iConsumeOptPoint = pMainItem->GetOptPoint();
	pMainItem->SetOptPoint(pMainItem->GetOptPoint() - iConsumeOptPoint);

	//-------------------------------------------------------------------------------------
	// 2006.11.29 dhpark æ∆¿Ã≈€∞Ê«Ëƒ°∏¶ 0¿∏∑Œ √ ±‚»≠«’¥œ¥Ÿ.

	pMainItem->SetItemExp(0);

	//-------------------------------------------------------------------------------------
	// º∫∞¯ Ω«∆– √≥∏Æ

	UINT8		iMainDel = 0; // 0: ªË¡¶ æ∆¥‘ 1: ªË¡¶
	DBPCItem	tNewMain = {0,};
	DBPCItem	tNewMaterial[MAX_ITEM_UPGRADE_MATERIALS]	= {0,	}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM	tMaterialTrash[MAX_ITEM_UPGRADE_MATERIALS]	= {CONTAINER_TYPE_INVALID,0,0,};
	DBPCItem	tNewOpt[MAX_ITEM_UPGRADE_OPT_METERIALS]		= {0,	}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM	tOptTrash[MAX_ITEM_UPGRADE_OPT_METERIALS]	= {CONTAINER_TYPE_INVALID,0,0,};

	if(bSuccess)
	{

		//-------------------------------------------------------------------------------------
		// …æ≥˝≤ƒ¡œ

		for(int i=0; i<iNumOfMaterial; ++i)
		{
			tMaterialTrash[i].iContainerSlot.ContainerType	= MaterialItemData[i].iContainerType;
			tMaterialTrash[i].iContainerSlot.SlotIndex		= MaterialItemData[i].iContainerSlot;
			tMaterialTrash[i].iCount						= MaterialItemData[i].iItemCount;

			if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash[i], &tNewMaterial[i]))
				return DEFAULT_ERROR_ID;
		}

		for(int i=0; i<iNumOfMaterial; ++i)
		{
			pPC->TrashItem(tMaterialTrash[i].iContainerSlot.ContainerType, tMaterialTrash[i].iContainerSlot.SlotIndex, tMaterialTrash[i].iCount);
			SendPacket_TRASH(pPC, 1, &tMaterialTrash[i]);
			if(pMaterialItemInfo[i]->m_bCash)
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, true, true, true);
			else
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, true, true, false);
		}

		//-------------------------------------------------------------------------------------
		// …æ≥˝±¶ Ø
		for (int i=0; i <iNumOfOpt; ++i)
		{
			tOptTrash[i].iContainerSlot.ContainerType	= OptItemData[i].iContainerType;
			tOptTrash[i].iContainerSlot.SlotIndex		= OptItemData[i].iContainerSlot;
			tOptTrash[i].iCount							= OptItemData[i].iItemCount;

			if(!pPC->MakeContainerSlotItemForTrash(1, &tOptTrash[i], &tNewOpt[i]))
				return DEFAULT_ERROR_ID;
		}

		for(int i=0; i<iNumOfOpt; ++i)
		{
			pPC->TrashItem(tOptTrash[i].iContainerSlot.ContainerType, tOptTrash[i].iContainerSlot.SlotIndex, tOptTrash[i].iCount);
			SendPacket_TRASH(pPC, 1, &tOptTrash[i]);
			if(pOptItemInfo[i]->m_bCash)
				LoggingUpgradeItem(pPC, &OptItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tOptTrash[i].iCount, NULL, true, true, true);
			else
				LoggingUpgradeItem(pPC, &OptItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tOptTrash[i].iCount, NULL, true, true, false);
		}

		//-------------------------------------------------------------------------------------
		// MainItem ¡§∫∏ ∫Ø∞Ê.

		pMainItem->SetItemID( pResultItemInfo->m_iItemID );
		// For DB
		pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);
		// For Client
		CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMainContainerType,iMainContainerSlot,0,};
		pMainItem->MakeITEM(&tNewClientItem.Item);

		// SendPacket
		SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		SendPacket_ITEM_SC_UPGRADE(pPC, 0, pItemUpgradeInfo->m_iItemUpgradeID, 1);
		if(pMainItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, 1, NULL, true, false,true);
		else
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, 1, NULL, true, false,false);

	}
	else
	{
		GLOBAL_STRING_ID iErrorMsg = 11000023;
		if(pItemUpgradeInfo->m_iFail == 1) iErrorMsg = 11000021;
		else if( pItemUpgradeInfo->m_iFail == 2) iErrorMsg = 11000022;

		//-------------------------------------------------------------------------------------
		// Main ªË¡¶
		if(pItemUpgradeInfo->m_iFail & 1)
		{
			// For DB
			pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);
			TRASH_ITEM tMainTrash = {iMainContainerType, iMainContainerSlot, 1};
			iMainDel = 1;
			pPC->TrashItem(tMainTrash.iContainerSlot.ContainerType, tMainTrash.iContainerSlot.SlotIndex, tMainTrash.iCount);
			SendPacket_TRASH(pPC,1, &tMainTrash);
			if(pMainItemInfo->m_bCash)
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMainTrash.iCount, NULL, false, true, true);
			else
				LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMainTrash.iCount, NULL, false, true,false);
		}
		else
		{
			CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMainContainerType,iMainContainerSlot,0,};
			pPC->MakeContainerItem( (CONTAINER_TYPE)iMainContainerType,iMainContainerSlot, &tNewClientItem);
			SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		}

		//-------------------------------------------------------------------------------------
		// ¿Á∑· ªË¡¶
		if(pItemUpgradeInfo->m_iFail & 2)
		{
			// æ∆¿Ã≈€ æ∆¿Ãµ ∫Ø∞Ê
			for(int i=0; i<iNumOfMaterial; ++i)
			{
				tMaterialTrash[i].iContainerSlot.ContainerType = MaterialItemData[i].iContainerType;
				tMaterialTrash[i].iContainerSlot.SlotIndex = MaterialItemData[i].iContainerSlot;
				tMaterialTrash[i].iCount = MaterialItemData[i].iItemCount;

				// ¿Á∑· æ∆¿Ã≈€ ªË¡¶
				if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash[i], &tNewMaterial[i]))
					return DEFAULT_ERROR_ID;
			}

			for(int i=0; i<iNumOfMaterial; ++i)
			{
				pPC->TrashItem(tMaterialTrash[i].iContainerSlot.ContainerType, tMaterialTrash[i].iContainerSlot.SlotIndex, tMaterialTrash[i].iCount);
				SendPacket_TRASH(pPC, 1, &tMaterialTrash[i]);	
				if(pMaterialItemInfo[i]->m_bCash)
					LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, false, true, true);
				else
					LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, false, true,false);
			}
		}

		SendPacket_ITEM_SC_UPGRADE(pPC, iErrorMsg,pItemUpgradeInfo->m_iItemUpgradeID, 1);
	}	

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(ITEM_SD_UPGRADE);
	*pMsg << pPC->GetCharID();
	*pMsg << (UINT8)iMainDel;
	pMsg->PushBack(&tNewMain, sizeof(DBPCItem));	
	*pMsg << iNumOfMaterial;
	pMsg->PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
	*pMsg << iNumOfOpt;
	pMsg->PushBack(tNewOpt, sizeof(DBPCItem)*iNumOfOpt);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}

	return 0;
}
// }}} 2008-11-23 add by zjp

GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_ADDTIME( CPC *pPC, int iItemAddTimeID, 
								  CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
								  CONTAINER_TYPE iMaterialContainerType, UINT8 iMaterialContainerSlot, ITEMNO iMaterialItemNo, UINT8 iMaterialItemCount)
{
	ITEMADDTIMEINFO* pItemAddTimeInfo = GetItemAddTimeInfoList()->Find(iItemAddTimeID);
	if(!pItemAddTimeInfo)	return DEFAULT_ERROR_ID;

	DBPCItem MainItem = {0,};
	ITEM MaterialItem = {0,};

	pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &MainItem);
	pPC->MakeItem(iMaterialContainerType, iMaterialContainerSlot, MaterialItem);

	//-----------------------------------------------------------------------
	// Mainø° ø√∏±ºˆ ¿÷¥¬ æ∆¿Ã≈€¿Œ¡ˆ ∞ÀªÁ
	if( MainItem.ItemData.iItemNo == 0 || MainItem.ItemData.iItemID == 0 || MainItem.ItemData.iStackCount < 1 )	return DEFAULT_ERROR_ID;
	CItemInfo *pMainItemInfo = GetItemInfoManager()->GetInfo(MainItem.ItemData.iItemID);
	if(!pMainItemInfo) return DEFAULT_ERROR_ID;
	// 2006.11.10 dhpark Ω√∞£ø¨¿Â¿∫ ∏ﬁ¿Œæ∆¿Ã≈€¿« ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ«æÓµµ ∆˜«‘Ω√≈µ¥œ¥Ÿ.

	//-------------------------------------------------------------------------
	// Material ø° ø√∏±ºˆ ¿÷¥¬ æ∆¿Ã≈€¿Œ¡ˆ ∞ÀªÁ
	if( MaterialItem.iItemNo == 0 || MaterialItem.iItemID == 0 || MaterialItem.iStackCount <= 0 ) return DEFAULT_ERROR_ID;
	CItemInfo *pMaterialItemInfo = GetItemInfoManager()->GetInfo(MaterialItem.iItemID);
	if(!pMaterialItemInfo) return DEFAULT_ERROR_ID;
	// 2006.11.10 dhpark ¿Á∑·¿Œ ∞ÊøÏ¥¬ ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€ ¡¶ø‹
	if(0 < pMaterialItemInfo->m_iTimeType && 0 >= MaterialItem.iLifeTime) return DEFAULT_ERROR_ID;

	// 2009-01-05 zjp£¨–ﬁ’˝≥ËŒÔº” ±º‰≤ª—È÷§bug
	if (pItemAddTimeInfo->iMeterialItemID != MaterialItem.iItemID)		return DEFAULT_ERROR_ID;
	if (pItemAddTimeInfo->iItemAddTimeID != MainItem.ItemData.iItemID)	return DEFAULT_ERROR_ID;

	// Req √º≈©
	if( pPC->CheckRequire(pItemAddTimeInfo->arrRequire, pItemAddTimeInfo->iTotalCnt_Require) < LT_COMMAND_NO_ERR )
	{
		return DEFAULT_ERROR_ID;
	}

	// Ω√Ω∫≈€√÷¥ÎΩ√∞£ ∞ÀªÁ. LifeTime¿∏∑Œ ∞ÀªÁ«ÿæﬂ«’¥œ¥Ÿ. DBø° µÈæÓ∞°¥¬ √÷¥Î∞™
	CItem *pItem = GetItemManager()->Find(MainItem.ItemData.iItemNo);
	if(!pItem) return DEFAULT_ERROR_ID;
	if(ITEMADDTIME_MAX_ADDTIME < pItem->GetLifeTime() + pItemAddTimeInfo->iAddTime) return DEFAULT_ERROR_ID;


	DECLARE_VAR(TCHAR,szETC,64);

	//-------------------------------------------------------------------------------------
	// ¿Á∑· æ∆¿Ã≈€ ªË¡¶
	DBPCItem tNewMaterial = {0,	}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM tMaterialTrash = {iMaterialContainerType,iMaterialContainerSlot, pItemAddTimeInfo->iMeterialItemCount};

	if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash, &tNewMaterial))
		return DEFAULT_ERROR_ID;
	
	pPC->TrashItem(tMaterialTrash.iContainerSlot.ContainerType, tMaterialTrash.iContainerSlot.SlotIndex, tMaterialTrash.iCount);
	SendPacket_TRASH(pPC, 1, &tMaterialTrash);
	if(pMaterialItemInfo->m_bCash)
	{
		LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_EXT_LIFETIME, tMaterialTrash.iCount, NULL, true, true, true);
		//CPCMain::Log_Use(pPC,LOG_ITEM_CASHSHOP,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE,pMaterialItemInfo->m_iItemID,0,szETC);
	}
	else
	{
		LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_ITEM::EXT_LIFETIME, tMaterialTrash.iCount, NULL, true, true, false);
		//CPCMain::Log_Use(pPC,LOG_ITEM,COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM,pMaterialItemInfo->m_iItemID,0,szETC);
	}
	
	//------------------------------------------------------------------------------------------------
	// MainItem ¡§∫∏ ∫Ø∞Ê.
	DBPCItem tNewMain = MainItem;
	UINT8 byChangeStartTime = 0; // 0 : ¡§æ◊¡¶∏Èº≠ ∏∏∑·æ»µ» æ∆¿Ã≈€¿« Ω√∞£ø¨¿Â, 1 : ¡§æ◊¡¶∏Èº≠ ∏∏∑·µ» æ∆¿Ã≈€¿« Ω√∞£ø¨¿Â, 2 : ¡æ∑Æ¡¶ æ∆¿Ã≈€¿« Ω√∞£ø¨¿Â
	// ∂Û¿Ã«¡≈∏¿”¿∫ SetItemInfo()ø° ¿««ÿº≠ ∫Ø∞Êµ«¡ˆ æ Ω¿¥œ¥Ÿ. ∫∞µµ ºˆ¡§ø‰∏¡
	if(0 >= pItem->GetLifeTime()) // ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€¿Œ ∞ÊøÏ
	{
		tNewMain.ItemData.iLifeTime = pItemAddTimeInfo->iAddTime;
		// ¿ÃπÃ ∏∏∑·µ» æ∆¿Ã≈€¿Œ ∞ÊøÏø°¥¬ ∑Œµ˘Ω√∞£(«√∑π¿ÃΩ√¿€Ω√∞£)¿ª √ ±‚»≠«’¥œ¥Ÿ.
		pItem->SetLoadingTime(time(NULL));
		// ¡§æ◊¡¶∏Èº≠ ∏∏∑·µ» æ∆¿Ã≈€¿ª ø¨¿Â«“∂ß¥¬ Ω√¿€Ω√∞£¿ª ∫Ø∞Ê«ÿæﬂ«’¥œ¥Ÿ. ¿Ã∂ß¥¬ 1∑Œ º≥¡§«ÿæ∆«‘
		if(1 == pMainItemInfo->m_iTimeType) byChangeStartTime = 1; // 1 : ¡§æ◊¡¶∏Èº≠ ∏∏∑·µ» æ∆¿Ã≈€¿« Ω√∞£ø¨¿Â
	}
	else
	{
		tNewMain.ItemData.iLifeTime += pItemAddTimeInfo->iAddTime;

		// æ∆¡˜ ∏∏∑·æ»µ» æ∆¿Ã≈€¿Œ ∞ÊøÏ¥¬ ¡§æ◊¡¶(1)øÕ ¡§∑Æ¡¶(2)¿« ∞ÊøÏ∞° ¥Ÿ∏®¥œ¥Ÿ.
		// ¡§æ◊¡¶¿Œ ∞ÊøÏ¥¬ DB¿« ∞™ø° √ﬂ∞°µ«¥¬ ∞™¿ª ¥ı«ÿæﬂ«’¥œ¥Ÿ.(SP≥ªø°º≠ √≥∏Æ) *** ¡ﬂø‰ -- ¿Ã∑∏∞‘«ÿæﬂ ¿Á∑Œ±◊¿ŒΩ√ Ω√∞£¿Ã ¡§ªÛ¿˚¿∏∑Œ «•«ˆµÀ¥œ¥Ÿ.
		// ¡§∑Æ¡¶¿Œ ∞ÊøÏ¥¬ ∞‘¿”ªÛ¿« ≥≤¿∫Ω√∞£ø° √ﬂ∞°µ«¥¬ ∞™¿ª ¥ı«ÿº≠ DBø° ¿˙¿Â«’¥œ¥Ÿ.
		// «œ¡ˆ∏∏ µŒ∞ÊøÏ∏µŒ ∞‘¿”ªÛ¿« ≥≤¿∫Ω√∞£¿∫ µø¿œ«œ∞‘ √≥∏Æ«ÿæﬂ«’¥œ¥Ÿ.
		if(1 == pMainItemInfo->m_iTimeType)
		{
			byChangeStartTime = 0; // 0 : ¡§æ◊¡¶∏Èº≠ ∏∏∑·æ»µ» æ∆¿Ã≈€¿« Ω√∞£ø¨¿Â
		}
		else
		{
			byChangeStartTime = 2; // 2 : ¡æ∑Æ¡¶ æ∆¿Ã≈€¿« Ω√∞£ø¨¿Â
		}
	}
	pItem->SetLifeTime(tNewMain.ItemData.iLifeTime);

	// ≈∏¿Ã∏”ø°º≠ ªË¡¶«œ∞Ì ¿ÁµÓ∑œ«ÿæﬂ«‘.
	GetTimerQueue64()->KillTimer((UINT64)pItem->GetItemNo());
	GetTimerQueue64()->SetTimer((UINT64)pItem->GetItemNo(), pPC->GetGUID(), pPC->GetCharID(), CPCMain::ExpireItemByTime, NULL, pItem->GetRemainTime());

	// ªË¡¶¥¬ ∫∞µµ √≥∏Æ«œ∞Ì Ω√∞£∫Ø∞Ê¿∫ ITEM_SC_ADDTIME ∆–≈∂ø°º≠ √≥∏Æ«’¥œ¥Ÿ.
	ITEM_LIFETIME stItemLifeTime;
	ZeroMemory(&stItemLifeTime, sizeof(ITEM_LIFETIME));
	stItemLifeTime.stSlotInfo.ContainerType = (CONTAINER_TYPE)tNewMain.ContainerInfo.ContainerType;
	stItemLifeTime.stSlotInfo.SlotIndex		= (SLOT_INDEX)tNewMain.ContainerInfo.SlotIndex;
	stItemLifeTime.iLifeTime				= tNewMain.ItemData.iLifeTime;
	SendPacket_ITEM_SC_ADDTIME(pPC, iItemAddTimeID, 0, &stItemLifeTime);

	if(pMainItemInfo->m_bCash)
	{
		LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_EXT_LIFETIME, 1, NULL, true, false, true);		
		//CPCMain::Log_Use(pPC,LOG_ITEM_CASHSHOP,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE,MainItem.ItemData.iItemID,MainItem.ItemData.iItemNo,szETC);
	}
	else
	{
		LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::EXT_LIFETIME, 1, NULL, true, false, false);		
		//CPCMain::Log_Use(pPC,LOG_ITEM,COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM,MainItem.ItemData.iItemID,MainItem.ItemData.iItemNo,szETC);
	}

	// *** ¡÷¿« : ¡§æ◊¡¶∏Èº≠ ∏∏∑·æ»µ» æ∆¿Ã≈€¿Œ ∞ÊøÏ¥¬ √ﬂ∞°«“∞™∏∏ ¿˙¿Â«ÿº≠ SPø°º≠ DB¿« LifeTimeø° ¥ı«“∂ß ªÁøÎ«œ∞‘«’¥œ¥Ÿ.
	if(0 == byChangeStartTime)	tNewMain.ItemData.iLifeTime = pItemAddTimeInfo->iAddTime; 

	//// DB Sending
	{
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return DEFAULT_ERROR_ID;

		pMsg->Init(ITEM_SD_ADDTIME);
		*pMsg << pPC->GetCharID();
		pMsg->PushBack(&tNewMain, sizeof(DBPCItem));
		pMsg->PushBack(byChangeStartTime);
		pMsg->PushBack(&tNewMaterial, sizeof(DBPCItem));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return DEFAULT_ERROR_ID;
		}
	}

	return 0;
}

void CPCMain::SendPacket_ITEM_SC_ADDSP(CPC* pPC, GLOBAL_STRING_ID ErrorID, ITEM_SP* pItemSP)
{
	CPacketComposer objPacket(ITEM_SC_ADDSP);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ErrorID);
	if(0 == ErrorID) // º∫∞¯¿œ∂ß
	{
		objPacket.PushBack(pItemSP, sizeof(ITEM_SP));
	}
	SENDPACKET2(pPC, objPacket);
}

void CPCMain::Proc_ITEM_CS_ADDSP(CPC* pPC, CONTAINER_SLOT* pMainItemPos, ITEMNO iMainItemNo, CONTAINER_SLOT* pMaterialItemPos, ITEMNO iMaterialItemNo)
{
	// ªÛ≈¬ ∞ÀªÁ
	if(!pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(!pPC->CheckDoing(DOING_PLAY)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ∫Ì∑œ¡ﬂ¿Œ¡ˆ ∞ÀªÁ
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(pPC->IsBlock()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ¡◊æ˙¥¬¡ˆ ∞ÀªÁ
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(pPC->IsDead()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ∏ﬁ¿Œ æ∆¿Ã≈€ ∞ÀªÁ -----------------------------------------------------------------
	CItem* pMainItem = pPC->GetItem(pMainItemPos->ContainerType, pMainItemPos->SlotIndex);
	if(!pMainItem)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(!pMainItem) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] ContainerType = %d, SlotIndex = %d \n", pPC->GetName(), pPC->GetCharID(), pMainItemPos->ContainerType, pMainItemPos->SlotIndex);
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}
	ITEMNO itemNoForPet = pMainItem->GetItemNo();
	CPet *pPet = pPC->GetPetManager().GetPet(itemNoForPet);
	if (pPet == NULL)
	{		
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- pPet == NULL \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] ContainerType = %d, SlotIndex = %d \n", pPC->GetName(), pPC->GetCharID(), pMainItemPos->ContainerType, pMainItemPos->SlotIndex);
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return ;// √ª”–◊∞±∏µƒ≥ËŒÔ
	}
	CItemInfo* pMainItemInfo = GetItemInfoManager()->GetInfo(pMainItem->GetItemID());
	if(!pMainItemInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(!pMainItemInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), pMainItem->GetItemID());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ItemNo ∞ÀªÁ
	if(pMainItem->GetItemNo() != iMainItemNo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(pMainItem->GetItemNo() != iMainItemNo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] iMainItemNo = %I64d \n", pPC->GetName(), pPC->GetCharID(), iMainItemNo);
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ∆Í¿Â¬¯¿ßƒ°ø° ¿Â¬¯µ» æ∆¿Ã≈€¿Œ¡ˆ ∞ÀªÁ
	if(FIGURE_PET != pMainItem->GetPosContainer())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(FIGURE_PET != pMainItem->GetPosContainer() || PET_SLOT_EQUIP != pMainItem->GetPosSlot()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] ContainerType = %d, SlotIndex = %d \n", pPC->GetName(), pPC->GetCharID(), pMainItemPos->ContainerType, pMainItemPos->SlotIndex);
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}
	
	// ¿Ø»ø±‚∞£ ∞ÀªÁ
	if(0 < pMainItemInfo->m_iTimeType && 0 >= pMainItem->GetLifeTime())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(0 < pMainItemInfo->m_iTimeType && 0 >= pMainItem->GetLifeTime()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] m_iTimeType = %d, LifeTime = %d \n", pPC->GetName(), pPC->GetCharID(), pMainItemInfo->m_iTimeType, pMainItem->GetLifeTime());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}
	
	if (pMainItemInfo->m_uIsOldPet == 0)
	{
		// SP≈©±‚ ∞ÀªÁ
		if(90 < pMainItem->GetItemSP())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(90 < pMainItem->GetItemSP()) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d] GetItemSP() = %d \n", pPC->GetName(), pPC->GetCharID(), pMainItem->GetItemSP());
			SC_ERROR(szError);
			
			SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
			return;
		}
	}
	else
	{
		t_Pet_Attr petAttr = pPet->GetPetAttr();
		if (petAttr.m_nSp > 90)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_ITEM_CS_ADDSP() -- petAttr.m_nSp > 90 \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d] GetItemSP() = %d \n", pPC->GetName(), pPC->GetCharID(), pMainItem->GetItemSP());
			SC_ERROR(szError);
			
			SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
			return;
		}
	}

	// ¿Á∑· æ∆¿Ã≈€ ∞ÀªÁ -----------------------------------------------------------------
	CItem* pMaterialItem = pPC->GetItem(pMaterialItemPos->ContainerType, pMaterialItemPos->SlotIndex);
	if(!pMaterialItem)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(!pMaterialItem) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] ContainerType = %d, SlotIndex = %d \n", pPC->GetName(), pPC->GetCharID(), pMaterialItemPos->ContainerType, pMaterialItemPos->SlotIndex);
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	CItemInfo* pMaterialItemInfo = GetItemInfoManager()->GetInfo(pMaterialItem->GetItemID());
	if(!pMaterialItemInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(!pMaterialItemInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), pMaterialItem->GetItemID());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ItemNo ∞ÀªÁ
	if(pMaterialItem->GetItemNo() != iMaterialItemNo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(pMaterialItem->GetItemNo() != iMaterialItemNo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] iMaterialItemNo = %I64d \n", pPC->GetName(), pPC->GetCharID(), iMaterialItemNo);
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}
	
	// ¿Ø»ø±‚∞£ ∞ÀªÁ
	if(0 < pMaterialItemInfo->m_iTimeType && 0 >= pMaterialItem->GetLifeTime())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(0 < pMaterialItemInfo->m_iTimeType && 0 >= pMaterialItem->GetLifeTime()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] m_iTimeType = %d, LifeTime = %d \n", pPC->GetName(), pPC->GetCharID(), pMaterialItemInfo->m_iTimeType, pMaterialItem->GetLifeTime());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ∆Í∏‘¿Ã¥¬ ETCæ∆¿Ã≈€∏∏ ∞°¥…«’¥œ¥Ÿ. ETCæ∆¿Ã≈€ ø©∫Œ ∞ÀªÁ
	if(INVENTORY_ETC != pMaterialItem->GetPosContainer() || INVENTORY_ETC != pMaterialItemInfo->m_InventoryType)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(INVENTORY_ETC != pMaterialItem->GetPosContainer() || INVENTORY_ETC != pMaterialItemInfo->m_InventoryType) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] GetPosContainer() = %d, m_InventoryType = %d \n", pPC->GetName(), pPC->GetCharID(), pMaterialItemPos->ContainerType, pMaterialItemInfo->m_InventoryType);
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ¿Á∑·æ∆¿Ã≈€¿« ºˆ ∞ÀªÁ
	if(0 >= pMaterialItem->GetStackNow())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(0 >= pMaterialItem->GetStackNow()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] GetStackNow() = %d \n", pPC->GetName(), pPC->GetCharID(), pMaterialItem->GetStackNow());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}

	// ¿Á∑· æ∆¿Ã≈€ ªË¡¶ -----------------------------------------------------------------
	DBPCItem tNewMaterial = {0,}; // ¿Á∑· ºˆ¡§. 1∞≥æø º“∏
	TRASH_ITEM tMaterialTrash = { pMaterialItem->GetPosContainer(), pMaterialItem->GetPosSlot(), 1 };
	// ∑Œ±◊∏¶ ¿ß«ÿº≠ ¿˙¿Â«œ¥¬ ¡§∫∏
	ITEM	MaterialItem	= {0,};
	pPC->MakeItem(pMaterialItem->GetPosContainer(), pMaterialItem->GetPosSlot(), MaterialItem);

	if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash, &tNewMaterial))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEM_CS_ADDSP() -- if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash, &tNewMaterial)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		
		SendPacket_ITEM_SC_ADDSP(pPC, DEFAULT_ERROR_ID, NULL);
		return;
	}
	
	// *** ¡ﬂø‰ -- ¿Ã «‘ºˆ ªÁøÎ»ƒø°¥¬ pMaterialItem ªÁøÎ∫“∞°
	pPC->TrashItem(tMaterialTrash.iContainerSlot.ContainerType, tMaterialTrash.iContainerSlot.SlotIndex, tMaterialTrash.iCount);
	pMaterialItem = NULL;
	SendPacket_TRASH(pPC, 1, &tMaterialTrash);

	DECLARE_VAR(TCHAR,szETC,64);
	if(pMaterialItemInfo->m_bCash)
	{
		LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_PET_EAT, tMaterialTrash.iCount, NULL, true, true, true);
		//CPCMain::Log_Use(pPC,LOG_ITEM_CASHSHOP,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE,pMaterialItemInfo->m_iItemID,0,szETC);
	}
	else
	{
		LoggingUpgradeItem(pPC, &MaterialItem, COSPPacket4Log::LOGTYPE_ITEM::PET_EAT, tMaterialTrash.iCount, NULL, true, true, false);
		//CPCMain::Log_Use(pPC,LOG_ITEM,COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM,pMaterialItemInfo->m_iItemID,0,szETC);
	}

	// MainItem ¡§∫∏ ∫Ø∞Ê. -----------------------------------------------------------
	INT16 sNewItemSP = 0;
	t_Pet_Attr petAttr = pPet->GetPetAttr();

	if (pMainItemInfo->m_uIsOldPet == 0)
	{
		sNewItemSP = pMainItem->GetItemSP() + 10 + GetRandom(11); // 10 ~ 20 ªÁ¿Ã¿« ∞™¿ª ø¯«ﬂ¿Ω.
		if(ITEM_MAX_ITEMSP < sNewItemSP) sNewItemSP = ITEM_MAX_ITEMSP;
		pMainItem->SetItemSP(sNewItemSP);
	}
	else
	{
		petAttr.m_nSp = petAttr.m_nSp + 10 + GetRandom(11);
		if (petAttr.m_nSp > ITEM_MAX_ITEMSP)
		{	
			petAttr.m_nSp = ITEM_MAX_ITEMSP;
		}
		pPet->SetPetAttr(petAttr);		
	}

	// DB¡§∫∏ ºˆ¡§
	if (pMainItemInfo->m_uIsOldPet == 0)
	{
		SendPacket_ITEM_SD_ADDSP(pMainItem->GetItemNo(), pMainItem->GetItemSP(), iMaterialItemNo, tNewMaterial.ItemData.iStackCount);
	}

	//	±£¥Ê–¬≥ËŒÔµƒ Ù–‘
	if (pMainItemInfo->m_uIsOldPet == 1)
	{
		//	∑¢ÀÕ≥ËŒÔ Ù–‘∏ƒ±‰µƒ ˝æ›∞¸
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
		
		//	∑¢ÀÕ ˝æ›ø‚≤Ÿ◊˜£¨¥Ê¥¢SP
		CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg)
		{
			return;
		}
		pMsg->Init(ITEM_SD_PET_SET_SP);
		pMsg->PushBack(petAttr.m_ItemNo);
		pMsg->PushBack(petAttr.m_nSp);
		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);		
		}

	}	
	else
	{
		// ≈¨∂Û¿Ãæ∆Æø° º∫∞¯ º€Ω≈
		ITEM_SP stItemSP;
		stItemSP.stSlotInfo.ContainerType = pMainItem->GetPosContainer();
		stItemSP.stSlotInfo.SlotIndex  = pMainItem->GetPosSlot();
		stItemSP.sItemSP = pMainItem->GetItemSP();
		SendPacket_ITEM_SC_ADDSP(pPC, 0, &stItemSP);
	}
}

int CPCMain::Looting(CPC *pc, CLootingBag *pLootingBag, LOOTING_ITEM *pLootingItem)
{ 
	// ∆¿¿Ã √ﬂ∞°µ«∏È ∫πºˆ∞≥¿« º“¿Ø¿⁄∞ÀªÁ « ø‰
	if(!pLootingBag->CheckOwner(pc->GetCharID())) return ErrLootingBagOwner;  // 1. º“¿Ø¿⁄ ∞À¡ı.

	UINT8 iBagSlot = 0;
	
	ITEM				tItemPack = {0,}; // ∑Á∆√ æ∆¿Ã≈€
	DBPCItem			tContainerItem = {0,}; // ∞·∞˙ µ∫Òµ•¿Ã≈∏

	iBagSlot = pLootingItem->iSlotIndex;
	// ∑Á∆√πÈæ»¿« «ÿ¥Á æ∆¿Ã≈€¿Ã ¿ÃπÃ DB¿€æ˜¡ﬂ¿Œ¡ˆ ∞ÀªÁ«’¥œ¥Ÿ.
	if(pLootingBag->CheckDBWorking(iBagSlot)) return ErrLootingBagDBWorking;
	// ∑Á∆√πÈø°º≠ ∑Á∆√ æ∆¿Ã≈€ ¡§∫∏ æÚ±‚
	if( !pLootingBag->IsValidSlot(iBagSlot) ) return ErrLootingBagSlot;
	if( !pLootingBag->GetGiveItem( tItemPack, iBagSlot ) ) return ErrLootingBagSlot;

	// ø©¿Ø ΩΩ∑‘ √£±‚
	//	øπæ‡ ¿€æ˜
	//    µ∫Òµ•¿Ã≈∏ ∏∏µÈ±‚.
	int iRealTargetCount = pc->ReserveContainerSlotItem( 1,
									&tItemPack,
									&tContainerItem	);
	
	if( iRealTargetCount  <= 0 ) return ErrInvalidItem; // ∫ÛΩΩ∑‘¿Ã æ¯∞≈≥™ ¥Ÿ∏• ¿Ã¿Ø∑Œ DBPCItem¿ª ∏∏µÈ¡ˆ ∏¯«— ∞ÊøÏ

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return ErrPostDBJob;

	pMsg->Init(ITEM_SD_LOOTING);
	*pMsg << pc->GetCharID();
	*pMsg << pc->GetUserID();
	*pMsg << pLootingBag->GetGUID();
	pMsg->PushBack(pLootingItem, sizeof(LOOTING_ITEM));
	pMsg->PushBack(&tContainerItem, sizeof(DBPCItem));	

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return ErrPostDBJob;
	}

	// «ÿ¥Á æ∆¿Ã≈€¿ª DB¿€æ˜¡ﬂ ªÛ≈¬∑Œ º≥¡§«’¥œ¥Ÿ.
	pLootingBag->SetDBWorking(iBagSlot, true);

	// ∫Ì∑œªÛ≈¬∏¶ º≥¡§«’¥œ¥Ÿ.
	pc->SetBlock();

	return ErrNoError;
}

INT32 CPCMain::Trash(CPC *pc, TRASH_ITEM *pTrashItem)
{ 
	if(!pTrashItem || !pc) return -1; // error √≥∏Æ
	ITEM SrcItem = {0,	};
	if(!pc->MakeItem(pTrashItem->iContainerSlot.ContainerType,pTrashItem->iContainerSlot.SlotIndex, SrcItem)) return -1;
	if(SrcItem.iStackCount < pTrashItem->iCount ) return -1;
	if(SrcItem.iBackPrice > 0 ) return -1; // ∏∂¿œ∏Æ¡ˆ∞° ¿÷¥¬ ∞ÊøÏ π´¡∂∞« ∫“∞°.

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(SrcItem.iItemID);
	if(!pItemInfo || !pItemInfo->CheckAvailable(ITEM_AVAILABLE_DESTROY)) return -1;
	if(pItemInfo->m_iMileage) return -1;

	// 2006.12.19 dhpark ªË¡¶Ω√ ¿Â¬¯µ» æ∆¿Ã≈€¿∫ ªË¡¶∏¯«œµµ∑œ ¡¶«—
	if(IsEquipProc(pTrashItem->iContainerSlot.ContainerType)) return -1;

	//	…æ≥˝À˘”–≥ËŒÔµƒººƒ‹°¢ŒÔ∆∑£¨ Ù–‘
	//	SrcItem.iItemNo
	if (pItemInfo->m_InventoryType == INVENTORY_PET)
	{
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(pMsg)
		{
			// æ∆¿Ã≈€ ∫∏≥ª±‚
			pMsg->Init(ITEM_SD_DEL_PET_ALL_ITEM);
			*pMsg << SrcItem.iItemNo;

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
			}
		}
	}
	// ªË¡¶¿€æ˜
	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::DESTROY_ITEM;
	if(pItemInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_DESTROY_ITEM;

	if(TrashItem(pc, pItemInfo, pTrashItem, iLogType, true) > 0) // ∑Œ±◊«√∑°±◊øÕ ªÛ∞¸æ¯¿Ã π´¡∂∞« ≥≤±Ë
	{
		// Client ªË¡¶ ∆–≈∂ ∫∏≥ª±‚ // ¿Ã∫•∆Æø° ¿««ÿº≠ ªË¡¶µ«¥¬¡ˆø° ¥Î«— ±∏∫– « ø‰æ¯¿Ω (±‚»π)
		SendPacket_TRASH(pc, 1, pTrashItem);
		return pTrashItem->iCount;
	}
		
	return -1;
}


void CPCMain::SendItemInfo(CPC* pc )
{
	if(!pc) return;

	pc->DebugContainer();

	CONTAINER_ITEM_LIST tList;
	CONTAINER_ITEM tContainerItem ;
	
	UINT8 tType;
	for(UINT8 i = 0; MAX_CONTAINER_ORDER >= i; ++i)
	{
		tList.clear();
		tType = INIT_CONTAINER_ORDER[i];
		for(UINT8 iSlot = SLOT_START_INDEX; pc->GetMaxSlot((CONTAINER_TYPE)tType) >= iSlot ; ++iSlot)
		{
			if(pc->MakeContainerItem((CONTAINER_TYPE)tType,iSlot,&tContainerItem))
			{
				tList.insert(tList.end(),tContainerItem);
			}
		}
		SendPacket_CONTAINER_INFOS(pc, &tList);
	}

	///add by chenhao 08.9.4∑¢ÀÕ≤È’“µ¿æﬂ–≈œ¢
	if (pc->GetExtendData()->nWhereItemCount > 0)
	{
		CPacketComposer packet(ITEM_SC_WHERE_COMMAMD_INFOS);

		packet.PushBack(pc->GetExtendData()->nWhereItemCount);
		packet.PushBack(pc->GetExtendData()->tWhereItem, 11*sizeof(WHERE_ITEMINFO));
		
		SENDPACKET2(pc,packet);
	}

	///add by chenhao 08.10.13∑¢ÀÕ¡Ï»°µ¿æﬂ–≈œ¢
	CPacketComposer packet(GREENERGUIDE_SC_EVENT);
	packet.PushBack(pc->GetFetchLevel());
	SENDPACKET2(pc,packet);
}

bool CPCMain::ReqContainerInfos(CPC *pReqPC /* ø‰√ª¿⁄ */, CPC *pPC, CONTAINER_TYPE iTargetContainer)
{
	if(!pReqPC) return false;
	if(!pPC) return false;

	CONTAINER_ITEM_LIST tList;
	CONTAINER_ITEM tContainerItem ;

	// ∫“« ø‰
	//memset(&tContainerItem, 0, sizeof(CONTAINER_ITEM));

	tList.clear();

	for(UINT8 iSlot = SLOT_START_INDEX; pPC->GetMaxSlot((CONTAINER_TYPE)iTargetContainer) >= iSlot ; ++iSlot)
	{
		if(pPC->MakeContainerItem((CONTAINER_TYPE)iTargetContainer,iSlot,&tContainerItem))
		{
			tList.push_back(tContainerItem);
		}
	}
	SendPacket_CONTAINER_INFOS(pPC, &tList);

	return true;
}

bool CPCMain::ReqFigureInfos(CPC *pReqPC /* ø‰√ª¿⁄ */, CPC *pPC, INT8 iNumOfContainer , CONTAINER_TYPE iTargetContainer[])
{
	if(!pReqPC) return false;
	if(!pPC) return false;

	CONTAINER_ITEM_LIST tList;
	CONTAINER_ITEM tContainerItem ;

	size_t sizeContainerItem = sizeof(CONTAINER_ITEM);

	tList.clear();
	// ∆–≈∂ ∏∏µÈ±‚
	for(int i = 0; i<iNumOfContainer; ++i)
	{
		for(UINT8 iSlot = SLOT_START_INDEX; pPC->GetMaxSlot((CONTAINER_TYPE)iTargetContainer[i]) >= iSlot ; ++iSlot)
		{
			if(pPC->MakeContainerItem((CONTAINER_TYPE)iTargetContainer[i],iSlot,&tContainerItem))
			{
				tList.push_back(tContainerItem);
			}
		}
	}

	// ∆–≈∂ ∫∏≥ª±‚
	CPacketComposer packet(ITEM_SC_FIGURE_INFOS_FOR_SINGLE);

	packet.PushBack(pReqPC->GetGUID());
	packet.PushBack(pPC->GetGUID());
	packet.PushBack((UINT16)tList.size());

	CONTAINER_ITEM_ITOR itrCurr = tList.begin();
	while(itrCurr != tList.end())
	{
		packet.PushBack((LPVOID)&(*itrCurr), (UINT16) sizeContainerItem);
		itrCurr++;
	}
	SENDPACKET2(pReqPC,packet);

	return true;
}

// PC <-> PC ∞£ ∞≈∑°∏¶ «“∂ß ∞°¥… ø©∫Œ √º≈©.
//
//	1. ContainerType ∞˙ SlotIndex ¿« ¿Ø»øπ¸¿ß √º≈©.
//  2. «ÿ¥Á ¿ßƒ°ø° ¿÷¥¬ æ∆¿Ã≈€¿« ¿Ø»øº∫ √º≈©.
//  3. ¿Œ∫•≈‰∏Æ ƒ´≈◊∞Ì∏Æ∫∞ ø‰±∏ ∫ÛΩΩ∑‘ √º≈©.

bool CPCMain::AvailableMoveItemsToOtherPlayer( CPC *pSrcPC,	UINT8 iSrcNumOfContainerSlot, DBPCItem tDBPCItem[], CPC *pDestPC)
{
	CItemInfo *pItemInfo = NULL;

	int tReqEmptySlotClount[ITEM_TYPE_MAX-1] = {0,}; // ¿Œ∫•≈‰∏Æø°º≠ « ø‰«— ∞πºˆ √º≈©

	// ¿Ø»øº∫ ∞À¡ı
	for(int i=0; i< iSrcNumOfContainerSlot; ++i)
	{
		// «ÿ¥Á æ∆¿Ã≈€ ΩΩ∑‘∞˙ ¿Œµ¶Ω∫∞° ¿Ø»ø«—¡ˆ ∞À¡ı

		if(!pSrcPC->IsValidContainerSlot( (CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, 
										  tDBPCItem[i].ContainerInfo.SlotIndex ))
		{
			return false;
		}	

		// ∫π¡¶«ÿµ– µ•¿Ã≈∏øÕ ¡§»Æ»˜ ¿œƒ°«œ¥¬¡ˆ ∞À¡ı
		if(!pSrcPC->CheckCloneContainerItem(&tDBPCItem[i])) return false;

		// 
		// ΩΩ∑‘∞˙ ¿Œµ¶Ω∫∞° ¿Ø»ø«œ¥Ÿ∏È «ÿ¥Á ¿ßƒ°ø° ¿÷¥¬ æ∆¿Ã≈€¿Ã ¿Ø»ø«—¡ˆ ∞À¡ı
		CItem *pItem = pSrcPC->GetItem((CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, 
										tDBPCItem[i].ContainerInfo.SlotIndex);
		if( !pItem || !pItem->IsValid()) return false;

		pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
		if( !pItemInfo ) return false;

		// ∞¢ ƒ¡≈◊¿Ã≥  ∫∞∑Œ ∏Ó∞≥¿« ∫ÛΩΩ∑‘¿ª ø‰±∏«œ¥¬¡ˆ √º≈©.
		++tReqEmptySlotClount[pItemInfo->m_InventoryType];
	}

	//¿Œ∫•±‚¡ÿ ∫ÛΩΩ∑‘ ∞À¡ı

	//bool bSlotEnough = true;
	for(int iInventoryType = 0; iInventoryType< ITEM_TYPE_MAX-1 ; ++iInventoryType)
	{
		if(tReqEmptySlotClount[iInventoryType] > 0 )
		{
			CContainer *pDestPCContainer = pDestPC->GetContainer((CONTAINER_TYPE)iInventoryType);			
			if(tReqEmptySlotClount[iInventoryType] > pDestPCContainer->GetEmptySlotCount())
			{
				//bSlotEnough = false;
				return false;
				break;
			}
		}
	}
	return true;
}


//bool CPCMain::AvailableMoveItemsToOtherPlayer( CPC *pSrcPC, iSrcNumOfContainerSlot, CONTAINER_SLOT tSrcContainerSlot[], CPC *pDestPC)
//{
//	CItemInfo *pItemInfo = NULL;
//
//	int tReqEmptySlotClount[ITEM_TYPE_MAX-1] = {0,}; // ¿Œ∫•≈‰∏Æø°º≠ « ø‰«— ∞πºˆ √º≈©
//
//	// ¿Ø»øº∫ ∞À¡ı
//	for(int i=0; i< iSrcNumOfContainerSlot; ++i)
//	{
//		// «ÿ¥Á æ∆¿Ã≈€ ΩΩ∑‘∞˙ ¿Œµ¶Ω∫∞° ¿Ø»ø«—¡ˆ ∞À¡ı
//		if(!pSrcPC->IsValidContainerSlot(tSrcContainerSlot[i].ContainerType,tSrcContainerSlot[i].SlotIndex ));
//
//		// ΩΩ∑‘∞˙ ¿Œµ¶Ω∫∞° ¿Ø»ø«œ¥Ÿ∏È «ÿ¥Á ¿ßƒ°ø° ¿÷¥¬ æ∆¿Ã≈€¿Ã ¿Ø»ø«—¡ˆ ∞À¡ı
//		CItem *pItem = pSrcPC->GetItem(tSrcContainerSlot[i].ContainerType, tSrcContainerSlot[i].SlotIndex);
//		CLTAutoPtr3 <CItem> apItem(pItem);
//		if( !pItem || !pItem->IsValid()) return false;
//
//		pItemInfo = pItem->GetItemInfo();
//		if( !pItemInfo ) return false;
//
//		// ∞¢ ƒ¡≈◊¿Ã≥  ∫∞∑Œ ∏Ó∞≥¿« ∫ÛΩΩ∑‘¿ª ø‰±∏«œ¥¬¡ˆ √º≈©.
//		++tReqEmptySlotClount[pItemInfo->m_InventoryType];
//	}
//
//	//¿Œ∫•±‚¡ÿ ∫ÛΩΩ∑‘ ∞À¡ı
//
//	//bool bSlotEnough = true;
//	for(int iInventoryType = 0; iInventoryType< ITEM_TYPE_MAX-1 ; ++iInventoryType)
//	{
//		if(tReqEmptySlotClount[iInventoryType] > 0 )
//		{
//			CContainer *pDestPCContainer = pDestPC->GetContainer((CONTAINER_TYPE)iInventoryType);			
//			if(tReqEmptySlotClount[iInventoryType] > pDestPCContainer->GetEmptySlotCount())
//			{
//				//bSlotEnough = false;
//				return false;
//				break;
//			}
//		}
//	}
//	return true;
//}





// PC <-> PC ∞£ ∫πºˆ∞≥¿« æ∆¿Ã≈€¿ª ±≥»Ø«œ∞Ì ΩÕ¿ª∂ß.. 
// pPC1,pPC2 ¥¬ ¿Ã«‘ºˆ∏¶ ¿ÃøÎ«œ±‚¿¸ø° ø‹∫Œø°º≠ RefCount ∏¶ ø√∏Æ∞Ì µπæÓø√∞Õ
// 

bool  CPCMain::ChangeSlotPC2PC	(	
				CPC *pPC1,UINT8 iNumOfContainerSlot1, DBPCItem pDBItem1[], 
				CPC *pPC2,UINT8 iNumOfContainerSlot2, DBPCItem pDBItem2[]  )
{

	if( AvailableMoveItemsToOtherPlayer(pPC1, iNumOfContainerSlot1, pDBItem1, pPC2) &&
		AvailableMoveItemsToOtherPlayer(pPC2, iNumOfContainerSlot2, pDBItem2, pPC1) )
	{
		MoveItemsToEmptySlot(pPC1, iNumOfContainerSlot1, pDBItem1, pPC2);
		MoveItemsToEmptySlot(pPC2, iNumOfContainerSlot2, pDBItem2, pPC1);

		return true;

	}

	return false;
}

// ∆˜¡ˆº« ∫Ø∞Ê¿Ã≥™ ƒ´øÓ∆Æ ∫Ø∞Êø° ∞¸«— ∞ÕµÈø° ¥Î«ÿº≠∏∏ ªÁøÎ«“∂ß.
// IsCash¡§∫∏∞° ºº∆√¿Ã µ«¡ˆ æ ¿∏π«∑Œ ¡÷¿«.
void CPCMain::ConvertItemToItemData(const ITEM* pItem, ITEM_DATA *pItemData)
{
	pItemData->iItemID		= pItem->iItemID;			// æ∆¿Ã≈€ æ∆¿Ãµ
	pItemData->iStackCount	= pItem->iStackCount;		// æ∆¿Ã≈€ ∞πºˆ
	pItemData->iLifeTime	= pItem->iLifeTime;
	pItemData->iRare		= pItem->iRare;				// ∑πæÓµµ
	pItemData->iItemNo		= pItem->iItemNo;
	pItemData->iBackPrice	= pItem->iBackPrice;		
	pItemData->iOptPoint	= pItem->iOptPoint;
	pItemData->iItemExp		= pItem->iItemExp;
	pItemData->iItemSP		= pItem->iItemSP;
	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		pItemData->Opt[i] = pItem->Opt[i];	// ø…º«
	}
	pItemData->IsCash		= 0;
}

void CPCMain::ConvertItemDataToItem(const ITEM_DATA* pItemData, ITEM *pItem)
{
	pItem->iItemID		= pItemData->iItemID;			// æ∆¿Ã≈€ æ∆¿Ãµ
	pItem->iStackCount	= pItemData->iStackCount;		// æ∆¿Ã≈€ ∞πºˆ
	pItem->iLifeTime	= pItemData->iLifeTime;
	pItem->iRare		= pItemData->iRare;				// ∑πæÓµµ
	pItem->iItemNo		= pItemData->iItemNo;
	pItem->iBackPrice	= pItemData->iBackPrice;	
	pItem->iOptPoint	= pItemData->iOptPoint;
	pItem->iItemExp		= pItemData->iItemExp;
	pItem->iItemSP		= pItemData->iItemSP;

	for(int i=0; i< MAX_ITEM_OPT; ++i)
	{
		pItem->Opt[i] = pItemData->Opt[i];	// ø…º«
	}
}

// ¥Ÿ∏• ««Ω√ø°∞‘ ∞•∞ÊøÏø°¥¬ ∏”¡ˆ «œ¡ˆ æ ∞Ì 
// π´¡∂∞« ∫ÛΩΩ∑‘¿ª √£æ∆º≠ ∫∏≥ª¡ÿ¥Ÿ.
// pDBItem ¿∫ µ∫Ò ∞ªΩ≈øÎ.
void  CPCMain::MoveItemsToEmptySlot(CPC *pSrcPC,UINT8 iSrcNumOfContainerSlot, DBPCItem pDBItem[], CPC *pDestPC)
{

	CONTAINER_ITEM_LIST		ItemList;
	CONTAINER_ITEM			tContainerItem ;	
	UINT8					iNumOfTrashItem = 0;
	TRASH_ITEM				tTrashItem[MAX_TRASH];

	ItemList.clear();
	for(int i=0; i< iSrcNumOfContainerSlot; ++i)
	{
		CContainer *pDestContainer = pDestPC->GetContainer((CONTAINER_TYPE)pDBItem[i].ContainerInfo.ContainerType);
		UINT8 iDestSlotIndex = pDestContainer->GetEmptySlot();

		CItem *pItem = pSrcPC->GetItem((CONTAINER_TYPE)pDBItem[i].ContainerInfo.ContainerType, pDBItem[i].ContainerInfo.SlotIndex);

		if(pItem && pItem->IsValid())
		{
			CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
			//CItemInfo *pItemInfo = pItem->GetItemInfo();

			if(pItemInfo)
			{	


				// ∞°¡ˆ∞Ì ¿÷¥¯≥—ø°∞‘º≠ ª©∞Ì

				pSrcPC->UnSetItem((CONTAINER_TYPE)pDBItem[i].ContainerInfo.ContainerType, pDBItem[i].ContainerInfo.SlotIndex);
				tTrashItem[iNumOfTrashItem].iContainerSlot.ContainerType	= (CONTAINER_TYPE)pDBItem[i].ContainerInfo.ContainerType;
				tTrashItem[iNumOfTrashItem].iContainerSlot.SlotIndex		= (SLOT_INDEX)pDBItem[i].ContainerInfo.SlotIndex;
				tTrashItem[iNumOfTrashItem].iCount							= pItem->GetStackNow();
				++iNumOfTrashItem; 

				// ¡÷∑¡¥¬ ≥ø°∞‘ º¬«ÿ¡ÿ¥Ÿ.
				pDestPC->SetItem(pItemInfo->m_InventoryType,iDestSlotIndex, pItem);
				pDestPC->MakeContainerItem(pItemInfo->m_InventoryType,iDestSlotIndex,&tContainerItem);
				ItemList.push_back(tContainerItem);

				// DBøÎ µ•¿Ã≈∏∏¶ ºº∆√.
				pDBItem[i].ContainerInfo.ContainerType = pItemInfo->m_InventoryType;
				pDBItem[i].ContainerInfo.SlotIndex = iDestSlotIndex;

			}
		}
	}

	SendPacket_TRASH(pSrcPC, iNumOfTrashItem, tTrashItem);
	SendPacket_CONTAINER_INFOS(pDestPC, &ItemList);

}



//void CPCMain::MakeFigureInfo(CPC *pPC, CONTAINER_ITEM_LIST &tFigureList )
//{
//	UINT8 iSlot ;
//	//CONTAINER_ITEM_LIST tFigureList ;
//	tFigureList.clear();
//
//	CONTAINER_ITEM tContainerItem ;
//	memset(&tContainerItem, 0, sizeof(CONTAINER_ITEM));
//
//	UINT8 tType;
//	for(UINT8 i = 0; MAX_BROADCAST_CATEGORY > i; ++i)
//	{
//		tType = FIGURE_BROADCAST_CATEGORY[i];
//		for(iSlot = SLOT_START_INDEX; pPC->GetMaxSlot((CONTAINER_TYPE)tType) >= iSlot ; ++iSlot)
//		{
//			if(pPC->MakeContainerItem((CONTAINER_TYPE)tType,iSlot,&tContainerItem))
//			{
//				tFigureList.insert(tFigureList.end(), tContainerItem);
//			}
//		}
//	}
//}

void CPCMain::MakeFigurePacket( CPC *pPC, CPacketComposer &packet)
{
	FIGURE_ITEM tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_PET_SIZE + MAX_EFFECT_SIZE] ;
	UINT8 iSlot, tType ;
	UINT16 iTotalSize = 0;

	CONTAINER_ITEM tContainerItem ;
	memset(&tContainerItem, 0, sizeof(CONTAINER_ITEM));

	for(UINT8 i = 0; MAX_BROADCAST_CATEGORY > i; ++i)
	{
		tType = FIGURE_BROADCAST_CATEGORY[i];
		for(iSlot = SLOT_START_INDEX; pPC->GetMaxSlot((CONTAINER_TYPE)tType) >= iSlot ; ++iSlot)
		{
			if(pPC->MakeContainerItem((CONTAINER_TYPE)tType,iSlot,&tContainerItem))
			{
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(tContainerItem.Item.iItemID);
				if(!pItemInfo) continue;
				if(0 < pItemInfo->m_iTimeType && 0 >= tContainerItem.Item.iLifeTime) continue;
				tFigureItemList[iTotalSize].iItemID					= tContainerItem.Item.iItemID;
				tFigureItemList[iTotalSize].SlotInfo.ContainerType	= tContainerItem.SlotInfo.ContainerType;
				tFigureItemList[iTotalSize].SlotInfo.SlotIndex		= tContainerItem.SlotInfo.SlotIndex;
				++iTotalSize;
			}
		}
	}

	packet.PushBack(iTotalSize);
	packet.PushBack((LPVOID)tFigureItemList,sizeof(FIGURE_ITEM)*iTotalSize);
}

bool CPCMain::DivideItem(CPC *pc,CHANGE_SLOT *tChangeSlot)
{
	TRASH_ITEM TrashItem;
	DBPCItem SrcDBItem = {0,};
	DBPCItem NewDBItem = {0,};
	
	ITEM tItem = {0,};
	if(!pc->MakeItem(tChangeSlot->SrcSlotInfo.ContainerType,tChangeSlot->SrcSlotInfo.SlotIndex, tItem)) return false;
	tItem.iItemNo = 0;
	tItem.iStackCount = tChangeSlot->iCount;

	if(pc->ReserveItemToDest(tItem, NewDBItem, tChangeSlot->DestSlotInfo.ContainerType, tChangeSlot->DestSlotInfo.SlotIndex) <= 0) return false;

	// ±‰¡∏¿« ºˆ¡§µ» æ∆¿Ã≈€ø°º≠ µ•¿Ã≈∏∏¶ ∏∏µÁ¥Ÿ.
	TrashItem.iContainerSlot.ContainerType = tChangeSlot->SrcSlotInfo.ContainerType;
	TrashItem.iContainerSlot.SlotIndex = tChangeSlot->SrcSlotInfo.SlotIndex;
	TrashItem.iCount = tChangeSlot->iCount;
	if(pc->MakeContainerSlotItemForTrash(1,&TrashItem, &SrcDBItem) <= 0) return false;

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return false;

	pMsg->Init(ITEM_SD_DIVIDE);
	*pMsg << pc->GetCharID();
	*pMsg << pc->GetUserID();
	pMsg->PushBack(&NewDBItem, sizeof(DBPCItem));
	pMsg->PushBack(&SrcDBItem, sizeof(DBPCItem));	
	pMsg->PushBack(&TrashItem, sizeof(TRASH_ITEM));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return false;
	}

	// ∫Ì∑œªÛ≈¬∏¶ º≥¡§«’¥œ¥Ÿ.
	pc->SetBlock();

	return true;
}

bool CPCMain::Logging_Storage(CPC *pPC, CContainer *pSrcContainer, CContainer *pDestContainer, CItem *pItem, CItemInfo *pItemInfo, int iCount)
{
	if(pItem && pItemInfo)
	{
		if(!pItemInfo->m_bCash)	
		{
			// √¢∞Ì
			if(pSrcContainer->m_ContainerType == STORAGE && pDestContainer->m_ContainerType != STORAGE )
				Logging_Item2(pPC, pItem,COSPPacket4Log::LOGTYPE_ITEM::GET_STORAGE ,iCount, NULL);

			if(pSrcContainer->m_ContainerType != STORAGE && pDestContainer->m_ContainerType == STORAGE )
				Logging_Item2(pPC, pItem,COSPPacket4Log::LOGTYPE_ITEM::PUT_STORAGE ,iCount, NULL);

		}
		else
		{
			ITEM tItem ={0,	};
			pItem->MakeITEM(&tItem);

			if(pSrcContainer->m_ContainerType == STORAGE && pDestContainer->m_ContainerType != STORAGE )
				Logging_CashItem(pPC, &tItem,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GET_STORAGE ,iCount, 0, 0, NULL);

			if(pSrcContainer->m_ContainerType != STORAGE && pDestContainer->m_ContainerType == STORAGE )
				Logging_CashItem(pPC, &tItem,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_PUT_STORAGE ,iCount, 0, 0, NULL);

			// ƒ≥Ω¨¿Œ∫•
			if(pSrcContainer->m_ContainerType == INVENTORY_CASH && pDestContainer->m_ContainerType != INVENTORY_CASH )
				Logging_CashItem(pPC, &tItem,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GET_CASHINVEN ,iCount, 0, 0, NULL);

			if(pSrcContainer->m_ContainerType != INVENTORY_CASH && pDestContainer->m_ContainerType == INVENTORY_CASH )
				Logging_CashItem(pPC, &tItem,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_PUT_CASHINVEN ,iCount, 0, 0, NULL);

		}
	}
	return true;
}

// ¿Ãµø∏∏ «œ¥¬ ∞ÊøÏ
bool CPCMain::ChangeSlot(CPC *pc,CHANGE_SLOT *tChangeSlot)
{
	UINT8 iResultCount = tChangeSlot->iCount;
	if(!pc) return false;
	if(!tChangeSlot) return false;

	CONTAINER_TYPE SrcContainerType = tChangeSlot->SrcSlotInfo.ContainerType;
	UINT8	iSrcSlot = tChangeSlot->SrcSlotInfo.SlotIndex;

	CONTAINER_TYPE DestContainerType = tChangeSlot->DestSlotInfo.ContainerType;
	UINT8	iDestSlot = tChangeSlot->DestSlotInfo.SlotIndex;

	CContainer *pDestContainer = pc->GetContainer(DestContainerType);
	CContainer *pSrcContainer = pc->GetContainer(SrcContainerType);
	if(!pDestContainer || !pSrcContainer ) 
	{
		assert(false && "Critical Error!!!");
		return false;
	}

	if(!pSrcContainer->IsValidSlot(iSrcSlot) ||!pDestContainer->IsValidSlot(iDestSlot) ) return false;


	CItem *pSrcItem = pSrcContainer->GetSlotItem(iSrcSlot);
	CItem *pDestItem = pDestContainer->GetSlotItem(iDestSlot);

	if(!pSrcItem) return false;								

	CItemInfo *pSrcItemInfo = GetItemInfoManager()->GetInfo(pSrcItem->GetItemID());

	if(!pSrcItemInfo) return false;


	//«ÿ¥Á ƒ¡≈◊¿Ã≥ ∑Œ ¿Ãµø ∞°¥… «—∞°
	if( pSrcContainer->AvailableSlotChange(pDestContainer,iSrcSlot,iDestSlot)
		&& pDestContainer->AvailableSlotChange(pSrcContainer, iDestSlot,  iSrcSlot) )
	{
		iResultCount = pSrcItem->GetStackNow();
		

		// ¿ßƒ°∫Ø∞Ê¿Œ∞ÊøÏ øÕ ºˆ∑Æ∫Ø∞Ê(
		if( pDestItem &&
			pDestItem->GetItemID() == pSrcItem->GetItemID() &&
			(pSrcItemInfo->GetStackMax() - pDestItem->GetStackNow()  > 0) )
		{

			// ¿œ∫Œ∏∏ ∂ºæÓº≠ ø≈±‚∞≈≥™ Dest∑Œ ∫¥«’ µ«¥¬ ∞ÊøÏ
			ITEM tItem = {0,};
			
			pSrcItem->MakeITEM(&tItem);
			DBPCItem DestDBItem ={0,};
			DBPCItem SrcDBItem ={0,};
			TRASH_ITEM TrashItem ;

			iResultCount = pc->ReserveItemToDest(tItem, DestDBItem,DestContainerType,iDestSlot);
			if( iResultCount > 0)
			{
				// ±‰¡∏¿« ºˆ¡§µ» æ∆¿Ã≈€ø°º≠ µ•¿Ã≈∏∏¶ ∏∏µÁ¥Ÿ.
				TrashItem.iContainerSlot.ContainerType = tChangeSlot->SrcSlotInfo.ContainerType;
				TrashItem.iContainerSlot.SlotIndex = tChangeSlot->SrcSlotInfo.SlotIndex;
				TrashItem.iCount = DestDBItem.ItemData.iStackCount - pDestItem->GetStackNow();

				tChangeSlot->iCount = TrashItem.iCount;
				if(pc->MakeContainerSlotItemForTrash(1,&TrashItem, &SrcDBItem) > 0)
				{
					// ∏ﬁ∏∏Æ ¡ÔΩ√ π›øµ
					DSChangeSlotCount(pc, &DestDBItem, &SrcDBItem, tChangeSlot);

					// pScrItem ∑Œ±◊
					Logging_Storage(pc, pSrcContainer, pDestContainer,pSrcItem,pSrcItemInfo,TrashItem.iCount);

					//// DB Sending
					CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
					if(!pMsg) return false;
					pMsg->Init(ITEM_SD_CHANGE_SLOT_COUNT);
					*pMsg << pc->GetCharID();
					*pMsg << pc->GetUserID();
					pMsg->PushBack(&DestDBItem, sizeof(DBPCItem));
					pMsg->PushBack(&SrcDBItem, sizeof(DBPCItem));	
					pMsg->PushBack(tChangeSlot, sizeof(CHANGE_SLOT));

					if(!GetDBJobQueueEx()->AddDBJob(pMsg))
					{
						GetDBJobQueueEx()->Free(pMsg);
					}
					return true;
				}
			}
		}
		else
		{
			return ChangeItemPosition(pc, SrcContainerType, iSrcSlot, pSrcItem, DestContainerType, iDestSlot, pDestItem);
		}
	}

	return false;
}

bool CPCMain::ChangeItemPosition(CPC *pc, 
								 const CONTAINER_TYPE SrcContainerType, const UINT8 iSrcSlot, CItem *pSrcItem,
								 const CONTAINER_TYPE DestContainerType, const UINT8 iDestSlot, CItem *pDestItem)
{
	// ¿⁄∏Æ∞° ¿Ãµøµ«¥¬ ∞ÊøÏ ¡∂∞«
	//	 : Src/Dest µŒ∞≥¿« æ∆¿Ã≈€ ≈∏¿‘¿Ã ∞∞¡ˆ æ ¿∫ ∞ÊøÏ
	//	 : Src/Dest µŒ∞≥¿« æ∆¿Ã≈€ ≈∏¿‘¿Ã ∞∞¡ˆ∏∏ Src≥™Dest∞° √÷¥ÎΩ∫≈√ ºˆ¿Œ∞ÊøÏ.
	CHANGE_SLOT tChangeSlot = {(CONTAINER_TYPE)SrcContainerType, iSrcSlot, pSrcItem->GetStackNow(),(CONTAINER_TYPE)DestContainerType, iDestSlot};

	if(pc->ChangeItemPosition(SrcContainerType, iSrcSlot, pSrcItem, DestContainerType, iDestSlot, pDestItem))
	{


		// DB Data Making
		int iExist1 = 0; // º“Ω∫ ¿ßƒ°∑Œ ∫Ø∞Êµ» æ∆¿Ã≈€ø° ¥Î«— ∞™ √º≈©
		int iExist2 = 0;
		DBPCItem pcDBItem1 = {0,};
		DBPCItem pcDBItem2 = {0,};

		if( pc->MakeContainerDBItem(SrcContainerType, iSrcSlot, &pcDBItem1))
			iExist1 = 1;

		if(	pc->MakeContainerDBItem(DestContainerType, iDestSlot, &pcDBItem2))	
			iExist2 = 1;

		//// DB Sending
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return false;

		pMsg->Init(ITEM_SD_POSITION_CHANGE);
		*pMsg << pc->GetCharID();
		*pMsg << pc->GetUserID();
		*pMsg << iExist1;
		pMsg->PushBack(&pcDBItem1, sizeof(DBPCItem));	
		*pMsg << iExist2;
		pMsg->PushBack(&pcDBItem2, sizeof(DBPCItem));	
		pMsg->PushBack(&tChangeSlot, sizeof(CHANGE_SLOT)); // Change Slot

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			/** Logging */
			return false;

		}
		else
		{
			//tChangeSlot.iCount = iResultCount;
			SendPacket_CHANGE_SLOT(pc,&tChangeSlot);	
			if( IsEquipProc(tChangeSlot.DestSlotInfo.ContainerType) ||
				IsEquipProc(tChangeSlot.SrcSlotInfo.ContainerType))
			{
				// ¿Ø»ø±‚∞£∏∏∑· ∞ÀªÁ
				bool bExpire = false;
				CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pSrcItem->GetItemID());
				if(pItemInfo)
				{
					if(0 < pItemInfo->m_iTimeType && 0 >= pSrcItem->GetLifeTime()) bExpire = true;
				}

				SendEquip(pc, &tChangeSlot,pSrcItem->GetItemID(), bExpire);
			}
			return true;
		}
	}

	return false;
}

void CPCMain::ToggleWeaponSet(CPC *pc )
{
	CEquipContainer *pContainer = (CEquipContainer *)pc->GetContainer(FIGURE_EQUIP);

	if(pContainer)
	{

		UINT8 iOldEnableBucklerSlot = pContainer->GetEnableBucklerSlot();
		UINT8 iOldEnableWeaponSlot = pContainer->GetEnableWeaponSlot();

		UINT8 iNewEnableBucklerSlot = 0;
		UINT8 iNewEnableWeaponSlot = 0;

		// ∆–≈∂ ∫∏≥ª±‚.
		pc->OffItemEquipStatus(FIGURE_EQUIP, iOldEnableBucklerSlot);
		pc->OffItemEquipStatus(FIGURE_EQUIP, iOldEnableWeaponSlot);

		pContainer->ToggleWeaponSet(iNewEnableWeaponSlot, iNewEnableBucklerSlot);

		CItem *pNewBucklerItem = pc->GetItem(FIGURE_EQUIP, iNewEnableBucklerSlot);
		CItem *pNewWeaponItem = pc->GetItem(FIGURE_EQUIP, iNewEnableWeaponSlot);

		if(pNewBucklerItem)	pc->OnItemEquipStatus(FIGURE_EQUIP, iNewEnableBucklerSlot,  pNewBucklerItem);
		if(pNewWeaponItem)	pc->OnItemEquipStatus(FIGURE_EQUIP, iNewEnableWeaponSlot,  pNewWeaponItem);

		SendToggleWeaponSet(pc, LT_NO_ERROR, pContainer->GetEnableSet());

		//CPCMain PCMain;
		SendPacketForEffect(pc);
	}
	else
	{
		SendToggleWeaponSet(pc, LT_ERROR_FAILED, pContainer->GetEnableSet());
	}
}

void CPCMain::SendToggleWeaponSet(CPC *pc, RESULTCODE iError ,UINT8 uiActiveSet)
{
	CPacketComposer packet(ITEM_SC_TOGGLE_USE_WEAPON_SET);
	packet.PushBack(pc->GetGUID());
	packet.PushBack(iError);
	if(iError == LT_NO_ERROR)
	{
		packet.PushBack(uiActiveSet);
		BroadCastPacket(pc,packet);
	}
	else
	{
		SENDPACKET2(pc, packet);
	}
}


void CPCMain::EquipProc(CPC *pPC,CHANGE_SLOT *tChangeInfo)
{

	CHANGE_SLOT tOffSlot;

	CContainer *tSrcContainer	= pPC->GetContainer(tChangeInfo->SrcSlotInfo.ContainerType);   
	CContainer *tDestContainer	= pPC->GetContainer(tChangeInfo->DestSlotInfo.ContainerType);

	CItem *pSrcItem				= NULL;		// ¿Â¬¯/≈ª¬¯«œ∑¡¥¬ æ∆¿Ã≈€
	CItem *pDestItem			= NULL;		// ¿Â¬¯/≈ª¬¯«œ∑¡¥¬ ¿ßƒ°ø° ¿÷¥¬ æ∆¿Ã≈€.

	UINT8 iTakeOffSlot = 0;

	pSrcItem = pPC->GetItem(tChangeInfo->SrcSlotInfo.ContainerType, tChangeInfo->SrcSlotInfo.SlotIndex);
	if(!pSrcItem) return ;

	pDestItem = pPC->GetItem(tChangeInfo->DestSlotInfo.ContainerType, tChangeInfo->DestSlotInfo.SlotIndex);
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pSrcItem->GetItemID());

	// ¿Â¬¯«“ æ∆¿Ã≈€ø° ¥Î«— ¿Ø»øº∫ ∞ÀªÁ.

	if(!pInfo || !pSrcItem->IsValid()) return ;

	if( pDestItem && !tSrcContainer->AvailableItemIn(pDestItem,tChangeInfo->SrcSlotInfo.SlotIndex) ) return ;
	if( pSrcItem  && !tDestContainer->AvailableItemIn(pSrcItem,tChangeInfo->DestSlotInfo.SlotIndex) ) return ; 
	if( IsEquipProc(tChangeInfo->DestSlotInfo.ContainerType) && pPC->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR ) return;

	UINT8 iDownCount = 0;

	// ≥ª∑¡æﬂ«“ ΩΩ∑‘ ¡§∫∏∏¶ ±∏º∫«—¥Ÿ.
	UINT8 iRealMaxPart = 4;
	UINT tDownSlot[4]={0,0,0,0};

	for(UINT8 i = 0; MAX_USE_POS>i;++i)
	{
		if(pInfo->GetPosID(i,MAIN_PART) == tChangeInfo->DestSlotInfo.SlotIndex && tChangeInfo->DestSlotInfo.ContainerType == pInfo->m_EffectContainer )
		{
			for(UINT8 j = 0 ; MAX_PART >j; ++j)
			{
				tDownSlot[j] = pInfo->GetPosID(i,j);

			}
			break;
		}
	}

	// slot øÏº± º¯¿ßø° ¿««— ≥— √£±‚
	if(tDownSlot[MAIN_PART] > 0)
		iTakeOffSlot = tDestContainer->GetTakeOffSlot(tDownSlot[MAIN_PART]);

	if(iTakeOffSlot> 0)
	{
		bool bAddSlot = true;
		for(UINT8 i = 0; MAX_PART>i;++i)
		{
			if(tDownSlot[i]==iTakeOffSlot)
			{
				bAddSlot = false;
				break;
			}
		}

		if(bAddSlot)
			tDownSlot[MAX_PART] = iTakeOffSlot;
	}


	// ≥ª∑¡æﬂ«“ Ω«¡¶ ∞πºˆ∏¶ √£¥¬¥Ÿ.
	for(UINT8 j = 0 ; iRealMaxPart>j; ++j)
	{
		pDestItem = pPC->GetItem(tDestContainer->m_ContainerType,tDownSlot[j]);
		if(pDestItem)
		{
			if(pDestItem->IsValid())
			{
				iDownCount ++;
			}
		}
	}


	// ≥ª∏± ƒ¡≈◊¿Ã≥ ø° ø©¿Ø∞¯∞£¿Ã ¿÷¥¬¡ˆ »Æ¿Œ
	if(iDownCount <= tSrcContainer->GetEmptySlotCount()+1)
	{
		for(UINT8 i=1; iRealMaxPart > i ; ++i)
		{
			pDestItem = pPC->GetItem(tDestContainer->m_ContainerType, tDownSlot[i]);
			if(pDestItem)
			{
				tOffSlot.DestSlotInfo.ContainerType = tSrcContainer->m_ContainerType;
				tOffSlot.DestSlotInfo.SlotIndex = tSrcContainer->GetValidSlot(pDestItem->GetItemID(),pDestItem->GetStackNow());

				if(tOffSlot.DestSlotInfo.SlotIndex != 0)
				{
					tOffSlot.SrcSlotInfo.ContainerType = tDestContainer->m_ContainerType;
					tOffSlot.SrcSlotInfo.SlotIndex = tDownSlot[i];
					tOffSlot.iCount = pDestItem->GetStackNow();

					ChangeSlot(pPC, &tOffSlot);
				}
				else
				{
					return;
					// error

				}
			}
		}

		ChangeSlot(pPC, tChangeInfo);

	}

}


void CPCMain::BroadCastPacket(CPC *pc, CPacketComposer &rPacket, CHARID uiExceptedObject /*= 0 */)
{
	//CPCMain pcMain;
	SendPacketToAroundRegions(pc,rPacket, uiExceptedObject);

	return ;
}

bool CPCMain::IsEquipProc(CONTAINER_TYPE DestContainer)
{
	if(DestContainer == FIGURE_EQUIP || DestContainer == FIGURE_FASHION || DestContainer == FIGURE_PET || DestContainer == FIGURE_EFFECT)
	{
		return true;		
	}
	return false;
}


void CPCMain::SendEquip(CPC *pPC, CHANGE_SLOT *tChangeInfo, ITEMID tItemID, bool bExpire)
{
	if(bExpire) return;

	FIGURE_ITEM tFigureItem;

	tFigureItem.iItemID = tItemID;
	tFigureItem.SlotInfo = tChangeInfo->DestSlotInfo;

	if(IsEquipProc(tChangeInfo->DestSlotInfo.ContainerType ))
	{
		CPacketComposer packet(ITEM_SC_FIGURE_ON);
		packet.PushBack(pPC->GetGUID());
		packet.PushBack((LPVOID)&tFigureItem,sizeof(FIGURE_ITEM));

		BroadCastPacket(pPC,packet);
	}
	else if(IsEquipProc(tChangeInfo->SrcSlotInfo.ContainerType ) && (tChangeInfo->DestSlotInfo.ContainerType == INVENTORY_EQUIP || tChangeInfo->DestSlotInfo.ContainerType == INVENTORY_PET))
	{
		tFigureItem.SlotInfo = tChangeInfo->SrcSlotInfo;

		CPacketComposer packet(ITEM_SC_FIGURE_OFF);
		packet.PushBack(pPC->GetGUID());
		packet.PushBack((LPVOID)&tFigureItem,sizeof(FIGURE_ITEM));

		BroadCastPacket(pPC,packet);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Desc : æ∆¿Ã≈€ º“∏
// Return : 0∫∏¥Ÿ ≈´∞ÊøÏ º∫∞¯. 0∫∏¥Ÿ ¿€¿∫∞ÊøÏ Error  
//
//
//////////////////////////////////////////////////////////////////////////

int  CPCMain::UseItem( CPC *pc, CCharacter *pTargetChar,CONTAINER_SLOT &ContainerSlot)		 // º“∫Ò æ∆¿Ã≈€
{
	if(!pc || !pTargetChar) return ErrFatalError;

	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // ∑Œ±◊∏¶ ¿ß«œø© ªË¡¶µ«±‚¿¸¿«æ∆¿Ã≈€ ¡§∫∏∏¶ æÚæÓµ“
	TRASH_ITEM tTrashItem = { ContainerSlot, 1};
	
	// Item ∞À¡ı
	if(!pc->MakeContainerItem(ContainerSlot.ContainerType, ContainerSlot.SlotIndex,&tSrcItem)) ErrNotExistItem;
	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0) return ErrInvalidItem;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo ) return ErrInvalidItemInfo; // error
	if(!pInfo->m_iTotalEffect) return ErrNotExistEffect;

	// 2007.11.26 dhpark PVPº≠πˆ¿Œ∞ÊøÏ PVPªÁøÎ∞°¥…ø©∫Œ ∞ÀªÁ
	if(PEERTYPE_SERVER_PS == g_iServerType) // PVP¿Œ¥¯º≠πˆ¿Œ ∞ÊøÏ
	{
		if(!pInfo->CheckPVPUse()) return ErrNotPVPUseItem;
	}

	// 2006.10.26 dhpark ¿Ø»ø±‚∞£ ∏∏∑· æ∆¿Ã≈€ ªÁøÎ∫“∞°
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime) return ErrExpire;
	
	// ø‰±∏¡∂∞«
	if( pTargetChar->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
	{
		return ErrCheckRequire;
	}

	// Buff √º≈©
	if(!CheckBuff(pc, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList)) return ErrCheckBuff;
	
	// ƒ≈∏¿”
	if( !pc->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;

	if(	CPCMain::Effect(pc, pTargetChar, pInfo->m_iTotalEffect, pInfo->m_EffectList, pInfo->m_iLevel, 1))
	{

		// ªË¡¶¿€æ˜
		int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
		if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
		if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;

		pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

		// ªÁøÎ º∫∞¯. ≈¨∂Ûø¨∆Æø°º≠ «ÿ¥Á æ∆¿Ã≈€ ∞°∞®.
		CPacketComposer packet(ITEM_SC_USING);
		packet << pc->GetGUID();
		packet << (GLOBAL_STRING_ID) 0; // º∫∞¯
		packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pc, packet);
	}
	else
	{
		// ªÁøÎ º∫∞¯. ≈¨∂Ûø¨∆Æø°º≠ «ÿ¥Á æ∆¿Ã≈€ ∞°∞®.
		CPacketComposer packet(ITEM_SC_USING);
		packet << pc->GetGUID();
		packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID; // º∫∞¯
		//packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pc, packet);
	}
	return ErrNoError;
}

//////////////////////////////////////////////////////////////////////////
//
// Desc : æ∆¿Ã≈€ º“∏∑Œ ∞¯∞≥√§∆√
// Return : 0∫∏¥Ÿ ≈´∞ÊøÏ º∫∞¯. 0∫∏¥Ÿ ¿€¿∫∞ÊøÏ Error  
//
//
//////////////////////////////////////////////////////////////////////////

int  CPCMain::UseChatItem( CPC* pc,	CONTAINER_SLOT& UsingItemPos, ITEMNO iUsingItemNo, BROADCAST_SCOPE iScope, TCHAR* szMsg)		 
{
	if(!pc) return ErrFatalError;

	DBPCItem DBItem = {0,};
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // ∑Œ±◊∏¶ ¿ß«œø© ªË¡¶µ«±‚¿¸¿«æ∆¿Ã≈€ ¡§∫∏∏¶ æÚæÓµ“
	TRASH_ITEM tTrashItem = { UsingItemPos, 1};

	// µÈæÓø¬µ•¿Ã≈∏ ∞À¡ı
	if(!iUsingItemNo) return ErrInvalidItem;
//#ifndef __ADD_CHATROOM
	if( iScope != SCOPE_CHANNEL && iScope != SCOPE_WORLD) return ErrInvalidScope;
//#else
//	if( iScope != SCOPE_CHANNEL && iScope != SCOPE_WORLD && iScope != SCOPE_CHATROOM_ADVERT) return ErrInvalidScope;
//#endif

	// Item ∞À¡ı
	if(!pc->MakeContainerItem(UsingItemPos.ContainerType, UsingItemPos.SlotIndex,&tSrcItem)) ErrNotExistItem;
	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != iUsingItemNo) return ErrInvalidItem;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo ) return ErrInvalidItemInfo; // error
	if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 2) return ErrNotExistEffect;

	// 2006.10.26 dhpark ¿Ø»ø±‚∞£ ∏∏∑· æ∆¿Ã≈€ ªÁøÎ∫“∞°
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime) return ErrExpire;

	// ø‰±∏¡∂∞«
	if( pc->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
	{
		return ErrCheckRequire;
	}

	// Buff √º≈©
	if(!CheckBuff(pc, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList)) return ErrCheckBuff;

	// ƒ≈∏¿”
	if( !pc->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;

	if(iScope == SCOPE_CHANNEL && tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_CHAT_CHANNEL_ITEM)) return ErrInvalidScope;
	if(iScope == SCOPE_WORLD && tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_CHAT_WORLD_ITEM)) return ErrInvalidScope;
//#ifdef __ADD_CHATROOM
//	if(iScope == SCOPE_CHATROOM_ADVERT && tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_CHATROOM_ADVERT_ITEM)) return ErrInvalidScope;
//#endif
	// √§∆√
	if(SendMsg(pc, iScope, szMsg))
	{
		// ªË¡¶¿€æ˜
		int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
		if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
		if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;
		pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

		// ªÁøÎ º∫∞¯. ≈¨∂Ûø¨∆Æø°º≠ «ÿ¥Á æ∆¿Ã≈€ ∞°∞®.
		CPacketComposer packet(ITEM_SC_CHAT);
		packet << pc->GetGUID();
		packet << (GLOBAL_STRING_ID) 0; // º∫∞¯
		packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pc, packet);
	}
	else
	{
		// ªÁøÎ º∫∞¯. ≈¨∂Ûø¨∆Æø°º≠ «ÿ¥Á æ∆¿Ã≈€ ∞°∞®.
		CPacketComposer packet(ITEM_SC_CHAT);
		packet << pc->GetGUID();
		packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID; // º∫∞¯
		//packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pc, packet);
	}
	return ErrNoError;
}

///add by chenhao 08.8.29
int  CPCMain::UseCheatItem_Where( CPC *pc, char *pTargetChar,CONTAINER_SLOT &ContainerSlot,UINT32 uiSeq,int iWhereID)		 // º“∫Ò æ∆¿Ã≈€
{
	if(!pc || !pTargetChar) return ErrFatalError;
	
	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // ∑Œ±◊∏¶ ¿ß«œø© ªË¡¶µ«±‚¿¸¿«æ∆¿Ã≈€ ¡§∫∏∏¶ æÚæÓµ“
	TRASH_ITEM tTrashItem = { ContainerSlot, 1};

	CItemInfo *pInfo = NULL;
	int nID = 0;

	if (iWhereID == 0)
	{
		// Item ∞À¡ı
		if(!pc->MakeContainerItem(ContainerSlot.ContainerType, ContainerSlot.SlotIndex,&tSrcItem)) ErrNotExistItem;
		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0) return ErrInvalidItem;
		pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
		if(!pInfo ) return ErrInvalidItemInfo; // error

		if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 5) return ErrNotExistEffect;

		// 2006.10.26 dhpark ¿Ø»ø±‚∞£ ∏∏∑· æ∆¿Ã≈€ ªÁøÎ∫“∞°
		if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime) return ErrExpire;

		// ø‰±∏¡∂∞«
		if( pc->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
		{
			return ErrCheckRequire;
		}

		// Buff √º≈©
		if(!CheckBuff(pc, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList)) return ErrCheckBuff;

		// ƒ≈∏¿”
		if( !pc->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;

		nID = pc->SetNewWhereItem(pTargetChar, pInfo->m_iLevel, ContainerSlot);
		
		if (nID == -1)
		{
			return DEFAULT_ERROR_ID;
		}

	}
	else
	{
		if(!pc->CheckWhereItem(iWhereID, pTargetChar))
		{
			pc->CleanWhereItemInfo(iWhereID);
			return DEFAULT_ERROR_ID;
		}

		nID = iWhereID;
	}


	char szCheatCmd[512] = {0};
	sprintf(szCheatCmd, "where %s %d %d", pTargetChar,nID, uiSeq);

	if(!GetCheatCommandManager()->DispatchCommand(szCheatCmd,pc->GetID(),pc->GetPermission(), false))
	{
		pc->CleanWhereItemInfo(nID);
		return DEFAULT_ERROR_ID;
	}

	return ErrNoError;
}


int  CPCMain::UseCheatItem_Trace( CPC *pc, char *pTargetChar,CONTAINER_SLOT &ContainerSlot)
{
	if(!pc || !pTargetChar) return ErrFatalError;

	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // ∑Œ±◊∏¶ ¿ß«œø© ªË¡¶µ«±‚¿¸¿«æ∆¿Ã≈€ ¡§∫∏∏¶ æÚæÓµ“
	TRASH_ITEM tTrashItem = { ContainerSlot, 1};

	// Item ∞À¡ı
	if(!pc->MakeContainerItem(ContainerSlot.ContainerType, ContainerSlot.SlotIndex,&tSrcItem)) ErrNotExistItem;
	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0) return ErrInvalidItem;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo ) return ErrInvalidItemInfo; // error
	if(pInfo->m_Type != ITEM_TYPE_CONSUME) return ErrNotExistEffect;

	// 2007.11.26 dhpark PVPº≠πˆ¿Œ∞ÊøÏ PVPªÁøÎ∞°¥…ø©∫Œ ∞ÀªÁ
	if(PEERTYPE_SERVER_PS == g_iServerType) // PVP¿Œ¥¯º≠πˆ¿Œ ∞ÊøÏ
	{
		if(!pInfo->CheckPVPUse()) return ErrNotPVPUseItem;
	}

	// 2006.10.26 dhpark ¿Ø»ø±‚∞£ ∏∏∑· æ∆¿Ã≈€ ªÁøÎ∫“∞°
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime) return ErrExpire;

	char szCheatCmd[512] = {0};

	if (pInfo->m_iItemID == 170200602 && pInfo->m_SubType == 6)
	{
		sprintf(szCheatCmd, "goto %s", pTargetChar);
	}
	else if (pInfo->m_iItemID == 170200603 && pInfo->m_SubType == 7)
	{
		///ƒø±Í≤ª «GM’ ∫≈
		///»∑»œŒ™ƒø±ÍÕÊº“∫√”—
		if(!pc->CheckPermission(CHEAT_CS_COMMAND))
		{
			CPC* pTarget = GetPCMgr()->Find(pTargetChar);
			CLTAutoPtr<CPC> apTarget(pTarget);
			if(!pTarget) return false;
			//	Ω¯––∞Ÿ±¶œ‰ ±£¨ÕÊº“≤ªƒ‹±ª’ŸªΩ
			if (pTarget->CheckDoing(DOING_GAMBLE_CH | DOING_RCVTRADE | DOING_RCVINVITE_CHATROOM | DOING_CUTIN))
			{
				CPacketComposer packet(ITEM_SC_TRACK);
				packet << (ITEMID)pInfo->m_iItemID;
				packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID;
				SENDPACKET2(pc, packet);
				return LT_ERROR_FAILED;
			}
			if (NULL == pTarget->GetFriendList().GetFrindInfo(pc->GetName()))
			{
				CPacketComposer packet(ITEM_SC_TRACK);
				packet << (ITEMID)pInfo->m_iItemID;
				packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID;
				SENDPACKET2(pc, packet);

				return LT_ERROR_FAILED;
			}
		}
		sprintf(szCheatCmd, "Haul %s", pTargetChar);
	}
	else
	{
		return LT_ERROR_FAILED;
	}

	if(GetCheatCommandManager()->DispatchCommand(szCheatCmd,pc->GetID(),pc->GetPermission(), false))
	{
		// ªË¡¶¿€æ˜
		int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
		if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
		if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;

		pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

		CPacketComposer packet(ITEM_SC_TRACK);
		packet << (ITEMID)pInfo->m_iItemID;
		packet << (GLOBAL_STRING_ID)LT_NO_ERROR; // º∫∞¯
		SENDPACKET2(pc, packet);

		// ªÁøÎ º∫∞¯. ≈¨∂Ûø¨∆Æø°º≠ «ÿ¥Á æ∆¿Ã≈€ ∞°∞®.
		CPacketComposer packet1(ITEM_SC_USING);
		packet1 << pc->GetGUID();
		packet1 << (GLOBAL_STRING_ID) 0; // º∫∞¯
		packet1.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pc, packet1);
	}
	else
	{
		// ªÁøÎ º∫∞¯. ≈¨∂Ûø¨∆Æø°º≠ «ÿ¥Á æ∆¿Ã≈€ ∞°∞®.
		CPacketComposer packet(ITEM_SC_TRACK);
		packet << (ITEMID)pInfo->m_iItemID;
		packet << (GLOBAL_STRING_ID) DEFAULT_ERROR_ID; // º∫∞¯
		//packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
		SENDPACKET2(pc, packet);
	}
	return ErrNoError;
}

int  CPCMain::UseItem_MsgBoard( CPC *pc, CONTAINER_SLOT &ContainerSlot, INT iPosX, INT iPosY, UINT8 uiType, char * szMsg)
{
	if(!pc) return ErrFatalError;

	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // ∑Œ±◊∏¶ ¿ß«œø© ªË¡¶µ«±‚¿¸¿«æ∆¿Ã≈€ ¡§∫∏∏¶ æÚæÓµ“
	TRASH_ITEM tTrashItem = { ContainerSlot, 1};

	// Item ∞À¡ı
	if(!pc->MakeContainerItem(ContainerSlot.ContainerType, ContainerSlot.SlotIndex,&tSrcItem)) ErrNotExistItem;
	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0) return ErrInvalidItem;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo ) return ErrInvalidItemInfo; // error

	if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 4) return ErrNotExistEffect;

	// 2006.10.26 dhpark ¿Ø»ø±‚∞£ ∏∏∑· æ∆¿Ã≈€ ªÁøÎ∫“∞°
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime) return ErrExpire;

	// ø‰±∏¡∂∞«
	if( pc->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
	{
		return ErrCheckRequire;
	}

	// Buff √º≈©
	if(!CheckBuff(pc, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList)) return ErrCheckBuff;

	// ƒ≈∏¿”
	if( !pc->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;

	
	if (!GetMsgBoardManager()->AddMsgBoard(pc, pInfo->m_iItemID, uiType, iPosX, iPosY, szMsg))
	{
		return DEFAULT_ERROR_ID;
	}

	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
	if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
	if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;
	pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

	CPacketComposer packet(ITEM_SC_USING);
	packet << pc->GetGUID();
	packet << (GLOBAL_STRING_ID) 0; // º∫∞¯
	packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
	SENDPACKET2(pc, packet);

	return ErrNoError;
}


int  CPCMain::UseItem_DelMsgBoard( CPC *pc, CONTAINER_SLOT &ContainerSlot, GU_ID guid)
{
	if(!pc) return ErrFatalError;

	CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // ∑Œ±◊∏¶ ¿ß«œø© ªË¡¶µ«±‚¿¸¿«æ∆¿Ã≈€ ¡§∫∏∏¶ æÚæÓµ“
	TRASH_ITEM tTrashItem = { ContainerSlot, 1};

	// Item ∞À¡ı
	if(!pc->MakeContainerItem(ContainerSlot.ContainerType, ContainerSlot.SlotIndex,&tSrcItem)) ErrNotExistItem;
	if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0) return ErrInvalidItem;
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
	if(!pInfo ) return ErrInvalidItemInfo; // error

	if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 4) return ErrNotExistEffect;

	// 2006.10.26 dhpark ¿Ø»ø±‚∞£ ∏∏∑· æ∆¿Ã≈€ ªÁøÎ∫“∞°
	if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime) return ErrExpire;

	// ø‰±∏¡∂∞«
	if( pc->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )
	{
		return ErrCheckRequire;
	}

	// Buff √º≈©
	if(!CheckBuff(pc, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList)) return ErrCheckBuff;

	// ƒ≈∏¿”
	if( !pc->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;


	if (!GetMsgBoardManager()->DelMsgBoard(pc, pInfo->m_iItemID ,guid))
	{
		return DEFAULT_ERROR_ID;
	}

	int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
	if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
	if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;
	pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

	CPacketComposer packet(ITEM_SC_USING);
	packet << pc->GetGUID();
	packet << (GLOBAL_STRING_ID) 0; // º∫∞¯
	packet.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
	SENDPACKET2(pc, packet);

	return ErrNoError;
}

//	–¬‘ˆº”µƒ¡ƒÃÏ√¸¡Ó
int  CPCMain::ChatUseCash(CPC* pc, CSessionContext* pSessionContext, CONTAINER_SLOT& UsingItemPos, ITEMNO iUsingItemNo, BROADCAST_SCOPE iScope, TCHAR* szMsg, ITEMID itemID)
{
	if (!pc) return ErrFatalError;
	if (pSessionContext == NULL) return ErrFatalError;

	if (iScope != SCOPE_WORLD && iScope != SCOPE_CHANNEL)
	{
		return ErrInvalidScope;
	}
	if (UsingItemPos.ContainerType != CONTAINER_TYPE_INVALID)
	{
		DBPCItem DBItem = {0,};
		CONTAINER_ITEM tSrcItem = {CONTAINER_TYPE_INVALID,0,0,}; // ∑Œ±◊∏¶ ¿ß«œø© ªË¡¶µ«±‚¿¸¿«æ∆¿Ã≈€ ¡§∫∏∏¶ æÚæÓµ“
		TRASH_ITEM tTrashItem = { UsingItemPos, 1};
		// µÈæÓø¬µ•¿Ã≈∏ ∞À¡ı
		if(!iUsingItemNo) return ErrInvalidItem;
		// Item ∞À¡ı
		if(!pc->MakeContainerItem(UsingItemPos.ContainerType, UsingItemPos.SlotIndex,&tSrcItem)) return ErrNotExistItem;
	
		if(tSrcItem.Item.iStackCount<=0 || tSrcItem.Item.iItemNo == 0 || tSrcItem.Item.iItemNo != iUsingItemNo) return ErrInvalidItem;
		CItemInfo *pInfo = GetItemInfoManager()->GetInfo(tSrcItem.Item.iItemID);
		if(!pInfo ) return ErrInvalidItemInfo; // error
		if(pInfo->m_Type != ITEM_TYPE_CONSUME || pInfo->m_SubType != 2) return ErrNotExistEffect;

		// 2006.10.26 dhpark ¿Ø»ø±‚∞£ ∏∏∑· æ∆¿Ã≈€ ªÁøÎ∫“∞°
		if(0 < pInfo->m_iTimeType && 0 >= tSrcItem.Item.iLifeTime) return ErrExpire;

		// ø‰±∏¡∂∞«
		if( pc->CheckRequire(pInfo->m_RequireList, pInfo->m_iTotalRequireCnt) < LT_COMMAND_NO_ERR )	return ErrCheckRequire;

		// Buff √º≈©
		if(!CheckBuff(pc, pInfo->m_bBuffCheck, pInfo->m_iLevel, pInfo->m_iTotalEffect, pInfo->m_EffectList)) return ErrCheckBuff;

		// ƒ≈∏¿”
		if( !pc->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;

		//if(iScope == SCOPE_CHANNEL && tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_CHAT_CHANNEL_ITEM)) return ErrInvalidScope;
		//if(iScope == SCOPE_WORLD && tSrcItem.Item.iItemID != GET_GLOBAL_VALUE(LOGIC_VALUE_CHAT_WORLD_ITEM)) return ErrInvalidScope;

		//	…Ë÷√∫√itemID
		itemID = tSrcItem.Item.iItemID;
		
		UINT8 nBugleType = 0;

		BUGLEINFO *pBugleInfo = GetBugleInfoList()->Find(itemID);
		if (pBugleInfo == NULL)
		{
			char szError[512] = {0,};
			sprintf(szError, "Error Cannot GetBugleInfoList()->Find");
			SC_ERROR(szError);
			return ErrFatalError;
		}
		nBugleType = pBugleInfo->byType;

		if (iScope == SCOPE_CHANNEL)
		{
			if (nBugleType == 1)
			{
				//	∑¢ÀÕœ˚œ¢
				//	÷±Ω”œÚøÕªß∂À∑¢ÀÕπ„≤•œ˚œ¢

				GLOBAL_STRING_ID uiGlobalStringID = 0;			// for error or notice string

				UINT8 uiFontColor		= 0;		// ±‚∫ªº≥¡§  CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions			= 0;
				TCHAR* pszSenderName	= pc->GetName();
				UINT8 uiSender			= (UINT8)min(LEN_NAME,_tcslen(pszSenderName));
				UINT8 nMsg				= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));

				CPacketComposer packet(CHAT_SC_MSG_MONEY);
				packet << uiGlobalStringID;
				if(nMsg > 0)
				{
					if((pc)->GetPermission() >= CPermissionInfo::USER_GM_2)
					{
						uiFontColor = 6;		// ø°∏ﬁ∂ˆµÂªˆ  CHAT_COLOR.LDT::ItemID
					}

					packet << (BROADCAST_SCOPE) iScope;
					packet << uiFontColor << uiOptions;
					packet << itemID;
					packet << nMsg;										// ∏ﬁºº¡ˆ ¡§∫∏
					packet.PushBack(szMsg,(USHORT)nMsg);

					packet << pc->GetGUID();						// º€Ω≈¿⁄ ¡§∫∏
					packet << uiSender;
					packet.PushBack(pszSenderName,(USHORT)uiSender);
					packet << (UINT16)(g_ServerID % 100);
				}
				//  ∑¢ÀÕ ˝æ›
				GetPCMgr()->BroadcastPacket(packet);

				//	∑¢ÀÕ≥…π¶∫Û£¨œ˙ªŸŒÔ∆∑
				int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
				if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
				if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;
				pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

				//	»√øÕªß∂À÷™µ¿–Ë“™œ˙ªŸŒÔ∆∑
				CPacketComposer packets(MONEY_SC_CHAT);
				packets << pc->GetGUID();
				packets << (GLOBAL_STRING_ID) 0; // º∫∞¯
				packets.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
				SENDPACKET2(pc, packets);
			}
			else if (nBugleType == 2)
			{
				GLOBAL_STRING_ID uiGlobalStringID = 0;			// for error or notice string

				UINT8 uiFontColor		= 0;		// ±‚∫ªº≥¡§  CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions			= 0;
				//	÷±Ω”œÚ±æGS∑¢ÀÕ«Èæ∞¡ƒÃÏµƒ∞¸
				UINT8 nMsg				= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));

				CHARACTER_INFO2 pcinfo;
				memset(&pcinfo, 0, sizeof(pcinfo));
				if (!pc->GetCharInfo2(&pcinfo))
				{
					char szError[512] = {0,};
					sprintf(szError, "Error Cannot GetCharInfo2");
					SC_ERROR(szError);
					return ErrFatalError;
				}

				FIGURE_ITEM tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE] ;
				UINT8 iSlot, tType ;
				UINT16 iTotalSize = 0;

				CONTAINER_ITEM tContainerItem ;
				memset(&tContainerItem, 0, sizeof(CONTAINER_ITEM));

				for(UINT8 i = 0; MAX_BROADCAST_CATEGORY - 1 > i; ++i)
				{
					tType = FIGURE_BROADCAST_CATEGORY[i];
					for(iSlot = SLOT_START_INDEX; pc->GetMaxSlot((CONTAINER_TYPE)tType) >= iSlot ; ++iSlot)
					{
						if(pc->MakeContainerItem((CONTAINER_TYPE)tType,iSlot,&tContainerItem))
						{
							CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(tContainerItem.Item.iItemID);
							if(!pItemInfo) continue;
							if(0 < pItemInfo->m_iTimeType && 0 >= tContainerItem.Item.iLifeTime) continue;
							tFigureItemList[iTotalSize].iItemID					= tContainerItem.Item.iItemID;
							tFigureItemList[iTotalSize].SlotInfo.ContainerType	= tContainerItem.SlotInfo.ContainerType;
							tFigureItemList[iTotalSize].SlotInfo.SlotIndex		= tContainerItem.SlotInfo.SlotIndex;
							++iTotalSize;
						}
					}
				}

				CPacketComposer packetchatpcinfo(CHAT_SC_MSG_PCINFO);
				packetchatpcinfo << (GLOBAL_STRING_ID)uiGlobalStringID;
				if (nMsg > 0)
				{
					packetchatpcinfo << (BROADCAST_SCOPE) iScope;
					packetchatpcinfo << uiFontColor << uiOptions;
					packetchatpcinfo << itemID;
					packetchatpcinfo.PushBack(&pcinfo, sizeof(pcinfo));
					packetchatpcinfo << iTotalSize;
					packetchatpcinfo.PushBack(tFigureItemList, iTotalSize * sizeof(FIGURE_ITEM));
					packetchatpcinfo << nMsg;
					packetchatpcinfo.PushBack(szMsg,(USHORT)nMsg);
					packetchatpcinfo << (UINT16)(g_ServerID % 100);
				}
				GetPCMgr()->BroadcastPacket(packetchatpcinfo);

				//	∑¢ÀÕ≥…π¶∫Û£¨œ˙ªŸŒÔ∆∑
				int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
				if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
				if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;
				pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

				//	»√øÕªß∂À÷™µ¿–Ë“™œ˙ªŸŒÔ∆∑
				CPacketComposer packets(MONEY_SC_CHAT);
				packets << pc->GetGUID();
				packets << (GLOBAL_STRING_ID) 0; // º∫∞¯
				packets.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
				SENDPACKET2(pc, packets);
			}
		}
		else
		{
			if (nBugleType == 1)
			{
				//	œÚMGMT∑˛ŒÒ∆˜∑¢ÀÕ ˝æ›
				TCHAR* pszSenderName	= pc->GetName();
				UINT8 uiFontColor		= 0;		// ±‚∫ªº≥¡§  CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions			= 0;
				UINT8 nMsg				= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));
				UINT8 uiSender			= (UINT8)min(LEN_NAME,_tcslen(pszSenderName));

				//	œÚmgmt∑˛ŒÒ∆˜∑¢ÀÕœ˚œ¢
				if(g_Connector2MS.IsConnected())
				{
					// MS º≠πˆø° ∏ﬁºº¡ˆ ¡ﬂ∞Ë ø‰√ª
					CPacketComposer packet(GM_CHAT_MSG_ROUTE_MONEY);
					packet << (BROADCAST_SCOPE) iScope;
					packet << uiFontColor << uiOptions;
					packet << itemID;
					packet << nMsg;
					packet.PushBack(szMsg,nMsg);
					packet << uiSender;							// º€Ω≈¿⁄ ¡§∫∏
					packet.PushBack(pszSenderName,uiSender);
					packet << g_WorldID;
					packet << (UINT16)(g_ServerID % 100);

					g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());

					//	∑¢ÀÕ≥…π¶∫Û£¨œ˙ªŸŒÔ∆∑
					int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
					if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
					if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;
					pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);


					//	»√øÕªß∂À÷™µ¿–Ë“™œ˙ªŸŒÔ∆∑
					CPacketComposer packets(MONEY_SC_CHAT);
					packets << pc->GetGUID();
					packets << (GLOBAL_STRING_ID) 0; // º∫∞¯
					packets.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
					SENDPACKET2(pc, packets);
				}
			}
			else if (nBugleType == 2)
			{
				UINT8 uiFontColor		= 0;		// ±‚∫ªº≥¡§  CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions			= 0;
				//	÷±Ω”œÚ±æGS∑¢ÀÕ«Èæ∞¡ƒÃÏµƒ∞¸
				UINT8 nMsg				= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));

				CHARACTER_INFO2 pcinfo;
				memset(&pcinfo, 0, sizeof(pcinfo));
				if (!pc->GetCharInfo2(&pcinfo))
				{
					char szError[512] = {0,};
					sprintf(szError, "Error Cannot GetCharInfo2");
					SC_ERROR(szError);
					return ErrFatalError;
				}
				//	œÚmgmt∑˛ŒÒ∆˜∑¢ÀÕœ˚œ¢
				if(g_Connector2MS.IsConnected())
				{
					FIGURE_ITEM tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE] ;
					UINT8 iSlot, tType ;
					UINT16 iTotalSize = 0;

					CONTAINER_ITEM tContainerItem ;
					memset(&tContainerItem, 0, sizeof(CONTAINER_ITEM));

					for(UINT8 i = 0; MAX_BROADCAST_CATEGORY - 1 > i; ++i)
					{
						tType = FIGURE_BROADCAST_CATEGORY[i];
						for(iSlot = SLOT_START_INDEX; pc->GetMaxSlot((CONTAINER_TYPE)tType) >= iSlot ; ++iSlot)
						{
							if(pc->MakeContainerItem((CONTAINER_TYPE)tType,iSlot,&tContainerItem))
							{
								CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(tContainerItem.Item.iItemID);
								if(!pItemInfo) continue;
								if(0 < pItemInfo->m_iTimeType && 0 >= tContainerItem.Item.iLifeTime) continue;
								tFigureItemList[iTotalSize].iItemID					= tContainerItem.Item.iItemID;
								tFigureItemList[iTotalSize].SlotInfo.ContainerType	= tContainerItem.SlotInfo.ContainerType;
								tFigureItemList[iTotalSize].SlotInfo.SlotIndex		= tContainerItem.SlotInfo.SlotIndex;
								++iTotalSize;
							}
						}
					}
					CPacketComposer packetchatpcinfo(GM_CHAT_MSG_PCINFO);
					if (nMsg > 0)
					{
						packetchatpcinfo << (BROADCAST_SCOPE) iScope;
						packetchatpcinfo << uiFontColor << uiOptions;
						packetchatpcinfo << itemID;
						packetchatpcinfo.PushBack(&pcinfo, sizeof(pcinfo));
						packetchatpcinfo << iTotalSize;
						packetchatpcinfo.PushBack(tFigureItemList, iTotalSize * sizeof(FIGURE_ITEM));
						packetchatpcinfo << nMsg;
						packetchatpcinfo.PushBack(szMsg,(USHORT)nMsg);
						packetchatpcinfo << (UINT16)(g_ServerID % 100);
					}
					g_Connector2MS.SendBufferEx(packetchatpcinfo.GetBuffer(),packetchatpcinfo.GetLength());

					//	∑¢ÀÕ≥…π¶∫Û£¨œ˙ªŸŒÔ∆∑
					int iLogType = COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM;
					if(pInfo->m_bCash) iLogType = COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE;
					if(!TrashItem(pc, pInfo, &tTrashItem, iLogType, pInfo->m_bLog)) return ErrInvalidItem;
					pc->ApplyCoolTime(MAX_ITEM_COOLTIME_INFO, pInfo->m_CoolTimeInfo, pInfo->m_iLevel);

					//	»√øÕªß∂À÷™µ¿–Ë“™œ˙ªŸŒÔ∆∑
					CPacketComposer packets(MONEY_SC_CHAT);
					packets << pc->GetGUID();
					packets << (GLOBAL_STRING_ID) 0; // º∫∞¯
					packets.PushBack(&tTrashItem, sizeof(TRASH_ITEM));
					SENDPACKET2(pc, packets);
				}
			}
			else 
			{
				return ErrFatalError;
			}			
		}

		
	}
	else
	{
		if (iScope == SCOPE_WORLD)
		{
			//	mgmt√ª”–¡¨Ω”…œ£¨ƒ«√¥æÕ «¥ÌŒÛ
			if(!g_Connector2MS.IsConnected())
			{
				return ErrFatalError;
			}
		}
		//	ø€≥˝ÕÊº“µƒµ„æÌ
		UINT8 nBugleType = 0;
		BUGLEINFO *pBugleInfo = GetBugleInfoList()->Find(itemID);
		if (pBugleInfo == NULL)
		{
			char szError[512] = {0,};
			sprintf(szError, "Error Cannot GetBugleInfoList()->Find");
			SC_ERROR(szError);
			return ErrFatalError;
		}
		nBugleType = pBugleInfo->byType;

		//	GM¿Æ∞»£¨÷±Ω”∑¢ÀÕ
		if (nBugleType == 3)
		{
			if (iScope == SCOPE_WORLD)
			{
				if(!pSessionContext || !CheckIPAddressForCheatCommand(pc,pSessionContext))
				{
					return ErrFatalError; 
				}	
				if(!pc->CheckPermission(CHEAT_CS_COMMAND))
				{
					//TCHAR* pszMsg = "NO PERMISSION";
					//CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
					return ErrFatalError;
				}
				//	œÚMGMT∑˛ŒÒ∆˜∑¢ÀÕœ˚œ¢
				TCHAR* pszSenderName	= pc->GetName();
				UINT8 uiFontColor		= 0;		// ±‚∫ªº≥¡§  CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions			= 0;
				UINT8 nMsg				= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));
				UINT8 uiSender			= (UINT8)min(LEN_NAME,_tcslen(pszSenderName));

				//	œÚmgmt∑˛ŒÒ∆˜∑¢ÀÕœ˚œ¢
				if(g_Connector2MS.IsConnected())
				{
					// MS º≠πˆø° ∏ﬁºº¡ˆ ¡ﬂ∞Ë ø‰√ª
					CPacketComposer packet(GM_CHAT_MSG_ROUTE_MONEY);
					packet << (BROADCAST_SCOPE) iScope;
					packet << uiFontColor << uiOptions;
					packet << itemID;
					packet << nMsg;
					packet.PushBack(szMsg,nMsg);
					packet << uiSender;							// º€Ω≈¿⁄ ¡§∫∏
					packet.PushBack(pszSenderName,uiSender);
					packet << g_WorldID;
					packet << (UINT16)(g_ServerID % 100);

					g_Connector2MS.SendBufferEx(packet.GetBuffer(),packet.GetLength());
				}
			}
			else
			{
				if(!pSessionContext || !CheckIPAddressForCheatCommand(pc,pSessionContext))
				{
					return ErrFatalError; 
				}	
				if(!pc->CheckPermission(CHEAT_CS_COMMAND))
				{
					//TCHAR* pszMsg = "NO PERMISSION";
					//CPCMain::SendMsg(pPC,SCOPE_SYSTEMMSG,pszMsg);
					return ErrFatalError;
				}
				//	 œÚµ±«∞µƒ∑˛ŒÒ∆˜∑¢ÀÕ ˝æ›
				//	÷±Ω”œÚøÕªß∂À∑¢ÀÕπ„≤•œ˚œ¢
				GLOBAL_STRING_ID uiGlobalStringID = 0;			// for error or notice string

				UINT8 uiFontColor		= 0;		// ±‚∫ªº≥¡§  CHAT_COLOR.LDT::ItemID
				UINT8 uiOptions			= 0;
				TCHAR* pszSenderName	= pc->GetName();
				UINT8 uiSender			= (UINT8)min(LEN_NAME,_tcslen(pszSenderName));
				UINT8 nMsg				= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));

				CPacketComposer packet(CHAT_SC_MSG_MONEY);
				packet << uiGlobalStringID;
				if(nMsg > 0)
				{
					if((pc)->GetPermission() >= CPermissionInfo::USER_GM_2)
					{
						uiFontColor = 6;		// ø°∏ﬁ∂ˆµÂªˆ  CHAT_COLOR.LDT::ItemID
					}

					packet << (BROADCAST_SCOPE) iScope;
					packet << uiFontColor << uiOptions;
					packet << itemID;
					packet << nMsg;										// ∏ﬁºº¡ˆ ¡§∫∏
					packet.PushBack(szMsg,(USHORT)nMsg);

					packet << pc->GetGUID();						// º€Ω≈¿⁄ ¡§∫∏
					packet << uiSender;
					packet.PushBack(pszSenderName,(USHORT)uiSender);
					packet << (UINT16)(g_ServerID % 100);
				}
				//  ∑¢ÀÕ ˝æ›
				GetPCMgr()->BroadcastPacket(packet);
			}
			return ErrNoError;
		}




		//	”√ªß¿Æ∞»£¨œ»ø€∑—£¨»ª∫Û∑¢ÀÕ
		UINT32 uMoney	= pBugleInfo->uiPrice;
		//	œ»ºÏ≤ÈÕÊº“µƒµ„æÌ
		if (pc->GetCash() < uMoney)
		{
			//char szError[512] = {0,};
			//sprintf(szError, "pc->GetCash() < uMoney");
			//SC_ERROR(szError);
			return CASHSHOP_ERROR_FAIL;
		}	

		char  szData[1024];
		memset(szData, 0, sizeof(szData));
		char *pData		= szData;
		UINT uSize		= 0;

		t_Cash_Direct_Buy_Doing cdbd;
		memset(&cdbd, 0, sizeof(cdbd));
		cdbd.enumDoingType = DOING_BROADCAST_MSG;
		
		memcpy(pData, &cdbd, sizeof(cdbd));
		pData += sizeof(cdbd);
		uSize += sizeof(cdbd);

		//	itemID
		memcpy(pData, &itemID, sizeof(itemID));
		pData += sizeof(itemID);
		uSize += sizeof(itemID);
		//	∑¢ÀÕµƒ∑∂Œß
		memcpy(pData, &iScope, sizeof(iScope));
		pData += sizeof(iScope);
		uSize += sizeof(iScope);

		//	œ˚œ¢≥§∂»
		UINT8 nMsg	= (UINT8)min(MAX_CHATMSG_LEN,_tcslen(szMsg));
		memcpy(pData, &nMsg, sizeof(nMsg));
		pData += sizeof(nMsg);
		uSize += sizeof(nMsg);

		//	œ˚œ¢µƒƒ⁄»›
		memcpy(pData, szMsg, nMsg);
		pData += nMsg;
		uSize += nMsg;

		//	µ⁄“ª÷÷¿Æ∞»£¨ÃÌº”∑¢ÀÕ»Àµƒ–’√˚
		if (nBugleType == 1)
		{
			TCHAR* pszSenderName	= pc->GetName();
			UINT8 uiSender			= (UINT8)min(LEN_NAME, _tcslen(pszSenderName));
            //	ÃÌº”∑¢ÀÕ»Àµƒ√˚◊÷µƒ≥§∂»
			memcpy(pData, &uiSender, sizeof(uiSender));
			pData += sizeof(uiSender);
			uSize += sizeof(uiSender);
			//	ÃÌº”∑¢ÀÕ»Àµƒ√˚◊÷
			memcpy(pData, pszSenderName, uiSender);
			pData += uiSender;
			uSize += uiSender;
			
			GU_ID id = pc->GetGUID();
			memcpy(pData, &id, sizeof(id));
			pData += sizeof(id);
			uSize += sizeof(id);
		}
		//	µ⁄∂˛÷÷¿Æ∞»£¨ÃÌº”∑¢ÀÕ»ÀµƒÕ‚π€–≈œ¢
		if (nBugleType == 2)
		{
			// ÃÌº”ÕÊº“µƒª˘±æ–≈œ¢
			CHARACTER_INFO2 pcinfo;
			memset(&pcinfo, 0, sizeof(pcinfo));
			if (!pc->GetCharInfo2(&pcinfo))
			{
				char szError[512] = {0,};
				sprintf(szError, "Error Cannot GetCharInfo2");
				SC_ERROR(szError);
				return ErrFatalError;
			}
			if (uSize + sizeof(pcinfo) > sizeof(szData))
			{
				char szError[512] = {0,};
				sprintf(szError, "Error uSize + sizeof(pcinfo) > sizeof(szData), Name: %s", pc->GetName());
				SC_ERROR(szError);
				return ErrFatalError;
			}
			//	–¥»ÎÕÊº“ª˘±æ–≈œ¢
			memcpy(pData, &pcinfo, sizeof(pcinfo));
			pData += sizeof(pcinfo);
			uSize += sizeof(pcinfo);

			//	ªÒ»°ÕÊº“µƒ◊∞±∏–≈œ¢
			FIGURE_ITEM tFigureItemList[MAX_FIGURE_SIZE + MAX_EQUIP_SIZE + MAX_FASHION_SIZE + MAX_EFFECT_SIZE] ;
			UINT8 iSlot, tType ;
			UINT16 iTotalSize = 0;

			CONTAINER_ITEM tContainerItem ;
			memset(&tContainerItem, 0, sizeof(CONTAINER_ITEM));

			for(UINT8 i = 0; MAX_BROADCAST_CATEGORY - 1 > i; ++i)
			{
				tType = FIGURE_BROADCAST_CATEGORY[i];
				for(iSlot = SLOT_START_INDEX; pc->GetMaxSlot((CONTAINER_TYPE)tType) >= iSlot ; ++iSlot)
				{
					if(pc->MakeContainerItem((CONTAINER_TYPE)tType,iSlot,&tContainerItem))
					{
						CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(tContainerItem.Item.iItemID);
						if(!pItemInfo) continue;
						if(0 < pItemInfo->m_iTimeType && 0 >= tContainerItem.Item.iLifeTime) continue;
						tFigureItemList[iTotalSize].iItemID					= tContainerItem.Item.iItemID;
						tFigureItemList[iTotalSize].SlotInfo.ContainerType	= tContainerItem.SlotInfo.ContainerType;
						tFigureItemList[iTotalSize].SlotInfo.SlotIndex		= tContainerItem.SlotInfo.SlotIndex;
						++iTotalSize;
					}
				}
			}
			if (uSize + sizeof(FIGURE_ITEM) * iTotalSize + sizeof(iTotalSize) > sizeof(szData))
			{
				char szError[512] = {0,};
				sprintf(szError, "Error uSize + sizeof(FIGURE_ITEM) * iTotalSize > sizeof(szData), Name: %s", pc->GetName());
				SC_ERROR(szError);
				return ErrFatalError;
			}

			//	–¥»Î◊∞±∏–≈œ¢
			memcpy(pData, &iTotalSize, sizeof(iTotalSize));
			pData += sizeof(iTotalSize);
			uSize += sizeof(iTotalSize);
			memcpy(pData, tFigureItemList, sizeof(FIGURE_ITEM) * iTotalSize);
			pData += sizeof(FIGURE_ITEM) * iTotalSize;
			uSize += sizeof(FIGURE_ITEM) * iTotalSize;
		}
		cdbd.uFollowingDataLen = uSize - sizeof(cdbd);
		memcpy(szData, &cdbd, sizeof(cdbd));
		int nResult = CPCMain::PROC_CASHSHOP_CS_DIRECT_BUY(pc, uMoney, 0, szData, uSize, itemID, NULL);
		return nResult;
	}
	return ErrNoError;
}

void CPCMain::DSLooting(CPC *pc, GU_ID iBagID, 
						LOOTING_ITEM *pLootingItem, 
						DBPCItem * tContainerItem)
{ 
	// ¿œ¥‹ ºº∆√ «—¥Ÿ
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tContainerItem->ItemData.iItemID);
	if(pItemInfo)
	{
			int iCreateCount = tContainerItem->ItemData.iStackCount;
			CItem *pItem = pc->GetItem((CONTAINER_TYPE)tContainerItem->ContainerInfo.ContainerType, (UINT8)tContainerItem->ContainerInfo.SlotIndex);
			if(pItem)
			{
				// ∞ªΩ≈.
				if(pItem->GetItemNo() == tContainerItem->ItemData.iItemNo)
				{	
					iCreateCount = iCreateCount - pItem->GetStackNow();
				}
			}

		if(pItemInfo->m_bLog)
		{
			//LoggingCreateItem(pc, tContainerItem->ItemData, ITEM_CREATE_TYPE_LOOTING ,iCreateCount);
			Logging_Item(pc, &tContainerItem->ItemData, COSPPacket4Log::LOGTYPE_ITEM::LOOTING_PRIORITY ,iCreateCount);
		}

#ifdef __EVENT_LOG
		// EventLoging
		Logging_Event(pc, &pItemInfo->m_EventCheck, iCreateCount);
#endif

		if(pc->SetItemInfo(tContainerItem))
		{
			// æ∆¿Ã≈€ ∆–≈∂ ∫∏≥ª±‚
			SendContainerSlotItemInfo(pc,(CONTAINER_TYPE)tContainerItem->ContainerInfo.ContainerType, tContainerItem->ContainerInfo.SlotIndex);
		}
	}

	// º∫∞¯ ∆–≈∂ ∫∏≥ª±‚. ∆¿√ﬂ∞°ø° µ˚∂Û ∆¿ø¯ ∏µŒø°∞‘ ∆–≈∂¿ª ∫∏≥¿¥œ¥Ÿ.
	CTeam* pActTeam = GetTeamMgr()->Find(pc->GetTeamID());
	if(!pActTeam) // ∆¿ø¯¿Ã æ∆¥œ∏È
	{
		SendPacket_LOOTING(pc, iBagID, 0, pLootingItem, pc->GetGUID(), tContainerItem->ItemData.iRare);
	}
	else // ∆¿ø¯¿Ã∏È
	{
		// ∆¿ø¯µÈø°∞‘ º€Ω≈
		CPC* pSendPC = NULL;
		for(int i=0; i<pActTeam->GetMemberCnt(); i++)
		{
			// √§≥Œ¿Ã ¥Ÿ∏£∏È ∆–Ω∫(∆¿ø˘µÂ»≠)
			if(g_ServerID != pActTeam->GetMember(i)->wServerID) continue;
			pSendPC = GetPCMgr()->Find(pActTeam->GetMember(i)->uiInstanceID);
			CLTAutoPtr<CPC> apSendPC(pSendPC);
			if(pSendPC)
			{
				SendPacket_LOOTING(pSendPC, iBagID, 0, pLootingItem, pc->GetGUID(), tContainerItem->ItemData.iRare);
			}
		}
	}

	CLootingBag *pLootingBag = (CLootingBag*)GetDynamicObjectManager()->Find(GetGUID2InstanceID(iBagID));
	CLTAutoPtr<CLootingBag> apLootingBag(pLootingBag);
	if(pLootingBag)
	{
		// ∑Á∆√πÈø°º≠ æ∆¿Ã≈€ ∏ÆΩ∫∆Æø°º≠ ¡¶∞≈. *** ¡÷¿« : DB¿€æ˜¡ﬂ ªÛ≈¬µµ ø©±‚º≠ «ÿ¡¶µÀ¥œ¥Ÿ.
		pLootingBag->RemoveItem(pLootingItem->iSlotIndex);

		CMapSetting*	pMapSetting	= GetMapManager()->FindMapSetting(pLootingBag->GetStageID(), pLootingBag->GetMapGroupID());
		// π„≤•“ªœ¬œ˚œ¢
		if (pItemInfo != NULL
			&& pMapSetting != NULL
			&& pItemInfo->m_uiItemPublicFlag != 0 
			&& pMapSetting->m_uiNoticeItem != 0
			&& pMapSetting->m_uiNoticeItemSet != 0)
		{
			SERVERNOTICE*	pServerNotice	= GetServerNoticeList()->Find(pMapSetting->m_uiNoticeItemSet);

			if (pServerNotice != NULL)
			{
				RESULTCODE		resultCode = LT_NO_ERROR;
				CPacketComposer packet(MSG_SC_NOTICE);
				char	szMsg[256];

				
				_snprintf(szMsg, sizeof(szMsg), pServerNotice->szMessage, pc->GetName(), pItemInfo->m_strItemName);
				szMsg[sizeof(szMsg)-1]		= 0;

				UINT16 len = 0;
				len			= (UINT16)strlen(szMsg);

				if (pServerNotice->uiBroadcastType)
				{
					CPCMain::SendPacket_GM_Notice(0, 0, pServerNotice->uiDelayTime, pServerNotice->uiOptionFlags, len, szMsg);
				}
				else
				{
					packet << resultCode << pServerNotice->uiDelayTime << pServerNotice->uiOptionFlags << len;
					packet.PushBack(szMsg, len);
					GetPCMgr()->BroadcastPacket(packet);
				}
			}
		}

		// æ∆¿Ã≈€¿ª ∏µŒ ¡·¿∏∏È ¡¶∞≈
		if(pLootingBag->GetTotalItem() < 1)
		{
			pLootingBag->LeaveMap
				(pLootingBag->GetStageID(),
				pLootingBag->GetMapGroupID(),
				pLootingBag->GetPosX(),
				pLootingBag->GetPosY(),
				pLootingBag->GetIndunID()
				);

			GetDynamicObjectManager()->Release(pLootingBag);
		}
	}
}

void CPCMain::DSDivideItem(CPC *pc, DBPCItem *pcItem,DBPCItem *pcItem2 , TRASH_ITEM *tTrashItem)
{
	CItemInfo *pItemInfo1 = GetItemInfoManager()->GetInfo(pcItem->ItemData.iItemID);
	CItemInfo *pItemInfo2 = GetItemInfoManager()->GetInfo(pcItem2->ItemData.iItemID);
	if(pcItem && pcItem2 && pItemInfo1 && pItemInfo2)
	{
		if(pc->SetItemInfo(pcItem) )
		{
			if(pc->TrashItem(tTrashItem->iContainerSlot.ContainerType, tTrashItem->iContainerSlot.SlotIndex, tTrashItem->iCount))
			{
				// µ•¿Ã≈∏ ∏∏µÈ±‚
				CONTAINER_ITEM tContainerItem;
				pc->MakeContainerItem((CONTAINER_TYPE)pcItem->ContainerInfo.ContainerType, 
					pcItem->ContainerInfo.SlotIndex,&tContainerItem);

				SendPacket_ITEM_SC_DIVIDE(pc, 0, tTrashItem, &tContainerItem);
				return ;
			}
		}
	}

	/** Logging */
	SendPacket_ITEM_SC_DIVIDE(pc, DEFAULT_ERROR_ID, NULL, NULL);
}

void CPCMain::DSChangeSlotCount(CPC *pc, DBPCItem *pcItem,DBPCItem *pcItem2 , CHANGE_SLOT *pChangeSlot)
{

	CItemInfo *pItemInfo1 = GetItemInfoManager()->GetInfo(pcItem->ItemData.iItemID);
	CItemInfo *pItemInfo2 = GetItemInfoManager()->GetInfo(pcItem2->ItemData.iItemID);
	if(pcItem && pcItem2 && pItemInfo1 && pItemInfo2)
	{
		if(pc->SetItemInfo(pcItem) )
		{
			if(pc->TrashItem( pChangeSlot->SrcSlotInfo.ContainerType, 
							  pChangeSlot->SrcSlotInfo.SlotIndex, pChangeSlot->iCount))
			{

				SendPacket_CHANGE_SLOT(pc,pChangeSlot);	
				return ;
			}

		}
	}
	return;
}

// 
bool CPCMain::MakeItemOption(ITEMID iItemID, int iRare, ITEM *pItemData, CItemInfo* pItemInfo)
{

	if(!pItemInfo) return false;

	// ø…º«∏∏µÈ±‚
	OPT_GROUP_INFO	*pGroupInfo = NULL;

	int	iGroupInfoID = 0;
	int iOptCount = 0;

	if( iRare <= 1) return true;

	// 1. OptKindø° µ˚∏• Group ID	
	if(pItemInfo->m_iOptType && pItemInfo->m_iOptClass)
	{
		// 2. ø…º« ∞πºˆ ∞·¡§
		iOptCount = iRare - 1;

		// 3. ø…º«∞πºˆ∏∏≈≠ ø…º« ∞·¡§ 
		// 3.1. ø…º«±◊∑Ï∞·¡§
		// 3.2. ø…º«±◊∑Ï ¡ﬂ∫π πË¡¶ 
		// 3.3. ø…º«±◊∑Ï ¡§∫∏ø°º≠ ø…º« ∞·¡§

		int iResultGroupInfoID[MAX_OPT_GROUP_LIST] = {0,};
		int iResultCount = 0;

		iResultCount = GetItemInfoManager()->GetOptGroupID(pItemInfo->m_iOptType, iOptCount, iResultGroupInfoID);
		for( int j=0; j<iResultCount; ++j)
		{

			iGroupInfoID = iResultGroupInfoID[j];
			pGroupInfo = GetItemInfoManager()->GetOptGroupInfo(iGroupInfoID);

			if(pGroupInfo)
			{
				short iOptID = 0;
				int iLimitProb = pItemInfo->m_iOptClass;

				if(pGroupInfo->iTotalOptProb < iLimitProb) iLimitProb = pGroupInfo->iTotalOptProb;

				int iRandRes = GetRandom(pGroupInfo->OptProbList[iLimitProb-1].iAccProb);
				for(int k=0; k< iLimitProb; ++k )
				{
					if(iRandRes < pGroupInfo->OptProbList[k].iAccProb)
					{
						iOptID = pGroupInfo->OptProbList[k].iOptID;
						break;
					}
				}

				pItemData->Opt[j].iID = iOptID;
				pItemData->Opt[j].iValue = GetItemInfoManager()->GetOptValue(iOptID);

			}
		}

	}

	return true;
}

bool CPCMain::CheckHaveItemInInventory(CPC* pPC, ITEMID ItemID, UINT8 uiStackCount, UINT8 uiMaxDivideItem /* = 0*/)
{
	// ¿Œ∫•≈‰∏Æ ≈∏¿‘∏∏ ∞ÀªÁ«’¥œ¥Ÿ. ¿Â¬¯µ»∞Õ¿Ã≥™, ∆–º«, ∆÷¿∫ ∞Àªˆ«œ¡ˆ æ Ω¿¥œ¥Ÿ.
	CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(ItemID);
	if(!pItemInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "CheckHaveItemInInventory() -- if(!pItemInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d, uiStackCount = %d\n", pPC->GetName(), pPC->GetCharID(), ItemID, uiStackCount);
		SC_ERROR(szError);
		return false;
	}
	return pPC->CheckHaveItem((UINT8)pItemInfo->m_InventoryType, ItemID, uiStackCount, uiMaxDivideItem);
}

bool CPCMain::CheckHaveItemInEquip(CPC* pPC, CONTAINER_TYPE eContainerType, UINT8 iSlotIndex )
{
	// 	FIGURE_EQUIP, FIGURE_FASHION ∞° æ∆¥œ∏È ø°∑Ø
	//	FIGURE_PET,FIGURE_EFFECTÃÌº””⁄2009-01-07,by zjp
	if(eContainerType != FIGURE_EQUIP && eContainerType != FIGURE_FASHION
		&& eContainerType != FIGURE_PET && eContainerType != FIGURE_EFFECT)
		return false;
	
	CItem* pItem = pPC->GetItem(eContainerType, iSlotIndex);
	if(pItem && pItem->IsValid() )
	{
		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
		if(pItemInfo && pItemInfo->m_iTimeType <= 0 || 0 < pItem->GetLifeTime())
			return true;
	}

	char szError[512] = {0,};
	sprintf(szError, "CheckHaveItemInEquip() -- if(!pItem->IsValid())\n");
	SC_ERROR(szError);
	sprintf(szError, "    CharName = %s[%d], Container = %d, Slot = %d \n", pPC->GetName(), pPC->GetCharID(), eContainerType, iSlotIndex);
	SC_ERROR(szError);

	return false;
}

bool CPCMain::CheckHaveItemMotionInEquip(CPC* pPC, CONTAINER_TYPE eContainerType, UINT8 iSlotIndex, int iMotionTypeID )
{
	// 	FIGURE_EQUIP, FIGURE_FASHION ∞° æ∆¥œ∏È ø°∑Ø
	//	FIGURE_PET,FIGURE_EFFECTÃÌº””⁄2009-01-07,by zjp
	if(eContainerType != FIGURE_EQUIP && eContainerType != FIGURE_FASHION
		&& eContainerType != FIGURE_PET && eContainerType != FIGURE_EFFECT)
		return false;

	CItem* pItem = pPC->GetItem(eContainerType, iSlotIndex);
	if(pItem && pItem->IsValid() && (pItem->GetLifeTime()>0))
	{
	
		// ¿Œ∫•≈‰∏Æ ≈∏¿‘∏∏ ∞ÀªÁ«’¥œ¥Ÿ. ¿Â¬¯µ»∞Õ¿Ã≥™, ∆–º«, ∆÷¿∫ ∞Àªˆ«œ¡ˆ æ Ω¿¥œ¥Ÿ.
		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
		if(pItemInfo && 
			(pItemInfo->m_iTimeType <= 0 || 0 < pItem->GetLifeTime()) && 
			pItemInfo->m_WeaponMotionID[WEAPON_SET_WEAPON] == iMotionTypeID)
		{
			return true;
		}
	}

	char szError[512] = {0,};
	sprintf(szError, "CheckHaveItemIDInEquip()\n");
	SC_ERROR(szError);
	sprintf(szError, "    CharName = %s[%d], Container = %d, Slot = %d MotionID = %d\n", pPC->GetName(), pPC->GetCharID(), eContainerType, iSlotIndex, iMotionTypeID);
	SC_ERROR(szError);

	return false;
}


//// æ∆¿Ã≈€ ª˝º∫ ∑Œ±◊
//bool CPCMain::LoggingCreateItem(CPC *pOwner, ITEM& tItem, ITEM_CREATE_TYPE CreateType,int iCount )
//{
//	COSPPacket4Log::LOGTYPE_ITEM eLogType;
//	switch(CreateType)
//	{
//		case ITEM_CREATE_TYPE_LOOTING:
//			eLogType = COSPPacket4Log::LOGTYPE_ITEM::LOOTING_PRIORITY;
//			break;
//		case ITEM_CREATE_TYPE_QUEST:
//			eLogType = COSPPacket4Log::LOGTYPE_ITEM::GET_BY_QUEST;
//			break;
//		case ITEM_CREATE_TYPE_BUY_GMONEY:			// ∞◊≥ª ªÛ¡°(NPC)ø°º≠ ±∏∏≈«— Item ∞¸∑√ ±‚∑œ
//			eLogType = COSPPacket4Log::LOGTYPE_ITEM::BUY_FROM_NPC;
//			break;
//		case ITEM_CREATE_TYPE_GIFT:			// ∞◊≥ª ªÛ¡°(NPC)ø°º≠ ±∏∏≈«— Item ∞¸∑√ ±‚∑œ
//			eLogType = COSPPacket4Log::LOGTYPE_ITEM::GIFT;
//			break;
//		case ITEM_CREATE_TYPE_LOTTERY:				// ∞◊∫Ìø° ¿««ÿ ª˝º∫µ» æ∆¿Ã≈€ø° ¥Î«— ±‚∑œ			(Reserved)
//			eLogType = COSPPacket4Log::LOGTYPE_ITEM::LOTTERY_ITEM;
//			break;
//		case ITEM_CREATE_TYPE_BASIC:				// ƒ≥∏Ø≈Õ ª˝º∫Ω√ ±‚∫ª ¡¶∞¯ Equip Item(¿Â∫Ò,º“∏º∫,....)
//		case ITEM_CREATE_TYPE_OP:					// Ω√Ω∫≈€¿˚(CheatKeyµÓ)¿∏∑Œ ª˝º∫µ» æ∆¿Ã≈€ ∞¸∑√ ±‚∑œ (Reserved)			
//			return false;
//		default:
//			return false;
//	}
//
//	return Log_Item(pOwner,(UINT)tItem.iItemID,(UINT64)tItem.iItemNo,eLogType,iCount,NULL);
//}

// √¢∞Ì ∞¸∑√ ∑Œ±◊
// æ∆¿Ã≈€ ∞≈∑°/º“∏Í/ªÁøÎ ∑Œ±◊
bool CPCMain::Logging_Item2(CPC *pOwner, CItem *pNewItem,int loggingType,int nCount,CPC* pTarget)
{
	ITEM Item={0,};
	pNewItem->MakeITEM(&Item);
	Logging_Item(pOwner, &Item,loggingType,nCount,pTarget,NULL);
	return false;
}

bool CPCMain::Logging_Item(CPC *pOwner, ITEM *pItem, int loggingType,int nCount,CPC* pTarget,TCHAR* pszEtc/* = NULL*/)
{
	// Log «‡µø¿« ¡÷√º : pOwner

		COSPPacket4Log::LOGTYPE_ITEM eLogType = (COSPPacket4Log::LOGTYPE_ITEM)loggingType;
		switch(eLogType)
		{
			case COSPPacket4Log::LOGTYPE_ITEM::LOOTING_PRIORITY:
			case COSPPacket4Log::LOGTYPE_ITEM::GET_BY_QUEST:
			case COSPPacket4Log::LOGTYPE_ITEM::BUY_FROM_NPC:			// ∞◊≥ª ªÛ¡°(NPC)ø°º≠ ±∏∏≈«— Item ∞¸∑√ ±‚∑œ
			//case COSPPacket4Log::LOGTYPE_ITEM::GIFT:			// ∞◊≥ª ªÛ¡°(NPC)ø°º≠ ±∏∏≈«— Item ∞¸∑√ ±‚∑œ
			//case COSPPacket4Log::LOGTYPE_ITEM::LOTTERY_ITEM:				// ∞◊∫Ìø° ¿««ÿ ª˝º∫µ» æ∆¿Ã≈€ø° ¥Î«— ±‚∑œ			(Reserved)
			case COSPPacket4Log::LOGTYPE_ITEM::SELL_MARKET:			// ∞≥¿Œ ªÛ¡°ø°º≠ ∆« æ∆¿Ã≈€
			//case COSPPacket4Log::LOGTYPE_ITEM::BUY_MARKET:		// ∞≥¿Œ ªÛ¡°ø°º≠ ªÍ æ∆¿Ã≈€

			case COSPPacket4Log::LOGTYPE_ITEM::GET_STORAGE:			// √¢∞Ì Deposit
			case COSPPacket4Log::LOGTYPE_ITEM::PUT_STORAGE:			// √¢∞Ì Withdraw
			case COSPPacket4Log::LOGTYPE_ITEM::SELL_TO_NPC:
			case COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE:
			case COSPPacket4Log::LOGTYPE_ITEM::DESTROY_ITEM:
			case COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM:
			case COSPPacket4Log::LOGTYPE_ITEM::MAIL_ATTACHMENT:
			case COSPPacket4Log::LOGTYPE_ITEM::GIFT:
			case COSPPacket4Log::LOGTYPE_ITEM::EXT_LIFETIME:		// Ω√∞£¡¶ æ∆¿Ã≈€¿« Ω√∞£ ø¨¿Â 
			case COSPPacket4Log::LOGTYPE_ITEM::PET_EAT:				// PETø°∞‘ ∏‘ø©º≠ æ∆¿Ã≈€ º“∏Íµ 	
			case COSPPacket4Log::LOGTYPE_ITEM::GET_BY_CHANGE_CLASS:
			case COSPPacket4Log::LOGTYPE_ITEM::EVENTMISSION_ITEM:				// PETø°∞‘ ∏‘ø©º≠ æ∆¿Ã≈€ º“∏Íµ 	
			case COSPPacket4Log::LOGTYPE_ITEM::USE_QUEST:	
				return Log_Item(pOwner,(UINT)pItem->iItemID,(UINT64)pItem->iItemNo,eLogType,nCount,pTarget);

			case COSPPacket4Log::LOGTYPE_ITEM::LOTTERY_ITEM:		// ªÃ±‚ø° ¿««ÿ æ∆¿Ã≈€ æÚ¿Ω
				{
					TCHAR szEtc[MAX_PATH]={0};
					_stprintf(szEtc,"Count=[%d] Ely=[%I64u] Item=[%d:%d][%d]",
						nCount,(pOwner)?pOwner->GetMoney():-1,
							pItem->iItemID,pItem->iItemNo,pItem->iStackCount);

					return Log_ItemEx(pOwner,LOG_ITEM,(UINT)pItem->iItemID,(UINT64)pItem->iItemNo,eLogType, pTarget,szEtc);
				}

			default:
				break;
		}
	
	return false;
}
// Enchant/UPgrade/¡∂«’/Ω√∞£ø¨¿Â/∆Í∏‘¿Ã¡÷±‚
bool CPCMain::LoggingUpgradeItem(CPC *pOwner, ITEM *pItem, int loggingType,int nCount,CPC* pTarget, bool bSuccess, bool bDestroy,bool bCashItem /*= false*/)
{
	// Log «‡µø¿« ¡÷√º : pOwner

	if(bCashItem)
	{
		COSPPacket4Log::LOGTYPE_CASHITEM eLogType = (COSPPacket4Log::LOGTYPE_CASHITEM)loggingType;
		switch(eLogType)
		{
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM:

			//case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM_CREATE:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM_MATERIAL:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GAMBLING_ITEM_CREATE:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GAMBLING_ITEM_MATERIAL:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_EXT_LIFETIME:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_PET_EAT:
				{
					TCHAR szEtc[MAX_PATH]={0};
					TCHAR cSuccess = 'X';
					TCHAR cDestroy = 'X';

					if(bSuccess) cSuccess = 'O';
					if(bDestroy) cDestroy = 'O';

					_stprintf(szEtc,"SUCCESS=[%c] DESTROY=[%c] COUNT=[%d]",cSuccess,cDestroy,nCount);
					return Log_CashItem(pOwner,(UINT)pItem->iItemID,(UINT64)pItem->iItemNo,eLogType,nCount, 0, 0, NULL,szEtc);
				}
				break;
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_NPC_REWARD_CREATE:
			case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_NPC_REWARD_MATERIAL:
				{
					TCHAR szEtc[MAX_PATH] = {0,};
					_stprintf(szEtc,"PPoint=[%d] Count=[%d] Ely=[%I64u]",(pOwner)?pOwner->GetPVPPoint():-1,nCount,(pOwner)?pOwner->GetMoney():-1);
					return Log_CashItem(pOwner,(UINT)pItem->iItemID,(UINT64)pItem->iItemNo,eLogType,nCount, 0, 0, NULL,szEtc);
				}
				break;

			default:
				break;
		}
	}
	else
	{
		COSPPacket4Log::LOGTYPE_ITEM eLogType = (COSPPacket4Log::LOGTYPE_ITEM)loggingType;
		switch(eLogType)
		{
			case COSPPacket4Log::LOGTYPE_ITEM::ENCHANT_LOG:			// Enchant
			case COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM:		// ∞≠»≠

			//case COSPPacket4Log::LOGTYPE_ITEM::MIX_ITEM:			// ¡∂«’
			case COSPPacket4Log::LOGTYPE_ITEM::MIX_ITEM_CREATE:
			case COSPPacket4Log::LOGTYPE_ITEM::MIX_ITEM_MATERIAL:
			case COSPPacket4Log::LOGTYPE_ITEM::GAMBLING_ITEM_CREATE:
			case COSPPacket4Log::LOGTYPE_ITEM::GAMBLING_ITEM_MATERIAL:

			case COSPPacket4Log::LOGTYPE_ITEM::EXT_LIFETIME:		// Ω√∞£ø¨¿Â
			case COSPPacket4Log::LOGTYPE_ITEM::PET_EAT:				// ∆Í∏‘¿Ã¡÷±‚
				{
					TCHAR szEtc[MAX_PATH]={0};
					TCHAR cSuccess = 'X';
					TCHAR cDestroy = 'X';

					if(bSuccess) cSuccess = 'O';
					if(bDestroy) cDestroy = 'O';

					_stprintf(szEtc,"SUCCESS=[%c] DESTROY=[%c] COUNT=[%d]",cSuccess,cDestroy,nCount);
					return  Log_ItemEx(pOwner,LOG_ITEM,(UINT)pItem->iItemID,(UINT64)pItem->iItemNo,eLogType, pTarget,szEtc);
				}
				break;
			case COSPPacket4Log::LOGTYPE_ITEM::NPC_REWARD_CREATE:
			case COSPPacket4Log::LOGTYPE_ITEM::NPC_REWARD_MATERIAL:
				{
					TCHAR szEtc[MAX_PATH] = {0,};
					_stprintf(szEtc,"PPoint=[%d] Count=[%d] Ely=[%I64u]",(pOwner)?pOwner->GetPVPPoint():-1,nCount,(pOwner)?pOwner->GetMoney():-1);
					return  Log_ItemEx(pOwner,LOG_ITEM,(UINT)pItem->iItemID,(UINT64)pItem->iItemNo,eLogType, pTarget,szEtc);
				}
				break;

			default:
				break;
		}
	}
	return false;
}

bool CPCMain::Logging_CashItem(CPC *pOwner, ITEM *pItem, int loggingType,int nCount, int iOz, int iMileage, TCHAR *szTargetName,TCHAR* pszEtc /*= NULL*/)
{
	// Log «‡µø¿« ¡÷√º : pOwner

	COSPPacket4Log::LOGTYPE_CASHITEM eLogType = (COSPPacket4Log::LOGTYPE_CASHITEM)loggingType;
	switch(eLogType)
	{
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_LOOTING_PRIORITY:				// Drop Item Ω¿µÊ
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GET_BY_QUEST:				// ƒ˘Ω∫∆Æ ∫∏ªÛ æ∆¿Ã≈€

		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_BUY:				// ±∏∏≈
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_SELL:				// ∆«∏≈
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE:			// ±≥»Ø¿ª ≈Î«ÿ ∞«≥◊¡ÿ ƒ≥Ω√º• æ∆¿Ã≈€
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GET_STORAGE:		// √¢∞Ìø° ∏√±‰ ƒ≥Ω√º• æ∆¿Ã≈€	
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_PUT_STORAGE:		// √¢∞Ìø°º≠ √£¿∫ ƒ≥Ω√º• æ∆¿Ã≈€	
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_DESTROY_ITEM:		// ¿Ø¿˙¿« º±≈√ø° ¿««— ∆ƒ±´
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE:				// ƒ≥Ω√º• æ∆¿Ã≈€ ªÁøÎø° ¿««— º“∏Í
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MAIL_ATTACHMENT:	// ∏ﬁ¿œø° √∑∫Œµ» ƒ≥Ω√º• æ∆¿Ã≈€					
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIFT:

		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_BUY_MARKET:			// ∞≥¿Œ ªÛ¡°ø°º≠ ªÍ æ∆¿Ã≈€
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_SELL_MARKET:		// ∞≥¿Œ ªÛ¡°ø° ∆« æ∆¿Ã≈€

		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_EXT_LIFETIME:		// Ω√∞£¡¶ æ∆¿Ã≈€¿« Ω√∞£ ø¨¿Â 
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_PET_EAT:			// PETø°∞‘ ∏‘ø©º≠ æ∆¿Ã≈€ º“∏Íµ 

		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_LOTTERY_ITEM:		// ªÃ±‚ø° ¿««ÿ ƒ≥Ω√ æ∆¿Ã≈€ æÚ¿Ω
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GET_CASHINVEN:		// √¢∞Ìø° ∏√±‰ ƒ≥Ω√º• æ∆¿Ã≈€	
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_PUT_CASHINVEN:		// √¢∞Ìø°º≠ √£¿∫ ƒ≥Ω√º• æ∆¿Ã≈€	
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_EVENTMISSION_ITEM:	// ∞≠¡¶¿Ã∫•∆Æø° ¿««ÿ ƒ≥Ω√ æ∆¿Ã≈€ æÚ¿Ω
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE_QUEST:			// ƒ˘Ω∫∆Æ∏¶ ¿ß«— ƒ≥Ω¨æ∆¿Ã≈€ ªÁøÎ

			return Log_CashItem(pOwner,(UINT)pItem->iItemID,(UINT64)pItem->iItemNo,eLogType,nCount, iOz, iMileage, szTargetName,pszEtc);

		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_ENCHANT_LOG:
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM:
		//case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM:

		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM_CREATE:
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM_MATERIAL:
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_NPC_REWARD_CREATE:
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_NPC_REWARD_MATERIAL:
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GAMBLING_ITEM_CREATE:
		case COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GAMBLING_ITEM_MATERIAL:


			assert(false && "Use LoggingUpgradeItem() function!!!");
			break;
		default:
			break;
	}

	return false;
}


void CPCMain::SendPacket_ITEM_SC_ENCHANT(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iEnchantID, UINT8 iEnchanted )
{
	CPacketComposer packet(ITEM_SC_ENCHANT);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iEnchanted);
	packet.PushBack(ErrorID);
	packet.PushBack(iEnchantID);
	SENDPACKET2(pPC, packet);

	UINT64 uiAction = ACTION_STOP;
	GOB_SEQ_INDEX eSeqIndex = GOB_SEQ_NULL;

	if(iEnchanted && ErrorID) // ¿Œ√æ∆Æ∏¶ «ﬂ¥¬µ• Ω«∆–«— ∞ÊøÏ
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_FAILED;
	}
	else if(iEnchanted && !ErrorID) // ¿Œ√æ∆Æ∏¶ «ﬂ¥¬µ• º∫∞¯«— ∞ÊøÏ
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_SUCCESSED;
	}
	
	if( pPC->GetCoordPhysics()->IsActionChange(uiAction) )
	{
		pPC->SetRevAttackIndex(eSeqIndex);
		pPC->SetAction(uiAction);
	}
	
}

void CPCMain::SendPacket_ITEM_SC_UPGRADE(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iUpgradeID, UINT8 iUpgraded )
{
	CPacketComposer packet(ITEM_SC_UPGRADE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iUpgraded);
	packet.PushBack(ErrorID);
	packet.PushBack(iUpgradeID);
	SENDPACKET2(pPC, packet);

	UINT64 uiAction = ACTION_STOP;
	GOB_SEQ_INDEX eSeqIndex = GOB_SEQ_NULL;

	if(iUpgraded && ErrorID) // ¿Œ√æ∆Æ∏¶ «ﬂ¥¬µ• Ω«∆–«— ∞ÊøÏ
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_FAILED;
	}
	else if(iUpgraded && !ErrorID) // ¿Œ√æ∆Æ∏¶ «ﬂ¥¬µ• º∫∞¯«— ∞ÊøÏ
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_SUCCESSED;
	}

	if( pPC->GetCoordPhysics()->IsActionChange(uiAction) )
	{
		pPC->SetRevAttackIndex(eSeqIndex);
		pPC->SetAction(uiAction);
	}

}

void CPCMain::SendPacket_ITEM_SC_MIX(CPC *pPC, GLOBAL_STRING_ID ErrorID,  UINT8 iMixd, int iMixID /*=0*/, UINT8 iNumOfMeterial /* = 0*/, TRASH_ITEM stMeterial[] /*= NULL*/, CONTAINER_ITEM* stResult /* = NULL*/)
{
		// ITEMMIX_INFO		stItemMixInfo;			// ƒ≥∏Ø≈Õ¿« ¡∂«’¡§∫∏
		// UINT8			iNumOfMeterial;
		// TRASH_ITEM		stMeterial[];
		// CONTAINER_ITEM	stResult;
	CPacketComposer packet(ITEM_SC_MIX);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(ErrorID);
	if(!ErrorID)
	{
		packet.PushBack(iMixd);
		packet.PushBack(iMixID);
		packet.PushBack(pPC->GetItemMixInfo(), sizeof(ITEMMIX_INFO));
		packet.PushBack(iNumOfMeterial);
		packet.PushBack(stMeterial, sizeof(TRASH_ITEM)*iNumOfMeterial);
		packet.PushBack(stResult, sizeof(CONTAINER_ITEM));
	}
	SENDPACKET2(pPC, packet);

	UINT64 uiAction = ACTION_STOP;
	GOB_SEQ_INDEX eSeqIndex = GOB_SEQ_NULL;

	if(!iMixd && !ErrorID) // ¿Œ√æ∆Æ∏¶ «ﬂ¥¬µ• Ω«∆–«— ∞ÊøÏ
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_FAILED;
	}
	else if(iMixd && !ErrorID) // ¿Œ√æ∆Æ∏¶ «ﬂ¥¬µ• º∫∞¯«— ∞ÊøÏ
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_SUCCESSED;
	}

	if( pPC->GetCoordPhysics()->IsActionChange(uiAction) )
	{
		pPC->SetRevAttackIndex(eSeqIndex);
		pPC->SetAction(uiAction);
	}
}

//ITEM_SC_ADDTIME,
// GU_ID			iGUID;					// ¿Ø¿˙¿« GU_ID
// int				iItemAddTimeID;	
// GLOBAL_STRING_ID	iResultError;			// 0: º∫∞¯ 0∫∏¥Ÿ ≈©∏È ≤Œ. æ∆¿Ã≈€ ¡§∫∏∞ªΩ≈øÎ¿∫ µ˚∑Œ (ITEM_SC_TRASH) µÓ¿« ∆–≈∂¿∏∑Œ ¿¸¥ﬁ.
// ITEM_LIFETIME	stItemLifeTime;			// º∫∞¯Ω√ø°∏∏ ¿Ø»ø«— ∫Ø∞Êµ» ∂Û¿Ã«¡≈∏¿”¡§∫∏
void CPCMain::SendPacket_ITEM_SC_ADDTIME(CPC *pPC, int iItemAddTimeID, GLOBAL_STRING_ID ErrorID, ITEM_LIFETIME* pItemLifeTime)
{
	CPacketComposer packet(ITEM_SC_ADDTIME);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iItemAddTimeID);
	packet.PushBack(ErrorID);
	if(0 == ErrorID && pItemLifeTime)
	{
		packet.PushBack(pItemLifeTime, sizeof(ITEM_LIFETIME));
	}
	SENDPACKET2(pPC, packet);
}

void CPCMain::SendPacket_ITEM_SD_UPDATE_LIFETIME(CPC* pPC, int iNumOfItem, DBPCItem tDBPCItem[])
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(ITEM_SD_UPDATE_LIFETIME);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(iNumOfItem);
	for(int i= 0; i < iNumOfItem; ++i)
	{
		pMsg->PushBack(tDBPCItem[i].ItemData.iItemNo);
		pMsg->PushBack(tDBPCItem[i].ItemData.iLifeTime);
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
	}
}

//////////////////////////////////////////////////////////////////////////
//	Beauty Shop
//
GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_BASIC_FIGURE_CHANGE(CPC* pPC, int iBeautyShopID, CONTAINER_SLOT tUseItemPos[], ITEMNO iUseItemNo[])
{
	if(GetLocalizationManager()->GetFlag(LOCAL_DEFINE_BEAUTYSHOP)) return ErrNotOpenCashShop;
	CBeautyShopInfo* pBeautyShopInfo = GetBeautyShopInfoManager()->GetShopInfo(iBeautyShopID);
	if(!pBeautyShopInfo || !pBeautyShopInfo->IsValid()) return DEFAULT_ERROR_ID;
	//if(pBeautyShopInfo->m_iFigureSlotIndex != iSlotIndex) return DEFAULT_ERROR_ID; 
	
	CItemInfo* pOldFigureItemInfo = NULL;
	CItemInfo* pNewFigureItemInfo = NULL;

	CItem* pFigureItem = pPC->GetItem(FIGURE_BASIC, pBeautyShopInfo->m_iFigureSlotIndex);
	
	// «ˆ¿Á¿Â¬¯¡ﬂ¿Œ ±‚∫ª æ∆¿Ã≈€ ¡§∫∏ æÚ∞Ì ¿Ø»øº∫ ∞À¡ı.
	if(!pFigureItem) return DEFAULT_ERROR_ID;
	if(!pFigureItem->IsValid()) return DEFAULT_ERROR_ID;
	pOldFigureItemInfo = GetItemInfoManager()->GetInfo(pFigureItem->GetItemID());
	if(!pOldFigureItemInfo) return DEFAULT_ERROR_ID;
	if(!pOldFigureItemInfo->IsValid()) return DEFAULT_ERROR_ID;
	if(pOldFigureItemInfo->GetEffectContainer() != FIGURE_BASIC || pOldFigureItemInfo->GetPosID(0,0) != pBeautyShopInfo->m_iFigureSlotIndex) return DEFAULT_ERROR_ID;
	if(pOldFigureItemInfo->m_bSpecialBasicFigure && pBeautyShopInfo->m_iServiceType == 1) return false;

	// ∫Ø∞Ê«“ ¿Â¬¯æ∆¿Ã≈€ æ∆¿Ã≈€ ¡§∫∏±∏«œ±‚.
	// 1. æ∆¿Ã≈€ æ∆¿Ãµ
	ITEMID iNewItemID = pBeautyShopInfo->m_iResultValue;

	if(pBeautyShopInfo->m_iServiceType == 0) // «¸≈¬
	{
		iNewItemID = iNewItemID + pOldFigureItemInfo->m_iItemID%100;
	}
	else if(pBeautyShopInfo->m_iServiceType == 1) // ªˆ±Ú
	{
		iNewItemID = pOldFigureItemInfo->m_iItemID/100*100 + iNewItemID; 
	}

	// Ω≈±‘æ∆¿Ã≈€ø° ¥Î«— ¡§∫∏ π◊¿Ø»øº∫ ∞ÀªÁ
	pNewFigureItemInfo = GetItemInfoManager()->GetInfo(iNewItemID);
	if(!pNewFigureItemInfo) return DEFAULT_ERROR_ID;
	if(!pNewFigureItemInfo->IsValid()) return DEFAULT_ERROR_ID;
	if(pNewFigureItemInfo->GetEffectContainer() != FIGURE_BASIC || pOldFigureItemInfo->GetPosID(0,0) != pBeautyShopInfo->m_iFigureSlotIndex) return DEFAULT_ERROR_ID;
	if(pNewFigureItemInfo == pOldFigureItemInfo) return DEFAULT_ERROR_ID; // ∞∞¿∫ æ∆¿Ã≈€¿∏∑Œ πŸ≤Ÿ±‚ ∫“∞°

	if(pPC->CheckRequire(pNewFigureItemInfo->m_RequireList,pNewFigureItemInfo->m_iTotalRequireCnt ) < LT_COMMAND_NO_ERR)
	{
		return DEFAULT_ERROR_ID;
	}
	//----------------------------------------------------------------------------
	//	ªË¡¶ Item ø° ∞¸«— ¿€æ˜.
	//
	ITEM		tUseItem[MAX_BEAUTY_SHOP_ITEM] = {0,};
	CItemInfo*	pUseItemInfo[MAX_BEAUTY_SHOP_ITEM]	= {0,}; // ¿Á∑· æ∆¿Ã≈€
    TRASH_ITEM	tTrashItem[MAX_BEAUTY_SHOP_ITEM] = {{tUseItemPos[0],1},{tUseItemPos[1],1}};
	DBPCItem	tTrashItem4DB[MAX_BEAUTY_SHOP_ITEM] = {0,};
	for(int i=0; i <pBeautyShopInfo->m_iUseItemCount; ++i)
	{
		// 1. Use Item ∞°¡Æø¿±‚
		if(tUseItemPos[i].ContainerType != INVENTORY_EVENT) return 9007003;
		if(!pPC->MakeItem(tUseItemPos[i].ContainerType,tUseItemPos[i].SlotIndex, tUseItem[i])) return DEFAULT_ERROR_ID;

		// 2. Use Item ¡∂∞« √º≈©
		if( tUseItem[i].iItemNo == 0 || tUseItem[i].iItemID == 0 || tUseItem[i].iStackCount <= 0 ) return 9007003;
		pUseItemInfo[i] = GetItemInfoManager()->GetInfo(tUseItem[i].iItemID);
		if(!pUseItemInfo[i]) return DEFAULT_ERROR_ID;
		if(pBeautyShopInfo->m_iUseItemID[i] != pUseItemInfo[i]->m_iItemID) return 9007003; // ƒÌ∆˘¿Ã ¿ﬂ∏¯ µ«æ˙¿Ω.
		//if(tUseItem[i].iStackCount < t[i].iItemCount) return 11000013;
	}


	// æ∆¿Ã≈€ ªË¡¶
	for(int i=0; i<pBeautyShopInfo->m_iUseItemCount; ++i)
	{
		if(!pPC->MakeContainerSlotItemForTrash(1, &tTrashItem[i], &tTrashItem4DB[i]))
			return DEFAULT_ERROR_ID;
	}

	DECLARE_VAR(TCHAR,szETC,64);

	for(int i=0; i<pBeautyShopInfo->m_iUseItemCount; ++i)
	{
		pPC->TrashItem(tTrashItem[i].iContainerSlot.ContainerType, tTrashItem[i].iContainerSlot.SlotIndex, tTrashItem[i].iCount);
		
		// OSP log
		if(pUseItemInfo[i]->m_bCash)
		{
			Logging_CashItem(pPC, &tTrashItem4DB[i].ItemData,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE, tTrashItem[i].iCount, 0, 0, NULL);
			//CPCMain::Log_Use(pPC,LOG_ITEM_CASHSHOP,COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_USE,tTrashItem4DB[i].ItemData.iItemID,tTrashItem4DB[i].ItemData.iItemNo,szETC);
		}
		else if(pUseItemInfo[i]->m_bLog)
		{
			Logging_Item(pPC, &tTrashItem4DB[i].ItemData,COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM, tTrashItem[i].iCount, NULL);

			////		∫‰∆ºº•				: <serialNo>:<oldItemID>,<newItemID>[,<serialNo>:<oldItemID>,<newItemID>,...]
			////_stprintf(szETC,"%I64u:%u,%u",pBeautyShopInfo->m_iUseItemID,0,0);
			//CPCMain::Log_Use(pPC,LOG_ITEM,COSPPacket4Log::LOGTYPE_ITEM::USE_ITEM,tTrashItem4DB[i].ItemData.iItemID,tTrashItem4DB[i].ItemData.iItemNo,szETC);
		}
	}

	DBPCItem tNewFigureItem4DB = {0,};
	tNewFigureItem4DB.ContainerInfo.ContainerType = FIGURE_BASIC;
	tNewFigureItem4DB.ContainerInfo.SlotIndex = pBeautyShopInfo->m_iFigureSlotIndex;

	CONTAINER_ITEM tNewFigureItem4Client = {FIGURE_BASIC, pBeautyShopInfo->m_iFigureSlotIndex, 0,};
	pFigureItem->SetItemID(iNewItemID);
	pFigureItem->MakeDBData(&tNewFigureItem4DB.ItemData);
	pFigureItem->MakeITEM(&tNewFigureItem4Client.Item);

	// DBø° ¡§∫∏ ∫∏≥ª±‚
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;
	pMsg->Init(ITEM_SD_BASIC_FIGURE_CHANGE);
	pMsg->PushBack(pPC->GetCharID());
	pMsg->PushBack(&tNewFigureItem4DB, sizeof(DBPCItem));
	pMsg->PushBack(tTrashItem4DB,sizeof(DBPCItem)*MAX_BEAUTY_SHOP_ITEM); // ªË¡¶1
	
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) 
	{
		GetDBJobQueueEx()->Free(pMsg);
	}

	// Clientø° ¡§∫∏ ∫∏≥ª±‚
	SendPacket_ITEM_SC_BASIC_FIGURE_CHANGE(pPC, 0, pBeautyShopInfo->m_iBeautyShopID, tTrashItem, iUseItemNo, &tNewFigureItem4Client);

	// BroadCasting
	FIGURE_ITEM tFigureItem = {tNewFigureItem4Client.SlotInfo, tNewFigureItem4Client.Item.iItemID};
	CPacketComposer packet(ITEM_SC_FIGURE_ON);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack((LPVOID)&tFigureItem,sizeof(FIGURE_ITEM));
	SendPacketToAroundRegions(pPC,packet, pPC->GetID());
	return 0;
}

void CPCMain::SendPacket_ITEM_SC_BASIC_FIGURE_CHANGE(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iBeautyShopID, TRASH_ITEM tUseItem[] , ITEMNO iUseItemNo[] ,CONTAINER_ITEM* pBasicItem )
{
	//GU_ID					iGUID;
	//GLOBAL_STRING_ID		iResultError;	
	//int					iBeautyShopID;	// ∫Ø«¸
	//TRASH_ITEM			UsingItemPos1;	// ªÁøÎµ»ƒÌ∆˘æ∆¿Ã≈€¿ßƒ°
	//ITEMNO				iUsingItemNo1;	// ªÁøÎµ»ƒÌ∆˘æ∆¿Ã≈€≈∞
	//TRASH_ITEM			UsingItemPos2;	// ªÁøÎµ»ƒÌ∆˘æ∆¿Ã≈€¿ßƒ°
	//ITEMNO				iUsingItemNo2;	// ªÁøÎµ»ƒÌ∆˘æ∆¿Ã≈€≈∞
	//CONTAINER_ITEM		NewCharItem;	// ºˆ¡§»ƒ ¡§∫∏

	CPacketComposer packet(ITEM_SC_BASIC_FIGURE_CHANGE);
	packet.PushBack(pPC->GetGUID());
	if( 0 == ErrorID &&  pBasicItem)
	{
		packet << ErrorID;
		packet << iBeautyShopID;
		packet.PushBack(&tUseItem[0], sizeof(TRASH_ITEM));
		packet << iUseItemNo[0];
		packet.PushBack(&tUseItem[1], sizeof(TRASH_ITEM));
		packet << iUseItemNo[1];
		packet.PushBack(pBasicItem, sizeof(CONTAINER_ITEM));
	}
	else 
	{
		packet << DEFAULT_ERROR_ID;
	}
	SENDPACKET2(pPC, packet);
}
//////////////////////////////////////////////////////////////////////////
//
//	Ω√∞£¡¶ æ∆¿Ã≈€ µÓ∑œ
//

// 2006.10.24 dhpark ∆Í¿Ã µÈæÓ∞°∏Èº≠ ¿Ø»ø±‚∞£∏∏∑·Ω√ ªË¡¶«œ¡ˆ æ ¥¬±∏¡∂∑Œ ∫Ø∞Ê«œ∞‘µ«æÓ ªÁøÎ«œ¡ˆ æ Ω¿¥œ¥Ÿ.
// º“∏Í «‡¿ß øπæ‡

// ∏∏∑· «‡¿ß øπæ‡
void CPCMain::ReserveTimeTypeItemExpire(CItem* pItem, CPC *pPC, int iAddtionalSec)
{
	if(pItem->GetOwner() != pPC->GetCharID())
	{
#ifdef _DEBUG
		assert(false);
#endif
	}
	// ≈∏¿Ã∏”ø° µÓ∑œ
	if(pItem)
	{
		// 2006.10.26 dhpark ¿Ø»ø±‚∞£¿Ã ∏∏∑·µ» æ∆¿Ã≈€¿∫ ≈∏¿Ã∏”ø° µÓ∑œ ∫“∞°
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
		if(pItemInfo && pItemInfo->m_iTimeType > 0 && 0 < pItem->GetLifeTime() && pItemInfo->GetStackMax() == 1)
		{
			GetTimerQueue64()->SetTimer(pItem->GetItemNo(),pPC->GetGUID(),pPC->GetCharID(),CPCMain::ExpireItemByTime,NULL, pItem->GetRemainTime() + iAddtionalSec);
		}
	}
}

// ∏∏∑· «‡¿ß
//			: *** ¡÷¿« -- æ∆¿Ã≈€ø° ¥Î«— ¿€æ˜¿∫ ∫Ì∑œ∞ÀªÁ«ÿæﬂ «œ¡ˆ∏∏ Ω√∞£∏∏∑·√≥∏Æ¥¬
//			: øπø‹¿˚¿∏∑Œ ∫Ì∑œ∞ÀªÁ∏¶ «œ¡ˆæ ∞Ì ¿˚øÎ«’¥œ¥Ÿ.
//			: «ˆ¿Á ∑Œ¡˜ªÛ øµ«‚¿ª ¡Ÿºˆæ¯¥Ÿ∞Ì ∆«¥‹µ«æÓ ∫Ì∑œ∞ÀªÁ∆–Ω∫«‘.
//			: ªı∑ŒøÓ ∑Œ¡˜±∏«ˆΩ√ øµ«‚¿ª πﬁ¥¬¡ˆ ∞Ì∑¡«ÿæﬂ«“¥ÎªÛ¿‘¥œ¥Ÿ.
bool CPCMain::ExpireItemByTime(LPVOID pData,UINT64 uiTimerID,LPVOID pExtraData)
{
	/** Ω√∞£¡¶ æ∆¿Ã≈€ πÃ∞· : ∫∏øœ ø‰±∏µ  */
	CItem *pItem = GetItemManager()->Find(uiTimerID);
	if(!pItem) return true; // ¿ÃπÃ ¡ˆøˆ¡ˆ∞Ì æ¯¥¬ ªÛ≈¬

	CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if(!pItemInfo) return true;

	CPC *pPC = GetPCMgr()->FindByCharID(pItem->GetOwner());
	if(!pPC)
	{
		return true;
		// ¿Ø¿˙∞° ¿ÃπÃ ≥™∞£ ∞ÊøÏ
	}

	if(pPC->CheckDoing(DOING_LOGIN)) // æ∆¡˜ ∑Œµ˘ æ»«ﬂ¿∏π«∑Œ ¥ŸΩ√ ¡˝æÓ ≥÷±‚
	{
		ReserveTimeTypeItemExpire(pItem, pPC, 10); // 10 √ »ƒø° ¥ŸΩ√ ∏∏∑·
		return true;
	}

	/** Ω√∞£¡¶ æ∆¿Ã≈€ πÃ∞· : ¿Ø¿˙∞° ∞°¡ˆ∞Ì ¿÷¥¬ æ∆¿Ã≈€∞˙ ∞∞¿∫¡ˆ ∫Ò±≥ */

	// ¿Â¬¯«œ∞Ì ¿÷¥¬ æ∆¿Ã≈€¿Ã ∏∏∑· µ«¥¬ ∞ÊøÏ
	if(IsEquipProc(pItem->GetPosContainer()))
	{
		pPC->OffItemEquipStatus(pItem->GetPosContainer(), pItem->GetPosSlot());
		SendPacketForEffect(pPC);

		FIGURE_ITEM tFigureItem; 
		tFigureItem.SlotInfo.ContainerType = pItem->GetPosContainer();
		tFigureItem.SlotInfo.SlotIndex = pItem->GetPosSlot();
		tFigureItem.iItemID = pItem->GetItemID();

		CPacketComposer packet(ITEM_SC_FIGURE_OFF);
		packet.PushBack(pPC->GetGUID());
		packet.PushBack((LPVOID)&tFigureItem,sizeof(FIGURE_ITEM));

		BroadCastPacket(pPC,packet);
	}

	// æ∆¿Ã≈€ ∏∏∑·√≥∏Æ
	pItem->SetLifeTime(0);
	
	// ¡§∑Æ¡¶¿Œ∞ÊøÏ¥¬ DB¿« ∂Û¿Ã«¡≈∏¿” ºˆ¡§
	if(pItemInfo->m_iTimeType == 2 && pItemInfo->GetStackMax() == 1)
	{
		//// DB Sending
		DBPCItem arrDBPCItem[1] = {0,};
		pPC->MakeContainerDBItem(pItem->GetPosContainer(), pItem->GetPosSlot(), &arrDBPCItem[0]);
		SendPacket_ITEM_SD_UPDATE_LIFETIME(pPC, 1, arrDBPCItem);
	}

	// ≈¨∂Û¿Ãæ∆Æø°∞‘ º€Ω≈
	CONTAINER_SLOT stItemPos;
	stItemPos.ContainerType  = pItem->GetPosContainer();
	stItemPos.SlotIndex = pItem->GetPosSlot();
	SendPacket_ITEM_SC_EXPIRE(pPC, &stItemPos);
			
	return true;
}

// DB µ•¿Ã≈∏ ∏∏µÈæÓº≠ ∫∏≥ª±‚
// ∑Œ±◊≥≤±‚±‚
bool CPCMain::TrashItem(CPC* pPC, CItemInfo* pItemInfo, TRASH_ITEM* pTrashItem, int iLogType, bool bLogging)
{
	if(!pItemInfo) return false;
	DBPCItem DBItem = {0,};
	if(pPC->MakeContainerSlotItemForTrash(1, pTrashItem, &DBItem) > 0)
	{
		// ¿Â¬¯«œ∞Ì ¿÷¥¬ æ∆¿Ã≈€¿Ã º“∏Í µ«¥¬ ∞ÊøÏ ( ø©±‚ ≈ª¿œ¿Ã Ω√∞£¡¶ æ∆¿Ã≈€ ¡¶ø‹«œ∞Ô ∞≈¿« æ¯¿Ω)
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return false;

		// Ω«¡¶ ªË¡¶ «‡¿ß
		if(pPC->TrashItem(pTrashItem->iContainerSlot.ContainerType,pTrashItem->iContainerSlot.SlotIndex,pTrashItem->iCount))
		{
			// ƒ≥Ω¨æ∆¿Ã≈€ ∆ƒ±´ ∞°¥…«œµµ∑œ º≥¡§ 2007/01/16
			if(pItemInfo->m_bCash) 
				Logging_CashItem(pPC, &DBItem.ItemData, (COSPPacket4Log::LOGTYPE_CASHITEM)iLogType, pTrashItem->iCount, 0,0, NULL);	
			else if(bLogging) // ¿œπ›æ∆¿Ã≈€¿Œ ∞ÊøÏ¥¬ ∑Œ±◊∏¶ ±‚∑œ «ÿæﬂ «œ¥¬ ∞ÊøÏ∏∏ true ∑Œ ≥—æÓø»
				Logging_Item(pPC, &DBItem.ItemData, (COSPPacket4Log::LOGTYPE_ITEM)iLogType, pTrashItem->iCount, NULL);
			
			// æ∆¿Ã≈€ ∫∏≥ª±‚
			pMsg->Init(ITEM_SD_TRASH);
			pMsg->PushBack(&DBItem, sizeof(DBPCItem));	

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				return false;
			}
		}

		return true;
	}

	return false;
}

GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_MIX( CPC *pPC, int iMixID, UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[])
{
	CItemMixInfo *pItemMixInfo = GetItemMixManager()->GetInfo(iMixID);
	if(!pItemMixInfo)	return DEFAULT_ERROR_ID;
	ITEM MaterialItem[MAX_ITEM_MIX_MATERIALS] = {0,};
	CItemInfo *pMaterialItemInfo[MAX_ITEM_MIX_MATERIALS]	= {0,}; // ¿Á∑· æ∆¿Ã≈€

	//----------------------------------------------------------------------------
	//	Material Item ø° ∞¸«— ¿€æ˜.
	//

	for(int i=0; i <iNumOfMaterial; ++i)
	{
		// 1. Material Item ∞°¡Æø¿±‚
		if(MaterialItemData[i].iContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(MaterialItemData[i].iContainerType,MaterialItemData[i].iContainerSlot, MaterialItem[i]);

		// 2. Material Item ¡∂∞« √º≈©
		if( MaterialItem[i].iItemNo == 0 || MaterialItem[i].iItemID == 0 || MaterialItem[i].iStackCount <= 0 ) return 11000012;
		pMaterialItemInfo[i] = GetItemInfoManager()->GetInfo(MaterialItem[i].iItemID);
		if(!pMaterialItemInfo[i]) return DEFAULT_ERROR_ID;
		if(!pItemMixInfo->IsValidMaterialItem(MaterialItem[i].iItemID, MaterialItemData[i].iItemCount, MaterialItem[i].iRare)) return 11000012;
		if(MaterialItem[i].iStackCount < MaterialItemData[i].iItemCount) return 11000013;
		if(0 < pMaterialItemInfo[i]->m_iTimeType && 0 >= MaterialItem[i].iLifeTime) return DEFAULT_ERROR_ID;
	}

	// Mix Require Check 
	//---------------------------------------------------------------------------
	if(pPC->CheckRequire(pItemMixInfo->m_ReqCmd, pItemMixInfo->m_iReqCount) < LT_COMMAND_NO_ERR)
	{
		return DEFAULT_ERROR_ID;
	}

	//---------------------------------------------------------------------------
	// º∫∞¯ √º≈©

	bool bSuccess = false;
	int iRandValue = GetRandom(100);

	// 2007.10.11 dhpark º∫∞¯»Æ∑¸ ∞ËªÍ ∞¯Ωƒ∫Ø∞Ê(¿Ø∏ÌªÛ)
	//int iSuccessProb = pItemMixInfo->m_iProbMod + ( pPC->GetItemMixInfo()->iSuccessProb + 10 ) * pPC->GetItemMixInfo()->iLv - pItemMixInfo->m_iMixBaseLv * 0.02  ;
	//if( iSuccessProb < 5) iSuccessProb = 5;
	int iSuccessProb = pItemMixInfo->m_iProbMod + ( pPC->GetItemMixInfo()->iSuccessProb + 10 ) * (pPC->GetItemMixInfo()->iLv - pItemMixInfo->m_iMixBaseLv) * (pItemMixInfo->m_iSuccessProbabilityRevision * 0.01);
	if( iSuccessProb < pItemMixInfo->m_iSuccessProbabilityMin) iSuccessProb = pItemMixInfo->m_iSuccessProbabilityMin;
	if( iSuccessProb > pItemMixInfo->m_iSuccessProbabilityMax) iSuccessProb = pItemMixInfo->m_iSuccessProbabilityMax;

	if(iSuccessProb > iRandValue)	bSuccess = true;

	//-------------------------------------------------------------------------------------
	// º∫∞¯ Ω«∆– √≥∏Æ

	DBPCItem	tNewMaterial[MAX_ITEM_MIX_MATERIALS] = {0,	}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM	tMaterialTrash[MAX_ITEM_MIX_MATERIALS] = {CONTAINER_TYPE_INVALID,0,0,};

	// Result Itemø° ∞¸«— ¿€æ˜.
	ITEM stResultItem = {0,};
	int iAddItemMixExp = 0;
	
	CItemInfo *pResultItemInfo		= NULL; // ∞·∞˙ æ∆¿Ã≈€

	if(bSuccess)
	{
		if(!pItemMixInfo->m_stSuccItem.iItemID) return DEFAULT_ERROR_ID;
		pResultItemInfo = GetItemInfoManager()->GetInfo(pItemMixInfo->m_stSuccItem.iItemID);
		if(!pResultItemInfo) return DEFAULT_ERROR_ID;

		// º∫∞¯¿Œ ∞ÊøÏ∏∏ ∑πæÓ/ø…º«∆˜¿Œ∆Æ/ø…º«¿ª ∫Ÿ¿”
		stResultItem			= pItemMixInfo->m_stSuccItem;
		stResultItem.iRare		= pItemMixInfo->GetItemRare(pPC->GetItemMixInfo()->iRareProb, pPC->GetItemMixInfo()->iLv, MAX_ITEM_RARE);
		stResultItem.iOptPoint	= pItemMixInfo->GetOptPoint(pPC->GetItemMixInfo()->iOptProb, pPC->GetItemMixInfo()->iLv); 
		MakeItemOption(stResultItem.iItemID,stResultItem.iRare, &stResultItem, pResultItemInfo); 

		iAddItemMixExp = pItemMixInfo->GetSuccExp(pPC->GetItemMixInfo()->iLv);
	}
	else 
	{
		stResultItem			= pItemMixInfo->m_stFailItem;
		stResultItem.iRare		= 1;
		iAddItemMixExp = pItemMixInfo->GetFailExp(pPC->GetItemMixInfo()->iLv);;
	}

	//-------------------------------------------------------------------------------------
	// ∞·∞˙ª˝º∫æ∆¿Ã≈€

	DBPCItem	tResultItem = {0,};	
	if(stResultItem.iItemID)
	{
		// ø…º« ∫Ÿ¿Ã±‚
		if(pPC->ReserveContainerSlotItem(1, &stResultItem, &tResultItem) < 1)
		{
			return DEFAULT_ERROR_ID;
		}
	}

	//-------------------------------------------------------------------------------------
	// º∫∞¯¿ÃµÁ Ω«∆–µÁ ¿Á∑·æ∆¿Ã≈€ ªË¡¶ µ•¿Ã≈∏ ∏∏µÈ±‚
	for(int i=0; i<iNumOfMaterial; ++i)
	{
		tMaterialTrash[i].iContainerSlot.ContainerType = MaterialItemData[i].iContainerType;
		tMaterialTrash[i].iContainerSlot.SlotIndex = MaterialItemData[i].iContainerSlot;
		tMaterialTrash[i].iCount = MaterialItemData[i].iItemCount;

		if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash[i], &tNewMaterial[i]))
			return DEFAULT_ERROR_ID;
	}

	//-------------------------------------------------------------------------------------
	// º∫∞¯¿ÃµÁ Ω«∆–µÁ º˜∑√µµ ø√∏Æ±‚
	if(pPC->AddItemMixExp(iAddItemMixExp))
	{

		//// DB Sending
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return DEFAULT_ERROR_ID;

		pMsg->Init(ITEM_SD_MIX);
		*pMsg << pPC->GetUserID();
		*pMsg << pPC->GetCharID();
		*pMsg << (UINT8)bSuccess;
		*pMsg << pItemMixInfo->m_iMixID;
		*pMsg << iNumOfMaterial;
		pMsg->PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
		pMsg->PushBack(tMaterialTrash, sizeof(TRASH_ITEM)*iNumOfMaterial);
		pMsg->PushBack(&tResultItem, sizeof(DBPCItem));
		pMsg->PushBack(pPC->GetItemMixInfo(), sizeof(ITEMMIX_INFO));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return DEFAULT_ERROR_ID;
		}

		pPC->SetBlock();
	}
	else
		return DEFAULT_ERROR_ID;
	return 0;
}

void CPCMain::Proc_ITEM_DS_MIX(CPC* pPC, UINT8 iSuccessed, int iMixID, DBPCItem& tDBPCItem, UINT8 iNumOfMaterial, DBPCItem MaterialItem[], TRASH_ITEM tMaterialTrash[])
{
	// æ∆¿Ã≈€ ¡÷±‚
	int iCreateCount = tDBPCItem.ItemData.iStackCount;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem.ItemData.iItemID);
	if(pItemInfo)
	{
		CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType, (UINT8)tDBPCItem.ContainerInfo.SlotIndex);
		if(pItem)
		{
			// ∞ªΩ≈.
			if(pItem->GetItemNo() == tDBPCItem.ItemData.iItemNo)
			{	
				iCreateCount = iCreateCount - pItem->GetStackNow();
			}
		}

		if(pPC->SetItemInfo(&tDBPCItem))
		{
			if(pItemInfo->m_bCash)
			{
				LoggingUpgradeItem(pPC, &tDBPCItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM_CREATE, iCreateCount, NULL, iSuccessed, false, true);
			}
			else
			{
				LoggingUpgradeItem(pPC, &tDBPCItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::MIX_ITEM_CREATE, iCreateCount, NULL, iSuccessed, false, false);
			}
		}
	}

	// ¿Á∑·æ∆¿Ã≈€ ªË¡¶
			
	for(int i=0; i<iNumOfMaterial; ++i)
	{
		pPC->TrashItem(tMaterialTrash[i].iContainerSlot.ContainerType, tMaterialTrash[i].iContainerSlot.SlotIndex, tMaterialTrash[i].iCount);
		// ∑Œ±◊πÃ∞·
		CItemInfo* pMaterialItemInfo = GetItemInfoManager()->GetInfo(MaterialItem[i].ItemData.iItemID);
		if(!pMaterialItemInfo) continue;

		if(pMaterialItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MaterialItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_MIX_ITEM_MATERIAL, tMaterialTrash[i].iCount, NULL, iSuccessed, true, true);
		else
			LoggingUpgradeItem(pPC, &MaterialItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::MIX_ITEM_MATERIAL, tMaterialTrash[i].iCount, NULL, iSuccessed, true, false);
	}

	// ∫Ì∑∞«ÿ¡¶
	pPC->UnsetBlock();

	CONTAINER_ITEM stResult ;
	ZeroMemory(&stResult, sizeof(CONTAINER_ITEM));
	pPC->MakeContainerItem((CONTAINER_TYPE)tDBPCItem.ContainerInfo.ContainerType, (UINT8)tDBPCItem.ContainerInfo.SlotIndex, &stResult);
	SendPacket_ITEM_SC_MIX(pPC, 0, iSuccessed, iMixID, iNumOfMaterial , tMaterialTrash, &stResult);
}


GLOBAL_STRING_ID CPCMain::Proc_GAMBLE_CS_REQ(  CPC *pPC, int iGambleID, UINT8 iBettingCount, UINT8 iNumOfMaterial, TRASH_ITEM TrashItem[], 	
											 UINT8	iNumOfAutoSell, int iAutoSellRewardID[])
{
#if 0
	// remove by zjp 2008-10-06
	CGambleInfo *pGambleInfo = GetGambleManager()->GetInfo(iGambleID);
	if(!pGambleInfo )	return DEFAULT_ERROR_ID;
	if(!pGambleInfo->IsValid()) return DEFAULT_ERROR_ID;

#ifdef _USE_COOLTIME_SAVE
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(iGambleID);

	// mijin 20080707 ∞◊∫Ìæ∆¿Ã≈€ø°µµ ƒ≈∏¿” ¿˚øÎø‰√ª, ƒ≈∏¿” √º≈©
	if(!pPC->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;
#endif

	// ¿Œ∫•∫∞ ∫Ûƒ≠æ¯¿∏∏È Ω«∆–
	if(!pPC->CheckEmptySlotInInventory(1)) 
	{
		SC_ERROR("There is no EmptySlot In Some Inventory\n");
		return DEFAULT_ERROR_ID;
	}

	ITEM MaterialItem[MAX_GAMBLE_MATERIALS] = {0,};
	CItemInfo *pMaterialItemInfo[MAX_GAMBLE_MATERIALS]	= {0,}; // ¿Á∑· æ∆¿Ã≈€

	//----------------------------------------------------------------------------
	//	Material Item ø° ∞¸«— ¿€æ˜.

	//
	DBPCItem	tNewMaterial[MAX_GAMBLE_MATERIALS] = {0,	}; // ¿Á∑· ºˆ¡§
	for(int i=0; i <iNumOfMaterial; ++i)
	{
		// 1. Material Item ∞°¡Æø¿±‚
		if(TrashItem[i].iContainerSlot.ContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(TrashItem[i].iContainerSlot.ContainerType,TrashItem[i].iContainerSlot.SlotIndex, MaterialItem[i]);

		// 2. Material Item ¡∂∞« √º≈©
		if( MaterialItem[i].iItemNo == 0 || MaterialItem[i].iItemID == 0 || MaterialItem[i].iStackCount <= 0 ) return 11000012;
		pMaterialItemInfo[i] = GetItemInfoManager()->GetInfo(MaterialItem[i].iItemID);
		if(!pMaterialItemInfo[i]) return DEFAULT_ERROR_ID;
		if(!pGambleInfo->IsValidMaterialItem(iBettingCount, i, MaterialItem[i].iItemID, TrashItem[i].iCount)) return 11000012;
		if(MaterialItem[i].iStackCount < TrashItem[i].iCount) return 11000013;
		if(0 < pMaterialItemInfo[i]->m_iTimeType && 0 >= MaterialItem[i].iLifeTime) return DEFAULT_ERROR_ID;

		if(!pPC->MakeContainerSlotItemForTrash(1, &TrashItem[i], &tNewMaterial[i]))
		return DEFAULT_ERROR_ID;

	}

	//-------------------------------------------------------------------------------------
	// πË∆√√≥∏Æ

	// Result Itemø° ∞¸«— ¿€æ˜. √÷¥Î∑Œ ≥™ø√ºˆ ¿÷¥¬ æ∆¿Ã≈€¿« ∞πºˆ¥¬ 3∞≥
	GAMBLE_REWARD*	pRewardInfo[MAX_GAMBLE_BETTING] = {0,};

	UINT8			iNumOfItem = 0;
	ITEM			aryResultItem[MAX_GAMBLE_BETTING] = {0,};
	DBPCItem		aryResultDBItem[MAX_GAMBLE_BETTING] = {0,};

	UINT8			iNumOfEffect = 0;
	int				aryEffectID[MAX_GAMBLE_BETTING] = {0,};

	int				aryRewardID[MAX_GAMBLE_BETTING] = {0,};
	UINT8			aryRewardAutoSell[MAX_GAMBLE_BETTING] = {0,};
	__int64			iCurrEly = pPC->GetMoney();

	if(!pGambleInfo->GetReward(iBettingCount, pRewardInfo)) return false;
	for(int i = 0; i < iBettingCount ; ++i)
	{
		bool bAutoSell = false;
		for(int k = 0; k < iNumOfAutoSell; ++k)
		{
			if(pRewardInfo[i]->iRewardID == iAutoSellRewardID[k]) bAutoSell = true;
		}

		// ¿⁄µø»Ø±ﬁ¿Œ ∞ÊøÏ
		if(bAutoSell)
		{
			iCurrEly += pRewardInfo[i]->iEly;				
		}
		else
		{
			// æ∆¿Ã≈€(or µ∑) 
			if(pRewardInfo[i]->stItem.iItemID)
			{
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pRewardInfo[i]->stItem.iItemID);
				if(!pItemInfo) return DEFAULT_ERROR_ID;
				aryResultItem[iNumOfItem] = pRewardInfo[i]->stItem;
				MakeItemOption(aryResultItem[iNumOfItem].iItemID, aryResultItem[iNumOfItem].iRare, &aryResultItem[iNumOfItem],pItemInfo); 
					++iNumOfItem;
			}

			//¿Ã∆—∆Æ
			if(pRewardInfo[i]->iEffectID)
			{
				aryEffectID[iNumOfEffect] = pRewardInfo[i]->iEffectID;
				++iNumOfEffect;			
			}
		}
		aryRewardID[i] = pRewardInfo[i]->iRewardID;
	}


	if(pPC->ReserveContainerSlotItem(iNumOfItem, aryResultItem, aryResultDBItem) != iNumOfItem)
	{
		return DEFAULT_ERROR_ID;
	}

	// ¿Ã∆—∆Æ ¡÷±‚
	Effect(pPC, pPC, iNumOfEffect, aryEffectID, 0, 1);

	// µ∑¡÷±‚
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iCurrEly))			// 2008/01/25 by Hoony0109 - ø§∏Æ ∞À¡ı.
	{
		char szError[512] = {0,};
		sprintf(szError, "CPCMain::Proc_GAMBLE_CS_REQ -- if(UNSAFE_ELY(iRemainEly)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, iRemainEly = %d \n", pPC->GetName(), pPC->GetCharID(), iCurrEly);
		SC_ERROR(szError);
		return DEFAULT_ERROR_ID;
	}
#endif
	pPC->SetMoney(iCurrEly);

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(GAMBLE_SD_REQ);
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << iCurrEly;
	*pMsg << iNumOfMaterial;
	pMsg->PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
	*pMsg << iNumOfItem;
	pMsg->PushBack(aryResultDBItem, sizeof(DBPCItem)*iNumOfItem);

	//--------------------------------------------------------------- √ﬂ∞°¡§∫∏
	pMsg->PushBack(TrashItem, sizeof(TRASH_ITEM)*iNumOfMaterial);
	*pMsg << pGambleInfo->m_iGambleID;
	*pMsg << iBettingCount;
	pMsg->PushBack(aryRewardID, sizeof(int)*iBettingCount);
	pMsg->PushBack(aryRewardAutoSell, sizeof(UINT8)*iBettingCount);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}

	pPC->SetBlock();

	return 0;
#else
	// add by zjp 2008-10-06
	CGambleInfo *pGambleInfo = GetGambleManager()->GetInfo(iGambleID);
	if(!pGambleInfo )	return DEFAULT_ERROR_ID;
	if(!pGambleInfo->IsValid()) return DEFAULT_ERROR_ID;

#ifdef _USE_COOLTIME_SAVE
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(iGambleID);

	// mijin 20080707 ∞◊∫Ìæ∆¿Ã≈€ø°µµ ƒ≈∏¿” ¿˚øÎø‰√ª, ƒ≈∏¿” √º≈©
	if(!pPC->CheckCoolTime(pInfo->m_iCoolTimeID)) return ErrCheckCoolTime;
#endif

	// ¿Œ∫•∫∞ ∫Ûƒ≠æ¯¿∏∏È Ω«∆–
	if (!pPC->CheckEmptySlot(INVENTORY_EQUIP, pGambleInfo->m_iCheckNumOfEquip)
		|| !pPC->CheckEmptySlot(INVENTORY_CONSUME, pGambleInfo->m_iCheckNumOfConsume)
		|| !pPC->CheckEmptySlot(INVENTORY_ETC, pGambleInfo->m_iCheckNumOfEtc)
		|| !pPC->CheckEmptySlot(INVENTORY_EVENT, pGambleInfo->m_iCheckNumOfQuest)
		|| !pPC->CheckEmptySlot(INVENTORY_PET, pGambleInfo->m_iCheckNumOfPet))
	{
		SC_ERROR("There is no EmptySlot In Some Inventory\n");
		return DEFAULT_ERROR_ID;
	}

	ITEM MaterialItem[MAX_GAMBLE_MATERIALS] = {0,};
	CItemInfo *pMaterialItemInfo[MAX_GAMBLE_MATERIALS]	= {0,}; // ¿Á∑· æ∆¿Ã≈€

	//----------------------------------------------------------------------------
	//	Material Item ø° ∞¸«— ¿€æ˜.

	//
	DBPCItem	tNewMaterial[MAX_GAMBLE_MATERIALS] = {0,	}; // ¿Á∑· ºˆ¡§
	for(int i=0; i <iNumOfMaterial; ++i)
	{
		// 1. Material Item ∞°¡Æø¿±‚
		if(TrashItem[i].iContainerSlot.ContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(TrashItem[i].iContainerSlot.ContainerType,TrashItem[i].iContainerSlot.SlotIndex, MaterialItem[i]);

		// 2. Material Item ¡∂∞« √º≈©
		if( MaterialItem[i].iItemNo == 0 || MaterialItem[i].iItemID == 0 || MaterialItem[i].iStackCount <= 0 ) return 11000012;
		pMaterialItemInfo[i] = GetItemInfoManager()->GetInfo(MaterialItem[i].iItemID);
		if(!pMaterialItemInfo[i]) return DEFAULT_ERROR_ID;
		if(!pGambleInfo->IsValidMaterialItem(iBettingCount, i, MaterialItem[i].iItemID, TrashItem[i].iCount)) return 11000012;
		if(MaterialItem[i].iStackCount < TrashItem[i].iCount) return 11000013;
		if(0 < pMaterialItemInfo[i]->m_iTimeType && 0 >= MaterialItem[i].iLifeTime) return DEFAULT_ERROR_ID;

		if(!pPC->MakeContainerSlotItemForTrash(1, &TrashItem[i], &tNewMaterial[i]))
		return DEFAULT_ERROR_ID;

	}

	//-------------------------------------------------------------------------------------
	// πË∆√√≥∏Æ

	// Result Itemø° ∞¸«— ¿€æ˜. √÷¥Î∑Œ ≥™ø√ºˆ ¿÷¥¬ æ∆¿Ã≈€¿« ∞πºˆ¥¬ 3∞≥
	GAMBLE_REWARD*	pRewardInfo[MAX_GAMBLE_BETTING] = {0,};

	UINT8			iNumOfItem = 0;
#if 0
	ITEM			aryResultItem[MAX_GAMBLE_BETTING] = {0,};
	DBPCItem		aryResultDBItem[MAX_GAMBLE_BETTING] = {0,};
#else
	ITEM			aryResultItem[MAX_GAMBLE_REWORD_ITEM] = {0,};
	DBPCItem		aryResultDBItem[MAX_GAMBLE_REWORD_ITEM] = {0,};
#endif

	UINT8			iNumOfEffect = 0;
	int				aryEffectID[MAX_GAMBLE_BETTING] = {0,};

	int				aryRewardID[MAX_GAMBLE_BETTING] = {0,};
	UINT8			aryRewardAutoSell[MAX_GAMBLE_BETTING] = {0,};
	__int64			iCurrEly = pPC->GetMoney();

	if(!pGambleInfo->GetReward(iBettingCount, pRewardInfo))
		return false;
	if (pRewardInfo == NULL)
		return false;
	for(int i = 0; i < iBettingCount ; ++i)
	{
		bool bAutoSell = false;
		for(int k = 0; k < iNumOfAutoSell; ++k)
		{
			if(pRewardInfo[i]->iRewardID == iAutoSellRewardID[k]) bAutoSell = true;
		}

		// ¿⁄µø»Ø±ﬁ¿Œ ∞ÊøÏ
		if(bAutoSell)
		{
			iCurrEly += pRewardInfo[i]->iEly;				
		}
		else
		{
			// æ∆¿Ã≈€(or µ∑) 
			for (int m = 0; m < sizeof(pRewardInfo[i]->stItem)/sizeof(pRewardInfo[i]->stItem[0]); ++m)
			{
				if (iNumOfItem >= sizeof(pRewardInfo[i]->stItem)/sizeof(pRewardInfo[i]->stItem[0]))
					return false;
				if(pRewardInfo[i]->stItem[m].iItemID)
				{
					CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(pRewardInfo[i]->stItem[m].iItemID);
					if(!pItemInfo) return DEFAULT_ERROR_ID;
					aryResultItem[iNumOfItem] = pRewardInfo[i]->stItem[m];
					MakeItemOption(aryResultItem[iNumOfItem].iItemID, aryResultItem[iNumOfItem].iRare, &aryResultItem[iNumOfItem],pItemInfo); 
						++iNumOfItem;
				}
			}
			//¿Ã∆—∆Æ
			if(pRewardInfo[i]->iEffectID)
			{
				aryEffectID[iNumOfEffect] = pRewardInfo[i]->iEffectID;
				++iNumOfEffect;			
			}
		}
		aryRewardID[i] = pRewardInfo[i]->iRewardID;
	}


	if(pPC->ReserveContainerSlotItem(iNumOfItem, aryResultItem, aryResultDBItem) != iNumOfItem)
	{
		return DEFAULT_ERROR_ID;
	}

	// ¿Ã∆—∆Æ ¡÷±‚
	Effect(pPC, pPC, iNumOfEffect, aryEffectID, 0, 1);

	// µ∑¡÷±‚
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iCurrEly))			// 2008/01/25 by Hoony0109 - ø§∏Æ ∞À¡ı.
	{
		char szError[512] = {0,};
		sprintf(szError, "CPCMain::Proc_GAMBLE_CS_REQ -- if(UNSAFE_ELY(iRemainEly)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], byGType = %d, iRemainEly = %d \n", pPC->GetName(), pPC->GetCharID(), iCurrEly);
		SC_ERROR(szError);
		return DEFAULT_ERROR_ID;
	}
#endif
	pPC->SetMoney(iCurrEly);

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(GAMBLE_SD_REQ);
	*pMsg << pPC->GetUserID();
	*pMsg << pPC->GetCharID();
	*pMsg << iCurrEly;
	*pMsg << iNumOfMaterial;
	pMsg->PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);
	*pMsg << iNumOfItem;
	pMsg->PushBack(aryResultDBItem, sizeof(DBPCItem)*iNumOfItem);

	//--------------------------------------------------------------- √ﬂ∞°¡§∫∏
	pMsg->PushBack(TrashItem, sizeof(TRASH_ITEM)*iNumOfMaterial);
	*pMsg << pGambleInfo->m_iGambleID;
	*pMsg << iBettingCount;
	pMsg->PushBack(aryRewardID, sizeof(int)*iBettingCount);
	pMsg->PushBack(aryRewardAutoSell, sizeof(UINT8)*iBettingCount);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}

	pPC->SetBlock();

	return 0;
#endif
}

// ∞∑∫Ì ∞·∞˙
bool CPCMain::Proc_GAMBLE_DS_REQ(CPC* pPC, UINT8 iNumOfItem, DBPCItem tDBPCItem[], UINT8 iNumOfMaterial,DBPCItem DBTrashItem[], TRASH_ITEM tTrashItem[])
{
	// æ∆¿Ã≈€ ¡÷±‚
	for(int i = 0; i < iNumOfItem; ++i)
	{
		int iCreateCount = tDBPCItem[i].ItemData.iStackCount;

		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tDBPCItem[i].ItemData.iItemID);
		if(pItemInfo)
		{
			CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tDBPCItem[i].ContainerInfo.ContainerType, (UINT8)tDBPCItem[i].ContainerInfo.SlotIndex);
			if(pItem)
			{
				// ∞ªΩ≈.
				if(pItem->GetItemNo() == tDBPCItem[i].ItemData.iItemNo)
				{	
					iCreateCount = iCreateCount - pItem->GetStackNow();
				}
			}

#ifdef __EVENT_LOG
			Logging_Event(pPC, &pItemInfo->m_EventCheck, iCreateCount);
#endif

			if(pPC->SetItemInfo(&tDBPCItem[i]))
			{
				if(pItemInfo->m_bCash)
				{
					LoggingUpgradeItem(pPC, &tDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GAMBLING_ITEM_CREATE, iCreateCount, NULL, true, false, true);
				}
				else
				{
					LoggingUpgradeItem(pPC, &tDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GAMBLING_ITEM_CREATE, iCreateCount, NULL, true, false, false);
				}
			}
		}
	}
	

	// º“∏∏∂¿Ã≈€ ªË¡¶ «‡¿ß
	for(int i = 0; i < iNumOfMaterial; ++i)
	{
		CItemInfo *pUseItemInfo = GetItemInfoManager()->GetInfo(DBTrashItem[i].ItemData.iItemID);
		if(!pUseItemInfo) return false;
	
		if(pPC->TrashItem(tTrashItem[i].iContainerSlot.ContainerType, tTrashItem[i].iContainerSlot.SlotIndex,tTrashItem[i].iCount))
		{
			// ƒ≥Ω¨æ∆¿Ã≈€ ∆ƒ±´ ∞°¥…«œµµ∑œ º≥¡§ 2007/01/16
			if(pUseItemInfo->m_bCash) 
			{
				LoggingUpgradeItem(pPC, &DBTrashItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GAMBLING_ITEM_MATERIAL, tTrashItem[i].iCount, NULL, true, true,true);	
			}
			else if(pUseItemInfo->m_bLog) // ¿œπ›æ∆¿Ã≈€¿Œ ∞ÊøÏ¥¬ ∑Œ±◊∏¶ ±‚∑œ «ÿæﬂ «œ¥¬ ∞ÊøÏ∏∏ true ∑Œ ≥—æÓø»
			{
				LoggingUpgradeItem(pPC, &DBTrashItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GAMBLING_ITEM_MATERIAL, tTrashItem[i].iCount, NULL, true, true,false);
			}
		}
	}

	return true;
}
// {{{ add by zjp 2008-09-04

GLOBAL_STRING_ID CPCMain::Proc_ITEM_CS_EFFECTUPGRADE( CPC *pPC, int iUpgradeID, 
											   CONTAINER_TYPE iMainContainerType, UINT8 iMainContainerSlot, ITEMNO iMainItemNo, 
											   UINT8 iNumOfMaterial, MATERIAL_DATA MaterialItemData[])
{
	// ÃÌº”¥˙¬Î
	EFFECTITEMINFO*		pInfo		= GetEffectItemInfoList()->Find(iUpgradeID);
	if (!pInfo)			return DEFAULT_ERROR_ID;

	CItem*				pMainItem		= NULL;
	DBPCItem			MainItem		= {0,};
	CItemInfo*			pMainItemInfo	= NULL;
	ITEM				MaterialItem[MAX_ITEM_UPGRADE_MATERIALS] = {0,};
	CItemInfo*			pResultItemInfo		= NULL;
	CItemInfo*			pMaterialItemInfo[MAX_ITEM_UPGRADE_MATERIALS]	= {0,};

	// 1. Main Item
	// ¥”∞¸π¸»°µ¿æﬂ–≈œ¢
	if( iMainContainerType >= FIGURE_EQUIP) return 10000031;
	pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &MainItem);
	pMainItem = pPC->GetItem(iMainContainerType, iMainContainerSlot);
	if(!pMainItem) return false;

	// ºÏ≤Èµ¿æﬂµƒ Ù–‘
	if( pMainItem->GetItemNo() == 0 || pMainItem->GetItemID() == 0 || pMainItem->GetStackNow() < 1 )	return 10000001;
	if( pMainItem->GetItemID() != pInfo->uiItemID ) return 11000011;

	pMainItemInfo = GetItemInfoManager()->GetInfo(pMainItem->GetItemID());
	if(!pMainItemInfo)  return 10000001;
	if( pMainItemInfo->m_Type != ITEM_TYPE_FIGURE) return  10000001;

	// ºÏ≤ÈMaterial item
	for(int i=0; i <iNumOfMaterial; ++i)
	{
		// 1. »°Material Item
		if(MaterialItemData[i].iContainerType >= FIGURE_EQUIP) return 10000031;
		pPC->MakeItem(MaterialItemData[i].iContainerType,MaterialItemData[i].iContainerSlot, MaterialItem[i]);

		// 2. ºÏ≤ÈMaterial Item
		if( MaterialItem[i].iItemNo == 0 || MaterialItem[i].iItemID == 0 || MaterialItem[i].iStackCount <= 0 ) return 11000012;
		pMaterialItemInfo[i] = GetItemInfoManager()->GetInfo(MaterialItem[i].iItemID);
		if(!pMaterialItemInfo[i]) return DEFAULT_ERROR_ID;
		if (pInfo->uiMaterialID != MaterialItem[i].iItemID)		return 11000012;		// ≤ƒ¡œ «∑Ò’˝»∑
		if(MaterialItem[i].iStackCount < MaterialItemData[i].iItemCount) return 11000013;
		if(0 < pMaterialItemInfo[i]->m_iTimeType && 0 >= MaterialItem[i].iLifeTime) return DEFAULT_ERROR_ID;
	}

	int		iMaxProb	= pInfo->result[0].iChance + pInfo->result[1].iChance + pInfo->result[2].iChance + pInfo->result[3].iChance;

	if (iMaxProb <= 0)		return DEFAULT_ERROR_ID;
	// ºÏ≤ÈŒÔ∆∑“—æ≠ÕÍ±œ
	bool bSuccess = false;
	int	iSelect		= 0;
	
	int iRandValue		= GetRandom(100);
	if (iRandValue < pInfo->iChance)
	{
		// ¥”4∏ˆΩ·π˚÷–—°≥ˆ“ª∏ˆ
		iRandValue		= GetRandom(iMaxProb);
		for (iSelect = 0; iSelect < sizeof(pInfo->result)/sizeof(pInfo->result[0]); ++iSelect)
		{
			if (iRandValue < pInfo->result[iSelect].iChance)
				break;
			iRandValue	= iRandValue - pInfo->result[iSelect].iChance;
		}
		bSuccess	= true;		// ≥…π¶
	}


	UINT8		iMainDel = 0; // 0: ªË¡¶ æ∆¥‘ 1: ªË¡¶
	DBPCItem	tNewMain = {0,};
	DBPCItem	tNewMaterial[MAX_ITEM_UPGRADE_MATERIALS] = {0,	}; // ¿Á∑· ºˆ¡§
	TRASH_ITEM	tMaterialTrash[MAX_ITEM_UPGRADE_MATERIALS] = {CONTAINER_TYPE_INVALID,0,0,};

	if(bSuccess)
	{
		// ø€≥˝ π”√µƒ≤ƒ¡œ
		for(int i=0; i<iNumOfMaterial; ++i)
		{
			tMaterialTrash[i].iContainerSlot.ContainerType = MaterialItemData[i].iContainerType;
			tMaterialTrash[i].iContainerSlot.SlotIndex = MaterialItemData[i].iContainerSlot;
			tMaterialTrash[i].iCount = MaterialItemData[i].iItemCount;

			if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash[i], &tNewMaterial[i]))
				return DEFAULT_ERROR_ID;
		}

		for(int i=0; i<iNumOfMaterial; ++i)
		{
			pPC->TrashItem(tMaterialTrash[i].iContainerSlot.ContainerType, tMaterialTrash[i].iContainerSlot.SlotIndex, tMaterialTrash[i].iCount);
			SendPacket_TRASH(pPC, 1, &tMaterialTrash[i]);
			if(pMaterialItemInfo[i]->m_bCash)
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, true, true, true);
			else
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, true, true, false);
		}

		// …Ë÷√≥…–¬µƒid
		pMainItem->SetItemID( pInfo->result[iSelect].iProperID );
		// For DB
		pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);
		// For Client
		CONTAINER_ITEM tNewClientItem = {(CONTAINER_TYPE)iMainContainerType,iMainContainerSlot,0,};
		pMainItem->MakeITEM(&tNewClientItem.Item);

		// SendPacket
		SendPacket_CONTAINER_INFO(pPC, &tNewClientItem);
		SendPacket_ITEM_SC_EFFECTUPGRADE(pPC, 0, pInfo->uiUpgradeID, 1);
		if(pMainItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, 1, NULL, true, false,true);
		else
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, 1, NULL, true, false,false);

	}
	else
	{
		// ŒÔ∆∑∫Õ≤ƒ¡œ∂º±ªÀªµ

		GLOBAL_STRING_ID iErrorMsg = 11000023;
		// For DB
		pPC->MakeContainerDBItem(iMainContainerType, iMainContainerSlot, &tNewMain);
		TRASH_ITEM tMainTrash = {iMainContainerType, iMainContainerSlot, 1};
		iMainDel = 1;
		pPC->TrashItem(tMainTrash.iContainerSlot.ContainerType, tMainTrash.iContainerSlot.SlotIndex, tMainTrash.iCount);
		SendPacket_TRASH(pPC,1, &tMainTrash);
		if(pMainItemInfo->m_bCash)
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMainTrash.iCount, NULL, false, true, true);
		else
			LoggingUpgradeItem(pPC, &MainItem.ItemData, COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMainTrash.iCount, NULL, false, true,false);

		for(int i=0; i<iNumOfMaterial; ++i)
		{
			tMaterialTrash[i].iContainerSlot.ContainerType = MaterialItemData[i].iContainerType;
			tMaterialTrash[i].iContainerSlot.SlotIndex = MaterialItemData[i].iContainerSlot;
			tMaterialTrash[i].iCount = MaterialItemData[i].iItemCount;

			if(!pPC->MakeContainerSlotItemForTrash(1, &tMaterialTrash[i], &tNewMaterial[i]))
				return DEFAULT_ERROR_ID;
		}

		for(int i=0; i<iNumOfMaterial; ++i)
		{
			pPC->TrashItem(tMaterialTrash[i].iContainerSlot.ContainerType, tMaterialTrash[i].iContainerSlot.SlotIndex, tMaterialTrash[i].iCount);
			SendPacket_TRASH(pPC, 1, &tMaterialTrash[i]);	
			if(pMaterialItemInfo[i]->m_bCash)
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, false, true, true);
			else
				LoggingUpgradeItem(pPC, &MaterialItem[i], COSPPacket4Log::LOGTYPE_ITEM::UPGRADE_ITEM, tMaterialTrash[i].iCount, NULL, false, true,false);
		}

		SendPacket_ITEM_SC_EFFECTUPGRADE(pPC, iErrorMsg, pInfo->uiUpgradeID, 1);
	}	

	//// DB Sending
	CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return DEFAULT_ERROR_ID;

	pMsg->Init(ITEM_SD_UPGRADE);
	*pMsg << pPC->GetCharID();
	*pMsg << (UINT8)iMainDel;
	pMsg->PushBack(&tNewMain, sizeof(DBPCItem));	
	*pMsg << iNumOfMaterial;
	pMsg->PushBack(tNewMaterial, sizeof(DBPCItem)*iNumOfMaterial);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg))
	{
		GetDBJobQueueEx()->Free(pMsg);
		return DEFAULT_ERROR_ID;
	}

	return 0;
}

void CPCMain::SendPacket_ITEM_SC_EFFECTUPGRADE(CPC *pPC, GLOBAL_STRING_ID ErrorID, int iUpgradeID, UINT8 iUpgraded )
{
	CPacketComposer packet(ITEM_SC_EFFECTUPGRADE);
	packet.PushBack(pPC->GetGUID());
	packet.PushBack(iUpgraded);
	packet.PushBack(ErrorID);
	packet.PushBack(iUpgradeID);
	SENDPACKET2(pPC, packet);

	UINT64 uiAction = ACTION_STOP;
	GOB_SEQ_INDEX eSeqIndex = GOB_SEQ_NULL;

	if(iUpgraded && ErrorID)
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_FAILED;
	}
	else if(iUpgraded && !ErrorID)
	{
		uiAction = ACTION_ENCHANT_RESULT;
		eSeqIndex = GOB_SEQ_ENCHANT_SUCCESSED;
	}

	if( pPC->GetCoordPhysics()->IsActionChange(uiAction) )
	{
		pPC->SetRevAttackIndex(eSeqIndex);
		pPC->SetAction(uiAction);
	}
}


	//	2008£≠10£≠14 ∏¯ÕÊº“≤÷ø‚ÃÌº”ŒÔ∆∑
int CPCMain::SDAddItem(CPC *pPC, ITEMID itemID, UINT16 uCount, int nLevel, size_t sIndex)
{
	if (itemID != 0)
	{
		if (uCount > 1)
		{
			return DEFAULT_ERROR_ID;
		}
		ITEM				tItemPack		= {0,}; // ∑Á∆√ æ∆¿Ã≈€
		DBPCItem			tContainerItem	= {0,}; // ∞·∞˙ µ∫Òµ•¿Ã≈∏

		CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(itemID);
		if(!pItemInfo) return DEFAULT_ERROR_ID;

		CGambleItemManagerCH *pItemManager = CGambleItemManagerCH::Instance();
		CGambleItemCollection *pCol = pItemManager->GetItemCollection(nLevel);
		if (pCol != NULL)
		{
			t_Gamble_Item *pItem = pCol->GetItem(sIndex);
			if (pItem != NULL)
			{
				tItemPack.iItemID	= pItemInfo->m_iItemID;
				tItemPack.iLifeTime = pItemInfo->m_iLifeTime;
				if (pItem->nRareLimit != 0)
				{
					tItemPack.iRare		= pItem->nRareLimit;
				}
				else
				{
					tItemPack.iRare		= pItemInfo->m_iRare;
				}
				if (pItem->nCount != 0)
				{
					tItemPack.iStackCount = pItem->nCount;
				}
				else
				{
					tItemPack.iStackCount = 1;
				}
				if (pItem->nOptMax != 0 && pItem->nOptMin != 0)
				{
					if (pItem->nOptMax >= pItem->nOptMin)
					{
						int nDif = pItem->nOptMax - pItem->nOptMin;
						if (nDif == 0)
						{
							tItemPack.iOptPoint = pItem->nOptMin;
						}
						else
						{
							int nOpt = rand() % nDif;
							tItemPack.iOptPoint = pItem->nOptMin + nOpt;
						}
					}
					else
					{
						tItemPack.iOptPoint = pItemInfo->GetOptPoint();
					}
				}
				else
				{
					tItemPack.iOptPoint = pItemInfo->GetOptPoint();
				}
			
			}
			else
			{
				tItemPack.iItemID	= pItemInfo->m_iItemID;
				tItemPack.iLifeTime = pItemInfo->m_iLifeTime;
				tItemPack.iRare		= pItemInfo->m_iRare;
				tItemPack.iStackCount = 1;
				tItemPack.iOptPoint = pItemInfo->GetOptPoint();
			}
		}
		else
		{
			tItemPack.iItemID	= pItemInfo->m_iItemID;
			tItemPack.iLifeTime = pItemInfo->m_iLifeTime;
			tItemPack.iRare		= pItemInfo->m_iRare;
			tItemPack.iStackCount = 1;
			tItemPack.iOptPoint = pItemInfo->GetOptPoint();
		}
		
		if (!MakeItemOption(pItemInfo->m_iItemID, tItemPack.iRare, &tItemPack, pItemInfo))
		{
			return DEFAULT_ERROR_ID;
		}

		int iRealTargetCount = pPC->ReserveContainerSlotItem(1, &tItemPack, &tContainerItem);
		
		if( iRealTargetCount  <= 0 ) return ErrInvalidItem; // ∫ÛΩΩ∑‘¿Ã æ¯∞≈≥™ ¥Ÿ∏• ¿Ã¿Ø∑Œ DBPCItem¿ª ∏∏µÈ¡ˆ ∏¯«— ∞ÊøÏ

		//// DB Sending
		CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
		if(!pMsg) return ErrPostDBJob;

		pMsg->Init(ITEM_SD_ADD_ITEM);
		*pMsg << pPC->GetCharID();
		*pMsg << pPC->GetUserID();
		pMsg->PushBack(&tContainerItem, sizeof(DBPCItem));	

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
			return ErrPostDBJob;
		}
	}
	return 0;
}
int CPCMain::DSAddItem(CPC *pPC, DBPCItem* tContainerItem)
{
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tContainerItem->ItemData.iItemID);
	if(pItemInfo)
	{
		int iCreateCount = tContainerItem->ItemData.iStackCount;
		CItem *pItem = pPC->GetItem((CONTAINER_TYPE)tContainerItem->ContainerInfo.ContainerType, (UINT8)tContainerItem->ContainerInfo.SlotIndex);
		if(pItem)
		{
			// ∞ªΩ≈.
			if(pItem->GetItemNo() == tContainerItem->ItemData.iItemNo)
			{	
				iCreateCount = iCreateCount - pItem->GetStackNow();
			}
		}

		if(pItemInfo->m_bLog)
		{
			//LoggingCreateItem(pc, tContainerItem->ItemData, ITEM_CREATE_TYPE_LOOTING ,iCreateCount);
			Logging_Item(pPC, &tContainerItem->ItemData, COSPPacket4Log::LOGTYPE_ITEM::LOOTING_PRIORITY ,iCreateCount);
		}

#ifdef __EVENT_LOG
		// EventLoging
		Logging_Event(pPC, &pItemInfo->m_EventCheck, iCreateCount);
#endif

		if(pPC->SetItemInfo(tContainerItem))
		{
			// æ∆¿Ã≈€ ∆–≈∂ ∫∏≥ª±‚
			SendContainerSlotItemInfo(pPC,(CONTAINER_TYPE)tContainerItem->ContainerInfo.ContainerType, tContainerItem->ContainerInfo.SlotIndex);
		}
	}
	return 0;
}

void CPCMain::SendPacket_SD_GetPetDetail(CPC* pPC)
{
	//	º”‘ÿµ⁄“ª∏ˆ≥ËŒÔ
	CItem* pItem1 = pPC->GetItem(FIGURE_PET, PET_SLOT_EQUIP);
	if(pItem1)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem1->GetItemID());
		if (pItemInfo == NULL)
		{
			return ;
		}
		if (pItemInfo->m_uIsOldPet == 0)		//	»Áπ˚ «¿œ≥ËŒÔ£¨ƒ«√¥÷±Ω”¥”LDT¿Ô√Ê∂¡»°≥ËŒÔ–≈œ¢
		{
			CPCMain::AddPetFromLDT(pPC, pItem1, PET_SLOT_EQUIP);
		}
		else
		{
			CDBJobMsg* pMsg1 = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg1) return;
			pMsg1->Init(ITEM_SD_GET_PET_DETAIL);
			pMsg1->PushBack(pItem1->GetItemNo());
			pMsg1->PushBack(pPC->GetUserID());
			pMsg1->PushBack(pPC->GetCharID());
			UINT8 uSlotIndex = (UINT8)PET_SLOT_EQUIP;
			*pMsg1 << uSlotIndex;
			*pMsg1 << pItemInfo->m_iItemID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg1))
			{
				GetDBJobQueueEx()->Free(pMsg1);
			}
		}
	}

	//	º”‘ÿµ⁄∂˛∏ˆ≥ËŒÔ
	CItem* pItem2 = pPC->GetItem(FIGURE_PET, PET_SLOT_EQUIP_SECOND);
	if(pItem2)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem2->GetItemID());
		if (pItemInfo == NULL)
		{
			return ;
		}
		if (pItemInfo->m_uIsOldPet == 0)		//	»Áπ˚ «¿œ≥ËŒÔ£¨ƒ«√¥÷±Ω”¥”LDT¿Ô√Ê∂¡»°≥ËŒÔ–≈œ¢
		{
			CPCMain::AddPetFromLDT(pPC, pItem2, PET_SLOT_EQUIP_SECOND);
		}
		else
		{
			CDBJobMsg* pMsg2 = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg2) return;
			pMsg2->Init(ITEM_SD_GET_PET_DETAIL);
			pMsg2->PushBack(pItem2->GetItemNo());
			pMsg2->PushBack(pPC->GetUserID());
			pMsg2->PushBack(pPC->GetCharID());
			UINT8 uSlotIndex = (UINT8)PET_SLOT_EQUIP_SECOND;
			*pMsg2 << uSlotIndex;
			*pMsg2 << pItemInfo->m_iItemID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg2)) 
			{
				GetDBJobQueueEx()->Free(pMsg2);
			}
		}
	}
	//	º”‘ÿµ⁄»˝∏ˆ≥ËŒÔ
	CItem* pItem3 = pPC->GetItem(FIGURE_PET, PET_SLOT_EQUIP_THIRD);
	if(pItem3)
	{
		CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem3->GetItemID());
		if (pItemInfo == NULL)
		{
			return ;
		}
		if (pItemInfo->m_uIsOldPet == 0)		//	»Áπ˚ «¿œ≥ËŒÔ£¨ƒ«√¥÷±Ω”¥”LDT¿Ô√Ê∂¡»°≥ËŒÔ–≈œ¢
		{
			CPCMain::AddPetFromLDT(pPC, pItem3, PET_SLOT_EQUIP_THIRD);
		}
		else
		{
			CDBJobMsg* pMsg3 = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg3) return;
			pMsg3->Init(ITEM_SD_GET_PET_DETAIL);
			pMsg3->PushBack(pItem3->GetItemNo());
			pMsg3->PushBack(pPC->GetUserID());
			pMsg3->PushBack(pPC->GetCharID());
			UINT8 uSlotIndex = (UINT8)PET_SLOT_EQUIP_THIRD;
			*pMsg3 << uSlotIndex;
			*pMsg3 << pItemInfo->m_iItemID;
			if(!GetDBJobQueueEx()->AddDBJob(pMsg3))
			{
				GetDBJobQueueEx()->Free(pMsg3);
			}
		}
	}
}

void CPCMain::SendPacket_SD_RemovePetDetail(ITEMNO& iItemNo)
{
	if (iItemNo == 0)
		return;

	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;

	pMsg->Init(ITEM_SD_REMOVE_PET_DETAIL);
	pMsg->PushBack(iItemNo);

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::SendPacket_SD_SetPetDetail(ITEMNO& iItemNo, t_PetAttr_Info& info)
{
	if (iItemNo == 0)
		return;

	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;

	pMsg->Init(ITEM_SD_SET_PET_DETAIL);
	pMsg->PushBack(iItemNo);
	pMsg->PushBack(&info, sizeof(info));

	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

void CPCMain::AddPetFromLDT(CPC *pPC, CItem* pItem, UINT8 uSlotIndex)
{
	if (pPC == NULL || pItem == NULL)
	{
		return ;
	}

	ITEMNO itemNo = pItem->GetItemNo();
	ITEMID itemID = pItem->GetItemID();
	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(itemID);
	if (pItemInfo == NULL)
	{
		return ;
	}

	CPet *pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet != NULL)	//	∏√≥ËŒÔ“—æ≠±ªÃÌº”£¨ƒ«√¥≤ª”√‘ŸÃÌº”≥ËŒÔ
	{
		return ;
	}

	t_Pet_Attr petAttr;
	memset(&petAttr, 0, sizeof(petAttr));
	petAttr.m_ePetStatus = enum_pet_playing;
	//petAttr.m_ePetType
	//petAttr.m_nHp	
	petAttr.m_itemID = itemID;
	petAttr.m_ItemNo = itemNo;
	petAttr.m_nExp	 = pItem->GetItemExp();
	petAttr.m_nLevel = pItemInfo->GetLevel();
	//petAttr.m_nMoney
	//petAttr.m_nShopInServerID
	petAttr.m_nSlotIndex = uSlotIndex;
	petAttr.m_nSp	= pItem->GetItemSP();
	//petAttr.m_nSSp
	memcpy(petAttr.m_szName, pItemInfo->m_strItemName, LEN_NAME);

	if (false == pPC->GetPetManager().AddPet(petAttr))
	{
		//SZ_ERROR("");
		return ;
	}
	//	∏¯≥ËŒÔÃÌº”≥ËŒÔººƒ‹
	pPet = pPC->GetPetManager().GetPet(itemNo);
	if (pPet == NULL)
	{
		return ;
	}
	for (UINT8 uIndex = 0; uIndex < MAX_ITEM_SKILL; ++uIndex)
	{
		ITEM_SKILL itemSkill = pItemInfo->m_arrItemSkill[uIndex];
		if (itemSkill.iSkillID != 0)
		{
			t_Pet_Skill petSkill;
			petSkill.nSkillID		= itemSkill.iSkillID;
			petSkill.nSkillLevel	= itemSkill.iSkillLv;
			pPet->AddSkill(petSkill);
		}
	}

	//t_PetAttr_Info petInfoToClient;
	//memset(&petInfoToClient, 0, sizeof(petInfoToClient));
	//petInfoToClient.exp = petAttr.m_nExp;
	//petInfoToClient.hp	= petAttr.m_nHp;
	//petInfoToClient.lv	= petAttr.m_nLevel;
	//petInfoToClient.sp	= petAttr.m_nSp;
	//petInfoToClient.ssp	= petAttr.m_nSSp;
	//memcpy(petInfoToClient.szPetName, petAttr.m_szName, sizeof(petInfoToClient.szPetName));
	//petInfoToClient.uPetStatus = petAttr.m_ePetStatus;
	//petInfoToClient.uStayServerID = petAttr.m_nShopInServerID;

	////	œÚøÕªß∂À∑¢ÀÕ ˝æ›∞¸
	//CPacketComposer packet(PET_SC_GET_INFO);
	//packet << uSlotIndex;
	//packet << itemNo;
	//packet.PushBack(&petInfoToClient, sizeof(petInfoToClient));

	//t_Pet_Skill_To_Client petSkillToClient[4];
	//memset(petSkillToClient, 0, sizeof(petSkillToClient));
	//int nSkillCountToClient = 0;

	//for (size_t sIndex = 0; sIndex < pPet->GetSkillCount(); ++sIndex)
	//{
	//	t_Pet_Skill petSkillTemp;
	//	memset(&petSkillTemp, 0, sizeof(petSkillTemp));

	//	bool bRes = pPet->GetSkill(sIndex, petSkillTemp);
	//	if (!bRes)
	//	{
	//		break;
	//	}
	//	petSkillToClient[nSkillCountToClient].nSkillID	= petSkillTemp.nSkillID;
	//	petSkillToClient[nSkillCountToClient].nLevel	= petSkillTemp.nSkillLevel;
	//	nSkillCountToClient++;
	//	if (nSkillCountToClient >= 4)
	//	{
	//		break;
	//	}
	//}
	//packet << nSkillCountToClient;
	//packet.PushBack(petSkillToClient, sizeof(petSkillToClient[0]) * nSkillCountToClient);

	//SENDPACKET2(pPC, packet);


	////	π„≤•∏¯±µƒÕÊº“£¨µ±«∞≥ËŒÔµƒ–≈œ¢
	//CPacketComposer packetPetAttrToClient(PET_SC_PET_ATTR_CHANGE);
	//packetPetAttrToClient << pPC->GetGUID();
	//packetPetAttrToClient << uSlotIndex;
	//packetPetAttrToClient << itemNo;
	//t_PetAttr_Info petAttrInfoToclient;
	//petAttrInfoToclient.exp = petAttr.m_nExp;
	//petAttrInfoToclient.hp  = petAttr.m_nHp;
	//petAttrInfoToclient.lv	= petAttr.m_nLevel;
	//petAttrInfoToclient.sp	= petAttr.m_nSp;
	//petAttrInfoToclient.ssp	= petAttr.m_nSSp;
	//memcpy(petAttrInfoToclient.szPetName, petAttr.m_szName, LEN_NAME);
	//petAttrInfoToclient.uPetStatus = petAttr.m_ePetStatus;
	//petAttrInfoToclient.uStayServerID = petAttr.m_nShopInServerID;
	//packetPetAttrToClient.PushBack(&petAttrInfoToclient, sizeof(petAttrInfoToclient));
	//CPCMain::BroadCastPacket(pPC, packetPetAttrToClient);
}
