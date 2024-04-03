// PCMain_Trade.cpp

#include "StdAfx.h"

#include "PC.h"
#include "PCManager.h"
#include "pcmain.h"

#include "../LataleGameLogic/EventManager.h"
#include "../LataleGameLogic/SkillManager.h"
#include "NPCManager.h"
#include "GlobalDefines_Share.h"

#include "../LataleGameLogic/Localize.h"
#include "./pet.h"
#include "./petmanager.h"

#ifdef _DEBUG
//#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

extern int g_iServerType;

//////////////////////////////////////////////////////////////////////////
//
// PC <-> NPC
//
// NPC 에게서 살기.


int CPCMain::BuyFromNPC(CPC *pPC, CNPC *pNpc, int iShopID, UINT8 iSlot, ITEM &tItem)
{
	if(!pPC || !pNpc) return ErrFatalError;
	if(!pNpc->CheckSellItem(iShopID,iSlot,tItem)) return ErrCheckTrade; 
	if(!pNpc->CheckPosition( pPC->GetMapGroupID(), 
							 pPC->GetStageID(), 
							 pPC->GetPosX(),
							 pPC->GetPosY(),
							 DISTANCE2_WHEN_NPC_TRADE))
	{	
		return ErrInvalidDistance; 
	}

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(tItem.iItemID);
	if(!pItemInfo ) return ErrInvalidItemInfo;

	NPC_TRADE *pShopInfo = pNpc->GetShopInfo(iShopID);
	if(!pShopInfo) return ErrNotExistShop;

	NPC_TRADE_ITEM* pShopItem = GetNPCMgr()->GetShopItem(pShopInfo->iPackageID[iSlot]);
	if(!pShopItem) return ErrInvalidItemInfo;

	DBPCItem DBItem = {0,};

	int iBuyPrice = GET_BUY_PRICE(pItemInfo->m_iPrice, tItem.iStackCount, pShopItem->SellRatio, pPC->GetBuyRatio());
	if(iBuyPrice < 1 || iBuyPrice > MAX_MONEY)
	{
		return ErrInvalidPrice;
	}

	if( pPC->GetMoney() >= iBuyPrice)  // 돈 체크
	{
		// 아이템 데이타 만들기
		tItem.iRare		= pShopItem->Item.iRare;
		tItem.iLifeTime = pShopItem->Item.iLifeTime;
		tItem.iOptPoint = pItemInfo->GetOptPoint();
		MakeItemOption(tItem.iItemID, tItem.iRare, &tItem, pItemInfo );

		__int64 iResultGMoney = pPC->GetMoney() - iBuyPrice;

#ifdef __USE_SAFE_ELY
		if(UNSAFE_ELY(iResultGMoney)) return ErrChangeMoney;
#else
		if(iResultGMoney < 0 ) return ErrChangeMoney;
#endif

		if(pPC->ReserveContainerSlotItem(1, &tItem, &DBItem) > 0)
		{
			//// DB Sending
			CDBJobMsg *pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
			if(!pMsg) return ErrPostDBJob;

			pMsg->Init(ITEM_SD_BUY_FROM_NPC);
			*pMsg << pPC->GetCharID();
			*pMsg << pPC->GetUserID();
			//-------------------------------- 거래 슬롯 관련 정보
			*pMsg << pNpc->m_iNpcID;
			*pMsg << iShopID;
			*pMsg << iSlot;
			*pMsg << iResultGMoney;
			//-------------------------------- 아이템 생성(갱신) 정보	
			pMsg->PushBack(&DBItem, sizeof(DBPCItem));

			if(!GetDBJobQueueEx()->AddDBJob(pMsg))
			{
				GetDBJobQueueEx()->Free(pMsg);
				return ErrPostDBJob;
			}

			// 블록상태를 설정합니다.
			pPC->SetBlock();
		}
		else 
			return ErrInvalidItem;
	}
	else
		return ErrMaxMoney;

	return ErrNoError;
}



//////////////////////////////////////////////////////////////////////////
//
//  NPC 에게 팔기
//  Return Value : LogicError
//


int CPCMain::SellToNPC(CPC *pPC, CNPC *pNpc, int iShopID, CONTAINER_ITEM &tContainerItem)
{

	LogicError Error		= ErrNoError;
	ITEM	  SrcItem = {0,};
	CItemInfo *pItemInfo	= NULL;
	CDBJobMsg *pMsg			= NULL;

	if(pPC && pNpc)
	{
		NPC_TRADE *pShopInfo = pNpc->GetShopInfo(iShopID);
		if(!pShopInfo) return ErrNotExistShop;

		if(!pNpc->CheckPosition(pPC->GetMapGroupID(), pPC->GetStageID(), pPC->GetPosX(),pPC->GetPosY(),DISTANCE2_WHEN_NPC_TRADE)) return ErrInvalidDistance;
		if(!pPC->MakeItem(tContainerItem.SlotInfo.ContainerType, tContainerItem.SlotInfo.SlotIndex,SrcItem)) return ErrNotExistItem;
		if(SrcItem.iItemNo != tContainerItem.Item.iItemNo || SrcItem.iStackCount < tContainerItem.Item.iStackCount ) return ErrInvalidItem;

		pItemInfo = GetItemInfoManager()->GetInfo(SrcItem.iItemID);
		if(!pItemInfo) return ErrInvalidItemInfo;
		if(!pItemInfo->CheckAvailable(ITEM_AVAILABLE_SELL)) return ErrCheckTrade;
		if(pItemInfo->m_bCash) return ErrNotAvailableSell; //캐쉬아이템은 팔기 되지 않음. // 기획적 정책. 2006. 4. 26

		TRASH_ITEM tTrashItem = {tContainerItem.SlotInfo,tContainerItem.Item.iStackCount};
		DBPCItem ResDBItem = {0,};

		if(pPC->MakeContainerSlotItemForTrash(1,&tTrashItem, &ResDBItem) > 0)
		{
			int iSellPrice = GET_SELL_PRICE(pItemInfo->m_iPrice, tContainerItem.Item.iStackCount,pShopInfo->iBuyPercent,pPC->GetSellRatio());
			__int64 iGMoney = pPC->GetMoney() + iSellPrice;
#ifdef __USE_SAFE_ELY
			if(SAFE_ELY(iGMoney))
#else
			if( iGMoney <= MAX_MONEY)
#endif
			{

				//////////////////////////////////////////////////////////////////////////
				//	즉시반영 형태
				//
				if(DSSellToNPC(pPC, iGMoney, &tTrashItem))
				{
					Logging_Item(pPC, &SrcItem, COSPPacket4Log::LOGTYPE_ITEM::SELL_TO_NPC, tTrashItem.iCount, NULL);

					//// DB Sending
					pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
					if(pMsg)
					{
						pMsg->Init(ITEM_SD_SELL_TO_NPC);
						*pMsg << pPC->GetCharID();
						*pMsg << iGMoney;
						pMsg->PushBack(&ResDBItem, sizeof(DBPCItem));
						pMsg->PushBack(&tTrashItem, sizeof(TRASH_ITEM));

						if(!GetDBJobQueueEx()->AddDBJob(pMsg))
						{
							GetDBJobQueueEx()->Free(pMsg);
							Error = ErrPostDBJob;
						}

					}
					else
						Error = ErrPostDBJob;;

				}

			}
			else
				Error = ErrMaxMoney;

		}
		else
			Error = ErrMakeTrashDBData;

	}
	else
		Error = ErrFatalError;


	return (int)Error;
}

void CPCMain::SendPacket_TRADE_SC_REQUEST(CPC* pPC, GU_ID SrcCharGUID, char* pszSrcCharName, GU_ID DstCharGUID, char* pszDstCharName, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(TRADE_SC_REQUEST);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(SrcCharGUID);
	objPacket.PushBack(pszSrcCharName, LEN_NAME+1);
	objPacket.PushBack(DstCharGUID);
	objPacket.PushBack(pszDstCharName, LEN_NAME+1);
	objPacket.PushBack(ErrorID);
	SENDPACKET2(pPC, objPacket);
}

// TRADE_SC_RESPONSE,
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GU_ID			SrcCharGUID;				// 거래요청자
// char				szSrcCharName[LEN_NAME+1];	// 거래요청자이름
// GU_ID			DstCharGUID;				// 거래대상자
// char				szDstCharName[LEN_NAME+1];	// 거래대상자이름
// UINT8			byAccept;					// 수락/거절
// GLOBAL_STRING_ID	ErrorID;					// 에러아이디(0이면 에러없음)
void CPCMain::SendPacket_TRADE_SC_RESPONSE(CPC* pPC, GU_ID SrcCharGUID, char* pszSrcCharName, GU_ID DstCharGUID, char* pszDstCharName, UINT8 byAccept, GLOBAL_STRING_ID ErrorID)
{
	CPacketComposer objPacket(TRADE_SC_RESPONSE);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(SrcCharGUID);
	objPacket.PushBack(pszSrcCharName, LEN_NAME+1);
	objPacket.PushBack(DstCharGUID);
	objPacket.PushBack(pszDstCharName, LEN_NAME+1);
	objPacket.PushBack(byAccept);
	objPacket.PushBack(ErrorID);
	SENDPACKET2(pPC, objPacket);
}

#ifndef __USE_TRADE_CASH
// 돈을 올린 PC의 보유금액과 비교하여 성공이면 두 아바타에게 모두 송신한다.
// TRADE_SC_PUSHMONEY,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GU_ID			ActCharGUID;	// 돈을 올린 아바타의 키
// UINT64			uiMoney;		// 올린 돈
void CPCMain::SendPacket_TRADE_SC_PUSHMONEY(CPC* pPC, GU_ID ActCharGUID, UINT64 uiMoney)
{
	CPacketComposer objPacket(TRADE_SC_PUSHMONEY);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	objPacket.PushBack(uiMoney);
	SENDPACKET2(pPC, objPacket);
}
#else
// 돈을 올린 PC의 보유금액과 비교하여 성공이면 두 아바타에게 모두 송신한다.
// TRADE_SC_PUSHMONEY,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GU_ID			ActCharGUID;	// 돈을 올린 아바타의 키
// UINT64			uiMoney;		// 올린 돈
// int				iCash;			// 올린 캐쉬
// int				iMile;			// 올린 마일리지

void CPCMain::SendPacket_TRADE_SC_PUSHMONEY(CPC* pPC, GU_ID ActCharGUID, UINT64 uiMoney, int iCash, int iMile)
{
	CPacketComposer objPacket(TRADE_SC_PUSHMONEY);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	objPacket.PushBack(uiMoney);
	objPacket.PushBack(iCash);
	objPacket.PushBack(iMile);
	SENDPACKET2(pPC, objPacket);
}
#endif

// 거래중인지, 아이템이 거래가능한건지, 해당 슬롯이 아이템이 이미 있는지 등등을 검사한후 성공이면 보내고 실패면 오류로그
// TRADE_SC_PUSHITEM,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GU_ID			ActCharGUID;	// 아이템을 올린 아바타키
// TRADE_ITEM		stTradeItem;	// 아이템을 올린 유저의 컨테이너,슬롯,트레이드슬롯 정보가 들어있는 구조체
// ITEM				stItem;			// 아이템에 대한 상세정보를 보내줘서 마우스를 아이템에 위치시키면 정보를 보여줄수있도록함
void CPCMain::SendPacket_TRADE_SC_PUSHITEM(CPC* pPC, GU_ID ActCharGUID, TRADE_ITEM* pTradeItem, ITEM* pItem)
{
	CPacketComposer objPacket(TRADE_SC_PUSHITEM);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	objPacket.PushBack(pTradeItem, sizeof(TRADE_ITEM));
	objPacket.PushBack(pItem, sizeof(ITEM));
	SENDPACKET2(pPC, objPacket);
}

// 조건을 검사한후 성공이면 보내고 실패면 오류로그
// TRADE_SC_POPITEM,
// GU_ID			ObjectGUID;		// 게임오브젝트아이디
// GU_ID			ActCharGUID;	// 아이템을 내린 아바타키
// SLOT_INDEX		TradeSlotIndex;	// 트레이드 슬롯
void CPCMain::SendPacket_TRADE_SC_POPITEM(CPC* pPC, GU_ID ActCharGUID, SLOT_INDEX TradeSlotIndex)
{
	CPacketComposer objPacket(TRADE_SC_POPITEM);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	objPacket.PushBack(TradeSlotIndex);
	SENDPACKET2(pPC, objPacket);
}

#ifdef __ADD_PCTRADE
// 상대방의 상태를 검사하여 WAIT상태로 변경하거나 대기완료모드로 전환합니다.
// TRADE_SC_WAIT,
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GU_ID			ActCharGUID;				// WAIT를 누른 아바타키
// UINT8			byAllWait;					// 거래대기완료여부
void CPCMain::SendPacket_TRADE_SC_WAIT(CPC* pPC, GU_ID ActCharGUID, UINT8 byAllWait)
{
	CPacketComposer objPacket(TRADE_SC_WAIT);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	objPacket.PushBack(byAllWait);
	SENDPACKET2(pPC, objPacket);
}
#endif

// 상대방의 상태를 검사하여 accept상태로 변경하거나 거래완료를 합니다.
// TRADE_SC_ACCEPT,
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GU_ID			ActCharGUID;				// accept를 누른 아바타키
// UINT8			byFinish;					// 거래완료여부
// GLOBAL_STRING_ID	ErrorID;					// 에러아이디(0이면 에러없음)
// GU_ID			ErrCharGUID;				// 오류제공자 아바타키
void CPCMain::SendPacket_TRADE_SC_ACCEPT(CPC* pPC, GU_ID ActCharGUID, UINT8 byFinish, GLOBAL_STRING_ID ErrorID, GU_ID ErrCharGUID)
{
	// 현재 결과에 따른 패킷내용의 변경(더 적게 보내는 것)은 하지 않는다. -- 이유??? 1. 편하다. 2. 에러위험을 줄인다.
	CPacketComposer objPacket(TRADE_SC_ACCEPT);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	objPacket.PushBack(byFinish);
	objPacket.PushBack(ErrorID);
	objPacket.PushBack(ErrCharGUID);
	SENDPACKET2(pPC, objPacket);
}

// 거래완료(DB)
// TRADE_SD_ACCEPT,
// USERID			ActUserID;		// Accept를 누른 User의 DB키
// CHARID			ActCharID;		// Accept를 누른 PC의 DB키
// UINT64			uiActMoney;		// Accept를 누른 PC의 Money(변경후)
// int				iActItemCnt;	// Accept를 누른 PC의 DB저장용아이템 개수
// DBPCItem			stActDBPCItem;	// Accept를 누른 PC의 DB저장용아이템 정보
// DBPCItem			stActDBPCItem;	// Accept를 누른 PC의 DB저장용아이템 정보
// DBPCItem			stActDBPCItem;	// Accept를 누른 PC의 DB저장용아이템 정보
// ...								// Accept를 누른 PC의 DB저장용아이템 개수만큼
// USERID			RcvUserID;		// 상대방 User의 DB키
// CHARID			RcvCharID;		// 상대방 PC의 DB키
// UINT64			uiRcvMoney;		// 상대방 PC의 Money(변경후)
// int				iRcvItemCnt;	// 상대방 PC의 DB저장용아이템 개수
// DBPCItem			stRcvDBPCItem;	// 상대방 PC의 DB저장용아이템 정보
// DBPCItem			stRcvDBPCItem;	// 상대방 PC의 DB저장용아이템 정보
// DBPCItem			stRcvDBPCItem;	// 상대방 PC의 DB저장용아이템 정보
// ...								// 상대방 PC의 DB저장용아이템 개수만큼
void CPCMain::SendPacket_TRADE_SD_ACCEPT(CPC* pActPC, UINT64 uiActMoney, int iActItemCnt, DBPCItem* pActDBPCItem, CPC* pRcvPC, UINT64 uiRcvMoney, int iRcvItemCnt, DBPCItem* pRcvDBPCItem)
{
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(!pMsg) return;
	pMsg->Init(TRADE_SD_ACCEPT);
	pMsg->PushBack(pActPC->GetUserID());
	pMsg->PushBack(pActPC->GetCharID());
	pMsg->PushBack(uiActMoney);
	pMsg->PushBack(iActItemCnt);
	for(int i=0; i<iActItemCnt; i++)
	{
		pMsg->PushBack(&pActDBPCItem[i], sizeof(DBPCItem));
	}
	pMsg->PushBack(pRcvPC->GetUserID());
	pMsg->PushBack(pRcvPC->GetCharID());
	pMsg->PushBack(uiRcvMoney);
	pMsg->PushBack(iRcvItemCnt);
	for(int i=0; i<iRcvItemCnt; i++)
	{
		pMsg->PushBack(&pRcvDBPCItem[i], sizeof(DBPCItem));
	}
	if(!GetDBJobQueueEx()->AddDBJob(pMsg)) GetDBJobQueueEx()->Free(pMsg);
}

// 거래취소를 두PC에게 송신합니다. 거래관리자에서 거래오브젝트 삭제
// TRADE_SC_CANCEL,
// GU_ID			ObjectGUID;					// 게임오브젝트아이디
// GU_ID			ActCharGUID;				// 거래를 취소한 아바타키
void CPCMain::SendPacket_TRADE_SC_CANCEL(CPC* pPC, GU_ID ActCharGUID)
{
	CPacketComposer objPacket(TRADE_SC_CANCEL);
	objPacket.PushBack(pPC->GetGUID());
	objPacket.PushBack(ActCharGUID);
	SENDPACKET2(pPC, objPacket);
}
////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.27 dhpark
// Note		: 거래요청
// Update	: 2005.09.02 dhpark
// Note		: 차단목록 검사 추가
// Update	: 2005.09.07 dhpark
// Note		: 에러메세지의 글로벌스트링아이디를 서버에서 보내주게 변경
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_REQUEST(CPC* pSrcPC, GU_ID DstCharGUID,UINT32 uiRequestCount)
{
	CPC* pDstPC = GetPCMgr()->Find(GetGUID2InstanceID(DstCharGUID));
	CLTAutoPtr<CPC> apDstPC(pDstPC);
	if(!pDstPC) // 거래대상자 상태검사 : 로그아웃
	{
		// GLOBAL_STRING_ID 4000001 : 상대방을 찾을 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), 0, "", 4000001); // 거래요청자에게 송신
		return;
	}

	// 2007.12.11 dhpark 자신이 PVP서버에 있는지 검사
	if(PEERTYPE_SERVER_PS == g_iServerType)
	{
		// GLOBAL_STRING_ID 51000021 : 격투장에 있는 캐릭터들은 사용할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), 0, "", 51000021); // 요청자에게 송신
		return;
	}

	// 2006.03.06 dhpark 클라이언트에서 응답을 받기전까지 다시 패킷을 보내지 못하도록 하기 위해서 이경우에도 응답을 송신하게 수정합니다.
	// 거래요청자 상태검사 : 죽음, 거래중, 대화중, 로딩중, 거래요청받는중, DB작업중
	// 상태 검사
	if(!pSrcPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_REQUEST() -- if(!pSrcPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pSrcPC->GetName(), pSrcPC->GetCharID(), pSrcPC->GetDoing());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// 블록중인지 검사
	if(pSrcPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_REQUEST() -- if(pSrcPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pSrcPC->GetName(), pSrcPC->GetCharID(), pSrcPC->IsBlock());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// 죽었는지 검사
	if(pSrcPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_REQUEST() -- if(pSrcPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pSrcPC->GetName(), pSrcPC->GetCharID());
		SC_ERROR(szError);

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// 거래대상자 상태검사 : 죽음, 거래중, 대화중, 로딩중, 거래요청받는중, DB작업중
	// 상태 검사
	if(!pDstPC->CheckDoing(DOING_PLAY))
	{
		//// 2006.03.09 dhpark 일반적인 로그로 분류되어서 주석처리합니다.
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_TRADE_CS_REQUEST() -- if(!pDstPC->CheckDoing(DOING_PLAY))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pDstPC->GetName(), pDstPC->GetCharID(), pDstPC->GetDoing());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// 블록중인지 검사
	if(pDstPC->IsBlock())
	{
		//// 2006.03.09 dhpark 일반적인 로그로 분류되어서 주석처리합니다.
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_TRADE_CS_REQUEST() -- if(pDstPC->IsBlock())\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pDstPC->GetName(), pDstPC->GetCharID(), pDstPC->IsBlock());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// 죽었는지 검사
	if(pDstPC->IsDead())
	{
		//// 2006.03.09 dhpark 일반적인 로그로 분류되어서 주석처리합니다.
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_TRADE_CS_REQUEST() -- if(pDstPC->IsDead())\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d]\n", pDstPC->GetName(), pDstPC->GetCharID());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// Game Option : Trade 요청 허용 상태인가?
	if(!pDstPC->ActionRestrict_IsAllowed(SSO_REQ_TRADE))
	{
		//// 2006.03.09 dhpark 일반적인 로그로 분류되어서 주석처리합니다.
		//char szError[512] = {0,};
		//sprintf(szError, "Proc_TEAM_CS_REQUEST() -- if(!pDstPC->ActionRestrict_IsAllowed(SSO_REQ_TEAM))\n");
		//SC_ERROR(szError);
		//sprintf(szError, "    CharName = %s[%d], iOptions = %d\n", pDstPC->GetName(), pDstPC->GetCharID(), pDstPC->GetGameOptions());
		//SC_ERROR(szError);

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// 양쪽의 상태검사 : 적정거리(스테이지, 맵그룹 검사 포함), 거래요청자를 거래대상자가 차단했는지검사
	if(!CheckInterval(pSrcPC, pDstPC) || pDstPC->GetBlockList().IsBlocked(pSrcPC->GetName()))
	{
		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	// 2006.03.09 dhpark 요청자와 대상자가 동일인인지 검사
	if(pSrcPC->GetCharID() == pDstPC->GetCharID())
	{
		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 4001030); // 거래요청자에게 송신
		return;
	}

	pDstPC->SetDoing(DOING_RCVTRADE); // 거래대상자 대기상태설정 : 거래요청받는중, 거래요청자아이디
	pDstPC->SetTradePCID(pSrcPC->GetID());

	SendPacket_TRADE_SC_REQUEST(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 0); // 거래요청자에게 송신
	SendPacket_TRADE_SC_REQUEST(pDstPC, pSrcPC->GetGUID(), pSrcPC->GetName(), DstCharGUID, pDstPC->GetName(), 0); // 거래대상자에게 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.27 dhpark
// Note		: 거래요청에 대한 응답
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_RESPONSE(CPC* pDstPC, UINT8 byAccept)
{
	// 거래요청자를 가져오기 위해서 사용합니다.
	if(!pDstPC->CheckDoing(DOING_RCVTRADE)) // 거래요청받은 상태가 아니면 무시
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_RESPONSE() -- if(!pDstPC->CheckDoing(DOING_RCVTRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    DstName = %s[%d]\n", pDstPC->GetName(), pDstPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	CPC* pSrcPC = GetPCMgr()->Find(pDstPC->GetTradePCID()); // 거래요청했던 아바타의 아이디로 PC의 포인터를 가져옴
	CLTAutoPtr<CPC> apSrcPC(pSrcPC);
	if(!pSrcPC) // 거래요청자 상태검사 : 로그아웃
	{
		pDstPC->SetDoing(DOING_PLAY); // 거래대상자 대기상태해제

		// GLOBAL_STRING_ID 4000001 : 상대방을 찾을 수 없습니다.
		SendPacket_TRADE_SC_RESPONSE(pDstPC, 0, "", pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4000001); // 거래대상자에게 송신
		return;
	}

	// 거래요청자 상태검사 : 죽음, 거래중, 대화중, 로딩중, DB작업중
	// 상태 검사
	if(!pSrcPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_RESPONSE() -- if(!pSrcPC->CheckDoing(DOING_PLAY))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pSrcPC->GetName(), pSrcPC->GetCharID(), pSrcPC->GetDoing());
		SC_ERROR(szError);

		pDstPC->SetDoing(DOING_PLAY); // 거래대상자 대기상태해제

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_RESPONSE(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래요청자에게 송신
		SendPacket_TRADE_SC_RESPONSE(pDstPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래대상자에게 송신
		return;
	}

	// 블록중인지 검사
	if(pSrcPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_RESPONSE() -- if(pSrcPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pSrcPC->GetName(), pSrcPC->GetCharID(), pSrcPC->IsBlock());
		SC_ERROR(szError);

		pDstPC->SetDoing(DOING_PLAY); // 거래대상자 대기상태해제

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_RESPONSE(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래요청자에게 송신
		SendPacket_TRADE_SC_RESPONSE(pDstPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래대상자에게 송신
		return;
	}

	// 죽었는지 검사
	if(pSrcPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_RESPONSE() -- if(pSrcPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d]\n", pSrcPC->GetName(), pSrcPC->GetCharID());
		SC_ERROR(szError);

		pDstPC->SetDoing(DOING_PLAY); // 거래대상자 대기상태해제

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_RESPONSE(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래요청자에게 송신
		SendPacket_TRADE_SC_RESPONSE(pDstPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래대상자에게 송신
		return;
	}

	// 양쪽의 상태검사 : 적정거리(스테이지, 맵그룹 검사 포함)
	if(!CheckInterval(pDstPC, pSrcPC))
	{
		pDstPC->SetDoing(DOING_PLAY); // 거래대상자 대기상태해제

		// GLOBAL_STRING_ID 4001030 : 상대방과 지금 거래를 할 수 없습니다.
		SendPacket_TRADE_SC_RESPONSE(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래요청자에게 송신
		SendPacket_TRADE_SC_RESPONSE(pDstPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 4001030); // 거래대상자에게 송신
		return;
	}

	if(0 == byAccept)	// 거절이면
	{
		pDstPC->SetDoing(DOING_PLAY); // 거래대상자 대기상태해제
	}
	else				// 수락이면
	{
		// 거래대상자 상태검사 : 죽음, DB작업중. 클라이언트에서 자동으로 거절송신
		// 블록중인지 검사
		if(pDstPC->IsBlock())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TRADE_CS_RESPONSE() -- if(pDstPC->IsBlock())\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pDstPC->GetName(), pDstPC->GetCharID(), pDstPC->IsBlock());
			SC_ERROR(szError);
			return;
		}

		// 죽었는지 검사
		if(pDstPC->IsDead())
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_TRADE_CS_RESPONSE() -- if(pDstPC->IsDead())\n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d]\n", pDstPC->GetName(), pDstPC->GetCharID());
			SC_ERROR(szError);
			return;
		}

		pSrcPC->SetDoing(DOING_TRADE); // 거래요청자 행동상태설정 : 거래중, 거래대상자아이디
		pDstPC->SetDoing(DOING_TRADE); // 거래대상자 행동상태설정 : 거래중, 거래요청자아이디

		// 트레이드 준비
		pSrcPC->GetTrade()->Init(pDstPC->GetID());
		pDstPC->GetTrade()->Init(pSrcPC->GetID());
	}

	SendPacket_TRADE_SC_RESPONSE(pSrcPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 0); // 거래요청자에게 송신
	SendPacket_TRADE_SC_RESPONSE(pDstPC, pSrcPC->GetGUID(), pSrcPC->GetName(), pDstPC->GetGUID(), pDstPC->GetName(), byAccept, 0); // 거래대상자에게 송신
}

#ifndef __USE_TRADE_CASH
////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.27 dhpark
// Note		: 거래창에 돈 올리기
// Update	: 2005.08.03 dhpark
// Note		: 거래중 상대방이 사라지면 클라이언트에서 거래취소패킷을 송신하므로
//			: 대상자 로그아웃검사시 거래취소를 송신하지 않도록 수정
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_PUSHMONEY(CPC* pActPC, UINT64 uiMoney)
{
	CPC* pRcvPC = GetPCMgr()->Find(pActPC->GetTrade()->GetRcvCharID());
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pActPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(!pActPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pRcvPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(!pRcvPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pRcvPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pRcvPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pRcvPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pRcvPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_PCTRADE
	// Trade 상태검사 : 요청자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#else
	// Trade 상태검사 : 요청자 거래종료
	if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래종료
	if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#endif

	// 돈 검사
	if(0 > uiMoney || pActPC->GetMoney() < uiMoney)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(0 > uiMoney || pActPC->GetMoney() < uiMoney)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], PC Money = %I64u, uiMoney = %I64u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetMoney(), uiMoney);
		SC_ERROR(szError);
		return;
	}

	// Trade 상태해제
	pActPC->GetTrade()->SetStep(TRADE_STEP_NONE);
	pRcvPC->GetTrade()->SetStep(TRADE_STEP_NONE);

	// 돈 저장
	pActPC->GetTrade()->SetMoney(uiMoney);

	// 성공시 송신
	SendPacket_TRADE_SC_PUSHMONEY(pActPC, pActPC->GetGUID(), uiMoney); // 요청자에게 송신
	SendPacket_TRADE_SC_PUSHMONEY(pRcvPC, pActPC->GetGUID(), uiMoney); // 대상자에게 송신
}
#else //__USE_TRADE_CASH
void CPCMain::Proc_TRADE_CS_PUSHMONEY(CPC* pActPC, UINT64 uiMoney, int iCash, int iMile)
{
	CPC* pRcvPC = GetPCMgr()->Find(pActPC->GetTrade()->GetRcvCharID());
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pActPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(!pActPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pRcvPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(!pRcvPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pRcvPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pRcvPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pRcvPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pRcvPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_PCTRADE
	// Trade 상태검사 : 요청자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#else
	// Trade 상태검사 : 요청자 거래종료
	if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래종료
	if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#endif

	// 돈 검사
	if(0 > uiMoney || pActPC->GetMoney() < uiMoney)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(0 > uiMoney || pActPC->GetMoney() < uiMoney)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], PC Money = %I64u, uiMoney = %I64u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetMoney(), uiMoney);
		SC_ERROR(szError);
		return;
	}

	// 상대방 거래 캐쉬 여부 체크 20080310 mijin 
	if(pRcvPC->GetTrade()->CheckCash() && (0 < iCash || 0 < iMile ))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if(pRcvPC->GetTrade()->CheckCash() && pActPC->GetTrade()->CheckCash())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], PC Money = %I64u, uiMoney = %I64u, iCash = %d, iMile = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetMoney(), uiMoney, iCash, iMile);
		SC_ERROR(szError);
		return;
	}

	// 캐쉬와 마일리지가 동일하게 들어왔을경우 20080320 mijin
	if(0 < iCash && 0 < iMile )
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- 0 < iCash && 0 < iMile\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], PC Money = %I64u, uiMoney = %I64u, iCash = %d, iMile = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetMoney(), uiMoney, iCash, iMile);
		SC_ERROR(szError);
		return;
	}

	// 캐쉬 검사 20080310 mijin
	if( iCash < 0																				//캐쉬거래단위보다 작을때
		|| (GetLocalizationManager()->GetFlag(LOCAL_DEFINE_TRADE_CASH_UNIT) > 0 && (iCash % GetLocalizationManager()->GetFlag(LOCAL_DEFINE_TRADE_CASH_UNIT)) != 0)		//캐쉬거래단위가 아닐때
		|| pActPC->GetCash() < iCash															//가지고있는 캐쉬보다 큰 캐쉬를 거래하려고 할때
		|| iMile < 0																			//마일리지거래단위보다 작을때
		|| (GetLocalizationManager()->GetFlag(LOCAL_DEFINE_TRADE_MILE_UNIT) > 0 && (iMile % GetLocalizationManager()->GetFlag(LOCAL_DEFINE_TRADE_MILE_UNIT)) != 0)		//마일리지 거래단위가 아닐때
		|| pActPC->GetMile() < iMile )															//가지고 있는 마일리보자 큰 마일리지를 거래하려고 할때
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHMONEY() -- if( 0 > iCash || pActPC->GetCash() < iCash || 0 > iMile || pActPC->GetMile() < iMile )\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], PC Money = %I64u, uiMoney = %I64u, iCash = %d, iMile = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetMoney(), uiMoney, iCash, iMile);
		SC_ERROR(szError);
		return;
	}

	// Trade 상태해제
	pActPC->GetTrade()->SetStep(TRADE_STEP_NONE);
	pRcvPC->GetTrade()->SetStep(TRADE_STEP_NONE);

	// 돈 저장
	pActPC->GetTrade()->SetMoney(uiMoney);

	// 캐쉬 저장 20080308 mijin 
	pActPC->GetTrade()->SetCash(iCash, iMile);

	// 수수료 계산,저장 20080312 mijin
	int iCashComm = GET_TRADE_CASH_COMM(iCash, GetLocalizationManager()->GetFlag(LOCAL_DEFINE_TRADE_CASH_COMM));
	int iMileComm = GET_TRADE_CASH_COMM(iMile, GetLocalizationManager()->GetFlag(LOCAL_DEFINE_TRADE_MILE_COMM));
	pActPC->GetTrade()->SetCommission(iCashComm, iMileComm);

	// 성공시 송신 20080308 mijin 
	SendPacket_TRADE_SC_PUSHMONEY(pActPC, pActPC->GetGUID(), uiMoney, iCash, iMile); // 요청자에게 송신
	SendPacket_TRADE_SC_PUSHMONEY(pRcvPC, pActPC->GetGUID(), uiMoney, iCash, iMile); // 대상자에게 송신
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 거래창에 아이템 올리기
// Update	: 2005.08.03 dhpark
// Note		: 거래중 상대방이 사라지면 클라이언트에서 거래취소패킷을 송신하므로
//			: 대상자 로그아웃검사시 거래취소를 송신하지 않도록 수정
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_PUSHITEM(CPC* pActPC, TRADE_ITEM* pTradeItem)
{
	CPC* pRcvPC = GetPCMgr()->Find(pActPC->GetTrade()->GetRcvCharID());
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pActPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pActPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pRcvPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pRcvPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pRcvPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(pRcvPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pRcvPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(pRcvPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_PCTRADE
	// Trade 상태검사 : 요청자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#else
	// Trade 상태검사 : 요청자 거래종료
	if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래종료
	if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#endif

	// Trade 슬롯검사 : 클라이언트가 같은아이템을 또 올리는것인지 검사
	if(!pActPC->GetTrade()->CheckItem(&pTradeItem->stActSlotInfo))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pActPC->GetTrade()->CheckItem())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ContainerType = %d, SlotIndex = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pTradeItem->stActSlotInfo.ContainerType, pTradeItem->stActSlotInfo.SlotIndex);
		SC_ERROR(szError);
		return;
	}

	// Trade 슬롯검사 : 빈슬롯아님
	if(!pActPC->GetTrade()->CheckBlankSlot(pTradeItem->TradeSlotIndex))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pActPC->GetTrade()->CheckBlankSlot(pTradeItem->TradeSlotIndex))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], TradeSlotIndex = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pTradeItem->TradeSlotIndex);
		SC_ERROR(szError);
		return;
	}

	// 아이템클래스 검사
	ITEM stItem = {0,};
	CItem* pItem = pActPC->GetItem(pTradeItem->stActSlotInfo.ContainerType, pTradeItem->stActSlotInfo.SlotIndex);
	if(!pItem)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pItem)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ContainerType = %d, SlotIndex = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pTradeItem->stActSlotInfo.ContainerType, pTradeItem->stActSlotInfo.SlotIndex);
		SC_ERROR(szError);
		return;
	}
	// 아이템구조체 가져오기
	if(!pItem->MakeITEM(&stItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pItem->MakeITEM(&stItem))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ContainerType = %d, SlotIndex = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pTradeItem->stActSlotInfo.ContainerType, pTradeItem->stActSlotInfo.SlotIndex);
		SC_ERROR(szError);
		return;
	}

	// 아이템정보 검사
	CItemInfo *pInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());
	if(!pInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pInfo)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ItemID = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pItem->GetItemID());
		SC_ERROR(szError);
		return;
	}
	// 아이템검사(트레이드가능여부검사포함)
	if(!pInfo->CheckAvailable(ITEM_AVAILABLE_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pInfo->CheckAvailable(ITEM_AVAILABLE_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ItemID = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pItem->GetItemID());
		SC_ERROR(szError);
		return;
	}

	// 아이템검사(시간제아이템거래불가)
	if(pInfo->m_iTimeType > 0)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(pInfo->m_iTimeType > 0) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ItemID = %d, m_iTimeType = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pItem->GetItemID(), pInfo->m_iTimeType);
		SC_ERROR(szError);
		return;
	}

	// 컨테이너정보 검사
	CContainer* pContainer = pActPC->GetContainer(pTradeItem->stActSlotInfo.ContainerType);
	if(!pContainer)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pContainer)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ContainerType = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pTradeItem->stActSlotInfo.ContainerType);
		SC_ERROR(szError);
		return;
	}
	// 트레이드가능한 컨테이너인지 검사
	if(!pContainer->CheckAvailable(CONTAINER_AVAILABLE_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_PUSHITEM() -- if(!pContainer->CheckAvailable(CONTAINER_AVAILABLE_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ContainerType = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pTradeItem->stActSlotInfo.ContainerType);
		SC_ERROR(szError);
		return;
	}

	// Trade 상태해제
	pActPC->GetTrade()->SetStep(TRADE_STEP_NONE);
	pRcvPC->GetTrade()->SetStep(TRADE_STEP_NONE);

	// 저장
	DBPCItem stDBPCItem;
	ZeroMemory(&stDBPCItem, sizeof(DBPCItem));
	pActPC->MakeContainerDBItem(pTradeItem->stActSlotInfo.ContainerType, pTradeItem->stActSlotInfo.SlotIndex, &stDBPCItem);
	pActPC->GetTrade()->SetItem(pTradeItem->TradeSlotIndex, &stDBPCItem);

	// 성공시 송신
	SendPacket_TRADE_SC_PUSHITEM(pActPC, pActPC->GetGUID(), pTradeItem, &stItem); // 요청자에게 송신
	SendPacket_TRADE_SC_PUSHITEM(pRcvPC, pActPC->GetGUID(), pTradeItem, &stItem); // 대상자에게 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 거래창에 아이템 내리기
// Update	: 2005.08.03 dhpark
// Note		: 거래중 상대방이 사라지면 클라이언트에서 거래취소패킷을 송신하므로
//			: 대상자 로그아웃검사시 거래취소를 송신하지 않도록 수정
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_POPITEM(CPC* pActPC, SLOT_INDEX TradeSlotIndex)
{
	CPC* pRcvPC = GetPCMgr()->Find(pActPC->GetTrade()->GetRcvCharID());
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pActPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(!pActPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pRcvPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(!pRcvPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pRcvPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(pRcvPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pRcvPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(pRcvPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_PCTRADE
	// Trade 상태검사 : 요청자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래대기이상
	if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#else
	// Trade 상태검사 : 요청자 거래종료
	if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래종료
	if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
#endif

	// Trade 슬롯검사 : 빈슬롯
	if(pActPC->GetTrade()->CheckBlankSlot(TradeSlotIndex))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_POPITEM() -- if(pActPC->GetTrade()->CheckBlankSlot(TradeSlotIndex))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], TradeSlotIndex = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), TradeSlotIndex);
		SC_ERROR(szError);
		return;
	}

	// Trade 상태해제
	pActPC->GetTrade()->SetStep(TRADE_STEP_NONE);
	pRcvPC->GetTrade()->SetStep(TRADE_STEP_NONE);

	// 슬롯을 비움	
	pActPC->GetTrade()->ClearSlot(TradeSlotIndex);

	// 성공시 송신
	SendPacket_TRADE_SC_POPITEM(pActPC, pActPC->GetGUID(), TradeSlotIndex); // 요청자에게 송신
	SendPacket_TRADE_SC_POPITEM(pRcvPC, pActPC->GetGUID(), TradeSlotIndex); // 대상자에게 송신
}

#ifdef __ADD_PCTRADE
////////////////////////////////////////////////////////////////////////////////
// Create	: 2007.03.21 dhpark
// Note		: 거래대기상태로 변경. 거래물품/돈을 올려놓고 대기하는 상태
//			: 거래중 상대방이 사라지면 클라이언트에서 거래취소패킷을 송신하므로
//			: 대상자 로그아웃검사시 거래취소를 송신하지 않도록 함
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_WAIT(CPC* pActPC)
{
	CPC* pRcvPC = GetPCMgr()->Find(pActPC->GetTrade()->GetRcvCharID());
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pActPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(!pActPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pRcvPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(!pRcvPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pRcvPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(pRcvPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pRcvPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(pRcvPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// Trade 상태검사 : 요청자 대기완료
	if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(TRADE_STEP_ALLWAIT <= pActPC->GetTrade()->GetStep()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ActStep = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetTrade()->GetStep());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 대기완료
	if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_WAIT() -- if(TRADE_STEP_ALLWAIT <= pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], RcvStep = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetTrade()->GetStep());
		SC_ERROR(szError);
		return;
	}

	// 대상자의 Trade 상태검사하여 요청자의 상태설정 또는 거래완료/에러
	if(TRADE_STEP_NONE == pRcvPC->GetTrade()->GetStep())	// 대상자가 수락상태가 아니므로 나만 수락상태로
	{
		pActPC->GetTrade()->SetStep(TRADE_STEP_WAIT);

		SendPacket_TRADE_SC_WAIT(pActPC, pActPC->GetGUID(), 0); // 요청자에게 송신
		SendPacket_TRADE_SC_WAIT(pRcvPC, pActPC->GetGUID(), 0); // 대상자에게 송신
		return;
	}

	// 대상이 대기상태인 경우만 남음. 대기완료로 -------

	// Trade 상태설정
	pActPC->GetTrade()->SetStep(TRADE_STEP_ALLWAIT);
	pRcvPC->GetTrade()->SetStep(TRADE_STEP_ALLWAIT);

	// 클라이언트에 송신
	SendPacket_TRADE_SC_WAIT(pActPC, pActPC->GetGUID(), 1); // 요청자에게 송신
	SendPacket_TRADE_SC_WAIT(pRcvPC, pActPC->GetGUID(), 1); // 대상자에게 송신
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 거래수락 -- 상대방이 수락상태면 거래완료, 미수락상태면 내꺼만 수락상태로 변경
// Update	: 2005.08.03 dhpark
// Note		: 거래중 상대방이 사라지면 클라이언트에서 거래취소패킷을 송신하므로
//			: 대상자 로그아웃검사시 거래취소를 송신하지 않도록 수정
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_ACCEPT(CPC* pActPC)
{
	CPC* pRcvPC = GetPCMgr()->Find(pActPC->GetTrade()->GetRcvCharID());
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pActPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(!pActPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pActPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(pActPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pActPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(pActPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 대상자 상태검사 : 죽음, 거래중아님, 로딩중, DB작업중
	// 상태 검사
	if(!pRcvPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(!pRcvPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pRcvPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(pRcvPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], IsBlock() = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pRcvPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(pRcvPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

#ifdef __ADD_PCTRADE
	// Trade 상태검사 : 요청자 거래상태검사
	if(TRADE_STEP_ALLWAIT > pActPC->GetTrade()->GetStep() && TRADE_STEP_ACCEPT < pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(TRADE_STEP_ALLWAIT > pActPC->GetTrade()->GetStep() && TRADE_STEP_ACCEPT < pActPC->GetTrade()->GetStep()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ActSetp = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetTrade()->GetStep());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래상태검사
	if(TRADE_STEP_ALLWAIT > pRcvPC->GetTrade()->GetStep() && TRADE_STEP_ACCEPT < pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(TRADE_STEP_ALLWAIT > pRcvPC->GetTrade()->GetStep() && TRADE_STEP_ACCEPT < pRcvPC->GetTrade()->GetStep()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], RcvStep = %d \n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetTrade()->GetStep());
		SC_ERROR(szError);
		return;
	}

	// 대상자의 Trade 상태검사하여 요청자의 상태설정 또는 거래완료/에러
	if(TRADE_STEP_ACCEPT != pRcvPC->GetTrade()->GetStep())	// 대상자가 수락상태가 아니므로 나만 수락상태로
	{
		pActPC->GetTrade()->SetStep(TRADE_STEP_ACCEPT);

		SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 0); // 요청자에게 송신
		SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 0); // 대상자에게 송신
		return;
	}
#else
	// Trade 상태검사 : 요청자 거래종료
	if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())

	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래종료
	if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_ACCEPT() -- if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 대상자의 Trade 상태검사하여 요청자의 상태설정 또는 거래완료/에러
	if(TRADE_STEP_NONE == pRcvPC->GetTrade()->GetStep())	// 대상자가 수락상태가 아니므로 나만 수락상태로
	{
		pActPC->GetTrade()->SetStep(TRADE_STEP_ACCEPT);

		SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 0); // 요청자에게 송신
		SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 0); // 대상자에게 송신
		return;
	}
#endif

	// 대상이 수락상태인 경우만 남음. 교환 시작 -------

	// Trade 상태설정
	pActPC->GetTrade()->SetStep(TRADE_STEP_FINISH);
	pRcvPC->GetTrade()->SetStep(TRADE_STEP_FINISH);

	// 검사/교환을 위한 데이터준비
	GU_ID ErrCharGUID = 0;
	UINT8 byActDBPCItemCnt = 0, byRcvDBPCItemCnt = 0;
	DBPCItem arrActDBPCItem[MAX_TRADE_SLOT], arrRcvDBPCItem[MAX_TRADE_SLOT];
	ZeroMemory(arrActDBPCItem, sizeof(DBPCItem)*MAX_TRADE_SLOT);
	ZeroMemory(arrRcvDBPCItem, sizeof(DBPCItem)*MAX_TRADE_SLOT);
	GetCheckItemListForTrade(pActPC, arrActDBPCItem, byActDBPCItemCnt, pRcvPC, arrRcvDBPCItem, byRcvDBPCItemCnt);

	// 거래검사 : 돈, 아이템아이디, 아이템/컨테이너/슬롯/여유공간
	if(!CheckMoney(ErrCharGUID, pActPC, pRcvPC)
		|| !CheckItemListForTrade(ErrCharGUID, pActPC, arrActDBPCItem, byActDBPCItemCnt, pRcvPC, arrRcvDBPCItem, byRcvDBPCItemCnt))	// 검사결과 에러발생
	{
		// GLOBAL_STRING_ID 4001040 : [아이템을 저장 할 수 없는 PC 이름]님이 더 이상 아이템을 저장 할 수 없어서 거래가 취소 되었습니다.
		SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 1, 4001040, ErrCharGUID); // 요청자에게 송신
		SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 1, 4001040, ErrCharGUID); // 대상자에게 송신
	}
#ifdef __USE_TRADE_CASH //20080311 mijin
	else if (!CheckCash(ErrCharGUID, pActPC, pRcvPC))
	{
		// 금액 정보가 맞지 않습니다. 잠시 후 다시 시도해주세요. (Global String ID: 9001016)
		SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 1, 9001016, ErrCharGUID); // 요청자에게 송신
		SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 1, 9001016, ErrCharGUID); // 대상자에게 송신
	}
#endif
	else	// 성공
	{
		int iError = ErrNoError;

#ifdef __USE_TRADE_CASH //20080311 mijin

		if( pActPC->GetTrade()->CheckCash() || pRcvPC->GetTrade()->CheckCash() ) //캐쉬가 거래 될때만 osp를 거친다
			iError = CPCMain::Proc_CASHSHOP_CS_TRADE(pActPC, byActDBPCItemCnt, arrActDBPCItem, pRcvPC, byRcvDBPCItemCnt, arrRcvDBPCItem);

		if(iError == ErrNoError)
		{
			// 돈교환함수 호출
			// osp에서 에러로 돌아올경우 엘리를 롤백하기 위해서 캐쉬보다 먼저 계산한다
			AddMoney(pActPC, pRcvPC->GetTrade()->GetMoney() - pActPC->GetTrade()->GetMoney());
			AddMoney(pRcvPC, pActPC->GetTrade()->GetMoney() - pRcvPC->GetTrade()->GetMoney());
		}
		else //if(iError)
		{
			char szError[512] = {0,};
			sprintf(szError, "CASHSHOP_CS_TRADE %d [%d,%d,%s,%d,%d,%I64u][%d,%d,%s,%d,%d,%I64u]\n", iError, pActPC->GetUserID(), pActPC->GetCharID(), pActPC->GetName(), pActPC->GetDoing(), pActPC->IsBlock(), pActPC->GetMoney(),
				pRcvPC->GetUserID(), pRcvPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetDoing(), pRcvPC->IsBlock(), pRcvPC->GetMoney());

			SC_ERROR(szError);
			DebugPrint(szError);

			SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 1, DEFAULT_ERROR_ID); // 요청자에게 송신
			SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 1, DEFAULT_ERROR_ID); // 대상자에게 송신

			pActPC->SetDoing(DOING_PLAY); // 요청자 로직상태해제
			pRcvPC->SetDoing(DOING_PLAY); // 대상자 로직상태해제

		}
		

		if( pActPC->GetTrade()->CheckCash() || pRcvPC->GetTrade()->CheckCash() ) //캐쉬가 거래 될때만 osp를 거친다
			return;
#else
		// 돈교환함수 호출
		AddMoney(pActPC, pRcvPC->GetTrade()->GetMoney() - pActPC->GetTrade()->GetMoney());
		AddMoney(pRcvPC, pActPC->GetTrade()->GetMoney() - pRcvPC->GetTrade()->GetMoney());		
#endif

		// Ely 거래 로그
		if(pActPC->GetTrade()->GetMoney() > 0)
			Log_Ely(pActPC,COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE,pActPC->GetTrade()->GetMoney(),pRcvPC);
		if(pRcvPC->GetTrade()->GetMoney() > 0)
			Log_Ely(pRcvPC,COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE,pRcvPC->GetTrade()->GetMoney(),pActPC);


		// *** 아이템교환을 하기전에 로그를 보내야합니다. 로그함수가 CItem*형을 원하므로 실제 변경한후에 로그를 남길수없습니다.
		for(int i=0; i<byActDBPCItemCnt; i++)
		{
//			CItem* pItem = pActPC->GetItem((CONTAINER_TYPE)arrActDBPCItem[i].ContainerInfo.ContainerType, arrActDBPCItem[i].ContainerInfo.SlotIndex);
//			if(pItem)
//			{
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(arrActDBPCItem[i].ItemData.iItemID);
				if(pItemInfo && pItemInfo->m_bCash) 
					Logging_CashItem(pActPC, &arrActDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, arrActDBPCItem[i].ItemData.iStackCount, 0, 0, pRcvPC->GetName());
				else
					Logging_Item(pActPC, &arrActDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE, arrActDBPCItem[i].ItemData.iStackCount, pRcvPC);
					
//			}
		}
		for(int i=0; i<byRcvDBPCItemCnt; i++)
		{
//			CItem* pItem = pRcvPC->GetItem((CONTAINER_TYPE)arrRcvDBPCItem[i].ContainerInfo.ContainerType, arrRcvDBPCItem[i].ContainerInfo.SlotIndex);
//			if(pItem)
//			{
				CItemInfo* pItemInfo = GetItemInfoManager()->GetInfo(arrRcvDBPCItem[i].ItemData.iItemID);
				if(pItemInfo && pItemInfo->m_bCash) 
					Logging_CashItem(pRcvPC, &arrRcvDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_CASHITEM::CASHITEM_GIVE_TRADE, arrRcvDBPCItem[i].ItemData.iStackCount, 0, 0, pActPC->GetName());
				else
					Logging_Item(pRcvPC, &arrRcvDBPCItem[i].ItemData, COSPPacket4Log::LOGTYPE_ITEM::GIVE_TRADE, arrRcvDBPCItem[i].ItemData.iStackCount, pActPC);
//			}
		}

		// 아이템교환함수 호출
		MoveItemsToEmptySlot(pActPC, byActDBPCItemCnt, arrActDBPCItem, pRcvPC);
		MoveItemsToEmptySlot(pRcvPC, byRcvDBPCItemCnt, arrRcvDBPCItem, pActPC);

		// DB저장
		// *** 주의 *** DB저장시는 교환이 완료된 상태의 데이터를 매개변수로 입력해야합니다.
		SendPacket_TRADE_SD_ACCEPT(pActPC, pActPC->GetMoney(), byRcvDBPCItemCnt, arrRcvDBPCItem, pRcvPC, pRcvPC->GetMoney(), byActDBPCItemCnt, arrActDBPCItem);	// Send To DB

		// 클라이언트에 송신
		SendPacket_TRADE_SC_ACCEPT(pActPC, pActPC->GetGUID(), 1); // 요청자에게 송신
		SendPacket_TRADE_SC_ACCEPT(pRcvPC, pActPC->GetGUID(), 1); // 대상자에게 송신
	}
	pActPC->SetDoing(DOING_PLAY); // 요청자 로직상태해제
	pRcvPC->SetDoing(DOING_PLAY); // 대상자 로직상태해제

}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.09.28 dhpark
// Note		: 교환완료(DB)
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_SD_ACCEPT(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney, DBPCItem* pRcvDBPCItem)
{
	CODBC4GameDB* pGameDB = GetDBJobQueueThread()->GetGameDB();
	if(!pGameDB)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_SD_ACCEPT() -- if(!pGameDB)\n");
		SC_ERROR(szError);
		assert(pGameDB);
		return;
	}

	if(!pGameDB->Ex_Trade_Accept(ActUserID, ActCharID, uiActMoney, pActDBPCItem, RcvUserID, RcvCharID, uiRcvMoney, pRcvDBPCItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_SD_ACCEPT() -- if(!pGameDB->Ex_Trade_Accept())\n");
		SC_ERROR(szError);
	}
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 거래취소
// Update	: 2005.08.01 dhpark
// Note		: 죽은 상태에서도 거래취소 가능하도록 조건검사 제거
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_TRADE_CS_CANCEL(CPC* pActPC)
{
	CPC* pRcvPC = GetPCMgr()->Find(pActPC->GetTrade()->GetRcvCharID());
	CLTAutoPtr<CPC> apRcvPC(pRcvPC);
	if(!pRcvPC) // 대상자 상태검사 : 로그아웃
	{
		// 요청자 상태검사 : 거래중
		if(pActPC->CheckDoing(DOING_TRADE))
		{
			pActPC->SetDoing(DOING_PLAY); // 요청자 로직상태해제
			SendPacket_TRADE_SC_CANCEL(pActPC, 0); // 요청자에게 거래취소 송신
		}
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_CANCEL() -- if(!pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 요청자 상태검사 : 거래중아님, 로딩중
	// 상태 검사
	if(!pActPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_CANCEL() -- if(!pActPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 대상자 상태검사 : 거래중아님, 로딩중
	// 상태 검사
	if(!pRcvPC->CheckDoing(DOING_TRADE))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_CANCEL() -- if(!pRcvPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], iDoing = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pRcvPC->GetDoing());
		SC_ERROR(szError);

		pActPC->SetDoing(DOING_PLAY); // 요청자 로직상태해제
		SendPacket_TRADE_SC_CANCEL(pActPC, pActPC->GetGUID()); // 요청자에게 송신
		return;
	}

	// Trade 상태검사 : 요청자 거래종료
	if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_CANCEL() -- if(TRADE_STEP_FINISH == pActPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}
	// Trade 상태검사 : 대상자 거래종료
	if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_TRADE_CS_CANCEL() -- if(TRADE_STEP_FINISH == pRcvPC->GetTrade()->GetStep())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	pActPC->SetDoing(DOING_PLAY); // 요청자 로직상태해제
	pRcvPC->SetDoing(DOING_PLAY); // 대상자 로직상태해제

	// 성공시 송신
	SendPacket_TRADE_SC_CANCEL(pActPC, pActPC->GetGUID()); // 요청자에게 송신
	SendPacket_TRADE_SC_CANCEL(pRcvPC, pActPC->GetGUID()); // 대상자에게 송신
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 아이템 교환 / 검사를 위한 데이터만들기
////////////////////////////////////////////////////////////////////////////////
void CPCMain::GetCheckItemListForTrade(CPC* pActPC, DBPCItem arrActDBPCItem[], UINT8& byActDBPCItemCnt, CPC* pRcvPC, DBPCItem arrRcvDBPCItem[], UINT8& byRcvDBPCItemCnt)
{
	pActPC->GetTrade()->GetCheckItemList(arrActDBPCItem, byActDBPCItemCnt);
	pRcvPC->GetTrade()->GetCheckItemList(arrRcvDBPCItem, byRcvDBPCItemCnt);
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 돈을 검사하여 에러면 false & 에러 아바타 아이디 반환
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckMoney(GU_ID& ErrCharGUID, CPC* pActPC, CPC* pRcvPC)
{
	if(pActPC->GetMoney() < pActPC->GetTrade()->GetMoney()
		|| 0 > pRcvPC->GetTrade()->GetMoney() + pActPC->GetMoney()
		|| MAX_MONEY < pRcvPC->GetTrade()->GetMoney() + pActPC->GetMoney())
	{
		ErrCharGUID = pActPC->GetGUID();

		char szError[512] = {0,};
		sprintf(szError, "CheckMoney() -- if(pActPC->GetMoney() < pActPC->GetTrade()->GetMoney() || 0 > pRcvPC->GetTrade()->GetMoney() + pActPC->GetMoney() || MAX_MONEY < pRcvPC->GetTrade()->GetMoney() + pActPC->GetMoney())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ActPC Money = %I64u, ActTrade Money = %I64u, RcvPC Money = %I64u, RcvTrade Money = %I64u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetMoney(), pActPC->GetTrade()->GetMoney(), pRcvPC->GetMoney(), pRcvPC->GetTrade()->GetMoney());
		SC_ERROR(szError);
		return false;
	}
	if(pRcvPC->GetMoney() < pRcvPC->GetTrade()->GetMoney()
		|| 0 > pActPC->GetTrade()->GetMoney() + pRcvPC->GetMoney()
		|| MAX_MONEY < pActPC->GetTrade()->GetMoney() + pRcvPC->GetMoney())
	{
		ErrCharGUID = pRcvPC->GetGUID();

		char szError[512] = {0,};
		sprintf(szError, "CheckMoney() -- if(pRcvPC->GetMoney() < pRcvPC->GetTrade()->GetMoney() || 0 > pActPC->GetTrade()->GetMoney() + pRcvPC->GetMoney() || MAX_MONEY < pActPC->GetTrade()->GetMoney() + pRcvPC->GetMoney())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ActPC Money = %I64u, ActTrade Money = %I64u, RcvPC Money = %I64u, RcvTrade Money = %I64u\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetMoney(), pActPC->GetTrade()->GetMoney(), pRcvPC->GetMoney(), pRcvPC->GetTrade()->GetMoney());
		SC_ERROR(szError);
		return false;
	}
	return true;
}



////////////////////////////////////////////////////////////////////////////////
// Create	: 2008.03.10 mijin
// Note		: 캐쉬 검사
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckCash(GU_ID& ErrCharGUID, CPC* pActPC, CPC* pRcvPC)
{
	if( (pActPC->GetTrade()->CheckCash() && pRcvPC->GetTrade()->CheckCash())	// 둘다 캐쉬를 올렸을경우
		|| 0 > pActPC->GetTrade()->GetCash()									// 요청자 거래캐쉬가 0 보다 작을때
		|| pActPC->GetCash() < pActPC->GetTrade()->GetCash())					// 요청자 보유캐쉬보다 거래할캐쉬가 더 클때
	{
		ErrCharGUID = pActPC->GetGUID();

		char szError[512] = {0,};
		sprintf(szError, "CheckMoney() -- if( (pActPC->GetTrade()->CheckCash() && pRcvPC->GetTrade()->CheckCash()) || 0 > pActPC->GetTrade()->GetCash() || pActPC->GetCash() < pActPC->GetTrade()->GetCash())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ActPC Cash = %d, ActTrade Cash = %d, ActPC Mile = %d, ActTrade Mile = %d, RcvPC Cash = %d, RcvTrade Cash = %d, RcvPC Mile = %d, RcvTrade Mile = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetCash(), pActPC->GetTrade()->GetCash(), pActPC->GetMile(), pActPC->GetTrade()->GetMile(), pRcvPC->GetCash(), pRcvPC->GetTrade()->GetCash(), pRcvPC->GetMile(), pRcvPC->GetTrade()->GetMile());
		SC_ERROR(szError);
		return false;
	}

	if( 0 > pRcvPC->GetTrade()->GetCash()									// 대상자 거래캐쉬가 0 보다 작을때
		|| pRcvPC->GetCash() < pRcvPC->GetTrade()->GetCash())					// 대상자 보유캐쉬보다 거래할캐쉬가 더 클때
	{
		ErrCharGUID = pRcvPC->GetGUID();

		char szError[512] = {0,};
		sprintf(szError, "CheckMoney() -- if( 0 > pRcvPC->GetTrade()->GetCash() || pRcvPC->GetCash() < pRcvPC->GetTrade()->GetCash())\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d], ActPC Cash = %d, ActTrade Cash = %d, ActPC Mile = %d, ActTrade Mile = %d, RcvPC Cash = %d, RcvTrade Cash = %d, RcvPC Mile = %d, RcvTrade Mile = %d\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID(), pActPC->GetCash(), pActPC->GetTrade()->GetCash(), pActPC->GetMile(), pActPC->GetTrade()->GetMile(), pRcvPC->GetCash(), pRcvPC->GetTrade()->GetCash(), pRcvPC->GetMile(), pRcvPC->GetTrade()->GetMile());
		SC_ERROR(szError);
		return false;
	}


	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 슬롯의 빈공간등을 검사하여 에러면 false & 에러 아바타 아이디 반환
// Update	: 2005.08.10 dhpark
// Note		: AvailableMoveItemsToOtherPlayer() 함수는 Act의 거래아이템리스트로 
//			: Rcv의 컨테이너별 빈슬롯을 검사하므로 false이면 Rcv가 빈슬롯이 없는 경우입니다. 
//			: Act가 빈슬롯이 없다고 보내던 에러를 Rcv가 빈슬롯이 없다는 것으로 수정
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckItemListForTrade(GU_ID& ErrCharGUID, CPC* pActPC, DBPCItem arrActDBPCItem[], UINT8 byActDBPCItemCnt, CPC* pRcvPC, DBPCItem arrRcvDBPCItem[], UINT8 byRcvDBPCItemCnt)
{
	if(!AvailableMoveItemsToOtherPlayer(pActPC, byActDBPCItemCnt, arrActDBPCItem, pRcvPC))
	{
		ErrCharGUID = pRcvPC->GetGUID();

		char szError[512] = {0,};
		sprintf(szError, "CheckItemListForTrade() -- if(!AvailableMoveItemsToOtherPlayer(pActPC, byActDBPCItemCnt, arrActDBPCItem, pRcvPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return false;
	}

	if(!AvailableMoveItemsToOtherPlayer(pRcvPC, byRcvDBPCItemCnt, arrRcvDBPCItem, pActPC))
	{
		ErrCharGUID = pActPC->GetGUID();

		char szError[512] = {0,};
		sprintf(szError, "CheckItemListForTrade() -- if(!AvailableMoveItemsToOtherPlayer(pRcvPC, byRcvDBPCItemCnt, arrRcvDBPCItem, pActPC)\n");
		SC_ERROR(szError);
		sprintf(szError, "    ActName = %s[%d], RcvName = %s[%d]\n", pActPC->GetName(), pActPC->GetCharID(), pRcvPC->GetName(), pRcvPC->GetCharID());
		SC_ERROR(szError);
		return false;
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2005.07.28 dhpark
// Note		: 두 아바타간의 거리를 체크
// Update	: 2005.07.29 dhpark
// Note		: 스테이지와 맵그룹 검사(동일한 지역에 있는지 검사)
////////////////////////////////////////////////////////////////////////////////
bool CPCMain::CheckInterval(CPC* pSrcPC, CPC* pDstPC)
{
	UINT uiSrcStageID = pSrcPC->GetStageID();
	UINT uiSrcMapGroupID = pSrcPC->GetMapGroupID();
	UINT uiDstStageID = pDstPC->GetStageID();
	UINT uiDstMapGroupID = pDstPC->GetMapGroupID();

	if(uiSrcStageID != uiDstStageID || uiSrcMapGroupID != uiDstMapGroupID)
	{
		return false;
	}

	float fSrcPosX = pSrcPC->GetPosX();
	float fSrcPosY = pSrcPC->GetPosY();
	float fDstPosX = pDstPC->GetPosX();
	float fDstPosY = pDstPC->GetPosY();

	if((fDstPosX > fSrcPosX - CHECK_INTERVAL_X && fDstPosX < fSrcPosX + CHECK_INTERVAL_X) && 
		(fDstPosY > fSrcPosY - CHECK_INTERVAL_Y && fDstPosY < fSrcPosY + CHECK_INTERVAL_Y)) 
	{
		return true;
	}
	return false;	
}

bool CPCMain::DSBuyFromNPC(CPC *pPC, int iNpcID, int iShopID, UINT8 iSlot, __int64 iGMoney, DBPCItem *pDBItem)
{
	pPC->SetMoney(iGMoney);

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pDBItem->ItemData.iItemID);
	if(pItemInfo)
	{
		int iCreateCount = pDBItem->ItemData.iStackCount;

		CItem *pItem = pPC->GetItem((CONTAINER_TYPE)pDBItem->ContainerInfo.ContainerType, (UINT8)pDBItem->ContainerInfo.SlotIndex);
		if(pItem)
		{
			// 갱신.
			if(pItem->GetItemNo() == pDBItem->ItemData.iItemNo)
			{	
				iCreateCount = iCreateCount - pItem->GetStackNow();
			}
		}

#ifdef __EVENT_LOG
		// EventLoging
		Logging_Event(pPC, &pItemInfo->m_EventCheck, iCreateCount);
#endif		
		//CPCMain::LoggingCreateItem(pPC, pDBItem->ItemData, ITEM_CREATE_TYPE_BUY_GMONEY ,iCreateCount);
		Logging_Item(pPC, &pDBItem->ItemData, COSPPacket4Log::LOGTYPE_ITEM::BUY_FROM_NPC ,iCreateCount);
	}

	pPC->SetItemInfo(pDBItem );

	// 아이템 패킷 보내기
	SendContainerSlotItemInfo(pPC,(CONTAINER_TYPE)pDBItem->ContainerInfo.ContainerType, pDBItem->ContainerInfo.SlotIndex);

	// money 획득 동기화
	STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
	SendUpdateStatEx(pPC,1,&tStatPack);

	// 성공
	SendPacket_NPC_SHOP_SC_BUY(pPC, 0);
	return true;
}

//  NPC 에게 팔기
bool CPCMain::DSSellToNPC(CPC *pPC, __int64 iGMoney, TRASH_ITEM *pTrashItem)
{


	CItem *pItem = pPC->GetItem(pTrashItem->iContainerSlot.ContainerType, pTrashItem->iContainerSlot.SlotIndex);
	if(!pItem || !pItem->IsValid()) return false;

	CItemInfo *pItemInfo = GetItemInfoManager()->GetInfo(pItem->GetItemID());

	// 돈갱신
	pPC->SetMoney(iGMoney);
	// money 획득 동기화
	STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
	SendUpdateStatEx(pPC,1,&tStatPack);

	// 아이템 삭제
	if(pPC->TrashItem(pTrashItem->iContainerSlot.ContainerType, pTrashItem->iContainerSlot.SlotIndex, pTrashItem->iCount))
	{
		SendPacket_TRASH(pPC,1,pTrashItem);
	}

	return true;

}

////////////////////////////////////////////////////////////////////////////////
// Create	: 2006.11.28 dhpark
// Note		: 아이템스킬을 이용한 아이템판매
////////////////////////////////////////////////////////////////////////////////
void CPCMain::Proc_ITEMSKILL_CS_SELL(CPC* pPC, CONTAINER_SLOT* pSkillItemPos, int iSkillID, CONTAINER_ITEM* pSellItem)
{
	// 상태 검사
	if(!pPC->CheckDoing(DOING_PLAY))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pPC->CheckDoing(DOING_TRADE))\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], iDoing = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->GetDoing());
		SC_ERROR(szError);
		return;
	}

	// 블록중인지 검사
	if(pPC->IsBlock())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(pPC->IsBlock())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], IsBlock() = %d\n", pPC->GetName(), pPC->GetCharID(), pPC->IsBlock());
		SC_ERROR(szError);
		return;
	}

	// 죽었는지 검사
	if(pPC->IsDead())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(pPC->IsDead())\n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d] \n", pPC->GetName(), pPC->GetCharID());
		SC_ERROR(szError);
		return;
	}

	// 아이템이 존재하는지 검사
	CItem* pSkillItem = pPC->GetItem(pSkillItemPos->ContainerType, pSkillItemPos->SlotIndex);
	if(!pSkillItem)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pSkillItem) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ContainerType = %d, SlotIndex = %d \n", pPC->GetName(), pPC->GetCharID(), pSkillItemPos->ContainerType, pSkillItemPos->SlotIndex);
		SC_ERROR(szError);
		return;
	}

	// 아이템이 장착되어있는지 검사
	if(!IsEquipProc(pSkillItemPos->ContainerType))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!IsEquipProc(pSkillItemPos->ContainerType)) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ContainerType = %d \n", pPC->GetName(), pPC->GetCharID(), pSkillItemPos->ContainerType);
		SC_ERROR(szError);
		return;
	}

	// 아이템정보 검사
	CItemInfo* pSkillItemInfo = GetItemInfoManager()->GetInfo(pSkillItem->GetItemID());
	if(!pSkillItemInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pSkillItemInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), pSkillItem->GetItemID());
		SC_ERROR(szError);
		return;
	}

	// 유효기간만료 검사
	if(0 < pSkillItemInfo->m_iTimeType && 0 >= pSkillItem->GetLifeTime())
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pSkillItemInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemNo = %I64d \n", pPC->GetName(), pPC->GetCharID(), pSkillItem->GetItemNo());
		SC_ERROR(szError);
		return;
	}

	if (pSkillItemInfo->m_uIsOldPet == 0)
	{
		int iSkillIndex = pSkillItemInfo->FindItemSkill(iSkillID);
		// 스킬을 아이템이 가지고 있는지 검사. 0보다 작으면 없는 스킬
		if(0 > iSkillIndex)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(0 > iSkillIndex) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], ItemID = %d, SkillID = %d \n", pPC->GetName(), pPC->GetCharID(), pSkillItem->GetItemID(), iSkillID);
			SC_ERROR(szError);
			return;
		}
		// 스킬이 상점판매속성을 가지고 있는지 검사
		CSkillInfo* pSkillInfo = GetSkillMgr()->GetSkillInfo(iSkillID);
		if(!pSkillInfo)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pSkillInfo) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], SkillID = %d \n", pPC->GetName(), pPC->GetCharID(), iSkillID);
			SC_ERROR(szError);
			return;
		}
		if(SST_ITEM_SELL != pSkillInfo->m_iSpecialSkillType)
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(SST_ITEM_SELL != pSkillInfo->m_iSpecialSkillType) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], SkillID = %d \n", pPC->GetName(), pPC->GetCharID(), iSkillID);
			SC_ERROR(szError);
			return;
		}
	}
	else
	{
		//	劤녘膠털뙤唐청唐欺構맡세콘
		t_Pet_Skill petSkill;
		petSkill.nSkillID		= 1002;
		petSkill.nSkillLevel	= 1;
		CPet *pPet = pPC->GetPetManager().GetPet(pSkillItem->GetItemNo());
		if (pPet == NULL)
		{
			return ;
		}
		if (!pPet->IsLearnedSkill(petSkill))
		{
			char szError[512] = {0,};
			sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pPet->IsLearnedSkill(petSkill)) \n");
			SC_ERROR(szError);
			sprintf(szError, "    CharName = %s[%d], SkillID = %d \n", pPC->GetName(), pPC->GetCharID(), petSkill.nSkillID);
			SC_ERROR(szError);
			return ;
		}
	}



	// 판매할 아이템에 대한 검사들...
	// 판매할 아이템의 정보생성
	ITEM stSellItem;
	if(!pPC->MakeItem(pSellItem->SlotInfo.ContainerType, pSellItem->SlotInfo.SlotIndex, stSellItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pPC->MakeItem()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), pSellItem->Item.iItemID);
		SC_ERROR(szError);
		return;
	}

	// 생성된 정보와 클라이언트가 보낸정보 비교
	if(stSellItem.iItemNo != pSellItem->Item.iItemNo || stSellItem.iStackCount < pSellItem->Item.iStackCount)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(stSellItem.iItemNo != pSellItem->Item.iItemNo || stSellItem.iStackCount < pSellItem->Item.iStackCount) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], stSellItem.iItemNo = %I64d, pSellItem->Item.iItemNo = %I64d, stSellItem.iStackCount = %d, pSellItem->Item.iStackCount = %d \n", pPC->GetName(), pPC->GetCharID(), stSellItem.iItemNo, pSellItem->Item.iItemNo, stSellItem.iStackCount, pSellItem->Item.iStackCount);
		SC_ERROR(szError);
		return;
	}

	// 판매할 아이템정보 검사
	CItemInfo* pSellItemInfo = GetItemInfoManager()->GetInfo(stSellItem.iItemID);
	if(!pSellItemInfo)
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pSellItemInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), stSellItem.iItemID);
		SC_ERROR(szError);
		return;
	}

	// 판매가능한지 검사
	if(!pSellItemInfo->CheckAvailable(ITEM_AVAILABLE_SELL))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(!pSellItemInfo) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), stSellItem.iItemID);
		SC_ERROR(szError);
		return;
	}

	// 캐쉬템인지 검사
	if(pSellItemInfo->m_bCash) //캐쉬아이템은 팔기 되지 않음. // 기획적 정책. 2006. 4. 26
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(pSellItemInfo->m_bCash) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), stSellItem.iItemID);
		SC_ERROR(szError);
		return;
	}

	// 삭제용 정보생성
	TRASH_ITEM tTrashItem = {pSellItem->SlotInfo,pSellItem->Item.iStackCount};
	DBPCItem ResDBItem = {0,};
	if(0 >= pPC->MakeContainerSlotItemForTrash(1,&tTrashItem, &ResDBItem))
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(0 >= pPC->MakeContainerSlotItemForTrash()) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), stSellItem.iItemID);
		SC_ERROR(szError);
		return;
	}

	// 판매가격 결정
	int iSellPrice = GET_SELL_PRICE(pSellItemInfo->m_iPrice, pSellItem->Item.iStackCount,ITEMSKILL_SELL_PERCENT,pPC->GetSellRatio());
	__int64 iGMoney = pPC->GetMoney() + iSellPrice;
	// 맥스머니 검사
#ifdef __USE_SAFE_ELY
	if(UNSAFE_ELY(iGMoney))
#else
	if(MAX_MONEY < iGMoney)
#endif
	{
		char szError[512] = {0,};
		sprintf(szError, "Proc_ITEMSKILL_CS_SELL() -- if(MAX_MONEY < iGMoney) \n");
		SC_ERROR(szError);
		sprintf(szError, "    CharName = %s[%d], ItemID = %d \n", pPC->GetName(), pPC->GetCharID(), stSellItem.iItemID);
		SC_ERROR(szError);
		return;
	}

	// 돈갱신
	pPC->SetMoney(iGMoney);
	// money 획득 동기화
	STATUS_CHANGE_EX tStatPack = {STATUS_EX_ELY,pPC->GetMoney()};
	SendUpdateStatEx(pPC,1,&tStatPack);

	// 아이템 삭제
	if(pPC->TrashItem(tTrashItem.iContainerSlot.ContainerType, tTrashItem.iContainerSlot.SlotIndex, tTrashItem.iCount))
	{
		SendPacket_TRASH(pPC,1,&tTrashItem);
	}

	Logging_Item(pPC, &stSellItem, COSPPacket4Log::LOGTYPE_ITEM::SELL_TO_NPC, tTrashItem.iCount, NULL);

	//// DB Sending
	CDBJobMsg* pMsg = GetDBJobQueueEx()->AllocDBJobMsg();
	if(pMsg)
	{
		pMsg->Init(ITEM_SD_SELL_TO_NPC);
		*pMsg << pPC->GetCharID();
		*pMsg << iGMoney;
		pMsg->PushBack(&ResDBItem, sizeof(DBPCItem));
		pMsg->PushBack(&tTrashItem, sizeof(TRASH_ITEM));

		if(!GetDBJobQueueEx()->AddDBJob(pMsg))
		{
			GetDBJobQueueEx()->Free(pMsg);
		}
	}
}
